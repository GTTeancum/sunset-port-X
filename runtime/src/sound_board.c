/**
 *    Name:        sound_board.c
 *    Description: the game's own sound board: the Z80's memory map, the sound chips and their samples, the
 *                 frame's hashes and mix
 *    Version:     0.1.0
 *    Created:     29-11-2026
 *    Modified:    29-11-2026
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 *    Behavior follows MAME's konami/tmnt2.cpp (Nicola Salmoria): ssriders_audio_map, sound_arm_nmi_w and
 *    z80_nmi_w, the routes' gains; sound/k053260.cpp's ports between the two CPUs; and how MAME's sound streams
 *    make their samples, as tools/core/konami/reference/sound/ksound_053260.cpp keeps them for the reference.
 *    MAME's terms are in tools/core/konami/reference/mame/LICENSE. Every chip catches up with the present (the
 *    running block's time) before the program writes it, and before it reads the YM2151 or the K053260's
 *    voices' status, as MAME's streams update before those. The Simpsons' runtime/src/sound_board.c is the
 *    model; here the chips' clock is not the Z80's, so what they do on theirs (samples, timers, the K053260's
 *    timer steps) falls on the first Z80 cycle at or after it (sound_internal.h).
 */
#include "sound_internal.h"

#include "game/data.h"
#include "sound/support.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

ssriders_sound_board ssriders_sound;

#define SAMPLE_CLOCKS 64    /* both chips' samples, on the chips' clock */
#define TIMER_CLOCKS  16    /* the K053260's timer step, on its clock */
#define NO_TIME UINT64_MAX

#define PROGRAM_END 0xF000u /* the program and its data: 0000-EFFF */
#define RAM_END     0xF800u
#define FM_PORTS    0xF800u /* F800-F801 */
#define PCM_PORTS   0xFA00u /* FA00-FA2F */
#define PCM_END     0xFA30u
#define PCM_STATUS  0x29    /* the voices' status */
#define NMI_ARM     0xFC00u

#define MIX_FM  1.0f        /* tmnt2.cpp's routes: the YM2151's output 0 to the left, 1 to the right */
#define MIX_PCM 0.7f        /* the K053260's two, each to its side */

/* how many samples start before Z80 cycle 'cycle' (sample n starts at the chips' clock 64 n) */
static uint64_t samples_before(uint64_t cycle)
{
	return cycle == 0 ? 0 : (cycle - 1) * SSRIDERS_SOUND_CLOCK / ((uint64_t)SAMPLE_CLOCKS * SSRIDERS_SOUND_CPU_CLOCK) + 1;
}

/* ---- a chip's samples: its two outputs interleaved, from sample number 'first' on ---- */

typedef struct
{
	float *data;
	size_t count, capacity;     /* values, not samples */
	uint64_t first;
	uint64_t made;              /* samples made so far */
	float *taken;               /* the frame's, taken out */
	size_t taken_count, taken_capacity;
} samples;

static samples g_fm_samples, g_pcm_samples;

static void out_of_memory(void)
{
	fprintf(stderr, "The sound board ran out of memory for its samples\n");
	exit(3);
}

static void push(samples *source, const int32_t values[2])
{
	if (source->count + 2 > source->capacity)
	{
		source->capacity = source->count + 2 + source->count / 2 + 1024;
		source->data = (float *)realloc(source->data, source->capacity * sizeof(float));
		if (!source->data)
			out_of_memory();
	}
	/* as MAME's streams hand them: the value / 32768 */
	source->data[source->count++] = (float)values[0] * (1.0f / 32768.0f);
	source->data[source->count++] = (float)values[1] * (1.0f / 32768.0f);
	source->made++;
}

static void reset_samples(samples *source)
{
	source->count = 0;
	source->first = source->made = 0;
	source->taken_count = 0;
}

/* ---- time ---- */

static uint64_t g_now_override = NO_TIME;    /* while a timer runs out or steps, its own time */

static uint64_t now(void)
{
	return g_now_override != NO_TIME ? g_now_override : sound_cpu_access();
}

