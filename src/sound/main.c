/**
 *    Name:        main.c
 *    Description: the program's frame: the reset, the interrupts, sound_main and its main loop, the silence of every channel
 *    Version:     0.1.0
 *    Created:     29-11-2026
 *    Modified:    09-12-2026
 *    Author:      Sebastian Toyos
 *
 *    Sunset Riders (arcade, Konami 1991): the Z80 sound program decompiled into C by
 *    tools/decompile_sound.py, with the names of sound_symbols.txt.
 */
#include "sound.h"
#if defined(SSRIDERS_XBOX_FIXED_VIDEO) && !defined(SSRIDERS_XBOX_REFERENCE_SOUND)
void xbox_z80_align_timer_b_poll(void);
#endif

/* The reset: answers 0 on both ports to the 68000, keeps the board's first command, keeps the self
   test's failures in A' (83: bits 0 and 1 set), adds up the program's 60 KB (a sum of EA4E clears bit 1)
   and tests the RAM with four patterns (all read back clears bit 0); bits 0, 1 and 7 of it go to the
   68000's port FA02, then sound_main. */
void BOARD_ORIGINAL(sound_reset)(void)
{
	uint8_t board_status = 0, ram_test_pattern = 0, test_pattern_start = 0;
	uint16_t ignored16 = 0, ignored16_2 = 0, program_address = 0, program_checksum = 0, ram_test_cursor = 0;
	uint8_t previous_ram_test_pattern = 0;

	z80_block(52);
	interrupts_off();
	z80_write8(PCM_FA02, 0u);
	z80_write8(PCM_FA03, 0u);
	z80_block(81);
	first_command_at_reset = z80_read8(PCM_FA00);
	a_alt = 0x83u;
	z80_write8(PCM_FA02, 0u);
	program_address = 0u;
	program_checksum = 0u;
	ram_test_pattern = 0u;
	for (;;)
	{
		z80_block(46);
		program_checksum += ((uint32_t)ram_test_pattern << 8) | z80_read8(program_address);
		program_address++;
		if (program_address >> 8 == 0xF0u)
			break;
		z80_cycles(5);
	}
	z80_block(21);
	if (program_checksum >> 8 == 0xEAu)
	{
		z80_block(21);
		if ((uint8_t)program_checksum == 0x4Eu)
		{
			z80_block(16);
			a_alt = a_alt & ~2u;
		}
	}
	z80_block(7);
	test_pattern_start = 0u;
	do
	{
		z80_block(10);
		ram_test_cursor = FM_0;
		do
		{
			z80_block(28);
			z80_write8(ram_test_cursor, test_pattern_start);
			if (z80_read8(ram_test_cursor) != test_pattern_start)
			{
				z80_block(38);
				board_status = a_alt & 0x83u;
				z80_write8(PCM_FA02, board_status);
				a_alt = board_status;
				sound_main(&ignored16, &ignored16_2);
				return;
			}
			z80_block(27);
			ram_test_cursor++;
		} while (ram_test_cursor >> 8 != 0xF8u);
		z80_block(25);
		previous_ram_test_pattern = test_pattern_start;
		test_pattern_start = previous_ram_test_pattern + 0x55u;
	} while (previous_ram_test_pattern <= (uint8_t)(previous_ram_test_pattern + 0x55u));
	z80_block(16);
	a_alt = a_alt & ~1u;
	z80_block(38);
	board_status = a_alt & 0x83u;
	z80_write8(PCM_FA02, board_status);
	a_alt = board_status;
	sound_main(&ignored16, &ignored16_2);
}

/* The 68000's command (IRQ, taken only in the main loop's two windows with interrupts on): points the
   YM2151's registers in HL' and DE', keeps the command (FA00) in command and handles it (sound_command). */
void sound_interrupt(void)
{
	uint8_t command = 0;
	uint16_t ignored16 = 0, ignored16_2 = 0, interrupted_channel = 0, interrupted_pair = 0;

	z80_block(42);
	interrupts_off();
	z80_block(50);
	bc_alt = interrupted_pair;
	de_alt = FM_F800;
	hl_alt = 0xF801u;
	command = z80_read8(PCM_FA00);
	received_command = command;
	sound_command(command, &ignored16, &ignored16_2, &interrupted_channel);
}

/* The K053260's NMI, armed by a write to FC00: the voices' keys (F687) to the chip's register FA28. */
void sound_nmi(void)
{
	z80_block(68);
	z80_write8(PCM_FA28, voice_key_and_reverse_copy);
}

/* Sets the stack, clears the RAM, sets the YM2151's timers up, stops every channel (stop_everything),
   clears the K053260's voices and starts it; then the main loop. */
