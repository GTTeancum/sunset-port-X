/**
 *    Name:        sound_cpu.c
 *    Description: runs the decompiled sound program on the sound board's time: the Z80's timing model
 *    Version:     0.3.0
 *    Created:     29-11-2026
 *    Modified:    08-12-2026
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 *    The sound program is C (src/sound/, tools/decompile_sound.py) and keeps the Z80's time itself: every
 *    basic block of the original starts with z80_block(cycles). The rules are The Simpsons' (its
 *    runtime/src/sound_cpu.c, which tools/core/konami/reference/sound/ksound_053260.cpp keeps around MAME's Z80
 *    with kref --sound-timing and the table tools/decompile_sound.py writes, build/sound/timing.txt), on this
 *    board's clocks:
 *      - the Z80's time counts in its own cycles (8 MHz) from the board's time 0 and moves on by each block's
 *        cycles (tools/core/z80/timing.py) and the extra cycles of a condition's longer way; the board's time
 *        is SSRIDERS_CPU_CLOCK / SSRIDERS_SOUND_CPU_CLOCK board cycles a Z80 cycle (2);
 *      - when a block starts, the YM2151's timers due by then run out and the K053260's timer steps (both on
 *        the chips' 3.579545 MHz: sound_internal.h), and the Z80 takes the 68000's interrupt if the line is up
 *        and it lets interrupts in (not right after an EI that ended the block before): 13 cycles, the line
 *        goes down (MAME's HOLD_LINE), then the handler (sound_interrupt, 0038); after it returns the same is
 *        looked at again. The main loop lets interrupts in for two windows of NOPs (EI ... DI, 07C7-07D0 and
 *        07D1-07D7): a block starts inside each (game_profile's SOUND_INTERRUPT_WINDOWS), where the interrupt
 *        comes in;
 *      - everything a block reads and writes happens at the time it starts;
 *      - the NMI is the K053260's SH1 (tmnt2.cpp's z80_nmi_w), whose line MAME holds up from the reset, so no
 *        pulse is an edge until a write of FC00 lowers it (sound_arm_nmi_w); the first pulse 4 cycles after
 *        that write or later raises it, and the Z80 takes it where the next block starts, before the IRQ: 11
 *        cycles, IFF1 off, the handler (sound_nmi, 0066), and IFF1 back from IFF2 as its RETN (0073) leaves it. The
 *        main loop writes FC00 only when F69C is not 0 and nothing sets it (the README's coverage: the NMI,
 *        which nothing arms), so no scenario takes one, and the reference's timing model has no rule for it:
 *        this one is this file's own;
 *      - the program has no HALT (z80_halt stops the game);
 *      - LDIR and LDDR (move_block): the block counts the last byte's 16 cycles, every other byte adds 21;
 *      - the board runs the program whenever its time moves on (ssriders_sound_run): from its reset
 *        (sound_reset: the ROM's sum and the RAM's test, some 0.4 s of the Z80's time, then sound_main), then
 *        the main loop again and again until the Z80's time is past the board's (the loop's top, 07C1:
 *        sound_symbols.txt's "loop" line, sound_main_loop). A pass waits there for the YM2151's timer B, so the Z80 may be a pass ahead
 *        of the board; the 68000 only reaches it through the ports and the interrupt, which the Z80 takes at
 *        the next pass's windows.
 *    A jump of the program to sound_main from the interrupt's handler (command FC, the K053260's ROM sum, when
 *    the 68000 writes FF to FA00 before it is done: "JP Z,$026D") leaves
 *    whatever it was in, as the Z80's stack starts over there ("LD SP,F800"): the board runs sound_main up to the
 *    main loop's top and goes on with its loop from there (sound_main, runtime/sound_replaced.txt), as The
 *    Simpsons' board does with its reset. Run as a call, it went back into the pass the interrupt came in, which
 *    ran on (test_rom's sum: one pass more than the reference before command FC, its Z80 RAM apart for 320
 *    frames).
 *    The reset's ROM test adds up the program's 60 KB over the bus (0000-EFFF), code and all, which the game on
 *    its assets alone does not have: the board has its own reset (sound_reset, runtime/sound_replaced.txt), which
 *    gives the sum good chips give in the time they take, as The Simpsons' check_rom does.
 */
#include "sound_internal.h"

#include "sound.h"

#include <setjmp.h>
#include <stdio.h>
#include <stdlib.h>

#define INTERRUPT_CYCLES 13     /* IM 1: the acknowledge, RST 38 */
#define NMI_CYCLES       11     /* the NMI's acknowledge: the return address pushed, on to 0066 */
#define REPEAT_CYCLES    21     /* a repeat of LDIR or LDDR */
#define NMI_BLOCK        4      /* sound_arm_nmi_w: a pulse within 4 cycles of the write does not raise the NMI */