/* ---- the YM2151 (its IRQ goes nowhere on this board) ---- */

static uint64_t g_deadline[2] = { NO_TIME, NO_TIME };    /* its timers, in Z80 cycles */
static uint64_t g_busy_until;
#if defined(SSRIDERS_XBOX_FIXED_VIDEO) && !defined(SSRIDERS_XBOX_REFERENCE_SOUND)
uint64_t sound_timer_b_unlatched_deadline(void)
{
	return (ssriders_sound.fm.status & 2u) ? NO_TIME : g_deadline[1];
}
#endif

static void fm_catch_up(uint64_t cycle)
{
	const uint64_t due = samples_before(cycle);

	while (g_fm_samples.made < due)
	{
		int32_t output[2];

		ssriders_ym2151_generate(&ssriders_sound.fm, output);
		push(&g_fm_samples, output);
	}
}

static void fm_set_timer(void *host, int timer, int32_t clocks)
{
	(void)host;
	g_deadline[timer] = clocks < 0 ? NO_TIME : now() + sound_chip_to_z80((uint64_t)clocks);
}

static void fm_set_busy_end(void *host, uint32_t clocks)
{
	(void)host;
	g_busy_until = now() + sound_chip_to_z80(clocks);
}

static bool fm_is_busy(void *host)
{
	(void)host;
	return now() < g_busy_until;
}

/* ---- the K053260 ---- */

#ifdef SSRIDERS_XBOX_FIXED_VIDEO
/* The first Z80 cycle at or after each 16-clock K053260 edge. Replace the
 * 32-bit CPU's software 64-bit divide on every poll with the very same
 * ceiling division carried forward: floor((n*N + D - 1)/D), n = 1, 2, ...
 * No timer event, sample or Z80 step is coalesced. */
static uint64_t g_pcm_edge;
static uint32_t g_pcm_remainder;

static inline void next_pcm_edge(void)
{
	const uint32_t n = TIMER_CLOCKS * SSRIDERS_SOUND_CPU_CLOCK;
	const uint32_t d = SSRIDERS_SOUND_CLOCK;
	g_pcm_edge += n / d;
	g_pcm_remainder += n % d;
	if (g_pcm_remainder >= d)
	{
		g_pcm_remainder -= d;
		g_pcm_edge++;
	}
}
#else
static uint64_t g_timer_steps;    /* the timer's steps taken: step n is at the chip's clock 16 (n + 1) */
#endif

static void pcm_catch_up(uint64_t cycle)
{
	const uint64_t due = samples_before(cycle);

	while (g_pcm_samples.made < due)
	{
		int32_t output[2];

		ssriders_k053260_generate(&ssriders_sound.pcm, output);
		push(&g_pcm_samples, output);
	}
}

void sound_timers_due(uint64_t cycle)
{
	for (;;)
	{
		const int timer = g_deadline[0] <= g_deadline[1] ? 0 : 1;
		const uint64_t when = g_deadline[timer];

		if (when > cycle)
			break;
		g_deadline[timer] = NO_TIME;
		fm_catch_up(when);
		g_now_override = when;
		ssriders_ym2151_timer_expired(&ssriders_sound.fm, timer);
		g_now_override = NO_TIME;
	}
	/* (its SH1 pulses, at every fourth step from the first, are the Z80's NMI where FC00 armed it: sound_cpu.c) */
	for (;;)
	{
#ifdef SSRIDERS_XBOX_FIXED_VIDEO
		const uint64_t when = g_pcm_edge;
#else
		const uint64_t when = sound_chip_to_z80((uint64_t)TIMER_CLOCKS * (g_timer_steps + 1));
#endif

		if (when > cycle)
			break;
		g_now_override = when;
		if (ssriders_k053260_step_timer(&ssriders_sound.pcm))
			sound_cpu_sh1(when);
		g_now_override = NO_TIME;
#ifdef SSRIDERS_XBOX_FIXED_VIDEO
		next_pcm_edge();
#else
		g_timer_steps++;
#endif
	}
}

/* ---- the Z80's bus ---- */

const uint8_t *(*ssriders_sound_data)(uint32_t place);

