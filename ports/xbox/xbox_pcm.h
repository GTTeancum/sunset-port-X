#ifndef SUNSET_XBOX_PCM_H
#define SUNSET_XBOX_PCM_H
#include <hal/audio.h>
#include <stdint.h>
#include <string.h>
#include <xboxkrnl/xboxkrnl.h>

extern AC97_DEVICE ac97Device;
enum { PCM_SLOTS=32, PCM_SLOT_FRAMES=1024 };
static int16_t (*pcm_buffers)[PCM_SLOT_FRAMES*2];
static unsigned pcm_lengths[PCM_SLOTS];
static unsigned pcm_primed;
static int pcm_running;
static int pcm_digital=1;
static volatile uint8_t *const ac97=(volatile uint8_t *)0xfec00000;

static int pcm_startup(void)
{
    pcm_buffers=MmAllocateContiguousMemory(sizeof(*pcm_buffers)*PCM_SLOTS);
    if (!pcm_buffers) return 0;
    XAudioInit(16,2,NULL,NULL);
    /* The original Xbox WM9709 has fixed volume. xemu's emulated STAC9700
       starts muted; touch mixer registers only if that codec identifies itself. */
    volatile uint16_t *codec=(volatile uint16_t *)ac97;
    if (codec[0x7c/2]==0x8384 && codec[0x7e/2]==0x7600) {
        codec[0x02/2]=0;
        codec[0x18/2]=0x0808;
    }
    return 1;
}

/* Pause both DMA engines and, when flushing, reset to descriptor zero.
 * Same cold-ring technique as Perfect Dark X; never overwrite a live slot. */
static int pcm_reset(void)
{
    static const unsigned control[2]={0x11b,0x17b};
    XAudioPause();
    pcm_running=0;
    pcm_primed=0;
    for (unsigned i=0;i<2;++i) {
        const unsigned cr=control[i];
        ac97[cr]=0x1e;
        uint64_t start=KeQueryPerformanceCounter();
        uint64_t budget=KeQueryPerformanceFrequency()/10;
        while (ac97[cr]&2)
            if (KeQueryPerformanceCounter()-start>=budget) return 0;
        ac97[cr-5]=0xff;
    }
    memset(pcm_lengths,0,sizeof(pcm_lengths));
    ac97Device.nextDescriptor=0;
    ac97Device.mmio[0x110>>2]=MmGetPhysicalAddress((void *)ac97Device.pcmOutDescriptor);
    ac97Device.mmio[0x170>>2]=MmGetPhysicalAddress((void *)ac97Device.pcmSpdifDescriptor);
    return 1;
}

static unsigned pcm_channel_depth(unsigned offset, unsigned next)
{
    /* Status bit zero is DMA halted. If LVI was completed the ring is empty,
       otherwise CIV still owns its buffer. PICB counts remaining 16-bit words. */
    unsigned civ=ac97[offset+4]&31;
    unsigned status=ac97[offset+6];
    unsigned remaining=*(volatile uint16_t *)(ac97+offset+8) / 2;
    if (civ!=(ac97[offset+4]&31)) return pcm_lengths[civ];
    if ((status&3)==3 && civ==((next+31)&31)) return 0;
    unsigned depth=(next-civ)&31;
    if (!depth) return 0;
    unsigned total=remaining>pcm_lengths[civ] ? pcm_lengths[civ] : remaining;
    for (unsigned i=1;i<depth;++i) total+=pcm_lengths[(civ+i)&31];
    return total;
}

static unsigned pcm_queued(void)
{
    if (!pcm_running) return pcm_primed;
    unsigned next=ac97Device.nextDescriptor;
    unsigned analog=pcm_channel_depth(0x110,next);
    /* xemu models S/PDIF registers but never consumes their descriptors.
       If S/PDIF falls several DMA packets behind analog, stop that engine
       rather than let its inactive ring backpressure working audio. */
    unsigned lead=((ac97[0x114]&31)-(ac97[0x174]&31))&31;
    if (pcm_digital && lead>=4 && lead<=24) {
        ac97[0x17b]=0x1c;
        pcm_digital=0;
    }
    unsigned digital=pcm_digital?pcm_channel_depth(0x170,next):0;
    return analog>digital?analog:digital;
}

static void pcm_resume(void)
{
    ac97[0x11b]=0x1d;
    if (pcm_digital) ac97[0x17b]=0x1d;
}

static int pcm_submit(const int16_t *samples,unsigned frames)
{
    if (!frames || frames>PCM_SLOT_FRAMES) return 0;
    unsigned slot=ac97Device.nextDescriptor;
    /* Keep a ring slot clear behind each active DMA engine. */
    if (pcm_running) {
        for (unsigned offset=0x110;offset<=(pcm_digital?0x170:0x110);offset+=0x60) {
            unsigned civ=ac97[offset+4]&31;
            if (slot==civ || ((slot+1)&31)==civ) return 0;
        }
    }
    memcpy(pcm_buffers[slot],samples,frames*4);
    pcm_lengths[slot]=frames;
    __asm__ volatile("sfence" ::: "memory");
    XAudioProvideSamples((uint8_t *)pcm_buffers[slot],frames*4,FALSE);
    if (!pcm_running) {
        pcm_primed+=frames;
        if (pcm_primed>=4096) {
            pcm_running=1;
            pcm_resume();
        }
    }
    return 1;
}
#endif