static struct
{
	uint64_t clock;             /* where the next block starts, Z80 cycles */
	uint64_t access;            /* where the running block's reads and writes happen */
	uint64_t nmi_from;          /* the first cycle an SH1 pulse raises the NMI at: 4 after FC00's write */
	bool interrupts;            /* IFF1 */
	bool interrupts_kept;       /* IFF2 */
	bool after_ei;              /* EI ended the block before */
	bool line;                  /* the 68000's IRQ, up until the Z80 takes it */
	bool nmi_line;              /* the NMI's line: up from the reset until a write of FC00 */
	bool nmi_pending;           /* the line went up: the Z80 takes it where the next block starts */
	bool running;               /* past the reset code: the main loop runs */
	bool in_program;            /* the board's loop runs the program (not the power on's reset) */
	jmp_buf loop_top;           /* where a jump to sound_main hands the board back its loop */
} z80;

void sound_cpu_reset(uint64_t cycle)
{
	z80.clock = z80.access = cycle;
	z80.nmi_from = 0;
	z80.interrupts = z80.interrupts_kept = z80.after_ei = z80.line = z80.running = false;
	/* (tmnt2.cpp's machine_reset holds the line up, and at the reset that is no edge) */
	z80.nmi_line = true;
	z80.nmi_pending = false;
}

uint64_t sound_cpu_access(void)
{
	return z80.access;
}

uint64_t sound_cpu_clock(void)
{
	return z80.clock;
}

void sound_cpu_irq(void)
{
	z80.line = true;
}

void sound_cpu_arm_nmi(void)
{
	z80.nmi_line = false;
	z80.nmi_from = z80.access + NMI_BLOCK;
}

void sound_cpu_sh1(uint64_t cycle)
{
	if (z80.nmi_line || cycle < z80.nmi_from)
		return;
	z80.nmi_line = true;
	z80.nmi_pending = true;
}

void sound_cpu_run(uint64_t until)
{
	if (setjmp(z80.loop_top) == 0 && !z80.running)
	{
		/* the reset runs up to the main loop's top (sound_main returns there) */
		z80.running = true;
		sound_reset();
	}
	/* (after a jump to sound_main, it has run up to the loop's top: the loop goes on from there) */
	z80.in_program = true;
	while (sound_board_time(z80.clock) < until)
		sound_main_loop();
	z80.in_program = false;
}

/* ---- what the program calls ---- */

void z80_block(int cycles)
{
	for (;;)
	{
		sound_timers_due(z80.clock);
		if (z80.nmi_pending)
		{
			/* the NMI: IFF1 off for its handler, back from IFF2 (unchanged) at its RETN */
			z80.nmi_pending = false;
			z80.after_ei = false;
			z80.interrupts = false;
			z80.clock += NMI_CYCLES;
			sound_nmi();
			z80.interrupts = z80.interrupts_kept;
			continue;
		}
		if (!z80.interrupts || z80.after_ei || !z80.line)
			break;
		z80.interrupts = z80.interrupts_kept = false;
		z80.line = false;
		z80.clock += INTERRUPT_CYCLES;
		sound_interrupt();
	}
	z80.after_ei = false;
	z80.access = z80.clock;
	z80.clock += (uint64_t)cycles;
}

#if defined(SSRIDERS_XBOX_FIXED_VIDEO) && !defined(SSRIDERS_XBOX_REFERENCE_SOUND)
/* In the read-only 22-cycle poll IRQ is disabled. If the NMI line is
   already high, no empty poll can execute a handler or change the bus.
   Keep the first successful poll's phase. The next z80_block dispatches
   all due chip events using their original timestamps. */
void xbox_z80_align_timer_b_poll(void)
{
	if (z80.interrupts || !z80.nmi_line || z80.nmi_pending)
		return;
	const uint64_t deadline = sound_timer_b_unlatched_deadline();
	if (deadline <= z80.clock)
		return;
	const uint64_t delta = deadline - z80.clock;
	if (delta <= UINT32_MAX - 21u)
		z80.clock += ((uint32_t)delta + 21u) / 22u * UINT64_C(22);
}
#endif

void z80_cycles(int cycles)
{
	z80.clock += (uint64_t)cycles;
}

void z80_halt(void)
{
	/* (The Simpsons' program waits there for the K053260's NMI; this one never halts) */
	fprintf(stderr, "Sound program: a HALT, which this program does not have\n");
	exit(3);
}