/* The sound program's data byte at a place of its region, where ssriders_sound_data says (else game_sound) */
static const uint8_t *sound_byte(uint32_t place)
{
	return ssriders_sound_data ? ssriders_sound_data(place) : &game_sound[place];
}

const uint8_t *ssriders_sound_data_at(uint32_t address)
{
	const uint8_t *byte = NULL;

	address &= 0xFFFFu;
	if (address < PROGRAM_END)
		byte = sound_byte(address);
	if (byte)
		return byte;
	fprintf(stderr, "The sound program read data at %04X in frame %llu, where it has none\n",
		(unsigned)address, (unsigned long long)ssriders_board.frame);
	exit(3);
}

#define SOUND_RECORD_COPIES 32
#define SOUND_RECORD_SIZE   64u    /* the largest record the program reads (an FM voice: 25 bytes), and some more */

const void *ssriders_sound_record(uint32_t address)
{
	static uint8_t copies[SOUND_RECORD_COPIES][SOUND_RECORD_SIZE];
	static unsigned next;
	/* (the first byte the program asks for must be there; on the ROM set's image the rest follows it) */
	const uint8_t *first = ssriders_sound_data_at(address);
	uint8_t *copy;

	if (!ssriders_sound_data)
		return first;
	copy = copies[next++ % SOUND_RECORD_COPIES];
	for (uint32_t offset = 0; offset < SOUND_RECORD_SIZE; offset++)
	{
		const uint32_t at = (address + offset) & 0xFFFFu;
		const uint8_t *byte = at < PROGRAM_END ? sound_byte(at) : NULL;

		copy[offset] = byte ? *byte : 0u;
	}
	return copy;
}

/* A table the program reads by name: on the ROM set's image, its bytes where they are; on the assets' pieces, a
   copy of the program's bytes from its place to the program's end, as the program reads it (past its own piece
   into the next), 0 where the assets give nothing (code). A table read from past its start (counted from one,
   or by a base before it) has its data a little after its place */
#define SOUND_TABLE_LEAD 0x100u

static const uint8_t *copy_sound_table(uint32_t place, const char **problem)
{
	uint32_t lead = 0, length = 0;
	uint8_t *copy;

	*problem = NULL;
	if (place >= PROGRAM_END)
	{
		*problem = "a sound table is outside the program";
		return NULL;
	}
	if (!ssriders_sound_data)
		return &game_sound[place];
	while (lead < SOUND_TABLE_LEAD && place + lead < PROGRAM_END && !ssriders_sound_data(place + lead))
		lead++;
	while (place + lead + length < PROGRAM_END && ssriders_sound_data(place + lead + length))
		length++;
	if (!length || (copy = calloc(PROGRAM_END - place + 4u, 1)) == NULL)
	{
		*problem = length ? "no memory for the sound program's tables" : "a sound table is in no asset";
		return NULL;
	}
	for (uint32_t offset = 0; place + offset < PROGRAM_END; offset++)
	{
		const uint8_t *byte = ssriders_sound_data(place + offset);

		copy[offset] = byte ? *byte : 0u;
	}
	return copy;
}

uint8_t sound_bus_read(uint16_t address)
{
	if (address < PROGRAM_END)
		return *ssriders_sound_data_at(address);
	if (address < RAM_END)
		return ssriders_sound.ram[address - PROGRAM_END];
	if (address == FM_PORTS || address == FM_PORTS + 1u)
	{
		fm_catch_up(now());
		return ssriders_ym2151_read(&ssriders_sound.fm, address & 1);
	}
	if (address >= PCM_PORTS && address < PCM_END)
	{
		/* the 68000's two ports (the board's), then the chip's registers (the voices' status after its samples
		   up to the present) */
		if (address < PCM_PORTS + 2u)
			return ssriders_board.sound_ports[address - PCM_PORTS];
		if (address == PCM_PORTS + PCM_STATUS)
			pcm_catch_up(now());
		return ssriders_k053260_read(&ssriders_sound.pcm, address - PCM_PORTS);
	}
	/* (what no device answers reads 0, as runtime/src/sound.c's map) */
	return 0;
}

