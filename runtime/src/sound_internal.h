/**
 *    Name:        sound_internal.h
 *    Description: between the game's sound board (sound_board.c) and its Z80's timing model (sound_cpu.c)
 *    Version:     0.1.0
 *    Created:     29-11-2026
 *    Modified:    29-11-2026
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 *    Three clocks: the board's time is the 68000's cycles (SSRIDERS_CPU_CLOCK, 16 MHz), the Z80 counts its own
 *    (SSRIDERS_SOUND_CPU_CLOCK, 8 MHz), and the YM2151 and the K053260 run on theirs (SSRIDERS_SOUND_CLOCK,
 *    3.579545 MHz). Every time the sound board keeps is in the Z80's cycles; what the chips do on their clock (a
 *    sample every 64, the K053260's timer step every 16, the YM2151's timers) falls on the first Z80 cycle at or
 *    after it, as tools/core/konami/reference/sound/ksound_053260.cpp has it (chip_to_z80, samples_before).
 */
#ifndef SSRIDERS_SOUND_INTERNAL_H
#define SSRIDERS_SOUND_INTERNAL_H

#include "ssriders/sound_board.h"

#include <stdbool.h>
#include <stdint.h>

/* The board's time when the Z80 has run 'cycles', and the first Z80 cycle at or after board time 'time' */
static inline uint64_t sound_board_time(uint64_t cycles)
{
	return cycles * SSRIDERS_CPU_CLOCK / SSRIDERS_SOUND_CPU_CLOCK;
}

static inline uint64_t sound_z80_time(uint64_t time)
{
	return (time * SSRIDERS_SOUND_CPU_CLOCK + SSRIDERS_CPU_CLOCK - 1) / SSRIDERS_CPU_CLOCK;
}

/* The first Z80 cycle at or after the chips' clock 'clocks' */
static inline uint64_t sound_chip_to_z80(uint64_t clocks)
{
	return (clocks * SSRIDERS_SOUND_CPU_CLOCK + SSRIDERS_SOUND_CLOCK - 1) / SSRIDERS_SOUND_CLOCK;
}

/* ---- the Z80 (sound_cpu.c) ---- */

/* At power on, at Z80 cycle 'cycle' */
void sound_cpu_reset(uint64_t cycle);
/* The program up to its main loop's top past board time 'until' */
void sound_cpu_run(uint64_t until);
/* The 68000's IRQ goes up */
void sound_cpu_irq(void);
/* A write of FC00: the NMI's line down, and the K053260's next SH1 pulse 4 cycles on or later raises it */
void sound_cpu_arm_nmi(void);
/* The K053260's SH1 pulses at Z80 cycle 'cycle': the NMI's line goes up where a write of FC00 lowered it */
void sound_cpu_sh1(uint64_t cycle);
/* The Z80's time: where the running block's accesses happen, and where the next block starts */
uint64_t sound_cpu_access(void);
uint64_t sound_cpu_clock(void);

/* ---- the board (sound_board.c) ---- */

/* The Z80's bus: memory map and chips (MAME's tmnt2.cpp ssriders_audio_map) */
uint8_t sound_bus_read(uint16_t address);
void sound_bus_write(uint16_t address, uint8_t data);
/* The YM2151's timers due by Z80 cycle 'cycle', in the order they run out, and the K053260's timer steps */
void sound_timers_due(uint64_t cycle);
#if defined(SSRIDERS_XBOX_FIXED_VIDEO) && !defined(SSRIDERS_XBOX_REFERENCE_SOUND)
uint64_t sound_timer_b_unlatched_deadline(void);
#endif

#endif