void BOARD_ORIGINAL(sound_main)(uint16_t *p_stop_result_pair, uint16_t *p_fm_address_port)
{
	uint8_t count = 0, register_number = 0, register_value = 0, stop_result_byte = 0;
	uint16_t fm_data_port = 0, register_number_pair = 0, shadow_clear_cursor = 0;

	z80_block(121);
	CHANNEL(FM_0)->priority = 0u;
	move_block(FM_0, 0xF001u, 0x7FFu, 1u);
	*p_fm_address_port = FM_F800;
	fm_data_port = 0xF801u;
	register_number = 0x14u;
	register_value = 0x28u;
	write_when_ready(register_value, *p_fm_address_port, fm_data_port, register_number);
	z80_block(31);
	register_number = 0x12u;
	register_value = 0xF2u;
	write_when_ready(register_value, *p_fm_address_port, fm_data_port, register_number);
	z80_block(31);
	register_number = 0x14u;
	register_value = 0x2Au;
	write_when_ready(register_value, *p_fm_address_port, fm_data_port, register_number);
	z80_block(17);
	stop_everything(&register_number_pair, p_fm_address_port);
	stop_result_byte = (uint8_t)register_number_pair;
	z80_block(17);
	shadow_clear_cursor = 0xFA08u;
	count = 0x27u;
	for (;;)
	{
		z80_block(36);
		z80_write8(shadow_clear_cursor, 0u);
		shadow_clear_cursor++;
		count--;
		if (count == 0u)
			break;
		z80_cycles(5);
	}
	z80_block(7);
	count = 0xFFu;
	for (;;)
	{
		z80_block(12);
		count--;
		if (count == 0u)
			break;
		z80_cycles(5);
	}
	z80_block(30);
	z80_write8(PCM_FA2F, 6u);
	*p_stop_result_pair = ((uint32_t)count << 8) | stop_result_byte;
}

/* Stops every sound: keeps the K053260's ongoing loops, clears the channels' records and the music's
   state, keys every YM2151 channel off and silences its operators. */