void sound_bus_write(uint16_t address, uint8_t data)
{
	if (address >= PROGRAM_END && address < RAM_END)
		ssriders_sound.ram[address - PROGRAM_END] = data;
	else if (address == FM_PORTS || address == FM_PORTS + 1u)
	{
		fm_catch_up(now());
		ssriders_ym2151_write(&ssriders_sound.fm, address & 1, data);
	}
	else if (address >= PCM_PORTS && address < PCM_END)
	{
		if (address == PCM_PORTS + 2u || address == PCM_PORTS + 3u)
		{
			/* the Z80's two ports, which the 68000 reads */
			ssriders_sound.answers[address - (PCM_PORTS + 2u)] = data;
			if (ssriders_sound.answers_to_board)
				ssriders_board.sound_ports[address - PCM_PORTS] = data;
		}
		else
		{
			pcm_catch_up(now());
			ssriders_k053260_write(&ssriders_sound.pcm, address - PCM_PORTS, data);
		}
	}
	else if (address == NMI_ARM)
		sound_cpu_arm_nmi();
}

/* ---- the board ---- */

const char *ssriders_sound_init(void)
{
	memset(&ssriders_sound, 0, sizeof(ssriders_sound));
	g_deadline[0] = g_deadline[1] = NO_TIME;
	g_busy_until = 0;
	g_now_override = NO_TIME;
#ifdef SSRIDERS_XBOX_FIXED_VIDEO
	g_pcm_edge = 0;
	g_pcm_remainder = SSRIDERS_SOUND_CLOCK - 1;
	next_pcm_edge();
#else
	g_timer_steps = 0;
#endif
	reset_samples(&g_fm_samples);
	reset_samples(&g_pcm_samples);
	sound_cpu_reset(sound_z80_time(ssriders_board.cycles));

	ssriders_sound.fm.set_timer = fm_set_timer;
	ssriders_sound.fm.set_busy_end = fm_set_busy_end;
	ssriders_sound.fm.is_busy = fm_is_busy;
	ssriders_ym2151_init(&ssriders_sound.fm);
	ssriders_k053260_init(&ssriders_sound.pcm, game_samples, GAME_SAMPLES_SIZE);

	/* the tables the program reads by name (src/sound/tables.c) */
	for (size_t index = 0; index < sound_table_count; index++)
	{
		const char *problem;
		const uint8_t *table = copy_sound_table(sound_tables[index].address, &problem);

		if (!table)
			return problem;
		*sound_tables[index].data = table;
	}
	return NULL;
}

void ssriders_sound_run(uint64_t time)
{
	sound_cpu_run(time);
}

static void sync_with_board(void)
{
	sound_cpu_run(ssriders_board.cycles);
}

void ssriders_sound_attach(void)
{
	ssriders_board.sound_sync = sync_with_board;
	ssriders_board.sound_irq = ssriders_sound_irq;
	ssriders_sound.answers_to_board = true;
}

void ssriders_sound_irq(void)
{
	sound_cpu_irq();
}

uint64_t ssriders_sound_z80_cycles(void)
{
	return sound_cpu_clock();
}

/* ---- the frame ---- */

static uint64_t g_frame_samples_hash;
static uint64_t g_source_hashes[2];
static int16_t *g_mix;
static size_t g_mix_count, g_mix_capacity;

static uint64_t hash_bytes(const void *data, size_t size, uint64_t hash)
{
	const uint8_t *bytes = (const uint8_t *)data;

	for (size_t index = 0; index < size; index++)
		hash = (hash ^ bytes[index]) * 0x100000001b3ull;
	return hash;
}

