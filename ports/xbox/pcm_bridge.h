#ifndef SUNSET_PCM_BRIDGE_H
#define SUNSET_PCM_BRIDGE_H
#include <stdint.h>
#include <stddef.h>

/* Q16 streaming conversion from the arcade's exact 3579545/64 Hz
 * to native Xbox stereo PCM. Keep the interpolation phase across frames. */
struct pcm_bridge { unsigned phase; int16_t previous[2]; int valid; };

static inline unsigned pcm_bridge_step(unsigned queued)
{
    const int nominal = 76364; /* round(65536*3579545/(64*48000)) */
    int adjust = ((int)queued - 4096) / 2;
    if (adjust < -1500) adjust = -1500;
    if (adjust > 1500) adjust = 1500;
    return nominal + adjust;
}

static inline unsigned pcm_bridge_convert(struct pcm_bridge *s,
    const int16_t *in, size_t frames, int16_t *out,
    unsigned capacity, unsigned step, int volume)
{
    unsigned written = 0;
    for (size_t i = 0; i < frames; ++i, in += 2) {
        if (s->valid) {
            while (s->phase < 65536) {
                if (written < capacity) {
                    for (unsigned c = 0; c < 2; ++c) {
                        int interpolated = s->previous[c] +
                            (((in[c] - s->previous[c]) * (int)(s->phase >> 1)) >> 15);
                        int sample = volume == 5 ? interpolated : interpolated * volume / 5;
                        *out++ = sample > 32767 ? 32767 : sample < -32768 ? -32768 : sample;
                    }
                    ++written;
                }
                s->phase += step;
            }
            s->phase -= 65536;
        }
        s->previous[0] = in[0];
        s->previous[1] = in[1];
        s->valid = 1;
    }
    return written;
}
#endif