void stop_everything(uint16_t *p_register_number_pair, uint16_t *p_fm_address_port)
{
	uint8_t clear_count = 0, fm_channel_number = 0, pcm_control_value = 0, pcm_key_mask = 0, priority_register_value = 0, register_number = 0, register_value = 0, release_byte = 0, sound = 0;
	uint16_t bc = 0, fm_data_port = 0, priority = 0;

	z80_block(31);
	clear_count = 0u;
	if (CHANNEL(PCM_3)->sound == 0u)
		z80_cycles(5);
	else
	{
		z80_block(28);
		if ((CHANNEL(PCM_3)->flags & 1u) == 0u)
			z80_cycles(5);
		else
		{
			z80_block(27);
			if (CHANNEL(PCM_3)->sound != 1u)
				z80_cycles(5);
			else
			{
				z80_block(7);
				clear_count = 8u;
			}
		}
	}
	z80_block(24);
	sound = CHANNEL(PCM_2)->sound;
	if (sound == 0u)
		z80_cycles(5);
	else
	{
		z80_block(14);
		if (sound != 0x39u)
			z80_cycles(5);
		else
		{
			z80_block(15);
			clear_count |= 4u;
		}
	}
	z80_block(453);
	pcm_control_value = clear_count;
	z80_write8(PCM_FA28, pcm_control_value);
	voice_key_and_reverse_copy = pcm_control_value;
	fm_level_offset = 0u;
	fm_level_offset_sign = 0u;
	pcm_volume_offset_low = 0u;
	pcm_volume_offset_high = 0u;
	global_transpose = 0u;
	tempo_divider_reload = 0u;
	tempo_divider_counter = 0u;
	tempo_skip_flag = 0u;
	fade_step_countdown = 0u;
	fade_unused_flag_before = 0u;
	fm_fade_attenuation = 0u;
	fade_step_count = 0u;
	fade_unused_flag_after = 0u;
	global_transpose = 0u;
	current_voice_mask = 0u;
	fast_fade_flag = 0u;
	priority = 0u;
	CHANNEL(FM_0)->priority = 0u;
	CHANNEL(FM_0)->sound = 0u;
	CHANNEL(FM_1)->priority = 0u;
	CHANNEL(FM_1)->sound = 0u;
	CHANNEL(FM_2)->priority = 0u;
	CHANNEL(FM_2)->sound = 0u;
	CHANNEL(FM_3)->priority = 0u;
	CHANNEL(FM_3)->sound = 0u;
	CHANNEL(FM_4)->priority = 0u;
	CHANNEL(FM_4)->sound = 0u;
	CHANNEL(FM_5)->priority = 0u;
	CHANNEL(FM_5)->sound = 0u;
	CHANNEL(FM_6)->priority = 0u;
	CHANNEL(FM_6)->sound = 0u;
	CHANNEL(FM_7)->priority = 0u;
	CHANNEL(FM_7)->sound = 0u;
	CHANNEL(PCM_0)->priority = 0u;
	CHANNEL(PCM_0)->sound = 0u;
	CHANNEL(PCM_1)->priority = 0u;
	CHANNEL(PCM_1)->sound = 0u;
	CHANNEL(PCM_2)->priority = 0u;
	CHANNEL(PCM_2)->sound = 0u;
	if (CHANNEL(PCM_0)->sound == 0x93u)
	{
		z80_cycles(5);
		z80_block(16);
		AS16(CHANNEL(PCM_3)->priority) = priority;
	}
	else
	{
		z80_block(24);
		if (CHANNEL(PCM_3)->sound == 0u)
		{
			z80_cycles(5);
			z80_block(16);
			AS16(CHANNEL(PCM_3)->priority) = priority;
		}
		else
		{
			z80_block(28);
			if ((CHANNEL(PCM_3)->flags & 1u) != 0u)
				z80_cycles(5);
			else
			{
				z80_block(16);
				AS16(CHANNEL(PCM_3)->priority) = priority;
			}
		}
	}
	z80_block(64);
	AS16(CHANNEL(PCM_SOUND_CHANNEL)->priority) = priority;
	priority_register_value = (uint8_t)priority;
	*p_fm_address_port = FM_F800;
	fm_data_port = 0xF801u;
	register_number = 8u;
	register_value = priority_register_value;
	write_fm_register(register_value, *p_fm_address_port, fm_data_port, register_number);
	z80_block(21);
	priority_register_value++;
	register_value = priority_register_value;
	write_fm_register(register_value, *p_fm_address_port, fm_data_port, register_number);
	z80_block(21);
	priority_register_value++;
	register_value = priority_register_value;
	write_fm_register(register_value, *p_fm_address_port, fm_data_port, register_number);
	z80_block(21);
	priority_register_value++;
	register_value = priority_register_value;
	write_fm_register(register_value, *p_fm_address_port, fm_data_port, register_number);
	z80_block(21);
	priority_register_value++;
	register_value = priority_register_value;
	write_fm_register(register_value, *p_fm_address_port, fm_data_port, register_number);
	z80_block(21);
	priority_register_value++;
	register_value = priority_register_value;
	write_fm_register(register_value, *p_fm_address_port, fm_data_port, register_number);
	z80_block(21);
	priority_register_value++;
	register_value = priority_register_value;
	write_fm_register(register_value, *p_fm_address_port, fm_data_port, register_number);
	z80_block(21);
	register_value = (uint8_t)(priority_register_value + 1u);
	write_fm_register(register_value, *p_fm_address_port, fm_data_port, register_number);
	z80_block(37);
	release_byte = CHANNEL(FM_0)->m1_release;
	bc = 0xDF00u;
	fm_write_when_ready(*p_fm_address_port, fm_data_port, &bc, &release_byte);
	z80_block(30);
	release_byte = CHANNEL(FM_0)->c1_release;
	fm_write_when_ready(*p_fm_address_port, fm_data_port, &bc, &release_byte);
	z80_block(30);
	release_byte = CHANNEL(FM_0)->m2_release;
	fm_write_when_ready(*p_fm_address_port, fm_data_port, &bc, &release_byte);
	z80_block(30);
	release_byte = CHANNEL(FM_0)->c2_release;
	fm_write_when_ready(*p_fm_address_port, fm_data_port, &bc, &release_byte);
	z80_block(30);
	release_byte = CHANNEL(FM_1)->m1_release;
	fm_write_when_ready(*p_fm_address_port, fm_data_port, &bc, &release_byte);
	z80_block(30);
	release_byte = CHANNEL(FM_1)->c1_release;
	fm_write_when_ready(*p_fm_address_port, fm_data_port, &bc, &release_byte);
	z80_block(30);
	release_byte = CHANNEL(FM_1)->m2_release;
	fm_write_when_ready(*p_fm_address_port, fm_data_port, &bc, &release_byte);
	z80_block(30);
	release_byte = CHANNEL(FM_1)->c2_release;
	fm_write_when_ready(*p_fm_address_port, fm_data_port, &bc, &release_byte);
	z80_block(30);
	release_byte = CHANNEL(FM_2)->m1_release;
	fm_write_when_ready(*p_fm_address_port, fm_data_port, &bc, &release_byte);
	z80_block(30);
	release_byte = CHANNEL(FM_2)->c1_release;
	fm_write_when_ready(*p_fm_address_port, fm_data_port, &bc, &release_byte);
	z80_block(30);
	release_byte = CHANNEL(FM_2)->m2_release;
	fm_write_when_ready(*p_fm_address_port, fm_data_port, &bc, &release_byte);
	z80_block(30);
	release_byte = CHANNEL(FM_2)->c2_release;
	fm_write_when_ready(*p_fm_address_port, fm_data_port, &bc, &release_byte);
	z80_block(30);
	release_byte = CHANNEL(FM_3)->m1_release;
	fm_write_when_ready(*p_fm_address_port, fm_data_port, &bc, &release_byte);
	z80_block(30);
	release_byte = CHANNEL(FM_3)->c1_release;
	fm_write_when_ready(*p_fm_address_port, fm_data_port, &bc, &release_byte);
	z80_block(30);
	release_byte = CHANNEL(FM_3)->m2_release;
	fm_write_when_ready(*p_fm_address_port, fm_data_port, &bc, &release_byte);
	z80_block(30);
	release_byte = CHANNEL(FM_3)->c2_release;
	fm_write_when_ready(*p_fm_address_port, fm_data_port, &bc, &release_byte);
	z80_block(30);
	release_byte = CHANNEL(FM_4)->m1_release;
	fm_write_when_ready(*p_fm_address_port, fm_data_port, &bc, &release_byte);
	z80_block(30);
	release_byte = CHANNEL(FM_4)->c1_release;
	fm_write_when_ready(*p_fm_address_port, fm_data_port, &bc, &release_byte);
	z80_block(30);
	release_byte = CHANNEL(FM_4)->m2_release;
	fm_write_when_ready(*p_fm_address_port, fm_data_port, &bc, &release_byte);
	z80_block(30);
	register_number = CHANNEL(FM_4)->c2_release;
	fm_write_when_ready(*p_fm_address_port, fm_data_port, &bc, &register_number);
	z80_block(30);
	release_byte = CHANNEL(FM_5)->m1_release;
	fm_write_when_ready(*p_fm_address_port, fm_data_port, &bc, &release_byte);
	z80_block(30);
	release_byte = CHANNEL(FM_5)->c1_release;
	fm_write_when_ready(*p_fm_address_port, fm_data_port, &bc, &release_byte);
	z80_block(30);
	release_byte = CHANNEL(FM_5)->m2_release;
	fm_write_when_ready(*p_fm_address_port, fm_data_port, &bc, &release_byte);
	z80_block(30);
	release_byte = CHANNEL(FM_5)->c2_release;
	fm_write_when_ready(*p_fm_address_port, fm_data_port, &bc, &release_byte);
	z80_block(30);
	release_byte = CHANNEL(FM_6)->m1_release;
	fm_write_when_ready(*p_fm_address_port, fm_data_port, &bc, &release_byte);
	z80_block(30);
	release_byte = CHANNEL(FM_6)->c1_release;
	fm_write_when_ready(*p_fm_address_port, fm_data_port, &bc, &release_byte);
	z80_block(30);
	release_byte = CHANNEL(FM_6)->m2_release;
	fm_write_when_ready(*p_fm_address_port, fm_data_port, &bc, &release_byte);
	z80_block(30);
	release_byte = CHANNEL(FM_6)->c2_release;
	fm_write_when_ready(*p_fm_address_port, fm_data_port, &bc, &release_byte);
	z80_block(30);
	release_byte = CHANNEL(FM_7)->m1_release;
	fm_write_when_ready(*p_fm_address_port, fm_data_port, &bc, &release_byte);
	z80_block(30);
	release_byte = CHANNEL(FM_7)->c1_release;
	fm_write_when_ready(*p_fm_address_port, fm_data_port, &bc, &release_byte);
	z80_block(30);
	release_byte = CHANNEL(FM_7)->m2_release;
	fm_write_when_ready(*p_fm_address_port, fm_data_port, &bc, &release_byte);
	z80_block(30);
	release_byte = CHANNEL(FM_7)->c2_release;
	fm_write_when_ready(*p_fm_address_port, fm_data_port, &bc, &release_byte);
	pcm_key_mask = (uint8_t)(bc >> 8);
	z80_block(31);
	register_number = 0x38u;
	fm_channel_number = 0u;
	register_value = 0u;
	write_fm_register(register_value, *p_fm_address_port, fm_data_port, register_number);
	z80_block(21);
	register_number++;
	register_value = fm_channel_number;
	write_fm_register(register_value, *p_fm_address_port, fm_data_port, register_number);
	z80_block(21);
	register_number++;
	register_value = fm_channel_number;
	write_fm_register(register_value, *p_fm_address_port, fm_data_port, register_number);
	z80_block(21);
	register_number++;
	register_value = fm_channel_number;
	write_fm_register(register_value, *p_fm_address_port, fm_data_port, register_number);
	z80_block(21);
	register_number++;
	register_value = fm_channel_number;
	write_fm_register(register_value, *p_fm_address_port, fm_data_port, register_number);
	z80_block(21);
	register_number++;
	register_value = fm_channel_number;
	write_fm_register(register_value, *p_fm_address_port, fm_data_port, register_number);
	z80_block(21);
	register_number++;
	register_value = fm_channel_number;
	write_fm_register(register_value, *p_fm_address_port, fm_data_port, register_number);
	z80_block(21);
	register_number++;
	register_value = fm_channel_number;
	write_fm_register(register_value, *p_fm_address_port, fm_data_port, register_number);
	z80_block(10);
	*p_register_number_pair = ((uint32_t)pcm_key_mask << 8) | fm_channel_number;
}