/* the chip's samples that start before 'due' out of it (into its 'taken'), into the hash */
static uint64_t take(samples *source, uint64_t due, uint64_t hash)
{
	const uint64_t available = source->count / 2;
	const uint64_t wanted = due - source->first;
	const size_t count = (size_t)(wanted < available ? wanted : available) * 2;

	/* Reuse the per-frame scratch storage; sample order is unchanged. */
	if (!source->taken || count > source->taken_capacity)
	{
		source->taken_capacity = count + 256;
		source->taken = (float *)realloc(source->taken,
			source->taken_capacity * sizeof(float));
		if (!source->taken)
			out_of_memory();
	}
	memcpy(source->taken, source->data, count * sizeof(float));
	source->taken_count = count;
	memmove(source->data, source->data + count, (source->count - count) * sizeof(float));
	source->count -= count;
	source->first += count / 2;
#ifdef SSRIDERS_XBOX_FIXED_VIDEO
	/* The retail frontend never requests diagnostic PCM hashes. */
	return hash;
#else
	return hash_bytes(source->taken, count * sizeof(float), hash);
#endif
}

static int16_t to_sample(float value)
{
	const int scaled = (int)(value * 32768.0f);

	return (int16_t)(scaled < -32768 ? -32768 : scaled > 32767 ? 32767 : scaled);
}

void ssriders_sound_end_frame(uint64_t time)
{
	const uint64_t cycle = sound_z80_time(time);
	uint64_t hash = 0xcbf29ce484222325ull;
	size_t count;

	sound_cpu_run(time);
	fm_catch_up(cycle);
	pcm_catch_up(cycle);

	/* the samples that start before the frame's end */
	hash = take(&g_fm_samples, samples_before(cycle), hash);
	g_frame_samples_hash = take(&g_pcm_samples, samples_before(cycle), hash);
#ifndef SSRIDERS_XBOX_FIXED_VIDEO
	g_source_hashes[0] = hash_bytes(g_fm_samples.taken, g_fm_samples.taken_count * sizeof(float), 0xcbf29ce484222325ull);
	g_source_hashes[1] = hash_bytes(g_pcm_samples.taken, g_pcm_samples.taken_count * sizeof(float), 0xcbf29ce484222325ull);
#endif

	/* the mix (tmnt2.cpp's routes to its stereo speaker): the YM2151's two outputs to the left and to the right,
	   the K053260's two to theirs at 0.7 */
	count = (g_fm_samples.taken_count < g_pcm_samples.taken_count ? g_fm_samples.taken_count : g_pcm_samples.taken_count) / 2;
	if (g_mix_capacity < count * 2)
	{
		g_mix_capacity = count * 2 + 1024;
		g_mix = (int16_t *)realloc(g_mix, g_mix_capacity * sizeof(int16_t));
		if (!g_mix)
			out_of_memory();
	}
	g_mix_count = 0;
	for (size_t index = 0; index < count; index++)
	{
		g_mix[g_mix_count++] = to_sample(MIX_FM * g_fm_samples.taken[index * 2] + MIX_PCM * g_pcm_samples.taken[index * 2]);
		g_mix[g_mix_count++] = to_sample(MIX_FM * g_fm_samples.taken[index * 2 + 1] + MIX_PCM * g_pcm_samples.taken[index * 2 + 1]);
	}
}

uint64_t ssriders_sound_samples_hash(void)
{
	return g_frame_samples_hash;
}

void ssriders_sound_source_hashes(uint64_t hashes[2])
{
	hashes[0] = g_source_hashes[0];
	hashes[1] = g_source_hashes[1];
}

uint64_t ssriders_sound_state_hash(void)
{
	const size_t stack = SSRIDERS_SOUND_STACK_START - PROGRAM_END, above = SSRIDERS_SOUND_STACK_END - PROGRAM_END;
	uint64_t hash = hash_bytes(ssriders_sound.ram, stack, 0xcbf29ce484222325ull);

	hash = hash_bytes(ssriders_sound.ram + above, SSRIDERS_SOUND_RAM_SIZE - above, hash);
	return hash_bytes(ssriders_sound.answers, sizeof(ssriders_sound.answers), hash);
}

const int16_t *ssriders_sound_mix(size_t *count)
{
	*count = g_mix_count;
	return g_mix;
}

uint32_t ssriders_sound_mix_rate(void)
{
	return (uint32_t)(SSRIDERS_SOUND_CLOCK / SAMPLE_CLOCKS);
}