void interrupts_on(void)
{
	z80.interrupts = z80.interrupts_kept = true;
}

void interrupts_on_after_block(void)
{
	z80.interrupts = z80.interrupts_kept = true;
	z80.after_ei = true;
}

void interrupts_off(void)
{
	z80.interrupts = z80.interrupts_kept = false;
}

uint8_t z80_read8(uint16_t address)
{
	return sound_bus_read(address);
}

uint16_t z80_read16(uint16_t address)
{
	const uint8_t low = sound_bus_read(address);

	return (uint16_t)(low | sound_bus_read((uint16_t)(address + 1u)) << 8);
}

void z80_write8(uint16_t address, uint8_t value)
{
	sound_bus_write(address, value);
}

void z80_write16(uint16_t address, uint16_t value)
{
	sound_bus_write(address, (uint8_t)value);
	sound_bus_write((uint16_t)(address + 1u), (uint8_t)(value >> 8));
}

void move_block(uint16_t source, uint16_t destination, uint16_t count, uint32_t upward)
{
	const uint32_t bytes = count ? count : 0x10000u;

	for (uint32_t moved = 0; moved < bytes; moved++)
	{
		sound_bus_write(destination, sound_bus_read(source));
		source = (uint16_t)(upward ? source + 1u : source - 1u);
		destination = (uint16_t)(upward ? destination + 1u : destination - 1u);
	}
	z80.clock += (uint64_t)REPEAT_CYCLES * (bytes - 1u);
}

void sound_invalid_jump(uint32_t address)
{
	fprintf(stderr, "Sound program: a jump to %04X, which no code of the program has\n", (unsigned)address);
	exit(3);
}

/* ---- the board's own in place of the program's (runtime/sound_replaced.txt) ---- */

/* The reset. The original, BOARD_ORIGINAL(sound_reset), answers 0 on both ports, keeps the board's first command,
   adds up the program's 60 KB (0000-EFFF) a byte at a time over the bus and clears bit 1 of the self test's
   failures (A') if the sum is EA4E, tests the RAM, sends the failures to FA02 and goes on to sound_main. The game
   has no program ROM to add up (its assets give the data, not the code): the board's sum is the one good chips
   give, and the test takes the time it takes on them, its blocks as the original's C counts them (46 cycles a
   byte and 5 more between two). The rest is the original's, line for line */
void sound_reset(void)
{
	uint8_t a = 0, b = 0, t1 = 0;
	uint16_t hl = 0, ignored16 = 0, ignored16_2 = 0;

	z80_block(52);
	interrupts_off();
	z80_write8(PCM_FA02, 0u);
	z80_write8(PCM_FA03, 0u);
	z80_block(81);
	first_command_at_reset = z80_read8(PCM_FA00);
	a_alt = 0x83u;
	z80_write8(PCM_FA02, 0u);
	for (uint32_t place = 0; place < 0xF000u; place++)
	{
		z80_block(46);
		if (place + 1u < 0xF000u)
			z80_cycles(5);
	}
	/* (the sum's high byte EA, its low byte 4E: the ROM is good) */
	z80_block(21);
	z80_block(21);
	z80_block(16);
	a_alt = a_alt & ~2u;
	z80_block(7);
	b = 0u;
	do
	{
		z80_block(10);
		hl = FM_0;
		do
		{
			z80_block(28);
			z80_write8(hl, b);
			if (z80_read8(hl) != b)
			{
				z80_block(38);
				a = a_alt & 0x83u;
				z80_write8(PCM_FA02, a);
				a_alt = a;
				sound_main(&ignored16, &ignored16_2);
				return;
			}
			z80_block(27);
			hl++;
		} while (hl >> 8 != 0xF8u);
		z80_block(25);
		t1 = b;
		b = t1 + 0x55u;
	} while (t1 <= (uint8_t)(t1 + 0x55u));
	z80_block(16);
	a_alt = a_alt & ~1u;
	z80_block(38);
	a = a_alt & 0x83u;
	z80_write8(PCM_FA02, a);
	a_alt = a;
	sound_main(&ignored16, &ignored16_2);
}

/* sound_main: the stack, the RAM cleared, the chips set up, then the main loop. Run by the reset, it runs up to the
   main loop's top and returns; reached by the program from the interrupt's handler ("JP Z,$026D"), it does the
   same, and then the board leaves what the program was in and goes on with its loop, as the Z80 does from
   sound_main's "LD SP,F800" */
void sound_main(uint16_t *p_bc, uint16_t *p_de)
{
	BOARD_ORIGINAL(sound_main)(p_bc, p_de);
	if (z80.in_program)
		longjmp(z80.loop_top, 1);
}