/* Clears every channel's note and key state, re-sends the YM2151 voice registers and releases the FM
   voices and the PCM voices, silencing all channels; the main loop runs it every 32 or 16 passes. */
uint16_t silence_all_channels(void)
{
	uint8_t a = 0, fm_channel_number = 0, pcm_key_mask = 0, register_number = 0, register_value = 0, release_byte = 0, sound = 0, zero_register_value = 0;
	uint16_t fm_address_port = 0, fm_data_port = 0, priority = 0, register_number_pair = 0;
	uint8_t fm_6_sound_at_key_off = 0, fm_7_sound_at_key_off = 0, fm_6_sound_at_sensitivity_clear = 0, fm_7_sound_at_sensitivity_clear = 0;

	z80_block(31);
	pcm_key_mask = 0u;
	if (CHANNEL(PCM_3)->sound == 0u)
		z80_cycles(5);
	else
	{
		z80_block(28);
		if ((CHANNEL(PCM_3)->flags & 1u) == 0u)
			z80_cycles(5);
		else
		{
			z80_block(11);
			pcm_key_mask = 8u;
		}
	}
	z80_block(24);
	if (CHANNEL(PCM_2)->sound == 0u)
		z80_cycles(5);
	else
	{
		z80_block(28);
		if ((CHANNEL(PCM_2)->flags & 1u) == 0u)
			z80_cycles(5);
		else
		{
			z80_block(8);
			pcm_key_mask |= 4u;
		}
	}
	z80_block(393);
	register_number = pcm_key_mask;
	z80_write8(PCM_FA28, register_number);
	voice_key_and_reverse_copy = register_number;
	CHANNEL(FM_0)->flags = 0u;
	fm_level_offset = 0u;
	fm_level_offset_sign = 0u;
	pcm_volume_offset_low = 0u;
	pcm_volume_offset_high = 0u;
	global_transpose = 0u;
	tempo_divider_reload = 0u;
	tempo_divider_counter = 0u;
	tempo_skip_flag = 0u;
	fade_step_countdown = 0u;
	fade_unused_flag_before = 0u;
	fm_fade_attenuation = 0u;
	fade_step_count = 0u;
	fade_unused_flag_after = 0u;
	global_transpose = 0u;
	current_voice_mask = 0u;
	priority = 0u;
	CHANNEL(FM_0)->priority = 0u;
	CHANNEL(FM_0)->sound = 0u;
	CHANNEL(FM_1)->priority = 0u;
	CHANNEL(FM_1)->sound = 0u;
	CHANNEL(FM_2)->priority = 0u;
	CHANNEL(FM_2)->sound = 0u;
	CHANNEL(FM_3)->priority = 0u;
	CHANNEL(FM_3)->sound = 0u;
	CHANNEL(FM_4)->priority = 0u;
	CHANNEL(FM_4)->sound = 0u;
	CHANNEL(FM_5)->priority = 0u;
	CHANNEL(FM_5)->sound = 0u;
	if (CHANNEL(FM_6)->sound == 0x25u)
		z80_cycles(5);
	else
	{
		z80_block(43);
		AS16(CHANNEL(FM_6)->priority) = priority;
		if (CHANNEL(FM_7)->sound == 0x25u)
			z80_cycles(5);
		else
		{
			z80_block(16);
			AS16(CHANNEL(FM_7)->priority) = priority;
		}
	}
	z80_block(72);
	AS16(CHANNEL(PCM_0)->priority) = priority;
	AS16(CHANNEL(PCM_1)->priority) = priority;
	AS16(CHANNEL(PCM_SOUND_CHANNEL)->priority) = priority;
	if (CHANNEL(PCM_2)->sound == 0u)
	{
		z80_cycles(5);
		z80_block(16);
		AS16(CHANNEL(PCM_2)->priority) = priority;
	}
	else
	{
		z80_block(28);
		if ((CHANNEL(PCM_2)->flags & 1u) != 0u)
			z80_cycles(5);
		else
		{
			z80_block(16);
			AS16(CHANNEL(PCM_2)->priority) = priority;
		}
	}
	z80_block(24);
	if (CHANNEL(PCM_3)->sound == 0u)
	{
		z80_cycles(5);
		z80_block(16);
		AS16(CHANNEL(PCM_3)->priority) = priority;
	}
	else
	{
		z80_block(28);
		if ((CHANNEL(PCM_3)->flags & 1u) != 0u)
			z80_cycles(5);
		else
		{
			z80_block(16);
			AS16(CHANNEL(PCM_3)->priority) = priority;
		}
	}
	z80_block(48);
	fm_channel_number = (uint8_t)priority;
	fm_address_port = FM_F800;
	fm_data_port = 0xF801u;
	a = 8u;
	register_value = fm_channel_number;
	write_fm_register(register_value, fm_address_port, fm_data_port, a);
	z80_block(21);
	fm_channel_number++;
	register_value = fm_channel_number;
	write_fm_register(register_value, fm_address_port, fm_data_port, a);
	z80_block(21);
	fm_channel_number++;
	register_value = fm_channel_number;
	write_fm_register(register_value, fm_address_port, fm_data_port, a);
	z80_block(21);
	fm_channel_number++;
	register_value = fm_channel_number;
	write_fm_register(register_value, fm_address_port, fm_data_port, a);
	z80_block(21);
	fm_channel_number++;
	register_value = fm_channel_number;
	write_fm_register(register_value, fm_address_port, fm_data_port, a);
	z80_block(21);
	fm_channel_number++;
	register_value = fm_channel_number;
	write_fm_register(register_value, fm_address_port, fm_data_port, a);
	z80_block(31);
	a_alt = a;
	sound = CHANNEL(FM_6)->sound;
	if (sound == 0x25u)
		z80_cycles(5);
	else
	{
		z80_block(25);
		fm_6_sound_at_key_off = sound;
		a = a_alt;
		a_alt = fm_6_sound_at_key_off;
		fm_channel_number++;
		register_value = fm_channel_number;
		write_fm_register(register_value, fm_address_port, fm_data_port, a);
		z80_block(31);
		a_alt = a;
		sound = CHANNEL(FM_7)->sound;
		if (sound == 0x25u)
			z80_cycles(5);
		else
		{
			z80_block(25);
			fm_7_sound_at_key_off = sound;
			register_number = a_alt;
			a_alt = fm_7_sound_at_key_off;
			register_value = (uint8_t)(fm_channel_number + 1u);
			write_fm_register(register_value, fm_address_port, fm_data_port, register_number);
		}
	}
	z80_block(37);
	release_byte = CHANNEL(FM_0)->m1_release;
	register_number_pair = 0xDF00u;
	fm_write_when_ready(fm_address_port, fm_data_port, &register_number_pair, &release_byte);
	z80_block(30);
	release_byte = CHANNEL(FM_0)->c1_release;
	fm_write_when_ready(fm_address_port, fm_data_port, &register_number_pair, &release_byte);
	z80_block(30);
	release_byte = CHANNEL(FM_0)->m2_release;
	fm_write_when_ready(fm_address_port, fm_data_port, &register_number_pair, &release_byte);
	z80_block(30);
	release_byte = CHANNEL(FM_0)->c2_release;
	fm_write_when_ready(fm_address_port, fm_data_port, &register_number_pair, &release_byte);
	z80_block(30);
	release_byte = CHANNEL(FM_1)->m1_release;
	fm_write_when_ready(fm_address_port, fm_data_port, &register_number_pair, &release_byte);
	z80_block(30);
	release_byte = CHANNEL(FM_1)->c1_release;
	fm_write_when_ready(fm_address_port, fm_data_port, &register_number_pair, &release_byte);
	z80_block(30);
	release_byte = CHANNEL(FM_1)->m2_release;
	fm_write_when_ready(fm_address_port, fm_data_port, &register_number_pair, &release_byte);
	z80_block(30);
	release_byte = CHANNEL(FM_1)->c2_release;
	fm_write_when_ready(fm_address_port, fm_data_port, &register_number_pair, &release_byte);
	z80_block(30);
	release_byte = CHANNEL(FM_2)->m1_release;
	fm_write_when_ready(fm_address_port, fm_data_port, &register_number_pair, &release_byte);
	z80_block(30);
	release_byte = CHANNEL(FM_2)->c1_release;
	fm_write_when_ready(fm_address_port, fm_data_port, &register_number_pair, &release_byte);
	z80_block(30);
	release_byte = CHANNEL(FM_2)->m2_release;
	fm_write_when_ready(fm_address_port, fm_data_port, &register_number_pair, &release_byte);
	z80_block(30);
	release_byte = CHANNEL(FM_2)->c2_release;
	fm_write_when_ready(fm_address_port, fm_data_port, &register_number_pair, &release_byte);
	z80_block(30);
	release_byte = CHANNEL(FM_3)->m1_release;
	fm_write_when_ready(fm_address_port, fm_data_port, &register_number_pair, &release_byte);
	z80_block(30);
	release_byte = CHANNEL(FM_3)->c1_release;
	fm_write_when_ready(fm_address_port, fm_data_port, &register_number_pair, &release_byte);
	z80_block(30);
	release_byte = CHANNEL(FM_3)->m2_release;
	fm_write_when_ready(fm_address_port, fm_data_port, &register_number_pair, &release_byte);
	z80_block(30);
	release_byte = CHANNEL(FM_3)->c2_release;
	fm_write_when_ready(fm_address_port, fm_data_port, &register_number_pair, &release_byte);
	z80_block(30);
	release_byte = CHANNEL(FM_4)->m1_release;
	fm_write_when_ready(fm_address_port, fm_data_port, &register_number_pair, &release_byte);
	z80_block(30);
	release_byte = CHANNEL(FM_4)->c1_release;
	fm_write_when_ready(fm_address_port, fm_data_port, &register_number_pair, &release_byte);
	z80_block(30);
	release_byte = CHANNEL(FM_4)->m2_release;
	fm_write_when_ready(fm_address_port, fm_data_port, &register_number_pair, &release_byte);
	z80_block(30);
	release_byte = CHANNEL(FM_4)->c2_release;
	fm_write_when_ready(fm_address_port, fm_data_port, &register_number_pair, &release_byte);
	z80_block(30);
	release_byte = CHANNEL(FM_5)->m1_release;
	fm_write_when_ready(fm_address_port, fm_data_port, &register_number_pair, &release_byte);
	z80_block(30);
	release_byte = CHANNEL(FM_5)->c1_release;
	fm_write_when_ready(fm_address_port, fm_data_port, &register_number_pair, &release_byte);
	z80_block(30);
	release_byte = CHANNEL(FM_5)->m2_release;
	fm_write_when_ready(fm_address_port, fm_data_port, &register_number_pair, &release_byte);
	z80_block(30);
	a = CHANNEL(FM_5)->c2_release;
	fm_write_when_ready(fm_address_port, fm_data_port, &register_number_pair, &a);
	z80_block(31);
	a_alt = a;
	sound = CHANNEL(FM_6)->sound;
	if (sound == 0x25u)
		z80_cycles(5);
	else
	{
		z80_block(34);
		a_alt = sound;
		release_byte = CHANNEL(FM_6)->m1_release;
		fm_write_when_ready(fm_address_port, fm_data_port, &register_number_pair, &release_byte);
		z80_block(30);
		release_byte = CHANNEL(FM_6)->c1_release;
		fm_write_when_ready(fm_address_port, fm_data_port, &register_number_pair, &release_byte);
		z80_block(30);
		release_byte = CHANNEL(FM_6)->m2_release;
		fm_write_when_ready(fm_address_port, fm_data_port, &register_number_pair, &release_byte);
		z80_block(30);
		a = CHANNEL(FM_6)->c2_release;
		fm_write_when_ready(fm_address_port, fm_data_port, &register_number_pair, &a);
		z80_block(31);
		a_alt = a;
		sound = CHANNEL(FM_7)->sound;
		if (sound == 0x25u)
			z80_cycles(5);
		else
		{
			z80_block(34);
			a_alt = sound;
			release_byte = CHANNEL(FM_7)->m1_release;
			fm_write_when_ready(fm_address_port, fm_data_port, &register_number_pair, &release_byte);
			z80_block(30);
			release_byte = CHANNEL(FM_7)->c1_release;
			fm_write_when_ready(fm_address_port, fm_data_port, &register_number_pair, &release_byte);
			z80_block(30);
			release_byte = CHANNEL(FM_7)->m2_release;
			fm_write_when_ready(fm_address_port, fm_data_port, &register_number_pair, &release_byte);
			z80_block(30);
			release_byte = CHANNEL(FM_7)->c2_release;
			fm_write_when_ready(fm_address_port, fm_data_port, &register_number_pair, &release_byte);
		}
	}
	z80_block(31);
	a = 0x38u;
	zero_register_value = 0u;
	register_value = 0u;
	write_fm_register(register_value, fm_address_port, fm_data_port, a);
	z80_block(21);
	a++;
	register_value = zero_register_value;
	write_fm_register(register_value, fm_address_port, fm_data_port, a);
	z80_block(21);
	a++;
	register_value = zero_register_value;
	write_fm_register(register_value, fm_address_port, fm_data_port, a);
	z80_block(21);
	a++;
	register_value = zero_register_value;
	write_fm_register(register_value, fm_address_port, fm_data_port, a);
	z80_block(21);
	a++;
	register_value = zero_register_value;
	write_fm_register(register_value, fm_address_port, fm_data_port, a);
	z80_block(21);
	a++;
	register_value = zero_register_value;
	write_fm_register(register_value, fm_address_port, fm_data_port, a);
	z80_block(29);
	a_alt = a;
	sound = CHANNEL(FM_6)->sound;
	if (sound == 0x25u)
	{
		z80_cycles(6);
		return fm_address_port;
	}
	z80_block(25);
	fm_6_sound_at_sensitivity_clear = sound;
	a = a_alt;
	a_alt = fm_6_sound_at_sensitivity_clear;
	a++;
	register_value = zero_register_value;
	write_fm_register(register_value, fm_address_port, fm_data_port, a);
	z80_block(21);
	a++;
	register_value = zero_register_value;
	write_fm_register(register_value, fm_address_port, fm_data_port, a);
	z80_block(29);
	a_alt = a;
	sound = CHANNEL(FM_7)->sound;
	if (sound == 0x25u)
	{
		z80_cycles(6);
		return fm_address_port;
	}
	z80_block(25);
	fm_7_sound_at_sensitivity_clear = sound;
	register_number = a_alt;
	a_alt = fm_7_sound_at_sensitivity_clear;
	register_number++;
	register_value = zero_register_value;
	write_fm_register(register_value, fm_address_port, fm_data_port, register_number);
	z80_block(10);
	return fm_address_port;
}

/* A pass of the main loop: an NMI armed if a write to FC00 is due, two windows with interrupts on for
   the 68000's command, waits for the YM2151's timer B and starts it again; the counter at F694 (every 32
   or 16 passes F696 and F697 one more, and 045E from 2F on), the tempo divider (F681, which sets F699 on
   its last pass) and the counter at F68D (up to 3A); runs the 8 YM2151 records (F000, F080 ... F380),
   the 4 K053260 ones (F400 ... F580) and the PCM sound record at F600; and moves the random bytes'
   pointer. */
void sound_main_loop(void)
{
	uint8_t a = 0, fm_channel_number = 0, pcm_poll_byte = 0, state_byte = 0;
	uint16_t channel = 0, channel_2 = 0, fm_address_port = 0, fm_data_port = 0, next_random_byte_pointer = 0, pcm_sound_channel = 0, pcm_voice = 0, pcm_voice_registers = 0;
	uint8_t counter_before_step = 0, tempo_divider_before_step = 0;

	z80_block(24);
	state_byte = nmi_arm_request;
	if (state_byte == 0u)
		z80_cycles(5);
	else
	{
		z80_block(17);
		interrupts_on();
		z80_write8(NMI_ARM_FC00, state_byte);
		z80_block(24);
		interrupts_off();
	}
	z80_block(8);
	interrupts_on();
	z80_block(64);
	interrupts_off();
	nmi_arm_request = 0u;
	pcm_poll_byte = z80_read8(PCM_FA00);
	if (pcm_poll_byte != 0xFAu)
		z80_cycles(5);
	else
	{
		z80_block(17);
		pcm_poll_byte = 0u;
		stereo_panning_enabled = 0u;
	}
	z80_block(14);
	if (pcm_poll_byte != 0xFBu)
		z80_cycles(5);
	else
	{
		z80_block(13);
		stereo_panning_enabled = pcm_poll_byte;
	}
	z80_block(30);
	fm_data_port = 0xF801u;
	z80_write8(FM_F800, 0x14u);
#if defined(SSRIDERS_XBOX_FIXED_VIDEO) && !defined(SSRIDERS_XBOX_REFERENCE_SOUND)
	xbox_z80_align_timer_b_poll();
#endif
	do
	{
		z80_block(22);
	} while (((z80_read8(fm_data_port) >> 1) & 1u) == 0u);
	z80_block(34);
	z80_write8(fm_data_port, 0x2Au);
	a = fade_step_countdown;
	if (a == 0u)
		z80_cycles(5);
	else
	{
		z80_block(24);
		counter_before_step = a;
		fade_step_countdown = counter_before_step - 1u;
		if (counter_before_step != 1u)
			z80_cycles(5);
		else
		{
			z80_block(24);
			if (fast_fade_flag != 0u)
			{
				z80_cycles(5);
				z80_block(20);
				fade_step_countdown = 0x10u;
			}
			else
			{
				z80_block(32);
				fade_step_countdown = 0x20u;
			}
			z80_block(74);
			fm_fade_attenuation++;
			a = fade_step_count + 1u;
			fade_step_count = a;
			if (a < 0x2Fu)
				z80_cycles(5);
			else
			{
				z80_block(17);
				fm_address_port = silence_all_channels();
			}
		}
	}
	z80_block(24);
	if (tempo_divider_reload == 0u)
		z80_cycles(5);
	else
	{
		z80_block(54);
		tempo_skip_flag = 0u;
		tempo_divider_before_step = tempo_divider_counter;
		tempo_divider_counter = tempo_divider_before_step - 1u;
		if (tempo_divider_before_step != 1u)
			z80_cycles(5);
		else
		{
			z80_block(46);
			tempo_skip_flag = 0xFFu;
			tempo_divider_counter = tempo_divider_reload;
		}
	}
	z80_block(24);
	a = repeat_lockout_counter;
	if (a == 0u)
		z80_cycles(5);
	else
	{
		z80_block(31);
		a++;
		repeat_lockout_counter = a;
		if (a != 0x3Au)
			z80_cycles(5);
		else
		{
			z80_block(17);
			repeat_lockout_counter = 0u;
		}
	}
	z80_block(45);
	fm_channel_number = 0u;
	channel_2 = FM_0;
	channel = 0xF001u;
	fm_address_port = run_fm_channel(fm_address_port, channel, channel_2, fm_channel_number);
	z80_block(48);
	fm_channel_number = 1u;
	channel_2 = FM_1;
	channel = 0xF081u;
	fm_address_port = run_fm_channel(fm_address_port, channel, channel_2, fm_channel_number);
	z80_block(48);
	fm_channel_number = 2u;
	channel_2 = FM_2;
	channel = 0xF101u;
	fm_address_port = run_fm_channel(fm_address_port, channel, channel_2, fm_channel_number);
	z80_block(48);
	fm_channel_number = 3u;
	channel_2 = FM_3;
	channel = 0xF181u;
	fm_address_port = run_fm_channel(fm_address_port, channel, channel_2, fm_channel_number);
	z80_block(48);
	fm_channel_number = 4u;
	channel_2 = FM_4;
	channel = 0xF201u;
	fm_address_port = run_fm_channel(fm_address_port, channel, channel_2, fm_channel_number);
	z80_block(48);
	fm_channel_number = 5u;
	channel_2 = FM_5;
	channel = 0xF281u;
	fm_address_port = run_fm_channel(fm_address_port, channel, channel_2, fm_channel_number);
	z80_block(48);
	fm_channel_number = 6u;
	channel_2 = FM_6;
	channel = unk_F301_ADDRESS;
	fm_address_port = run_fm_channel(fm_address_port, channel, channel_2, fm_channel_number);
	z80_block(48);
	fm_channel_number = 7u;
	channel_2 = FM_7;
	channel = unk_F381_ADDRESS;
	fm_address_port = run_fm_channel(fm_address_port, channel, channel_2, fm_channel_number);
	z80_block(81);
	current_channel_index = 0u;
	current_voice_mask = 0x11u;
	channel_2 = PCM_0;
	channel = 0xF401u;
	pcm_voice = 0xFA08u;
	fm_address_port = pcm_voice_update(fm_address_port, channel, channel_2, pcm_voice);
	z80_block(81);
	current_channel_index = 1u;
	current_voice_mask = 0x22u;
	channel_2 = PCM_1;
	channel = 0xF481u;
	pcm_voice = 0xFA10u;
	fm_address_port = pcm_voice_update(fm_address_port, channel, channel_2, pcm_voice);
	z80_block(81);
	current_channel_index = 2u;
	current_voice_mask = 0x44u;
	channel_2 = PCM_2;
	pcm_voice = 0xFA18u;
	channel = 0xF501u;
	fm_address_port = pcm_voice_update(fm_address_port, channel, channel_2, pcm_voice);
	z80_block(81);
	current_channel_index = 3u;
	current_voice_mask = 0x88u;
	channel_2 = PCM_3;
	pcm_voice = 0xFA20u;
	channel = unk_F581_ADDRESS;
	fm_address_port = pcm_voice_update(fm_address_port, channel, channel_2, pcm_voice);
	z80_block(81);
	current_channel_index = 2u;
	current_voice_mask = 0x88u;
	channel = unk_F601_ADDRESS;
	pcm_voice_registers = 0xFA20u;
	pcm_sound_channel = PCM_SOUND_CHANNEL;
	pcm_sound_run(fm_address_port, channel, pcm_sound_channel, pcm_voice_registers);
	z80_block(77);
	next_random_byte_pointer = random_bytes_pointer + 1u;
	random_bytes_pointer = next_random_byte_pointer;
	if (next_random_byte_pointer != 0xB3Cu)
		return;
	z80_block(36);
	random_bytes_pointer = random_bytes_ADDRESS;
}
