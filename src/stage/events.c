/**
 *    Name:        stage/events.c
 *    Description: a stage's events as it scrolls: the commands that bring in objects and change its state
 *    Version:     0.1.0
 *    Created:     29-11-2026
 *    Modified:    12-12-2026
 *    Author:      Sebastian Toyos
 *
 *    Sunset Riders (arcade, Konami 1991): the game's 68000 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Runs the power-on screen's step chosen by mode_step (build the screen and start the sound, wait for
   the job queue to empty, then wait out mode_timer), then lets enter_test_mode_on_test_switch switch to
   the test mode when its board input is set. */
void dispatch_power_on_step(void)
{
	switch ((uint8_t)mode_step)
	{
	case 0:
		start_power_on_screen();
		break;
	case 1:
		next_mode_step_when_jobs_done();
		break;
	case 2:
		wait_out_power_on_screen();
		break;
	}
	enter_test_mode_on_test_switch();
}

/* Starts the power-on screen: clears the tile banks, applies the screen flip, queues sound command 0xFA
   (0xFB when power_on_sound_setting is set), sets power_on_shown, moves to the next mode step and queues
   job 1 (fills the first tile layer) as pending. */
void start_power_on_screen(void)
{
	uint8_t value = 0;
	uint16_t value_2 = 0;

	tile_rom_banks = 0u;
	io_write8(TILES_603E00, 0u);
	io_write8(TILES_603B00, 0u);
	apply_screen_flip();
	game_on = 0u;
	value = 0xFAu;
	if (power_on_sound_setting != 0u)
		value = 0xFBu;
	enqueue_sound_byte(value);
	power_on_shown = 1u;
	mode_step = (mode_step & 0xFF00u) | ((uint8_t)mode_step + 1u & 0xFFu);
	jobs_pending++;
	value_2 = 1u;
	enqueue_job_word(value_2);
}

/* When no jobs are pending, sets mode_timer to 1 and moves to the next mode step. */
void next_mode_step_when_jobs_done(void)
{
	if (jobs_pending == 0u)
	{
		set_mode_timer_to_one();
		mode_step = (mode_step & 0xFF00u) | ((uint8_t)mode_step + 1u & 0xFFu);
	}
}

/* Sets mode_timer to 1, so the wait that counts it down ends on its first frame. */
void set_mode_timer_to_one(void)
{
	mode_timer = 1u;
}

/* Counts down mode_timer; when it runs out, a coin is inserted, or a player presses a button in free
   play, ends the power-on screen by moving to the next game mode (the attract) and clearing the mode
   step. */
void wait_out_power_on_screen(void)
{
	uint8_t frames_remaining = 0;

	frames_remaining = mode_timer;
	mode_timer = frames_remaining - 1u;
	if (frames_remaining == 1u || credits_this_frame != 0u || (((CONTROLS_BYTE(CONTROLS_BYTE_ADDRESS(0))->buttons | CONTROLS_BYTE(CONTROLS_BYTE_ADDRESS(1))->buttons | CONTROLS_BYTE(CONTROLS_BYTE_ADDRESS(2))->buttons | CONTROLS_BYTE(CONTROLS_BYTE_ADDRESS(3))->buttons) & 0x30u) != 0u && free_play != 0u))
	{
		game_mode++;
		mode_step &= 0xFF00u;
		return;
	}
}

/* Sets up the sprite chip's control values and, when flip_screen is set, sets the tile chip's flip bit
   and the sprite chip's flip bits and values for the reversed picture, keeping the written bytes in
   tile_flip_latch and sprite_control_latch. */
void apply_screen_flip(void)
{
	uint8_t sprite_mode_bits = 0, tile_flip_bits = 0;

	tile_flip_bits = tile_flip_latch & ~1u;
	sprite_mode_bits = sprite_control_latch & ~3u;
	io_write8(0x5A0000u, 3u);
	io_write8(SPRITE_CONTROL_5A0001, 0xA3u);
	io_write8(SPRITE_CONTROL_5A0004, 2u);
	io_write8(SPRITE_CONTROL_5A0005, 0xF9u);
	if (flip_screen != 0u)
	{
		tile_flip_bits ^= 1u;
		sprite_mode_bits ^= 3u;
		io_write8(0x5A0000u, 0u);
		io_write8(SPRITE_CONTROL_5A0001, 0x5Du);
		io_write8(SPRITE_CONTROL_5A0004, 3u);
		io_write8(SPRITE_CONTROL_5A0005, 0xF9u);
	}
	tile_flip_latch = tile_flip_bits;
	io_write8(TILES_603D00, tile_flip_bits);
	sprite_control_latch = sprite_mode_bits;
	io_write8(SPRITE_CONTROL_5A0009, sprite_mode_bits);
}

/* Runs the attract's step chosen by mode_step (screens, demos and the ranking), then reads the players'
   start buttons; when a player starts, it stops the sound, clears the scene counters and moves to the
   next game mode (the game); finally lets enter_test_mode_on_test_switch switch to the test mode. */
void CONSOLE_ORIGINAL(dispatch_attract_step)(uint32_t input_byte, uint32_t input_word, uint32_t input_word_high, uint32_t input_word_mid, uint32_t input_word_low)
{
	uint8_t sound_byte = 0;

	switch ((uint8_t)mode_step)
	{
	case 0:
		advance_mode_step_and_restart_scene();
		break;
	case 1:
		dispatch_wave_display_step();
		break;
	case 2:
		advance_attract_step_or_restart_on_coin();
		break;
	case 3:
		run_attract_step_unless_recording();
		break;
	case 4:
		dispatch_wave_screen_state();
		break;
	case 5:
		dispatch_demo_scene(input_byte, input_word, input_word_high, input_word_mid, input_word_low);
		break;
	case 6:
		advance_mode_step_unless_coin();
		break;
	case 7:
		run_attract_ranking_step();
		break;
	case 8:
		run_wave_progress_phase();
		break;
	case 9:
		run_attract_restart_step();
		break;
	}
	start_game_from_player_buttons();
	if (start_pressed != 0u)
	{
		sound_byte = 0u;
		queue_or_play_sound(sound_byte, 0u);
		mode_step &= 0xFF00u;
		game_scene = 0u;
		scene_step = 0u;
		scene_substep = 0u;
		game_mode++;
	}
	enter_test_mode_on_test_switch();
}

/* Last attract step: a coin sends the attract back to step 1; otherwise by game_scene it clears the
   display and queues the layer-clear job, then when the job queue is empty resets the scroll and sets a
   one-frame wait, then counts mode_timer down to restart the attract. */
void run_attract_restart_step(void)
{
	if (credits_this_frame != 0u)
	{
		restart_attract_on_coin();
		return;
	}
	switch (game_scene)
	{
	case 0:
		advance_display_sequence();
		return;
	case 1:
		restart_scroll_when_wave_idle();
		return;
	case 2:
		restart_attract_when_timer_ends();
		return;
	}
}

/* Clears all the display RAM, queues job 7 (clears the tile layers) and counts it as pending, then moves
   to the next scene. */
void advance_display_sequence(void)
{
	uint16_t value = 0;

	clear_all_display_ram();
	jobs_pending++;
	value = 7u;
	enqueue_job_word(value);
	game_scene++;
}

/* When the job queue is empty, resets the scroll state with init_scroll_state, sets mode_timer to 1 and
   moves to the next scene. */
void restart_scroll_when_wave_idle(void)
{
	uint32_t ignored = 0, ignored_2 = 0;

	if (jobs_pending == 0u)
	{
		init_scroll_state(&ignored, &ignored_2);
		set_mode_timer_to_one();
		game_scene++;
	}
}

/* Counts down mode_timer; when it runs out, restarts the attract by clearing the low byte of mode_step
   and the scene, step, substep and subsubstep counters. */
void restart_attract_when_timer_ends(void)
{
	uint8_t countdown_frames = 0;

	countdown_frames = mode_timer;
	mode_timer = countdown_frames - 1u;
	if (countdown_frames == 1u)
	{
		mode_step &= 0xFF00u;
		game_scene = 0u;
		scene_step = 0u;
		scene_substep = 0u;
		scene_subsubstep = 0u;
	}
}

/* Resets the scroll tile pointers to the base address, zeroes the scroll offsets and tile map layer
   registers, and clears the scroll state variables. */
void init_scroll_state(uint32_t *p_scroll_index, uint32_t *p_map_index)
{
	io_write8(TILES_603900, 0u);
	AT32(layer_a_scroll_x_high, -3) = 0x60000u;
	third_scroll_x = 0x60000u;
	layer_a_scroll_y = 0u;
	third_scroll_y = 0u;
	layer_b_scroll_x = 0x60000u;
	layer_b_scroll_y = 0u;
	layer_a_last_x = 0x60000u;
	third_layer_last_x = 0x60000u;
	layer_a_last_y = 0u;
	third_layer_last_y = 0u;
	layer_b_last_x = 0x60000u;
	layer_b_last_y = 0u;
	layer_a_x_older = 0x60000u;
	third_layer_x_older = 0x60000u;
	layer_a_y_older = 0u;
	third_layer_y_older = 0u;
	layer_b_x_older = 0x60000u;
	layer_b_y_older = 0u;
	layer_a_speed_x = 0;
	layer_a_speed_y = 0;
	layer_b_speed_x = 0;
	layer_b_speed_y = 0u;
	third_layer_speed_x = 0u;
	third_layer_speed_y = 0u;
	layer_a_moved_x = 0;
	layer_a_moved_y = 0u;
	layer_b_moved_x = 0u;
	layer_b_moved_y = 0u;
	third_layer_moved_x = 0u;
	third_layer_moved_y = 0u;
	io_write8(TILES_603400, 6u);
	*p_scroll_index = 0u;
	io_write8(TILES_603402, 0u);
	io_write8(TILES_603018, 0u);
	io_write8(TILES_603401, 6u);
	*p_map_index = 0u;
	io_write8(TILES_603403, 0u);
	probe_tile_number_8_15 = 0u;
	io_write8(TILES_603019, 0u);
}

/* Switches demo_number between 0 and 1 (which attract demo plays next), sends sound command 0, clears
   gameplay_started and the players playing, entering and spawning masks, moves to the next mode step and
   clears the scene counters. */
void choose_next_attract_demo(void)
{
	uint8_t sound_byte = 0;

	demo_number++;
	if (demo_number >= 2u)
		demo_number = 0u;
	sound_byte = 0u;
	queue_or_play_sound(sound_byte, 0u);
	gameplay_started = 0u;
	players_playing = 0u;
	players_entering = 0u;
	players_spawning = 0u;
	mode_step = (mode_step & 0xFF00u) | ((uint8_t)mode_step + 1u & 0xFFu);
	game_scene = 0u;
	scene_step = 0u;
	scene_substep = 0u;
	scene_subsubstep = 0u;
}

/* Attract step: a coin inserted this frame sends the attract back to step 1; otherwise it moves straight
   on to the next mode step. */
void advance_mode_step_unless_coin(void)
{
	if (credits_this_frame != 0u)
	{
		restart_attract_on_coin();
		return;
	}
	switch (game_scene)
	{
	case 0:
		break;
	}
	advance_mode_step_and_clear_scene();
}

/* Moves to the next mode step by incrementing the low byte of mode_step and clears game_scene,
   scene_step and scene_substep. */
void advance_mode_step_and_clear_scene(void)
{
	mode_step = (mode_step & 0xFF00u) | ((uint8_t)mode_step + 1u & 0xFFu);
	game_scene = 0u;
	scene_step = 0u;
	scene_substep = 0u;
}

/* Attract step that shows the ranking: a coin sends the attract back to step 1; otherwise by game_scene
   it clears the display, resets the scroll once the job queue is empty, pauses a few steps, runs the
   ranking screen and then moves to the next mode step. */
void run_attract_ranking_step(void)
{
	if (credits_this_frame != 0u)
	{
		restart_attract_on_coin();
		return;
	}
	switch (game_scene)
	{
	case 0:
		advance_wave_frame();
		break;
	case 1:
		init_scroll_when_jobs_done();
		break;
	case 2:
		advance_game_scene_once_a();
		break;
	case 3:
		advance_game_scene_once_b();
		break;
	case 4:
		advance_game_scene_when_jobs_done_a();
		break;
	case 5:
		run_high_score_phase();
		break;
	case 6:
		advance_mode_step_and_clear_substeps();
		break;
	}
}

/* Clears all the display RAM, queues job 7 (clears the tile layers) and counts it as pending, then moves
   to the next scene. */
void advance_wave_frame(void)
{
	uint16_t value = 0;

	clear_all_display_ram();
	jobs_pending++;
	value = 7u;
	enqueue_job_word(value);
	game_scene++;
}

/* When the job queue is empty, moves to the next scene, applies the screen flip and resets the scroll
   state. */
void init_scroll_when_jobs_done(void)
{
	uint32_t ignored = 0, ignored_2 = 0;

	if (jobs_pending == 0u)
	{
		game_scene++;
		apply_screen_flip();
		init_scroll_state(&ignored, &ignored_2);
	}
}

/* Moves to the next scene by incrementing game_scene. */
void advance_game_scene_once_a(void)
{
	game_scene++;
}

/* Moves to the next scene by incrementing game_scene. */
void advance_game_scene_once_b(void)
{
	game_scene++;
}

/* Moves to the next scene by incrementing game_scene once the job queue is empty. */
void advance_game_scene_when_jobs_done_a(void)
{
	if (jobs_pending == 0u)
		game_scene++;
}

/* Dispatches the high-score phase: initialises the display or draws the next high-score entry depending
   on the phase counter. */
void run_high_score_phase(void)
{
	empty_scene_dispatch_hook();
	switch (scene_substep)
	{
	case 0:
		dispatch_high_score_display_setup();
		return;
	case 1:
		run_high_score_display();
		return;
	}
}

/* Moves to the next mode step by incrementing the low byte of mode_step and clears game_scene,
   scene_step, scene_substep and scene_subsubstep. */
void advance_mode_step_and_clear_substeps(void)
{
	mode_step = (mode_step & 0xFF00u) | ((uint8_t)mode_step + 1u & 0xFFu);
	game_scene = 0u;
	scene_step = 0u;
	scene_substep = 0u;
	scene_subsubstep = 0u;
}

/* Attract step: a coin sends the attract back to step 1; otherwise by game_scene it starts the scene
   (clears the screens, or skips it when region_variant is set), waits for the job queue to empty, then
   runs the stage setup scene. */
void run_wave_progress_phase(void)
{
	if (credits_this_frame != 0u)
	{
		restart_attract_on_coin();
		return;
	}
	switch (game_scene)
	{
	case 0:
		reset_wave_progress();
		break;
	case 1:
		advance_game_scene_when_jobs_done_b();
		break;
	case 2:
		run_stage_setup_with_timers();
		break;
	}
}

/* Starts the scene: with region_variant set it skips it by moving to the next mode step, otherwise it
   queues the layer-clear job, clears the display RAM, fills the sprite RAM with its start pattern, moves
   to the next scene and zeroes all the timers and step counters. */
void reset_wave_progress(void)
{
	uint16_t value = 0;

	if (region_variant != 0u)
	{
		advance_mode_step_and_clear_all_steps();
		return;
	}
	jobs_pending++;
	value = 7u;
	enqueue_job_word(value);
	clear_all_display_ram();
	set_ascending_sprite_priorities();
	game_scene++;
	scene_timer = 0u;
	scene_step = 0u;
	step_timer = 0u;
	scene_substep = 0u;
	substep_timer = 0u;
	scene_subsubstep = 0u;
	subsubstep_timer = 0u;
	scene_minor_step = 0u;
	minor_step_timer = 0u;
	scene_last_step = 0u;
}

/* Moves to the next scene by incrementing game_scene once the job queue is empty. */
void advance_game_scene_when_jobs_done_b(void)
{
	if (jobs_pending == 0u)
		game_scene++;
}

/* Runs the stage setup step and then, when boss_encounter_state is zero, moves to the next mode step and
   clears all the step counters. */
void run_stage_setup_with_timers(void)
{
	run_stage_setup_step();
	if (boss_encounter_state != 0u)
		return;
	advance_mode_step_and_clear_all_steps();
}

/* Moves to the next mode step by incrementing the low byte of mode_step and clears mode_timer,
   game_scene and every scene step and its timer. */
void advance_mode_step_and_clear_all_steps(void)
{
	mode_step = (mode_step & 0xFF00u) | ((uint8_t)mode_step + 1u & 0xFFu);
	mode_timer = 0u;
	game_scene = 0u;
	scene_timer = 0u;
	scene_step = 0u;
	step_timer = 0u;
	scene_substep = 0u;
	substep_timer = 0u;
	scene_subsubstep = 0u;
	subsubstep_timer = 0u;
	scene_minor_step = 0u;
	minor_step_timer = 0u;
	scene_last_step = 0u;
}

/* Resets stage object counters and sets up wave spawn table pointers and shift values from the current
   stage index. */
void init_wave_spawn_pointers(void)
{
	uint16_t shift_table_offset = 0, stage_table_offset = 0;

	reset_stage_object_counters();
	shift_table_offset = (uint16_t)((uint32_t)(int8_t)stage_number << 3);
	spawn_list_front = TABLE32(spawn_lists, (uint32_t)(int16_t)shift_table_offset);
	spawn_list_back = TABLE32(spawn_lists, 0x4u + (uint32_t)(int16_t)shift_table_offset);
	stage_table_offset = (uint16_t)((uint32_t)(int8_t)stage_number << 1);
	spawn_shift_front = TABLE8(spawn_list_shifts, (uint32_t)(int16_t)stage_table_offset);
	spawn_shift_back = TABLE8(spawn_list_shifts, 0x1u + (uint32_t)(int16_t)stage_table_offset);
}

/* Fills the free spawn slots from the stage's spawn lists when the protection device answers its check:
   first the front layer's list at the camera's progress plus a margin, then, if slots are left, the back
   layer's list. */
void fill_spawn_slots_from_lists(uint32_t *p_object_type, uint32_t *p_shift_amount, uint32_t *p_available_space, uint32_t *p_wave_flags, uint32_t *p_wave_data, uint32_t *p_entry_table)
{
	uint8_t shift_amount = (uint8_t)*p_shift_amount;
	uint32_t entry_table = 0, slot_count = 0;

	*p_wave_data = (*p_wave_data & ~0xFFFFu) | 0x75Cu;
	protection_argument = *p_wave_data;
	protection_command = 0x100Bu;
	*p_wave_data = (*p_wave_data & ~0xFFFFu) | io_read16(PROTECTION_1C0800);
	if (io_read16(PROTECTION_1C0800) == 0x64u)
	{
		entry_table = 0x105A10u;
		slot_count = 0xFu;
		probe_tile_kind_0_15 = 0xFu;
		*p_entry_table = spawn_list_front;
		*p_available_space = AT32(layer_a_progress, -2) + FIXED_X(WIDER_RIGHT(0x10));
		ground_distance_0_7 = *p_available_space;
		shift_amount = spawn_shift_front;
		*p_object_type = 0u;
		second_probe_x_0_15 = 0u;
		allocate_wave_entry(*p_object_type, shift_amount, *p_available_space, &slot_count, p_wave_flags, p_wave_data, &entry_table, p_entry_table);
		spawn_list_front = *p_entry_table;
		slot_count = (slot_count & ~0xFF00u) | (probe_tile_kind_0_15 & 0xFF00u);
		if ((int16_t)slot_count >= 0)
		{
			*p_entry_table = spawn_list_back;
			*p_available_space = layer_b_progress + FIXED_X(WIDER_RIGHT(0x10));
			ground_distance_0_7 = *p_available_space;
			shift_amount = spawn_shift_back;
			*p_object_type = 0x40u;
			allocate_wave_entry(*p_object_type, shift_amount, *p_available_space, &slot_count, p_wave_flags, p_wave_data, &entry_table, p_entry_table);
			spawn_list_back = *p_entry_table;
		}
	}
	*p_shift_amount = (*p_shift_amount & 0xFFFFFF00u) | shift_amount;
}

/* Copies the spawn list entries whose trigger position the scroll has reached into free spawn slots,
   skipping entries meant for more players than are playing or for the second loop, and stops at the
   first entry not yet reached or when the slots run out. */
void CONSOLE_ORIGINAL(allocate_wave_entry)(uint8_t object_type, uint8_t shift_amount, uint32_t available_space, uint32_t *p_count, uint32_t *p_remaining_value, uint32_t *p_wave_flags, uint32_t *p_entry_table, uint32_t *p_wave_data)
{
	uint16_t count = (uint16_t)*p_count;
	uint16_t slot_count = 0, next_slot_count = 0;
	uint32_t scroll_position = 0;

	for (;;)
	{
		*p_wave_flags = SPAWN_TRIGGER(*p_wave_data)->position & 0xFFC0u;
		*p_wave_flags = m68k_shift(M68K_LSR, *p_wave_flags, shift_amount & 0x3Fu, 0u, 16);
		*p_wave_flags = (*p_wave_flags << 16) | (*p_wave_flags >> 16);
		scroll_position = available_space & ~0xFFFFu;
		*p_remaining_value = scroll_position - *p_wave_flags;
		if (scroll_position < *p_wave_flags)
			break;
		*p_wave_flags |= SPAWN_TRIGGER(*p_wave_data)->conditions;
		if (((*p_wave_flags & 1u) == 0u || player_count >= 2u) && ((*p_wave_flags & 2u) == 0u || player_count >= 3u) && ((*p_wave_flags & 4u) == 0u || player_count >= 4u) && ((*p_wave_flags & 8u) == 0u || second_loop != 0u))
		{
			while (WAVE_SLOT(*p_entry_table)->flags != 0u)
			{
				*p_entry_table += 0x20u;
				count = (count & ~0xFF00u) | (probe_tile_kind_0_15 & 0xFF00u);
				slot_count = count - 1u;
				count = slot_count;
				probe_tile_kind_0_15 = count;
				if (slot_count != 0xFFFFu)
					continue;
				fetch_x_offset_0_7 = *p_remaining_value;
				fetch_x_offset_16_31 = *p_remaining_value;
				*p_count = (*p_count & 0xFFFF0000u) | count;
				return;
			}
			WAVE_SLOT(*p_entry_table)->flags = 3u;
			WAVE_SLOT(*p_entry_table)->spawn_flags = object_type;
			*p_remaining_value = 0u - *p_remaining_value;
			WAVE_SLOT(*p_entry_table)->distance = *p_remaining_value;
			WAVE_SLOT(*p_entry_table)->x_fixed = *p_remaining_value + FIXED_X(PAST_RIGHT(0x20));
			*p_remaining_value = SPAWN_TRIGGER(*p_wave_data)->position & 0x3Fu;
			*p_remaining_value = (uint16_t)(*p_remaining_value << 3);
			*p_wave_data += 2u;
			if (*p_remaining_value >= 0x180u)
				*p_remaining_value = (uint16_t)(int8_t)*p_remaining_value;
			*p_remaining_value = (*p_remaining_value << 16) | (*p_remaining_value >> 16);
			WAVE_SLOT(*p_entry_table)->y_fixed = *p_remaining_value;
			*p_wave_flags = (*p_wave_flags & ~0xFFFFu) | SPAWN_TRIGGER(*p_wave_data - 0x2u)->wave;
			*p_remaining_value |= (uint8_t)*p_wave_flags;
			*p_wave_flags = (*p_wave_flags & ~0xFFFFu) | (uint16_t)((int16_t)*p_wave_flags >> 6);
			WAVE_SLOT(*p_entry_table)->wave_number = *p_wave_flags;
			*p_remaining_value = *p_remaining_value & ~0xC0u;
			WAVE_SLOT(*p_entry_table)->trigger_flags = *p_remaining_value;
			WAVE_SLOT(*p_entry_table)->spawns_left = 0u;
			WAVE_SLOT(*p_entry_table)->countdown = 0u;
			*p_entry_table += 0x20u;
			count = (count & ~0xFF00u) | (probe_tile_kind_0_15 & 0xFF00u);
			next_slot_count = count - 1u;
			count = next_slot_count;
			probe_tile_kind_0_15 = count;
			*p_wave_data += 2u;
			if (next_slot_count != 0xFFFFu)
				continue;
			break;
		}
		*p_wave_data += 4u;
	}
	fetch_x_offset_0_7 = *p_remaining_value;
	fetch_x_offset_16_31 = *p_remaining_value;
	*p_count = (*p_count & 0xFFFF0000u) | count;
}

/* Processes timed spawns and wave entries, then iterates the sprite RAM slots applying group speed
   offsets, updating wave entities, and dispatching each object's state handler. */
void run_wave_entity_step_loop(uint32_t *p_spawn_flags, uint32_t *p_level_data_ptr, uint32_t *p_level_flags, uint32_t *p_count, uint32_t *p_return_value, uint32_t *p_speed_y, uint32_t *p_group_speed_offset, uint32_t *p_spawn_table_ptr)
{
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, next_state_index = 0, object = 0, state_dispatch_index = 0, wave_step_timer = 0;
	uint32_t jump_target = 0;

	process_timed_spawns(p_level_data_ptr, p_level_flags, p_count, p_speed_y, &wave_step_timer, p_spawn_table_ptr);
	fill_spawn_slots_from_lists(p_level_flags, p_count, p_speed_y, &wave_step_timer, p_group_speed_offset, p_spawn_table_ptr);
	process_wave_spawn_slots(p_spawn_flags, p_level_data_ptr, p_level_flags, p_count, p_speed_y, &wave_step_timer, p_group_speed_offset, p_spawn_table_ptr);
	object = SPRITE_RAM;
	do
	{
		if (OBJECT(object)->flags == 0u)
			object += 0x80u;
		else
		{
			apply_scroll_movement_to_object(*p_group_speed_offset, object);
			update_wave_entity(object, p_spawn_flags, p_level_data_ptr, p_level_flags, &wave_step_timer);
			state_dispatch_index = (uint16_t)((uint32_t)(int8_t)OBJECT(object)->state << 2);
			nearby_player = object + 0x80u;
			jump_target = TABLE32(wave_entity_state_dispatch_table, (uint32_t)(int16_t)((uint32_t)(int8_t)OBJECT(object)->kind << 2));
			switch (jump_target)
			{
			case run_object_state_handler_ADDRESS:
				*p_return_value = run_object_state_handler(*p_return_value, state_dispatch_index, object);
				break;
			case dispatch_state_table_ADDRESS:
				*p_return_value = dispatch_state_table(*p_return_value, state_dispatch_index, object);
				break;
			case dispatch_state_variant_ADDRESS:
				*p_return_value = dispatch_state_variant(*p_return_value, state_dispatch_index, object);
				break;
			case dispatch_state_alt_ADDRESS:
				*p_return_value = dispatch_state_alt(*p_return_value, state_dispatch_index, object);
				break;
			case dispatch_wave_phase_ADDRESS:
				dispatch_wave_phase(state_dispatch_index, object, p_count, p_return_value, p_speed_y, &wave_step_timer, p_spawn_table_ptr);
				break;
			case dispatch_wave_action_state_ADDRESS:
				dispatch_wave_action_state(state_dispatch_index, object, p_count, p_return_value, p_speed_y, &wave_step_timer, p_spawn_table_ptr);
				break;
			case dispatch_boss_phase_ADDRESS:
				*p_return_value = dispatch_boss_phase(*p_return_value, state_dispatch_index, object);
				break;
			case enemy_step_dispatch_ADDRESS:
				enemy_step_dispatch(*p_count, state_dispatch_index, object, p_return_value, p_speed_y, &wave_step_timer, p_spawn_table_ptr);
				break;
			case dark_horse_step_dispatch_ADDRESS:
				dark_horse_step_dispatch(*p_count, state_dispatch_index, object, p_return_value, p_speed_y, &wave_step_timer, p_spawn_table_ptr);
				break;
			case dispatch_load_type_14_ADDRESS:
				*p_return_value = dispatch_load_type_14(*p_return_value, state_dispatch_index, object);
				break;
			case dispatch_load_type_15_ADDRESS:
				*p_return_value = dispatch_load_type_15(*p_return_value, state_dispatch_index, object);
				break;
			case load_boss_and_check_bounds_ADDRESS:
				*p_return_value = load_boss_and_check_bounds(*p_return_value, state_dispatch_index, object);
				break;
			case spawn_object_and_check_bounds_ADDRESS:
				*p_return_value = spawn_object_and_check_bounds(*p_return_value, state_dispatch_index, object);
				break;
			case dispatch_load_type_16_ADDRESS:
				*p_return_value = dispatch_load_type_16(*p_return_value, state_dispatch_index, object);
				break;
			case handle_state_a_ADDRESS:
				*p_return_value = handle_state_a(*p_return_value, state_dispatch_index, object);
				break;
			case handle_state_b_ADDRESS:
				*p_return_value = handle_state_b(*p_return_value, state_dispatch_index, object);
				break;
			case set_object_by_variant_ADDRESS:
				set_object_by_variant(state_dispatch_index, object);
				break;
			case dark_horse_state_dispatch_ADDRESS:
				*p_return_value = dark_horse_state_dispatch(*p_return_value, state_dispatch_index, object);
				break;
			case step_object_phase_ADDRESS:
				*p_return_value = step_object_phase(*p_return_value, state_dispatch_index, object);
				break;
			case run_boss_state_handler_ADDRESS:
				*p_return_value = run_boss_state_handler(*p_return_value, state_dispatch_index, object);
				break;
			case type_45_physics_update_ADDRESS:
				*p_return_value = type_45_physics_update(*p_return_value, state_dispatch_index, object);
				break;
			case type_46_physics_update_ADDRESS:
				*p_return_value = type_46_physics_update(*p_return_value, state_dispatch_index, object);
				break;
			case configure_group_spawn_part_ADDRESS:
				configure_group_spawn_part(state_dispatch_index, object, p_return_value, p_speed_y, &wave_step_timer);
				break;
			case spawn_handler_dispatch_ADDRESS:
				*p_return_value = spawn_handler_dispatch(*p_return_value, state_dispatch_index, object);
				break;
			case dispatch_group_part_action_ADDRESS:
				*p_return_value = dispatch_group_part_action(*p_return_value, state_dispatch_index, object);
				break;
			case dispatch_boss_state_ADDRESS:
				*p_return_value = dispatch_boss_state(*p_return_value, state_dispatch_index, object);
				break;
			case dispatch_group_part_four_states_ADDRESS:
				dispatch_group_part_four_states(*p_count, state_dispatch_index, object, p_return_value, p_speed_y, &wave_step_timer, p_spawn_table_ptr);
				break;
			case dispatch_group_part_five_states_ADDRESS:
				dispatch_group_part_five_states(*p_count, state_dispatch_index, object, p_return_value, p_speed_y, &wave_step_timer, p_spawn_table_ptr);
				break;
			case update_group_part_sprite_collision_ADDRESS:
				update_group_part_sprite_collision(*p_count, state_dispatch_index, object, p_return_value, p_speed_y, &wave_step_timer, p_spawn_table_ptr);
				break;
			case dispatch_group_part_c_states_ADDRESS:
				dispatch_group_part_c_states(*p_count, state_dispatch_index, object, p_return_value, p_speed_y, &wave_step_timer, p_spawn_table_ptr);
				break;
			case dispatch_group_part_d_states_ADDRESS:
				dispatch_group_part_d_states(*p_count, state_dispatch_index, object, p_return_value, p_speed_y, &wave_step_timer, p_spawn_table_ptr);
				break;
			case dispatch_group_part_e_states_ADDRESS:
				dispatch_group_part_e_states(*p_count, state_dispatch_index, object, p_return_value, p_speed_y, &wave_step_timer, p_spawn_table_ptr);
				break;
			case dispatch_group_part_type_f_state_ADDRESS:
				dispatch_group_part_type_f_state(*p_count, state_dispatch_index, object, p_return_value, p_speed_y, &wave_step_timer, p_spawn_table_ptr);
				break;
			case dispatch_group_part_type_e_state_ADDRESS:
				dispatch_group_part_type_e_state(*p_count, state_dispatch_index, object, p_return_value, p_speed_y, &wave_step_timer, p_spawn_table_ptr);
				break;
			case dispatch_group_part_directional_state_ADDRESS:
				dispatch_group_part_directional_state(*p_count, state_dispatch_index, object, p_return_value, p_speed_y, &wave_step_timer, p_spawn_table_ptr);
				break;
			case dispatch_group_part_type_b_state_ADDRESS:
				dispatch_group_part_type_b_state(*p_count, object, p_return_value, p_speed_y, &wave_step_timer, &state_dispatch_index, p_spawn_table_ptr);
				break;
			case dispatch_enemy_type_0x0e_state_ADDRESS:
				dispatch_enemy_type_0x0e_state(state_dispatch_index, object, p_return_value, p_speed_y, &wave_step_timer);
				break;
			case dispatch_enemy_type_0x0f_state_ADDRESS:
				dispatch_enemy_type_0x0f_state(state_dispatch_index, object, p_return_value, p_speed_y, &wave_step_timer);
				break;
			case dispatch_group_part_state_table_ADDRESS:
				dispatch_group_part_state_table(state_dispatch_index, object, p_count, p_return_value, p_speed_y, &wave_step_timer, p_spawn_table_ptr);
				break;
			case dispatch_group_part_walk_ADDRESS:
				dispatch_group_part_walk(state_dispatch_index, object, p_count, p_return_value, p_speed_y, &wave_step_timer, p_spawn_table_ptr);
				break;
			case dispatch_group_part_large_step_ADDRESS:
				dispatch_group_part_large_step(state_dispatch_index, object, p_count, p_return_value, p_speed_y, &wave_step_timer, p_spawn_table_ptr);
				break;
			case dispatch_group_part_init_ADDRESS:
				dispatch_group_part_init(state_dispatch_index, object, p_count, p_return_value, p_speed_y, &wave_step_timer, p_spawn_table_ptr);
				break;
			case dispatch_group_part_medium_step_ADDRESS:
				dispatch_group_part_medium_step(state_dispatch_index, object, p_count, p_return_value, p_speed_y, &wave_step_timer, p_spawn_table_ptr);
				break;
			case dispatch_group_part_init_from_table_ADDRESS:
				dispatch_group_part_init_from_table(state_dispatch_index, object, p_count, p_return_value, p_speed_y, &wave_step_timer, p_spawn_table_ptr);
				break;
			case dispatch_object_spawn_states_ADDRESS:
				dispatch_object_spawn_states(state_dispatch_index, object, p_count, p_return_value, p_speed_y, &wave_step_timer, p_spawn_table_ptr);
				break;
			case dispatch_load_from_part_records_ADDRESS:
				*p_return_value = dispatch_load_from_part_records(*p_return_value, state_dispatch_index, object);
				break;
			case dispatch_load_first_variant_ADDRESS:
				*p_return_value = dispatch_load_first_variant(*p_return_value, state_dispatch_index, object);
				break;
			case dispatch_load_next_variant_ADDRESS:
				*p_return_value = dispatch_load_next_variant(*p_return_value, state_dispatch_index, object);
				break;
			case dispatch_load_variant_two_ADDRESS:
				*p_return_value = dispatch_load_variant_two(*p_return_value, state_dispatch_index, object);
				break;
			case dispatch_type_33_state_ADDRESS:
				*p_return_value = dispatch_type_33_state(*p_return_value, state_dispatch_index, object);
				break;
			case dispatch_scroll_enemy_states_ADDRESS:
				dispatch_scroll_enemy_states(state_dispatch_index, object, p_count, p_return_value, p_speed_y, &wave_step_timer, p_spawn_table_ptr);
				break;
			case dispatch_hit_enemy_states_ADDRESS:
				dispatch_hit_enemy_states(state_dispatch_index, object, p_count, p_return_value, p_speed_y, &wave_step_timer, p_spawn_table_ptr);
				break;
			case dispatch_stumble_enemy_states_ADDRESS:
				dispatch_stumble_enemy_states(state_dispatch_index, object, p_count, p_return_value, p_speed_y, &wave_step_timer, p_spawn_table_ptr);
				break;
			case dispatch_rider_state_table_ADDRESS:
				dispatch_rider_state_table(state_dispatch_index, object, p_count, p_return_value, p_speed_y, &wave_step_timer, p_spawn_table_ptr);
				break;
			case dispatch_enemy_group_action_ADDRESS:
				dispatch_enemy_group_action(*p_count, state_dispatch_index, object, p_return_value, p_speed_y, &wave_step_timer, p_spawn_table_ptr);
				break;
			case dispatch_explosion_state_ADDRESS:
				*p_return_value = dispatch_explosion_state(*p_return_value, state_dispatch_index, object);
				break;
			case dispatch_blood_effect_state_ADDRESS:
				dispatch_blood_effect_state(*p_count, state_dispatch_index, object, p_return_value, p_speed_y, &wave_step_timer, p_spawn_table_ptr);
				break;
			case dispatch_dust_effect_state_ADDRESS:
				dispatch_dust_effect_state(*p_count, state_dispatch_index, object, p_return_value, p_speed_y, &wave_step_timer, p_spawn_table_ptr);
				break;
			case dispatch_debris_effect_state_ADDRESS:
				dispatch_debris_effect_state(state_dispatch_index, object, p_count, p_return_value, p_speed_y, &wave_step_timer, p_spawn_table_ptr);
				break;
			case dispatch_type_minus_62_state_ADDRESS:
				*p_return_value = dispatch_type_minus_62_state(*p_return_value, state_dispatch_index, object);
				break;
			case dispatch_type_minus_46_state_ADDRESS:
				*p_return_value = dispatch_type_minus_46_state(*p_return_value, state_dispatch_index, object);
				break;
			case dispatch_type_minus_67_state_ADDRESS:
				*p_return_value = dispatch_type_minus_67_state(*p_return_value, state_dispatch_index, object);
				break;
			case dispatch_type_minus_73_state_ADDRESS:
				*p_return_value = dispatch_type_minus_73_state(*p_return_value, state_dispatch_index, object);
				break;
			case dispatch_type_80_state_ADDRESS:
				dispatch_type_80_state(state_dispatch_index, object, p_level_data_ptr, p_level_flags, p_count, p_return_value, p_speed_y, &wave_step_timer, p_spawn_table_ptr);
				break;
			case run_type_80_state_handler_ADDRESS:
				run_type_80_state_handler(state_dispatch_index, object, p_level_data_ptr, p_level_flags, p_count, p_return_value, p_speed_y, &wave_step_timer, p_spawn_table_ptr);
				break;
			case run_type_80_flagged_state_handler_ADDRESS:
				run_type_80_flagged_state_handler(state_dispatch_index, object, p_level_data_ptr, p_level_flags, p_count, p_return_value, p_speed_y, &wave_step_timer, p_spawn_table_ptr);
				break;
			case dispatch_wave_state_handler_ADDRESS:
				dispatch_wave_state_handler(state_dispatch_index, object, p_level_data_ptr, p_level_flags, p_count, p_return_value, p_speed_y, &wave_step_timer, p_spawn_table_ptr);
				break;
			case dispatch_type_82_handler_ADDRESS:
				dispatch_type_82_handler(state_dispatch_index, object, p_level_data_ptr, p_level_flags, p_count, p_return_value, p_speed_y, &wave_step_timer, p_spawn_table_ptr);
				break;
			case dispatch_enemy_44_handler_ADDRESS:
				dispatch_enemy_44_handler(state_dispatch_index, object, p_level_data_ptr, p_level_flags, p_count, p_return_value, p_speed_y, &wave_step_timer, p_spawn_table_ptr);
				break;
			case dispatch_flagged_enemy_handler_ADDRESS:
				dispatch_flagged_enemy_handler(state_dispatch_index, object, p_level_data_ptr, p_level_flags, p_count, p_return_value, p_speed_y, &wave_step_timer, p_spawn_table_ptr);
				break;
			case spawn_or_update_type_46_ADDRESS:
				*p_return_value = spawn_or_update_type_46(*p_return_value, state_dispatch_index, object);
				break;
			case spawn_or_update_type_47_ADDRESS:
				*p_return_value = spawn_or_update_type_47(*p_return_value, state_dispatch_index, object);
				break;
			case spawn_or_update_type_48_ADDRESS:
				*p_return_value = spawn_or_update_type_48(*p_return_value, state_dispatch_index, object);
				break;
			case spawn_or_update_type_minus_89_ADDRESS:
				*p_return_value = spawn_or_update_type_minus_89(*p_return_value, state_dispatch_index, object);
				break;
			case spawn_or_update_type_minus_90_ADDRESS:
				*p_return_value = spawn_or_update_type_minus_90(*p_return_value, state_dispatch_index, object);
				break;
			case scenery_step_handler_ADDRESS:
				scenery_step_handler(state_dispatch_index, object, p_level_data_ptr, p_level_flags, p_count, p_return_value, p_speed_y, &wave_step_timer, p_spawn_table_ptr);
				break;
			case stage_step_handler_ADDRESS:
				stage_step_handler(state_dispatch_index, object, p_level_data_ptr, p_level_flags, p_count, p_return_value, p_speed_y, &wave_step_timer, p_spawn_table_ptr);
				break;
			case part_scenery_step_handler_ADDRESS:
				*p_return_value = part_scenery_step_handler(*p_return_value, state_dispatch_index, object);
				break;
			case type_minus_97_step_handler_ADDRESS:
				*p_return_value = type_minus_97_step_handler(*p_return_value, state_dispatch_index, object);
				break;
			case scenery_state_handler_one_ADDRESS:
				*p_return_value = scenery_state_handler_one(*p_return_value, state_dispatch_index, object);
				break;
			case handle_scenery_spawn_state_ADDRESS:
				*p_return_value = handle_scenery_spawn_state(*p_return_value, state_dispatch_index, object);
				break;
			case scenery_state_handler_three_ADDRESS:
				*p_return_value = scenery_state_handler_three(*p_return_value, state_dispatch_index, object);
				break;
			case dispatch_scenery_state_ADDRESS:
				*p_return_value = dispatch_scenery_state(*p_return_value, state_dispatch_index, object);
				break;
			case run_scenery_b28_state_handler_ADDRESS:
				run_scenery_b28_state_handler(*p_count, state_dispatch_index, object, p_return_value, p_speed_y, &wave_step_timer, p_spawn_table_ptr);
				break;
			case run_scenery_94_state_handler_ADDRESS:
				run_scenery_94_state_handler(*p_count, state_dispatch_index, object, p_return_value, p_speed_y, &wave_step_timer, p_spawn_table_ptr);
				break;
			case run_type_minus_94_state_handler_ADDRESS:
				run_type_minus_94_state_handler(*p_count, state_dispatch_index, object, p_return_value, p_speed_y, &wave_step_timer, p_spawn_table_ptr);
				break;
			case dispatch_scenery_type_1_state_ADDRESS:
				dispatch_scenery_type_1_state(*p_count, state_dispatch_index, object, p_return_value, p_speed_y, &wave_step_timer, p_spawn_table_ptr);
				break;
			case dispatch_scenery_type_2_state_ADDRESS:
				dispatch_scenery_type_2_state(*p_count, state_dispatch_index, object, p_return_value, p_speed_y, &wave_step_timer, p_spawn_table_ptr);
				break;
			case run_scenery_type_3_states_ADDRESS:
				run_scenery_type_3_states(*p_count, state_dispatch_index, object, p_return_value, p_speed_y, &wave_step_timer, p_spawn_table_ptr);
				break;
			case run_scenery_type_4_states_ADDRESS:
				run_scenery_type_4_states(*p_count, state_dispatch_index, object, p_return_value, p_speed_y, &wave_step_timer, p_spawn_table_ptr);
				break;
			case run_scenery_type_5_states_ADDRESS:
				run_scenery_type_5_states(*p_count, state_dispatch_index, object, p_return_value, p_speed_y, &wave_step_timer, p_spawn_table_ptr);
				break;
			case run_scenery_type_6_states_ADDRESS:
				run_scenery_type_6_states(*p_count, state_dispatch_index, object, p_return_value, p_speed_y, &wave_step_timer, p_spawn_table_ptr);
				break;
			case run_generic_object_states_ADDRESS:
				run_generic_object_states(*p_count, state_dispatch_index, object, p_return_value, p_speed_y, &wave_step_timer, p_spawn_table_ptr);
				break;
			case dispatch_scenery_state_table_ADDRESS:
				dispatch_scenery_state_table(*p_count, state_dispatch_index, object, p_return_value, p_speed_y, &wave_step_timer, p_spawn_table_ptr);
				break;
			case run_rider_scenery_states_ADDRESS:
				run_rider_scenery_states(*p_count, state_dispatch_index, object, p_return_value, p_speed_y, &wave_step_timer, p_spawn_table_ptr);
				break;
			case dispatch_scenery_state_handler_ADDRESS:
				dispatch_scenery_state_handler(*p_count, state_dispatch_index, object, p_return_value, p_speed_y, &wave_step_timer, p_spawn_table_ptr);
				break;
			case dispatch_scenery_left_step_ADDRESS:
				dispatch_scenery_left_step(state_dispatch_index, object, p_count, p_return_value, p_speed_y, &wave_step_timer, p_spawn_table_ptr);
				break;
			case dispatch_scenery_up_step_ADDRESS:
				dispatch_scenery_up_step(state_dispatch_index, object, p_count, p_return_value, p_speed_y, &wave_step_timer, p_spawn_table_ptr);
				break;
			case dispatch_entity_event_ADDRESS:
				*p_return_value = dispatch_entity_event(*p_return_value, state_dispatch_index, object);
				break;
			case dispatch_spawn_type_four_ADDRESS:
				*p_return_value = dispatch_spawn_type_four(*p_return_value, state_dispatch_index, object);
				break;
			case dispatch_spawn_type_one_ADDRESS:
				*p_return_value = dispatch_spawn_type_one(*p_return_value, state_dispatch_index, object);
				break;
			case dispatch_spawn_type_two_ADDRESS:
				*p_return_value = dispatch_spawn_type_two(*p_return_value, state_dispatch_index, object);
				break;
			case dispatch_train_car_state_ADDRESS:
				dispatch_train_car_state(state_dispatch_index, object, p_level_flags, p_count, p_return_value, p_speed_y, &wave_step_timer, p_spawn_table_ptr);
				break;
			case dispatch_wave_entity_action_ADDRESS:
				*p_return_value = dispatch_wave_entity_action(*p_return_value, state_dispatch_index, object);
				break;
			case run_state_handler_ADDRESS:
				run_state_handler(*p_count, state_dispatch_index, object, p_return_value, p_speed_y, &wave_step_timer, p_spawn_table_ptr);
				break;
			case dispatch_effect_step_ADDRESS:
				*p_return_value = dispatch_effect_step(*p_return_value, state_dispatch_index, object);
				break;
			case dispatch_type_72_handler_ADDRESS:
				dispatch_type_72_handler(state_dispatch_index, object, p_level_data_ptr, p_level_flags, p_count, p_return_value, p_speed_y, &wave_step_timer, p_spawn_table_ptr);
				break;
			case dispatch_boss_wave_handler_ADDRESS:
				dispatch_boss_wave_handler(state_dispatch_index, object, p_count, p_return_value, p_speed_y, &wave_step_timer, p_spawn_table_ptr);
				break;
			case dispatch_boss_type_handler_ADDRESS:
				*p_return_value = dispatch_boss_type_handler(*p_return_value, state_dispatch_index, object);
				break;
			case dispatch_object_spawn_command_ADDRESS:
				*p_return_value = dispatch_object_spawn_command(*p_return_value, state_dispatch_index, object);
				break;
			case dispatch_train_stage_handler_ADDRESS:
				dispatch_train_stage_handler(state_dispatch_index, object, p_count, p_return_value, p_speed_y, &wave_step_timer, p_spawn_table_ptr);
				break;
			case run_train_part_state_ADDRESS:
				run_train_part_state(state_dispatch_index, object, p_return_value, p_speed_y, &wave_step_timer);
				break;
			case run_train_car_state_ADDRESS:
				run_train_car_state(state_dispatch_index, object, p_return_value, p_speed_y, &wave_step_timer);
				break;
			case spawn_train_dispatch_object_ADDRESS:
				*p_return_value = spawn_train_dispatch_object(*p_return_value, state_dispatch_index, object);
				break;
			case spawn_explosion_dispatch_object_ADDRESS:
				*p_return_value = spawn_explosion_dispatch_object(*p_return_value, state_dispatch_index, object);
				break;
			case spawn_dust_dispatch_object_ADDRESS:
				*p_return_value = spawn_dust_dispatch_object(*p_return_value, state_dispatch_index, object);
				break;
			case spawn_smoke_dispatch_object_ADDRESS:
				*p_return_value = spawn_smoke_dispatch_object(*p_return_value, state_dispatch_index, object);
				break;
			case spawn_spark_dispatch_object_ADDRESS:
				*p_return_value = spawn_spark_dispatch_object(*p_return_value, state_dispatch_index, object);
				break;
			case boss_part_spawn_or_init_ADDRESS:
				*p_return_value = boss_part_spawn_or_init(*p_return_value, state_dispatch_index, object);
				break;
			case boss_part_smoke_or_init_ADDRESS:
				*p_return_value = boss_part_smoke_or_init(*p_return_value, state_dispatch_index, object);
				break;
			case boss_part_origin_or_init_ADDRESS:
				*p_return_value = boss_part_origin_or_init(*p_return_value, state_dispatch_index, object);
				break;
			case run_boss_part_up_state_ADDRESS:
				run_boss_part_up_state(state_dispatch_index, object, p_return_value, p_speed_y, &wave_step_timer);
				break;
			case run_boss_part_down_state_ADDRESS:
				run_boss_part_down_state(state_dispatch_index, object, p_return_value, p_speed_y, &wave_step_timer);
				break;
			case handle_boss_part_state_ADDRESS:
				*p_return_value = handle_boss_part_state(*p_return_value, state_dispatch_index, object);
				break;
			case dispatch_hawkeye_hank_state_ADDRESS:
				*p_return_value = dispatch_hawkeye_hank_state(*p_return_value, state_dispatch_index, object);
				break;
			case dispatch_type_minus_22_ADDRESS:
				*p_return_value = dispatch_type_minus_22(*p_return_value, state_dispatch_index, object);
				break;
			case run_brother_left_state_ADDRESS:
				*p_return_value = run_brother_left_state(*p_return_value, state_dispatch_index, object);
				break;
			case run_brother_right_state_ADDRESS:
				*p_return_value = run_brother_right_state(*p_return_value, state_dispatch_index, object);
				break;
			case handle_boss_phase_ADDRESS:
				*p_return_value = handle_boss_phase(*p_return_value, state_dispatch_index, object);
				break;
			case dispatch_brother_state_handler_ADDRESS:
				dispatch_brother_state_handler(*p_count, state_dispatch_index, object, p_return_value, p_speed_y, &wave_step_timer, p_spawn_table_ptr);
				break;
			case dispatch_scenery_state_b_ADDRESS:
				dispatch_scenery_state_b(*p_count, state_dispatch_index, object, p_return_value, p_speed_y, &wave_step_timer, p_spawn_table_ptr);
				break;
			case dispatch_part_state_ADDRESS:
				*p_return_value = dispatch_part_state(*p_return_value, state_dispatch_index, object);
				break;
			case dispatch_variant_a_state_ADDRESS:
				*p_return_value = dispatch_variant_a_state(*p_return_value, state_dispatch_index, object);
				break;
			case dispatch_variant_b_state_ADDRESS:
				*p_return_value = dispatch_variant_b_state(*p_return_value, state_dispatch_index, object);
				break;
			case dispatch_player_slide_state_ADDRESS:
				dispatch_player_slide_state(*p_spawn_flags, *p_count, state_dispatch_index, object, p_return_value, p_speed_y, &wave_step_timer, p_spawn_table_ptr);
				break;
			case dispatch_rider_jump_table_ADDRESS:
				dispatch_rider_jump_table(*p_spawn_flags, *p_count, state_dispatch_index, object, p_return_value, p_speed_y, &wave_step_timer, p_spawn_table_ptr);
				break;
			case dispatch_step_handler_ADDRESS:
				*p_return_value = dispatch_step_handler(*p_return_value, state_dispatch_index, object);
				break;
			case dispatch_richard_rose_state_ADDRESS:
				*p_return_value = dispatch_richard_rose_state(*p_return_value, state_dispatch_index, object);
				break;
			case dispatch_type_minus_77_state_ADDRESS:
				*p_return_value = dispatch_type_minus_77_state(*p_return_value, state_dispatch_index, object);
				break;
			case dispatch_platform_snap_state_ADDRESS:
				dispatch_platform_snap_state(*p_count, state_dispatch_index, object, p_return_value, p_speed_y, &wave_step_timer, p_spawn_table_ptr);
				break;
			case dispatch_state_handler_ADDRESS:
				*p_return_value = dispatch_state_handler(*p_return_value, state_dispatch_index, object);
				break;
			case dispatch_type_35_state_a_ADDRESS:
				*p_return_value = dispatch_type_35_state_a(*p_return_value, state_dispatch_index, object);
				break;
			case dispatch_type_35_state_b_ADDRESS:
				*p_return_value = dispatch_type_35_state_b(*p_return_value, state_dispatch_index, object);
				break;
			case dispatch_type_35_state_c_ADDRESS:
				*p_return_value = dispatch_type_35_state_c(*p_return_value, state_dispatch_index, object);
				break;
			case dispatch_type_9_handler_ADDRESS:
				*p_return_value = dispatch_type_9_handler(*p_return_value, state_dispatch_index, object);
				break;
			case dispatch_boss_action_ADDRESS:
				*p_return_value = dispatch_boss_action(*p_return_value, state_dispatch_index, object);
				break;
			case dispatch_type_31_handler_ADDRESS:
				*p_return_value = dispatch_type_31_handler(*p_return_value, state_dispatch_index, object);
				break;
			case init_spawned_object_ADDRESS:
				*p_return_value = init_spawned_object(*p_return_value, state_dispatch_index, object);
				break;
			case spawn_or_update_object_ADDRESS:
				spawn_or_update_object(state_dispatch_index, object, p_return_value, &wave_step_timer);
				break;
			case spawn_or_update_type_38_ADDRESS:
				spawn_or_update_type_38(state_dispatch_index, object, p_return_value, &wave_step_timer);
				break;
			case setup_or_update_type_38_ADDRESS:
				setup_or_update_type_38(state_dispatch_index, object, p_return_value, &wave_step_timer);
				break;
			case dispatch_type_43_action_ADDRESS:
				dispatch_type_43_action(state_dispatch_index, object, p_count, p_return_value, p_speed_y, &wave_step_timer);
				break;
			case dispatch_type_4_handler_ADDRESS:
				dispatch_type_4_handler(state_dispatch_index, object, p_return_value, &wave_step_timer);
				break;
			case dispatch_type_17_handler_ADDRESS:
				dispatch_type_17_handler(state_dispatch_index, object, p_return_value, &wave_step_timer);
				break;
			case dispatch_type_18_handler_ADDRESS:
				*p_return_value = dispatch_type_18_handler(*p_return_value, state_dispatch_index, object);
				break;
			case dispatch_type_19_handler_ADDRESS:
				*p_return_value = dispatch_type_19_handler(*p_return_value, state_dispatch_index, object);
				break;
			case dispatch_type_20_handler_ADDRESS:
				*p_return_value = dispatch_type_20_handler(*p_return_value, state_dispatch_index, object);
				break;
			case dispatch_type_21_variant_a_ADDRESS:
				dispatch_type_21_variant_a(state_dispatch_index, object, p_return_value, &wave_step_timer);
				break;
			case dispatch_type_21_variant_b_ADDRESS:
				dispatch_type_21_variant_b(state_dispatch_index, object, p_return_value, &wave_step_timer);
				break;
			case update_type_22_object_ADDRESS:
				*p_return_value = update_type_22_object(*p_return_value, state_dispatch_index, object);
				break;
			case update_type_23_object_ADDRESS:
				*p_return_value = update_type_23_object(*p_return_value, state_dispatch_index, object);
				break;
			case update_type_24_object_ADDRESS:
				*p_return_value = update_type_24_object(*p_return_value, state_dispatch_index, object);
				break;
			case process_enemy_wave_step_ADDRESS:
				process_enemy_wave_step(state_dispatch_index, object, p_count, p_return_value, p_speed_y, &wave_step_timer, p_spawn_table_ptr);
				break;
			case update_type_26_object_ADDRESS:
				*p_return_value = update_type_26_object(*p_return_value, state_dispatch_index, object);
				break;
			case dispatch_type_30_state_ADDRESS:
				dispatch_type_30_state(*p_spawn_flags, state_dispatch_index, p_level_data_ptr, p_level_flags, p_count, p_return_value, p_speed_y, &wave_step_timer, &object, p_spawn_table_ptr);
				break;
			case process_type_39_step_ADDRESS:
				process_type_39_step(state_dispatch_index, object, p_count, p_return_value, p_speed_y, &wave_step_timer, p_spawn_table_ptr);
				break;
			case dispatch_type_40_script_step_ADDRESS:
				dispatch_type_40_script_step(*p_count, state_dispatch_index, object, p_return_value, p_speed_y, &wave_step_timer, p_spawn_table_ptr);
				break;
			case init_or_update_type_41_ADDRESS:
				*p_return_value = init_or_update_type_41(*p_return_value, state_dispatch_index, object);
				break;
			case dispatch_type_41_command_ADDRESS:
				*p_return_value = dispatch_type_41_command(*p_return_value, state_dispatch_index, object);
				break;
			case init_or_update_type_50_ADDRESS:
				*p_return_value = init_or_update_type_50(*p_return_value, state_dispatch_index, object);
				break;
			case handle_type_51_state_ADDRESS:
				*p_return_value = handle_type_51_state(*p_return_value, state_dispatch_index, object);
				break;
			case handle_type_51_alt_state_ADDRESS:
				*p_return_value = handle_type_51_alt_state(*p_return_value, state_dispatch_index, object);
				break;
			case run_group_spawn_or_idle_ADDRESS:
				*p_return_value = run_group_spawn_or_idle(*p_return_value, state_dispatch_index, object);
				break;
			case dispatch_type_41_script_step_ADDRESS:
				dispatch_type_41_script_step(state_dispatch_index, object, p_count, p_return_value, p_speed_y, &wave_step_timer, p_spawn_table_ptr);
				break;
			case update_simple_part_group_ADDRESS:
				*p_return_value = update_simple_part_group(*p_return_value, state_dispatch_index, object);
				break;
			case run_group_script_step_ADDRESS:
				*p_return_value = run_group_script_step(*p_return_value, state_dispatch_index, object);
				break;
			case update_animated_part_group_ADDRESS:
				*p_return_value = update_animated_part_group(*p_return_value, state_dispatch_index, object);
				break;
			case process_group_object_step_ADDRESS:
				process_group_object_step(state_dispatch_index, object, p_count, p_return_value, p_speed_y, &wave_step_timer, p_spawn_table_ptr);
				break;
			case dispatch_state_handler_a_ADDRESS:
				dispatch_state_handler_a(state_dispatch_index, object, p_level_flags, p_count, p_return_value, p_speed_y, &wave_step_timer, p_spawn_table_ptr);
				break;
			case update_four_segment_object_ADDRESS:
				*p_return_value = update_four_segment_object(*p_return_value, state_dispatch_index, object);
				break;
			case update_seven_segment_group_ADDRESS:
				update_seven_segment_group(state_dispatch_index, object, p_return_value, p_speed_y, &wave_step_timer);
				break;
			}
			update_wave_spawner_objects(object, &next_state_index, p_count, p_return_value, p_speed_y, &wave_step_timer, p_spawn_table_ptr);
			dispatch_object_step(&next_state_index, p_level_data_ptr, p_level_flags, p_count, p_return_value, p_speed_y, &wave_step_timer, &object, p_spawn_table_ptr);
			apply_object_frame(&next_state_index, p_level_data_ptr, p_level_flags, p_count, p_return_value, p_speed_y, &wave_step_timer, &object, &ignored, &ignored_2, p_spawn_table_ptr, &ignored_3);
			*p_group_speed_offset = update_entity_scroll_position(object);
			if ((OBJECT(object)->flags & 2u) == 0u)
				check_entity_group_bounds(object);
			update_group_members(p_spawn_flags, &wave_step_timer, p_group_speed_offset, &object);
		}
	} while (object < SPRITE_RAM + 0x1C80u);
}

/* Steps the 16 spawn slots in use: a slot just filled first loads its wave descriptor, then each frame
   it follows the layers' scroll and counts its delay down, and when due runs its next script command,
   either a special command (boss_active on or off, halt the timed spawns, start or stop the screen
   shake) or a block of objects placed by allocate_level_objects, until its repeat count runs out and the
   slot is freed. */
void CONSOLE_ORIGINAL(process_wave_spawn_slots)(uint32_t *p_count, uint32_t *p_object_index, uint32_t *p_spawn_flags, uint32_t *p_object_type, uint32_t *p_wave_flags, uint32_t *p_scroll_offset, uint32_t *p_position_offset, uint32_t *p_data_pointer)
{
	uint32_t object_type = *p_object_type;
	bool new_wave_loaded = false, slot_needs_reprocess = false, timer_expired = false;
	uint8_t slot_flags = 0;
	uint16_t count = 0;
	uint32_t enemy_group_index = 0, slot_pointer = 0;
	uint8_t spawn_countdown = 0, command_byte = 0, remaining_spawns = 0;
	uint16_t wait_group_index = 0, combined_position = 0, group_index = 0, slot_index = 0;

	slot_pointer = 0x105A10u;
	count = 0xFu;
	do
	{
		slot_flags = WAVE_SLOT(slot_pointer)->flags;
		*p_spawn_flags = (*p_spawn_flags & ~0xFFu) | WAVE_SLOT(slot_pointer)->spawn_flags;
		second_probe_x_0_15 = (second_probe_x_0_15 & ~0xFFu) | (*p_spawn_flags & 0xFFu);
		if ((slot_flags & 1u) != 0u)
		{
			do
			{
				if (new_wave_loaded || (slot_flags & 2u) == 0u)
				{
					if (new_wave_loaded || (*p_spawn_flags & 8u) == 0u || boss_death_cleanup == 0u)
					{
						if (!new_wave_loaded)
						{
							*p_scroll_offset = (*p_scroll_offset & ~0xFFFFu) | layer_a_moved_y;
							fetch_x_offset_0_7 = *p_scroll_offset;
							if ((slot_flags & 0x20u) != 0u)
							{
								*p_scroll_offset = (*p_scroll_offset & ~0xFFFFu) | layer_b_moved_y;
								fetch_x_offset_0_7 = *p_scroll_offset;
							}
							if ((slot_flags & 0x80u) == 0u)
								WAVE_SLOT(slot_pointer)->y += *p_scroll_offset;
							*p_position_offset = LINKED(*p_position_offset, (uint16_t)layer_a_moved_x);
							if ((slot_flags & 0x20u) != 0u)
								*p_position_offset = LINKED(*p_position_offset, layer_b_moved_x);
							if ((slot_flags & 0x40u) == 0u)
							{
								*p_position_offset = LINKED(*p_position_offset, (uint16_t)(0u - *p_position_offset));
								WAVE_SLOT(slot_pointer)->x += *p_position_offset;
							}
						}
						do
						{
							if (slot_needs_reprocess || new_wave_loaded || (slot_flags & 4u) != 0u)
							{
								if (slot_needs_reprocess || new_wave_loaded || (*p_spawn_flags & 0x20u) == 0u || boss_active == 0u)
								{
									do
									{
										if (slot_needs_reprocess || new_wave_loaded || (*p_spawn_flags & 0x10u) == 0u)
										{
											if (slot_needs_reprocess || !new_wave_loaded)
											{
												slot_needs_reprocess = false;
												spawn_countdown = WAVE_SLOT(slot_pointer)->countdown;
												WAVE_SLOT(slot_pointer)->countdown = spawn_countdown - 1u;
											}
											if (new_wave_loaded || spawn_countdown == 1u)
											{
												do
												{
													if (timer_expired || !new_wave_loaded)
													{
														if (!timer_expired)
															*p_data_pointer = WAVE_SLOT(slot_pointer)->data_pointer;
														timer_expired = false;
														slot_flags = LEVEL_SCRIPT_BYTE(*p_data_pointer);
														(*p_data_pointer)++;
														command_byte = LEVEL_SCRIPT_BYTE(*p_data_pointer);
														probe_y_0_15 = (probe_y_0_15 & ~0xFFu) | command_byte;
														(*p_data_pointer)++;
														if (command_byte == 0u)
														{
															*p_position_offset = IN_PAGE(*p_position_offset, LEVEL_SCRIPT_BYTE(*p_data_pointer));
															*p_position_offset = LINKED(*p_position_offset, (uint16_t)(int8_t)*p_position_offset);
															*p_position_offset = LINKED(*p_position_offset, (uint16_t)(*p_position_offset << 2));
															(*p_data_pointer)++;
															switch ((uint16_t)*p_position_offset)
															{
															case 0:
																spawn_command_set_camera_stop();
																break;
															case 4:
																spawn_command_clear_camera_stop();
																break;
															case 8:
																spawn_command_set_boss_active();
																break;
															case 12:
																spawn_command_clear_boss_active();
																break;
															case 16:
																spawn_command_halt_timed_spawns();
																break;
															case 20:
																spawn_command_start_screen_shake();
																break;
															case 24:
																spawn_command_stop_screen_shake();
																break;
															}
														}
														else
														{
															*p_spawn_flags = (*p_spawn_flags & ~0xFFu) | LEVEL_SCRIPT_BYTE(*p_data_pointer);
															(*p_data_pointer)++;
															*p_spawn_flags = (*p_spawn_flags & ~0xFFFFu) | (uint16_t)(*p_spawn_flags << 8) | LEVEL_SCRIPT_BYTE(*p_data_pointer);
															second_probe_x_0_15 = (uint16_t)((int16_t)*p_spawn_flags >> 6);
															object_block_flags = WAVE_SLOT(slot_pointer)->spawn_flags;
															object_block_x = WAVE_SLOT(slot_pointer)->x_fixed;
															object_block_y = WAVE_SLOT(slot_pointer)->y_fixed;
															allocate_level_objects(slot_flags, p_object_index, p_spawn_flags, &object_type, p_wave_flags, p_scroll_offset, p_position_offset, p_data_pointer);
														}
														remaining_spawns = WAVE_SLOT(slot_pointer)->spawns_left;
														WAVE_SLOT(slot_pointer)->spawns_left = remaining_spawns - 1u;
													}
													if (!new_wave_loaded && remaining_spawns == 1u)
													{
														WAVE_SLOT(slot_pointer)->flags = 0u;
														WAVE_SLOT(slot_pointer)->spawn_flags = 0u;
													}
													else
													{
														if (!new_wave_loaded)
														{
															WAVE_SLOT(slot_pointer)->countdown = LEVEL_SCRIPT_BYTE(*p_data_pointer);
															(*p_data_pointer)++;
															WAVE_SLOT(slot_pointer)->data_pointer = *p_data_pointer;
														}
														new_wave_loaded = false;
														timer_expired = WAVE_SLOT(slot_pointer)->countdown == 0u;
													}
												} while (timer_expired);
											}
										}
										else
										{
											*p_data_pointer = WAVE_SLOT(slot_pointer)->data_pointer;
											*p_position_offset = IN_PAGE(*p_position_offset, LEVEL_SCRIPT_BYTE(*p_data_pointer));
											*p_position_offset = (*p_position_offset & ~0xFFu) | ((uint8_t)*p_position_offset >> 4);
											wait_group_index = *p_position_offset & 7u;
											*p_position_offset = LINKED(*p_position_offset, wait_group_index);
											slot_needs_reprocess = wait_group_index == 0u || enemy_group_counts((uint16_t)*p_position_offset) == 0u;
										}
									} while (slot_needs_reprocess);
								}
							}
							else
							{
								combined_position = *p_position_offset | *p_scroll_offset;
								*p_position_offset = LINKED(*p_position_offset, combined_position);
								slot_needs_reprocess = combined_position != 0u;
							}
						} while (slot_needs_reprocess);
					}
					else
					{
						WAVE_SLOT(slot_pointer)->flags = 0u;
						WAVE_SLOT(slot_pointer)->spawn_flags = 0u;
					}
				}
				else
				{
					*p_position_offset = WAVE_SLOT(slot_pointer)->wave_number;
					*p_position_offset = (uint16_t)(*p_position_offset << 2);
					*p_data_pointer = TABLE32(wave_scripts, (uint32_t)(int16_t)*p_position_offset);
					*p_wave_flags = (*p_wave_flags & ~0xFFu) | LEVEL_SCRIPT_BYTE(*p_data_pointer);
					ground_distance_0_7 = *p_wave_flags;
					(*p_data_pointer)++;
					object_type = (object_type & ~0xFFu) | LEVEL_SCRIPT_BYTE(*p_data_pointer);
					(*p_data_pointer)++;
					if ((WAVE_SLOT(slot_pointer)->blocked == 0u || (*p_wave_flags & 0x10u) != 0u) && ((object_type & 8u) == 0u || boss_death_cleanup == 0u))
					{
						*p_position_offset = IN_PAGE(*p_position_offset, (uint8_t)object_type);
						group_index = *p_position_offset & 7u;
						*p_position_offset = group_index;
						if (group_index == 0u || enemy_group_counts(*p_position_offset) == 0u)
						{
							if ((*p_wave_flags & 8u) != 0u)
							{
								slot_flags |= 8u;
								WAVE_SLOT(slot_pointer)->x -= 0x160u;
							}
							if ((*p_wave_flags & 0x80u) != 0u)
								slot_flags |= 0x80u;
							if ((*p_wave_flags & 0x40u) != 0u)
								slot_flags |= 0x40u;
							if ((*p_wave_flags & 0x20u) != 0u)
								slot_flags |= 0x20u;
							if ((*p_wave_flags & 4u) != 0u)
								slot_flags |= 4u;
							enemy_group_index = (uint8_t)object_type;
							enemy_group_index = enemy_group_index & 7u;
							*p_spawn_flags = *p_spawn_flags | enemy_group_index;
							second_probe_x_0_15 = (second_probe_x_0_15 & ~0xFFu) | (*p_spawn_flags & 0xFFu);
							if ((object_type & 0x20u) != 0u)
							{
								*p_spawn_flags |= 0x20u;
								second_probe_x_0_15 = (second_probe_x_0_15 & ~0xFFu) | (*p_spawn_flags & 0xFFu);
							}
							if ((object_type & 0x10u) != 0u)
							{
								*p_spawn_flags |= 0x10u;
								second_probe_x_0_15 = (second_probe_x_0_15 & ~0xFFu) | (*p_spawn_flags & 0xFFu);
							}
							if ((object_type & 8u) != 0u)
							{
								*p_spawn_flags |= 8u;
								second_probe_x_0_15 = (second_probe_x_0_15 & ~0xFFu) | (*p_spawn_flags & 0xFFu);
							}
							slot_flags &= ~2u;
							WAVE_SLOT(slot_pointer)->flags = slot_flags;
							WAVE_SLOT(slot_pointer)->spawn_flags = *p_spawn_flags;
							*p_position_offset = LEVEL_SCRIPT_BYTE_16(*p_data_pointer);
							WAVE_SLOT(slot_pointer)->spawns_left = *p_position_offset;
							*p_data_pointer += 2u;
							WAVE_SLOT(slot_pointer)->countdown = LEVEL_SCRIPT_BYTE(*p_data_pointer);
							(*p_data_pointer)++;
							WAVE_SLOT(slot_pointer)->data_pointer = *p_data_pointer;
							new_wave_loaded = true;
						}
						if (!new_wave_loaded)
						{
							WAVE_SLOT(slot_pointer)->flags = 0u;
							WAVE_SLOT(slot_pointer)->spawn_flags = 0u;
						}
					}
					else
					{
						WAVE_SLOT(slot_pointer)->flags = 0u;
						WAVE_SLOT(slot_pointer)->spawn_flags = 0u;
					}
				}
			} while (new_wave_loaded);
		}
		slot_index = count - 1u;
		count = slot_index;
		slot_pointer += 0x20u;
	} while (slot_index != 0xFFFFu);
	probe_x_8_15 = count;
	probe_tile_kind_0_15 = slot_flags;
	*p_count = (*p_count & 0xFFFF0000u) | count;
	*p_object_type = (*p_object_type & 0xFFFF0000u) | (object_type & 0xFFFFu);
}

/* Spawn script command: sets camera_stop_pending to 0x80, which the scroll code copies into
   camera_stopped at the end of the frame. */
void spawn_command_set_camera_stop(void)
{
	set_camera_stop_pending();
}

/* Spawn script command: clears camera_stop_pending. */
void spawn_command_clear_camera_stop(void)
{
	clear_camera_stop_pending();
}

/* Spawn script command: sets boss_active to 1, which stops the timed spawns and holds the slots flagged
   to wait while a boss is active. */
void spawn_command_set_boss_active(void)
{
	boss_active = 1u;
}

/* Spawn script command: clears boss_active. */
void spawn_command_clear_boss_active(void)
{
	boss_active = 0u;
}

/* Spawn script command: sets timed_spawns_halted to 1. */
void spawn_command_halt_timed_spawns(void)
{
	timed_spawns_halted = 1u;
}

/* Spawn script command: starts a screen shake that lasts until stopped and queues its sound command. */
void spawn_command_start_screen_shake(void)
{
	start_screen_shake_with_sound();
}

/* Spawn script command: stops the screen shake by clearing shake_timer and shake_phase. */
void spawn_command_stop_screen_shake(void)
{
	stop_screen_shake();
}

/* Places one object from a level object block: finds a run of free object slots, one per part, in the
   region chosen by level_flags, clears them and marks them in use, and gives one part the enemy group
   (counted in enemy_group_counts), its flags and its x and y from the level data plus the block's
   origin. Nothing is placed once boss_defeated is set, and when no run is free the region is only
   cleared for a few special object types. */
void CONSOLE_ORIGINAL(allocate_level_objects)(uint8_t level_flags, uint32_t *p_object_index, uint32_t *p_object_type, uint32_t *p_count, uint32_t *p_unused_value, uint32_t *p_unused_data, uint32_t *p_level_data, uint32_t *p_level_data_ptr)
{
	uint16_t count = (uint16_t)*p_count;
	uint8_t free_slots_needed = 0, slot_search_counter = 0;
	uint16_t group_flag_index = 0, ride_state = 0;
	uint32_t clear_value = 0, level_x_word = 0, object = 0, object_2 = 0, object_block = 0, object_x_offset = 0, part_count_address = 0, part_count_pointer = 0, zero_fill_value = 0;
	uint32_t stack = 0;
	uint8_t needed_before_step_down = 0, needed_before_step_up = 0;
	uint16_t parts_left_down = 0, parts_left_up = 0;
	uint32_t slot_clear_cursor = 0, slot_clear_cursor_3 = 0, slot_clear_cursor_4 = 0, slot_clear_cursor_5 = 0, slot_clear_cursor_6 = 0, slot_clear_cursor_7 = 0, slot_clear_cursor_8 = 0, slot_clear_cursor_9 = 0, slot_clear_cursor_10 = 0, slot_clear_cursor_11 = 0, slot_clear_cursor_12 = 0, slot_clear_cursor_13 = 0, slot_clear_cursor_14 = 0, slot_clear_cursor_15 = 0, slot_clear_cursor_16 = 0, slot_clear_cursor_17 = 0, slot_clear_cursor_18 = 0, slot_clear_cursor_19 = 0, slot_clear_cursor_20 = 0, slot_clear_cursor_21 = 0, slot_clear_cursor_22 = 0, slot_clear_cursor_23 = 0, slot_clear_cursor_24 = 0, slot_clear_cursor_25 = 0, slot_clear_cursor_26 = 0, slot_clear_cursor_27 = 0, slot_clear_cursor_28 = 0, slot_clear_cursor_29 = 0, slot_clear_cursor_30 = 0, slot_clear_cursor_31 = 0, slot_clear_cursor_32 = 0, slot_clear_cursor_33 = 0, slot_clear_cursor_37 = 0, slot_clear_cursor_38 = 0, slot_clear_cursor_39 = 0, slot_clear_cursor_40 = 0, slot_clear_cursor_41 = 0, slot_clear_cursor_42 = 0, slot_clear_cursor_43 = 0, slot_clear_cursor_44 = 0, slot_clear_cursor_45 = 0, slot_clear_cursor_46 = 0, slot_clear_cursor_47 = 0, slot_clear_cursor_48 = 0, slot_clear_cursor_49 = 0, slot_clear_cursor_50 = 0, slot_clear_cursor_51 = 0, slot_clear_cursor_52 = 0, slot_clear_cursor_53 = 0, slot_clear_cursor_54 = 0, slot_clear_cursor_55 = 0, slot_clear_cursor_56 = 0, slot_clear_cursor_57 = 0, slot_clear_cursor_58 = 0, slot_clear_cursor_59 = 0, slot_clear_cursor_60 = 0, slot_clear_cursor_61 = 0, slot_clear_cursor_62 = 0, slot_clear_cursor_63 = 0, slot_clear_cursor_64 = 0, slot_clear_cursor_65 = 0, slot_clear_cursor_66 = 0, slot_clear_cursor_67 = 0, slot_clear_cursor_68 = 0;

	if ((level_flags & 0x80u) != 0u)
	{
		*p_level_data = IN_PAGE(*p_level_data, level_flags);
		*p_level_data = LINKED(*p_level_data, *p_level_data & 0xFu);
		*p_level_data = LINKED(*p_level_data, (uint16_t)(*p_level_data << 3));
		object = object_slot_run_ends[(uint16_t)*p_level_data / 4u] - 0x80u;
		stack = object_slot_run_starts[(uint16_t)*p_level_data / 4u] - 0x80u;
		if (boss_defeated != 0u)
		{
			*p_level_data_ptr += 2u;
			return;
		}
		*p_object_index = (uint16_t)(int8_t)probe_y_0_15;
		part_count_pointer = object_part_counts_ADDRESS + (int16_t)*p_object_index;
		*p_object_index = (*p_object_index << 16) | (*p_object_index >> 16) | (uint16_t)second_probe_x_0_15;
		probe_y_0_15 = *p_object_index;
		*p_object_type = PART_COUNT(part_count_pointer);
		second_probe_x_0_15 = *p_object_type;
		for (;;)
		{
			slot_search_counter = *p_object_type;
			do
			{
				if ((OBJECT(object)->flags & 1u) == 0u)
				{
					needed_before_step_down = slot_search_counter;
					slot_search_counter = (uint8_t)(needed_before_step_down - 1u);
					if (needed_before_step_down == 1u)
					{
						count = *p_object_type;
						*p_unused_data = 0u;
						*p_unused_value = 0u;
						zero_fill_value = 0u;
						do
						{
							*p_level_data = zero_fill_value;
							slot_clear_cursor = object + 0x80u - 4u;
							OBJECT(slot_clear_cursor - 0x7Cu)->y_acceleration = zero_fill_value;
							OBJECT(slot_clear_cursor - 0x7Cu)->y_speed = zero_fill_value >> 16;
							slot_clear_cursor_3 = slot_clear_cursor - 4u;
							OBJECT(slot_clear_cursor_3 - 0x78u)->x_acceleration = *p_level_data;
							OBJECT(slot_clear_cursor_3 - 0x78u)->x_speed = *p_level_data >> 16;
							slot_clear_cursor_4 = slot_clear_cursor_3 - 4u;
							OBJECT(slot_clear_cursor_4 - 0x74u)->speed = *p_unused_data;
							OBJECT(slot_clear_cursor_4 - 0x74u)->action_time = *p_unused_data >> 16;
							slot_clear_cursor_5 = slot_clear_cursor_4 - 4u;
							OBJECT(slot_clear_cursor_5 - 0x70u)->wait = (uint8_t)(*p_unused_value >> 8u);
							OBJECT(slot_clear_cursor_5 - 0x70u)->step = (uint8_t)*p_unused_value;
							OBJECT(slot_clear_cursor_5 - 0x70u)->scroll_speed = *p_unused_value >> 16;
							slot_clear_cursor_6 = slot_clear_cursor_5 - 4u;
							OBJECT(slot_clear_cursor_6 - 0x6Cu)->attack = (uint8_t)(zero_fill_value >> 8u);
							OBJECT(slot_clear_cursor_6 - 0x6Cu)->hit = (uint8_t)zero_fill_value;
							OBJECT(slot_clear_cursor_6 - 0x6Cu)->frame_number = zero_fill_value >> 16;
							slot_clear_cursor_7 = slot_clear_cursor_6 - 4u;
							OBJECT(slot_clear_cursor_7 - 0x68u)->box_offset_y = *p_level_data;
							OBJECT(slot_clear_cursor_7 - 0x68u)->box_offset_x = *p_level_data >> 16;
							slot_clear_cursor_8 = slot_clear_cursor_7 - 4u;
							OBJECT(slot_clear_cursor_8 - 0x64u)->box_height = *p_unused_data;
							OBJECT(slot_clear_cursor_8 - 0x64u)->box_width = *p_unused_data >> 16;
							slot_clear_cursor_9 = slot_clear_cursor_8 - 4u;
							OBJECT(slot_clear_cursor_9 - 0x60u)->start_health = *p_unused_value;
							OBJECT(slot_clear_cursor_9 - 0x60u)->rest_y = *p_unused_value >> 16;
							slot_clear_cursor_10 = slot_clear_cursor_9 - 4u;
							OBJECT(slot_clear_cursor_10 - 0x5Cu)->base_offset_y = zero_fill_value;
							OBJECT(slot_clear_cursor_10 - 0x5Cu)->base_offset_x = zero_fill_value >> 16;
							slot_clear_cursor_11 = slot_clear_cursor_10 - 4u;
							OBJECT(slot_clear_cursor_11 - 0x58u)->sprite_offset_y = *p_level_data;
							OBJECT(slot_clear_cursor_11 - 0x58u)->sprite_offset_x = *p_level_data >> 16;
							slot_clear_cursor_12 = slot_clear_cursor_11 - 4u;
							OBJECT(slot_clear_cursor_12 - 0x54u)->y_fraction = *p_unused_data;
							OBJECT(slot_clear_cursor_12 - 0x54u)->y = *p_unused_data >> 16;
							slot_clear_cursor_13 = slot_clear_cursor_12 - 4u;
							OBJECT(slot_clear_cursor_13 - 0x50u)->x_fraction = *p_unused_value;
							OBJECT(slot_clear_cursor_13 - 0x50u)->x = *p_unused_value >> 16;
							slot_clear_cursor_14 = slot_clear_cursor_13 - 4u;
							OBJECT(slot_clear_cursor_14 - 0x4Cu)->animations = (OBJECT(slot_clear_cursor_14 - 0x4Cu)->animations & 0xFFFF0000u) | (zero_fill_value & 0xFFFFu);
							OBJECT(slot_clear_cursor_14 - 0x4Cu)->animations = (OBJECT(slot_clear_cursor_14 - 0x4Cu)->animations & 0xFFFFu) | ((zero_fill_value >> 16 & 0xFFFFu) << 16u);
							slot_clear_cursor_15 = slot_clear_cursor_14 - 4u;
							OBJECT(slot_clear_cursor_15 - 0x48u)->table = (OBJECT(slot_clear_cursor_15 - 0x48u)->table & 0xFFFF0000u) | (*p_level_data & 0xFFFFu);
							OBJECT(slot_clear_cursor_15 - 0x48u)->table = (OBJECT(slot_clear_cursor_15 - 0x48u)->table & 0xFFFFu) | ((*p_level_data >> 16 & 0xFFFFu) << 16u);
							slot_clear_cursor_16 = slot_clear_cursor_15 - 4u;
							OBJECT(slot_clear_cursor_16 - 0x44u)->source = (OBJECT(slot_clear_cursor_16 - 0x44u)->source & 0xFFFF0000u) | (*p_unused_data & 0xFFFFu);
							OBJECT(slot_clear_cursor_16 - 0x44u)->source = (OBJECT(slot_clear_cursor_16 - 0x44u)->source & 0xFFFFu) | ((*p_unused_data >> 16 & 0xFFFFu) << 16u);
							slot_clear_cursor_17 = slot_clear_cursor_16 - 4u;
							OBJECT(slot_clear_cursor_17 - 0x40u)->link = (OBJECT(slot_clear_cursor_17 - 0x40u)->link & 0xFFFF0000u) | (*p_unused_value & 0xFFFFu);
							OBJECT(slot_clear_cursor_17 - 0x40u)->link = (OBJECT(slot_clear_cursor_17 - 0x40u)->link & 0xFFFFu) | ((*p_unused_value >> 16 & 0xFFFFu) << 16u);
							slot_clear_cursor_18 = slot_clear_cursor_17 - 4u;
							OBJECT(slot_clear_cursor_18 - 0x3Cu)->box_y = zero_fill_value;
							OBJECT(slot_clear_cursor_18 - 0x3Cu)->box_x = zero_fill_value >> 16;
							slot_clear_cursor_19 = slot_clear_cursor_18 - 4u;
							OBJECT(slot_clear_cursor_19 - 0x38u)->wave_delay = (uint8_t)(*p_level_data >> 8u);
							OBJECT(slot_clear_cursor_19 - 0x38u)->extra_blocks = (uint8_t)*p_level_data;
							OBJECT(slot_clear_cursor_19 - 0x38u)->saved_x_fixed = (OBJECT(slot_clear_cursor_19 - 0x38u)->saved_x_fixed & 0xFFFFu) | ((*p_level_data >> 16 & 0xFFFFu) << 16u);
							slot_clear_cursor_20 = slot_clear_cursor_19 - 4u;
							OBJECT(slot_clear_cursor_20 - 0x34u)->terrain_flags = *p_unused_data;
							OBJECT(slot_clear_cursor_20 - 0x34u)->delay = *p_unused_data >> 16;
							slot_clear_cursor_21 = slot_clear_cursor_20 - 4u;
							OBJECT(slot_clear_cursor_21 - 0x30u)->countdown = *p_unused_value;
							OBJECT(slot_clear_cursor_21 - 0x30u)->scroll_offset = *p_unused_value >> 16;
							slot_clear_cursor_22 = slot_clear_cursor_21 - 4u;
							OBJECT(slot_clear_cursor_22 - 0x2Cu)->tile_position = zero_fill_value;
							OBJECT(slot_clear_cursor_22 - 0x2Cu)->goal_position = zero_fill_value >> 16;
							slot_clear_cursor_23 = slot_clear_cursor_22 - 4u;
							OBJECT(slot_clear_cursor_23 - 0x28u)->action = (uint8_t)(*p_level_data >> 8u);
							OBJECT(slot_clear_cursor_23 - 0x28u)->mirrored = (uint8_t)*p_level_data;
							OBJECT(slot_clear_cursor_23 - 0x28u)->data_cursor = (OBJECT(slot_clear_cursor_23 - 0x28u)->data_cursor & 0xFFFFu) | ((*p_level_data >> 16 & 0xFFFFu) << 16u);
							slot_clear_cursor_24 = slot_clear_cursor_23 - 4u;
							OBJECT(slot_clear_cursor_24 - 0x24u)->angle = (uint8_t)(*p_unused_data >> 8u);
							OBJECT(slot_clear_cursor_24 - 0x24u)->target_angle = (uint8_t)*p_unused_data;
							OBJECT(slot_clear_cursor_24 - 0x24u)->group_table = (OBJECT(slot_clear_cursor_24 - 0x24u)->group_table & 0xFFFFu) | ((*p_unused_data >> 16 & 0xFFFFu) << 16u);
							slot_clear_cursor_25 = slot_clear_cursor_24 - 4u;
							OBJECT(slot_clear_cursor_25 - 0x20u)->status = *p_unused_value;
							OBJECT(slot_clear_cursor_25 - 0x20u)->input_pointer = (OBJECT(slot_clear_cursor_25 - 0x20u)->input_pointer & 0xFFFFu) | ((*p_unused_value >> 16 & 0xFFFFu) << 16u);
							slot_clear_cursor_26 = slot_clear_cursor_25 - 4u;
							OBJECT(slot_clear_cursor_26 - 0x1Cu)->frame = (OBJECT(slot_clear_cursor_26 - 0x1Cu)->frame & 0xFFFF0000u) | (zero_fill_value & 0xFFFFu);
							OBJECT(slot_clear_cursor_26 - 0x1Cu)->frame = (OBJECT(slot_clear_cursor_26 - 0x1Cu)->frame & 0xFFFFu) | ((zero_fill_value >> 16 & 0xFFFFu) << 16u);
							slot_clear_cursor_27 = slot_clear_cursor_26 - 4u;
							OBJECT(slot_clear_cursor_27 - 0x18u)->part_animation = (uint8_t)(*p_level_data >> 8u);
							OBJECT(slot_clear_cursor_27 - 0x18u)->script_end = (uint8_t)*p_level_data;
							OBJECT(slot_clear_cursor_27 - 0x18u)->sprite_attributes = *p_level_data >> 16;
							slot_clear_cursor_28 = slot_clear_cursor_27 - 4u;
							OBJECT(slot_clear_cursor_28 - 0x14u)->animation_flags = (uint8_t)(*p_unused_data >> 8u);
							OBJECT(slot_clear_cursor_28 - 0x14u)->frame_time = (uint8_t)*p_unused_data;
							OBJECT(slot_clear_cursor_28 - 0x14u)->sprite_zoom_x = *p_unused_data >> 16;
							slot_clear_cursor_29 = slot_clear_cursor_28 - 4u;
							OBJECT(slot_clear_cursor_29 - 0x10u)->mode = (uint8_t)(*p_unused_value >> 8u);
							OBJECT(slot_clear_cursor_29 - 0x10u)->animation = (uint8_t)*p_unused_value;
							OBJECT(slot_clear_cursor_29 - 0x10u)->sprite_zoom_y = *p_unused_value >> 16;
							slot_clear_cursor_30 = slot_clear_cursor_29 - 4u;
							OBJECT(slot_clear_cursor_30 - 0xCu)->saved_colour = (uint8_t)(zero_fill_value >> 8u);
							OBJECT(slot_clear_cursor_30 - 0xCu)->scale = (uint8_t)zero_fill_value;
							OBJECT(slot_clear_cursor_30 - 0xCu)->sprite_x = zero_fill_value >> 16;
							slot_clear_cursor_31 = slot_clear_cursor_30 - 4u;
							OBJECT(slot_clear_cursor_31 - 0x8u)->health = *p_level_data;
							OBJECT(slot_clear_cursor_31 - 0x8u)->sprite_y = *p_level_data >> 16;
							slot_clear_cursor_32 = slot_clear_cursor_31 - 4u;
							OBJECT(slot_clear_cursor_32 - 0x4u)->draw_order = (uint8_t)(*p_unused_data >> 8u);
							OBJECT(slot_clear_cursor_32 - 0x4u)->frame_extra = (uint8_t)*p_unused_data;
							OBJECT(slot_clear_cursor_32 - 0x4u)->sprite_code = *p_unused_data >> 16;
							slot_clear_cursor_33 = slot_clear_cursor_32 - 4u;
							OBJECT(slot_clear_cursor_33)->flags = (uint8_t)(*p_unused_value >> 8u);
							OBJECT(slot_clear_cursor_33)->contact_mask = (uint8_t)*p_unused_value;
							OBJECT(slot_clear_cursor_33)->sprite_control = *p_unused_value >> 16;
							OBJECT(object)->flags = 1u;
							OBJECT(object)->status = *p_object_index;
							*p_object_index = (*p_object_index << 16) | (*p_object_index >> 16);
							OBJECT(object)->kind = *p_object_index;
							*p_object_index = (*p_object_index << 16) | (*p_object_index >> 16);
							probe_y_0_15 = *p_object_index;
							OBJECT(object)->parts = *p_object_type;
							if ((uint8_t)count == *p_object_type)
							{
								ride_state = level_flags & 0x70u;
								ride_state = ride_state >> 4;
								OBJECT(object)->ride_state = ride_state;
								if (enemy_group_counts(ride_state) != 0xFFu)
									enemy_group_counts(ride_state)++;
								OBJECT(object)->contact_mask = object_block_flags & 0x40u;
								object_x_offset = LEVEL_SCRIPT_BYTE(*p_level_data_ptr) << 8;
								(*p_level_data_ptr)++;
								object_x_offset = (uint16_t)((uint32_t)(int8_t)((object_x_offset | LEVEL_SCRIPT_BYTE(*p_level_data_ptr)) >> 6) << 1) & 0xFFFCu;
								OBJECT(object)->x_fixed = ((object_x_offset << 16) | (object_x_offset >> 16)) + object_block_x;
								*p_level_data = (uint16_t)((uint32_t)(int8_t)(LEVEL_SCRIPT_BYTE(*p_level_data_ptr) << 1) << 1);
								*p_level_data = ((*p_level_data << 16) | (*p_level_data >> 16)) + object_block_y;
								OBJECT(object)->y_fixed = *p_level_data;
								(*p_level_data_ptr)++;
							}
							parts_left_down = count;
							count = (uint16_t)(parts_left_down - 1u);
							object += 0x80u;
						} while (parts_left_down != 1u);
						script_arguments = zero_fill_value;
						probe_tile_number_8_15 = count;
						ground_distance_0_7 = *p_unused_value;
						fetch_x_offset_0_7 = *p_unused_data;
						fetch_x_offset_16_31 = *p_unused_data;
						*p_count = (*p_count & 0xFFFF0000u) | count;
						return;
					}
				}
				else
					slot_search_counter = *p_object_type;
				object -= 0x80u;
			} while (stack < object);
			*p_level_data = (*p_object_index << 16) | (*p_object_index >> 16);
			if ((uint16_t)*p_level_data != 0x1Du && (uint16_t)*p_level_data != 0x2Cu && (uint16_t)*p_level_data != 0xFFBFu && (uint16_t)*p_level_data != 0xFFB5u)
			{
				*p_level_data_ptr += 2u;
				return;
			}
			object = object_slot_run_ends[(level_flags & 0xFu) * 2u] - 0x80u;
			object_2 = object;
			do
			{
				OBJECT(object_2)->flags = 0u;
				OBJECT(object_2)->contact_mask = 0u;
				OBJECT(object_2)->sprite_control = 0u;
				OBJECT(object_2)->draw_order = 0u;
				OBJECT(object_2)->frame_extra = 0u;
				OBJECT(object_2)->sprite_code = 0u;
				OBJECT(object_2)->start_health = 0u;
				OBJECT(object_2)->rest_y = 0u;
				object_2 -= 0x80u;
			} while (stack < object_2);
		}
	}
	*p_level_data = IN_PAGE(*p_level_data, level_flags);
	*p_level_data = LINKED(*p_level_data, *p_level_data & 0xFu);
	*p_level_data = LINKED(*p_level_data, (uint16_t)(*p_level_data << 3));
	object_block = object_slot_run_starts[(uint16_t)*p_level_data / 4u];
	stack = object_slot_run_ends[(uint16_t)*p_level_data / 4u];
	if (boss_defeated != 0u)
	{
		*p_level_data_ptr += 2u;
		return;
	}
	*p_object_index = (uint16_t)(int8_t)probe_y_0_15;
	part_count_address = object_part_counts_ADDRESS + (int16_t)*p_object_index;
	*p_object_index = (*p_object_index << 16) | (*p_object_index >> 16) | (uint16_t)second_probe_x_0_15;
	probe_y_0_15 = *p_object_index;
	*p_object_type = PART_COUNT(part_count_address);
	second_probe_x_0_15 = *p_object_type;
	for (;;)
	{
		free_slots_needed = *p_object_type;
		do
		{
			if ((OBJECT(object_block)->flags & 1u) == 0u)
			{
				needed_before_step_up = free_slots_needed;
				free_slots_needed = (uint8_t)(needed_before_step_up - 1u);
				if (needed_before_step_up == 1u)
				{
					count = (uint16_t)(*p_object_type - 1u);
					*p_unused_data = 0u;
					*p_unused_value = 0u;
					clear_value = 0u;
					do
					{
						*p_level_data = clear_value;
						slot_clear_cursor_37 = object_block + 0x80u - 4u;
						OBJECT(slot_clear_cursor_37 - 0x7Cu)->y_acceleration = clear_value;
						OBJECT(slot_clear_cursor_37 - 0x7Cu)->y_speed = clear_value >> 16;
						slot_clear_cursor_38 = slot_clear_cursor_37 - 4u;
						OBJECT(slot_clear_cursor_38 - 0x78u)->x_acceleration = *p_level_data;
						OBJECT(slot_clear_cursor_38 - 0x78u)->x_speed = *p_level_data >> 16;
						slot_clear_cursor_39 = slot_clear_cursor_38 - 4u;
						OBJECT(slot_clear_cursor_39 - 0x74u)->speed = *p_unused_data;
						OBJECT(slot_clear_cursor_39 - 0x74u)->action_time = *p_unused_data >> 16;
						slot_clear_cursor_40 = slot_clear_cursor_39 - 4u;
						OBJECT(slot_clear_cursor_40 - 0x70u)->wait = (uint8_t)(*p_unused_value >> 8u);
						OBJECT(slot_clear_cursor_40 - 0x70u)->step = (uint8_t)*p_unused_value;
						OBJECT(slot_clear_cursor_40 - 0x70u)->scroll_speed = *p_unused_value >> 16;
						slot_clear_cursor_41 = slot_clear_cursor_40 - 4u;
						OBJECT(slot_clear_cursor_41 - 0x6Cu)->attack = (uint8_t)(clear_value >> 8u);
						OBJECT(slot_clear_cursor_41 - 0x6Cu)->hit = (uint8_t)clear_value;
						OBJECT(slot_clear_cursor_41 - 0x6Cu)->frame_number = clear_value >> 16;
						slot_clear_cursor_42 = slot_clear_cursor_41 - 4u;
						OBJECT(slot_clear_cursor_42 - 0x68u)->box_offset_y = *p_level_data;
						OBJECT(slot_clear_cursor_42 - 0x68u)->box_offset_x = *p_level_data >> 16;
						slot_clear_cursor_43 = slot_clear_cursor_42 - 4u;
						OBJECT(slot_clear_cursor_43 - 0x64u)->box_height = *p_unused_data;
						OBJECT(slot_clear_cursor_43 - 0x64u)->box_width = *p_unused_data >> 16;
						slot_clear_cursor_44 = slot_clear_cursor_43 - 4u;
						OBJECT(slot_clear_cursor_44 - 0x60u)->start_health = *p_unused_value;
						OBJECT(slot_clear_cursor_44 - 0x60u)->rest_y = *p_unused_value >> 16;
						slot_clear_cursor_45 = slot_clear_cursor_44 - 4u;
						OBJECT(slot_clear_cursor_45 - 0x5Cu)->base_offset_y = clear_value;
						OBJECT(slot_clear_cursor_45 - 0x5Cu)->base_offset_x = clear_value >> 16;
						slot_clear_cursor_46 = slot_clear_cursor_45 - 4u;
						OBJECT(slot_clear_cursor_46 - 0x58u)->sprite_offset_y = *p_level_data;
						OBJECT(slot_clear_cursor_46 - 0x58u)->sprite_offset_x = *p_level_data >> 16;
						slot_clear_cursor_47 = slot_clear_cursor_46 - 4u;
						OBJECT(slot_clear_cursor_47 - 0x54u)->y_fraction = *p_unused_data;
						OBJECT(slot_clear_cursor_47 - 0x54u)->y = *p_unused_data >> 16;
						slot_clear_cursor_48 = slot_clear_cursor_47 - 4u;
						OBJECT(slot_clear_cursor_48 - 0x50u)->x_fraction = *p_unused_value;
						OBJECT(slot_clear_cursor_48 - 0x50u)->x = *p_unused_value >> 16;
						slot_clear_cursor_49 = slot_clear_cursor_48 - 4u;
						OBJECT(slot_clear_cursor_49 - 0x4Cu)->animations = (OBJECT(slot_clear_cursor_49 - 0x4Cu)->animations & 0xFFFF0000u) | (clear_value & 0xFFFFu);
						OBJECT(slot_clear_cursor_49 - 0x4Cu)->animations = (OBJECT(slot_clear_cursor_49 - 0x4Cu)->animations & 0xFFFFu) | ((clear_value >> 16 & 0xFFFFu) << 16u);
						slot_clear_cursor_50 = slot_clear_cursor_49 - 4u;
						OBJECT(slot_clear_cursor_50 - 0x48u)->table = (OBJECT(slot_clear_cursor_50 - 0x48u)->table & 0xFFFF0000u) | (*p_level_data & 0xFFFFu);
						OBJECT(slot_clear_cursor_50 - 0x48u)->table = (OBJECT(slot_clear_cursor_50 - 0x48u)->table & 0xFFFFu) | ((*p_level_data >> 16 & 0xFFFFu) << 16u);
						slot_clear_cursor_51 = slot_clear_cursor_50 - 4u;
						OBJECT(slot_clear_cursor_51 - 0x44u)->source = (OBJECT(slot_clear_cursor_51 - 0x44u)->source & 0xFFFF0000u) | (*p_unused_data & 0xFFFFu);
						OBJECT(slot_clear_cursor_51 - 0x44u)->source = (OBJECT(slot_clear_cursor_51 - 0x44u)->source & 0xFFFFu) | ((*p_unused_data >> 16 & 0xFFFFu) << 16u);
						slot_clear_cursor_52 = slot_clear_cursor_51 - 4u;
						OBJECT(slot_clear_cursor_52 - 0x40u)->link = (OBJECT(slot_clear_cursor_52 - 0x40u)->link & 0xFFFF0000u) | (*p_unused_value & 0xFFFFu);
						OBJECT(slot_clear_cursor_52 - 0x40u)->link = (OBJECT(slot_clear_cursor_52 - 0x40u)->link & 0xFFFFu) | ((*p_unused_value >> 16 & 0xFFFFu) << 16u);
						slot_clear_cursor_53 = slot_clear_cursor_52 - 4u;
						OBJECT(slot_clear_cursor_53 - 0x3Cu)->box_y = clear_value;
						OBJECT(slot_clear_cursor_53 - 0x3Cu)->box_x = clear_value >> 16;
						slot_clear_cursor_54 = slot_clear_cursor_53 - 4u;
						OBJECT(slot_clear_cursor_54 - 0x38u)->wave_delay = (uint8_t)(*p_level_data >> 8u);
						OBJECT(slot_clear_cursor_54 - 0x38u)->extra_blocks = (uint8_t)*p_level_data;
						OBJECT(slot_clear_cursor_54 - 0x38u)->saved_x_fixed = (OBJECT(slot_clear_cursor_54 - 0x38u)->saved_x_fixed & 0xFFFFu) | ((*p_level_data >> 16 & 0xFFFFu) << 16u);
						slot_clear_cursor_55 = slot_clear_cursor_54 - 4u;
						OBJECT(slot_clear_cursor_55 - 0x34u)->terrain_flags = *p_unused_data;
						OBJECT(slot_clear_cursor_55 - 0x34u)->delay = *p_unused_data >> 16;
						slot_clear_cursor_56 = slot_clear_cursor_55 - 4u;
						OBJECT(slot_clear_cursor_56 - 0x30u)->countdown = *p_unused_value;
						OBJECT(slot_clear_cursor_56 - 0x30u)->scroll_offset = *p_unused_value >> 16;
						slot_clear_cursor_57 = slot_clear_cursor_56 - 4u;
						OBJECT(slot_clear_cursor_57 - 0x2Cu)->tile_position = clear_value;
						OBJECT(slot_clear_cursor_57 - 0x2Cu)->goal_position = clear_value >> 16;
						slot_clear_cursor_58 = slot_clear_cursor_57 - 4u;
						OBJECT(slot_clear_cursor_58 - 0x28u)->action = (uint8_t)(*p_level_data >> 8u);
						OBJECT(slot_clear_cursor_58 - 0x28u)->mirrored = (uint8_t)*p_level_data;
						OBJECT(slot_clear_cursor_58 - 0x28u)->data_cursor = (OBJECT(slot_clear_cursor_58 - 0x28u)->data_cursor & 0xFFFFu) | ((*p_level_data >> 16 & 0xFFFFu) << 16u);
						slot_clear_cursor_59 = slot_clear_cursor_58 - 4u;
						OBJECT(slot_clear_cursor_59 - 0x24u)->angle = (uint8_t)(*p_unused_data >> 8u);
						OBJECT(slot_clear_cursor_59 - 0x24u)->target_angle = (uint8_t)*p_unused_data;
						OBJECT(slot_clear_cursor_59 - 0x24u)->group_table = (OBJECT(slot_clear_cursor_59 - 0x24u)->group_table & 0xFFFFu) | ((*p_unused_data >> 16 & 0xFFFFu) << 16u);
						slot_clear_cursor_60 = slot_clear_cursor_59 - 4u;
						OBJECT(slot_clear_cursor_60 - 0x20u)->status = *p_unused_value;
						OBJECT(slot_clear_cursor_60 - 0x20u)->input_pointer = (OBJECT(slot_clear_cursor_60 - 0x20u)->input_pointer & 0xFFFFu) | ((*p_unused_value >> 16 & 0xFFFFu) << 16u);
						slot_clear_cursor_61 = slot_clear_cursor_60 - 4u;
						OBJECT(slot_clear_cursor_61 - 0x1Cu)->frame = (OBJECT(slot_clear_cursor_61 - 0x1Cu)->frame & 0xFFFF0000u) | (clear_value & 0xFFFFu);
						OBJECT(slot_clear_cursor_61 - 0x1Cu)->frame = (OBJECT(slot_clear_cursor_61 - 0x1Cu)->frame & 0xFFFFu) | ((clear_value >> 16 & 0xFFFFu) << 16u);
						slot_clear_cursor_62 = slot_clear_cursor_61 - 4u;
						OBJECT(slot_clear_cursor_62 - 0x18u)->part_animation = (uint8_t)(*p_level_data >> 8u);
						OBJECT(slot_clear_cursor_62 - 0x18u)->script_end = (uint8_t)*p_level_data;
						OBJECT(slot_clear_cursor_62 - 0x18u)->sprite_attributes = *p_level_data >> 16;
						slot_clear_cursor_63 = slot_clear_cursor_62 - 4u;
						OBJECT(slot_clear_cursor_63 - 0x14u)->animation_flags = (uint8_t)(*p_unused_data >> 8u);
						OBJECT(slot_clear_cursor_63 - 0x14u)->frame_time = (uint8_t)*p_unused_data;
						OBJECT(slot_clear_cursor_63 - 0x14u)->sprite_zoom_x = *p_unused_data >> 16;
						slot_clear_cursor_64 = slot_clear_cursor_63 - 4u;
						OBJECT(slot_clear_cursor_64 - 0x10u)->mode = (uint8_t)(*p_unused_value >> 8u);
						OBJECT(slot_clear_cursor_64 - 0x10u)->animation = (uint8_t)*p_unused_value;
						OBJECT(slot_clear_cursor_64 - 0x10u)->sprite_zoom_y = *p_unused_value >> 16;
						slot_clear_cursor_65 = slot_clear_cursor_64 - 4u;
						OBJECT(slot_clear_cursor_65 - 0xCu)->saved_colour = (uint8_t)(clear_value >> 8u);
						OBJECT(slot_clear_cursor_65 - 0xCu)->scale = (uint8_t)clear_value;
						OBJECT(slot_clear_cursor_65 - 0xCu)->sprite_x = clear_value >> 16;
						slot_clear_cursor_66 = slot_clear_cursor_65 - 4u;
						OBJECT(slot_clear_cursor_66 - 0x8u)->health = *p_level_data;
						OBJECT(slot_clear_cursor_66 - 0x8u)->sprite_y = *p_level_data >> 16;
						slot_clear_cursor_67 = slot_clear_cursor_66 - 4u;
						OBJECT(slot_clear_cursor_67 - 0x4u)->draw_order = (uint8_t)(*p_unused_data >> 8u);
						OBJECT(slot_clear_cursor_67 - 0x4u)->frame_extra = (uint8_t)*p_unused_data;
						OBJECT(slot_clear_cursor_67 - 0x4u)->sprite_code = *p_unused_data >> 16;
						slot_clear_cursor_68 = slot_clear_cursor_67 - 4u;
						OBJECT(slot_clear_cursor_68)->flags = (uint8_t)(*p_unused_value >> 8u);
						OBJECT(slot_clear_cursor_68)->contact_mask = (uint8_t)*p_unused_value;
						OBJECT(slot_clear_cursor_68)->sprite_control = *p_unused_value >> 16;
						OBJECT(object_block)->flags = 1u;
						OBJECT(object_block)->status = *p_object_index;
						*p_object_index = (*p_object_index << 16) | (*p_object_index >> 16);
						OBJECT(object_block)->kind = *p_object_index;
						*p_object_index = (*p_object_index << 16) | (*p_object_index >> 16);
						probe_y_0_15 = *p_object_index;
						OBJECT(object_block)->parts = *p_object_type;
						if ((uint8_t)count == 0u)
						{
							group_flag_index = level_flags & 0x70u;
							group_flag_index = group_flag_index >> 4;
							OBJECT(object_block)->ride_state = group_flag_index;
							if (enemy_group_counts(group_flag_index) != 0xFFu)
								enemy_group_counts(group_flag_index)++;
							OBJECT(object_block)->contact_mask = object_block_flags & 0x40u;
							level_x_word = LEVEL_SCRIPT_BYTE(*p_level_data_ptr) << 8;
							(*p_level_data_ptr)++;
							level_x_word = (uint16_t)((uint32_t)(int8_t)((level_x_word | LEVEL_SCRIPT_BYTE(*p_level_data_ptr)) >> 6) << 1) & 0xFFFCu;
							OBJECT(object_block)->x_fixed = ((level_x_word << 16) | (level_x_word >> 16)) + object_block_x;
							*p_level_data = (uint16_t)((uint32_t)(int8_t)(LEVEL_SCRIPT_BYTE(*p_level_data_ptr) << 1) << 1);
							*p_level_data = ((*p_level_data << 16) | (*p_level_data >> 16)) + object_block_y;
							OBJECT(object_block)->y_fixed = *p_level_data;
							(*p_level_data_ptr)++;
						}
						parts_left_up = count - 1u;
						count = parts_left_up;
						object_block -= 0x80u;
					} while (parts_left_up != 0xFFFFu);
					script_arguments = clear_value;
					probe_tile_number_8_15 = count;
					ground_distance_0_7 = *p_unused_value;
					fetch_x_offset_0_7 = *p_unused_data;
					fetch_x_offset_16_31 = *p_unused_data;
					*p_count = (*p_count & 0xFFFF0000u) | count;
					return;
				}
			}
			else
				free_slots_needed = *p_object_type;
			object_block += 0x80u;
		} while (object_block < stack);
		*p_level_data = (*p_object_index << 16) | (*p_object_index >> 16);
		if ((uint16_t)*p_level_data != 0x1Du && (uint16_t)*p_level_data != 0x2Cu && (uint16_t)*p_level_data != 0xFFBFu && (uint16_t)*p_level_data != 0xFFB5u)
		{
			*p_level_data_ptr += 2u;
			return;
		}
		object_block = object_slot_run_starts[(level_flags & 0xFu) * 2u];
		object_2 = object_block;
		do
		{
			OBJECT(object_2)->flags = 0u;
			OBJECT(object_2)->contact_mask = 0u;
			OBJECT(object_2)->sprite_control = 0u;
			OBJECT(object_2)->draw_order = 0u;
			OBJECT(object_2)->frame_extra = 0u;
			OBJECT(object_2)->sprite_code = 0u;
			OBJECT(object_2)->start_health = 0u;
			OBJECT(object_2)->rest_y = 0u;
			object_2 += 0x80u;
		} while (object_2 < stack);
	}
}

/* Reads the header fields of a level's object block from the level data and calls allocate_level_objects
   to fill the object slots. */
void read_level_object_block_header(uint32_t *p_object_index, uint32_t *p_level_flags, uint32_t *p_count, uint32_t *p_unused_data, uint32_t *p_unused_value, uint32_t *p_level_data_ptr)
{
	uint8_t level_script_byte = 0;
	uint32_t ignored = 0;

	object_block_x = (object_block_x & 0xFFFFu) | ((LEVEL_SCRIPT_BYTE_16(*p_level_data_ptr) & 0xFFFFu) << 16u);
	object_block_x &= 0xFFFF0000u;
	*p_level_data_ptr += 2u;
	object_block_y = (object_block_y & 0xFFFFu) | ((LEVEL_SCRIPT_BYTE_16(*p_level_data_ptr) & 0xFFFFu) << 16u);
	object_block_y &= 0xFFFF0000u;
	*p_level_data_ptr += 2u;
	object_block_flags = LEVEL_SCRIPT_BYTE(*p_level_data_ptr);
	(*p_level_data_ptr)++;
	level_script_byte = LEVEL_SCRIPT_BYTE(*p_level_data_ptr);
	(*p_level_data_ptr)++;
	probe_y_0_15 = (probe_y_0_15 & ~0xFFu) | LEVEL_SCRIPT_BYTE(*p_level_data_ptr);
	(*p_level_data_ptr)++;
	*p_level_flags = (*p_level_flags & ~0xFFu) | LEVEL_SCRIPT_BYTE(*p_level_data_ptr);
	(*p_level_data_ptr)++;
	*p_level_flags = (*p_level_flags & ~0xFFFFu) | (uint16_t)(*p_level_flags << 8) | LEVEL_SCRIPT_BYTE(*p_level_data_ptr);
	*p_level_flags = (*p_level_flags & ~0xFFFFu) | (uint16_t)((int16_t)*p_level_flags >> 6);
	second_probe_x_0_15 = (*p_level_flags & ~0xFFu) | (*p_level_flags & 0xFFu);
	allocate_level_objects(level_script_byte, p_object_index, p_level_flags, p_count, p_unused_data, p_unused_value, &ignored, p_level_data_ptr);
}

/* Restarts the timed spawns: clears spawn_clock and remembers the camera's current progress in
   spawn_camera_x. */
void reset_stage_object_counters(void)
{
	spawn_clock = 0u;
	spawn_camera_x = layer_a_progress;
}

/* Counts frames in spawn_clock while the camera stands still, the stage allows it and no boss is active;
   at 900, 1800, 2700 and then every 3600 frames (every 14,400 once timed spawns are halted or the camera
   is stopped) it places a block of enemies from a timed spawn table through
   read_level_object_block_header. */
void process_timed_spawns(uint32_t *p_level_data_ptr, uint32_t *p_level_flags, uint32_t *p_count, uint32_t *p_spawn_timer, uint32_t *p_spawn_flags, uint32_t *p_spawn_table_ptr)
{
	uint16_t camera_x_position = 0;

	camera_x_position = layer_a_progress;
	*p_spawn_flags = (*p_spawn_flags & ~0xFFFFu) | spawn_camera_x;
	fetch_x_offset_0_7 = *p_spawn_flags;
	*p_spawn_timer = (*p_spawn_timer & ~0xFFFFu) | spawn_clock;
	ground_distance_0_7 = *p_spawn_timer;
	spawn_camera_x = camera_x_position;
	spawn_clock = 0u;
	if (camera_x_position == (uint16_t)*p_spawn_flags && area_bytes_012fbc[stage_number] != 0u && scene_step == 0u && boss_active == 0u)
	{
		*p_spawn_timer = (*p_spawn_timer & ~0xFFFFu) | (uint16_t)(*p_spawn_timer + 1u);
		ground_distance_0_7 = *p_spawn_timer;
		spawn_clock = *p_spawn_timer;
		if (timed_spawns_halted != 0u || camera_stopped != 0u)
		{
			if ((uint16_t)*p_spawn_timer >= 0x3840u)
			{
				*p_spawn_table_ptr = stall_spawn_at_4_minutes_camera_stopped_ADDRESS;
				read_level_object_block_header(p_level_data_ptr, p_level_flags, p_count, p_spawn_timer, p_spawn_flags, p_spawn_table_ptr);
				spawn_clock = 0u;
			}
		}
		else if ((uint16_t)*p_spawn_timer == 0x384u)
		{
			*p_spawn_table_ptr = timed_spawn_0161ec_ADDRESS;
			read_level_object_block_header(p_level_data_ptr, p_level_flags, p_count, p_spawn_timer, p_spawn_flags, p_spawn_table_ptr);
		}
		else if ((uint16_t)*p_spawn_timer == 0x708u)
		{
			*p_spawn_table_ptr = timed_spawn_0161f6_ADDRESS;
			read_level_object_block_header(p_level_data_ptr, p_level_flags, p_count, p_spawn_timer, p_spawn_flags, p_spawn_table_ptr);
		}
		else if ((uint16_t)*p_spawn_timer == 0xA8Cu)
		{
			*p_spawn_table_ptr = stall_spawn_at_45_seconds_ADDRESS;
			read_level_object_block_header(p_level_data_ptr, p_level_flags, p_count, p_spawn_timer, p_spawn_flags, p_spawn_table_ptr);
		}
		else if ((uint16_t)*p_spawn_timer >= 0xE10u)
		{
			*p_spawn_table_ptr = timed_spawn_01620a_ADDRESS;
			read_level_object_block_header(p_level_data_ptr, p_level_flags, p_count, p_spawn_timer, p_spawn_flags, p_spawn_table_ptr);
			spawn_clock = 0u;
		}
	}
}

/* Writes a protection command word to the protection device register. */
void write_protection_word(void)
{
	io_write32(PROTECTION_1C0800, 0xC6012FDEu);
}

/* Runs the object's animation script commands for its status and script_position, calling each command's
   handler, and repeats while a command sets object_script_continue; it stops when the object is unused,
   has no status or has no command at that position. */
void dispatch_object_step(uint32_t *p_speed_x, uint32_t *p_return_value, uint32_t *p_extra_value, uint32_t *p_speed_y, uint32_t *p_speed_z, uint32_t *p_speeds, uint32_t *p_wave_data, uint32_t *p_object, uint32_t *p_tile_pointer)
{
	uint32_t command_entry_pointer = 0, command_offset = 0, state_table_pointer = 0;
	uint32_t jump_target = 0;

	OBJECT(*p_object)->script_end &= 0xFu;
	do
	{
		object_script_continue = 0u;
		if ((OBJECT(*p_object)->flags | OBJECT(*p_object)->contact_mask) == 0u || OBJECT(*p_object)->status == 0u)
			break;
		state_table_pointer = TABLE32(step_lists, 0x90u + (uint32_t)(int16_t)(OBJECT(*p_object)->status << 2));
		command_offset = mem_read16(state_table_pointer + 4u + (int16_t)((uint32_t)(int8_t)OBJECT(*p_object)->script_position << 1));
		if ((int16_t)command_offset < 0)
			break;
		command_entry_pointer = mem_read32(state_table_pointer) + (int16_t)command_offset;
		script_arguments = command_entry_pointer + 4u;
		jump_target = mem_read32(command_entry_pointer);
		switch (jump_target)
		{
		case run_rider_direction_handler_ADDRESS:
			run_rider_direction_handler(*p_object, p_speed_x, p_speed_y, p_speed_z, p_speeds, p_wave_data, p_tile_pointer);
			break;
		case step_rider_with_probe_box_ADDRESS:
			step_rider_with_probe_box(*p_object, p_speed_x, p_speed_y, p_speed_z, p_speeds, p_wave_data, p_tile_pointer);
			break;
		case rider_run_box_handler_ADDRESS:
			rider_run_box_handler(*p_object, p_speed_x, p_speed_y, p_speed_z, p_speeds, p_wave_data, p_tile_pointer);
			break;
		case run_group_part_type_b_handler_ADDRESS:
			run_group_part_type_b_handler(*p_object, p_speed_x, p_speed_y, p_speed_z, p_speeds, p_wave_data, p_tile_pointer);
			break;
		case dispatch_boss_step_state_ADDRESS:
			dispatch_boss_step_state(*p_object, p_speed_x, p_speed_y, p_speed_z, p_speeds, p_wave_data, p_tile_pointer);
			break;
		case dispatch_object_script_step_ADDRESS:
			dispatch_object_script_step(p_speed_x, p_return_value, p_extra_value, p_speed_y, p_speed_z, p_speeds, p_wave_data, p_object, p_tile_pointer);
			break;
		case dispatch_enemy_step_state_ADDRESS:
			dispatch_enemy_step_state(*p_object, p_speed_x, p_speed_y, p_speed_z, p_speeds, p_wave_data, p_tile_pointer);
			break;
		case dispatch_enemy_combat_action_ADDRESS:
			dispatch_enemy_combat_action(*p_speed_y, *p_object, p_speed_z, p_speeds, p_wave_data, p_tile_pointer);
			break;
		case enemy_spawn_check_ADDRESS:
			*p_wave_data = enemy_spawn_check(*p_wave_data, *p_object);
			break;
		case update_enemy_horse_state_ADDRESS:
			update_enemy_horse_state(*p_object);
			break;
		case clear_enemy_slot_table_ADDRESS:
			clear_enemy_slot_table(*p_object);
			break;
		case start_enemy_animation_28_ADDRESS:
			*p_wave_data = start_enemy_animation_28(*p_wave_data, *p_object);
			break;
		case start_enemy_animation_27_ADDRESS:
			*p_wave_data = start_enemy_animation_27(*p_wave_data, *p_object);
			break;
		case spawn_enemy_horse_ADDRESS:
			spawn_enemy_horse(*p_object);
			break;
		case advance_enemy_sprite_slot_ADDRESS:
			advance_enemy_sprite_slot(*p_object);
			break;
		case start_enemy_countdown_ADDRESS:
			start_enemy_countdown(*p_object);
			break;
		case update_dying_enemy_fall_ADDRESS:
			update_dying_enemy_fall(*p_object, p_speed_x, p_speed_y, p_speed_z, p_speeds, p_wave_data, p_tile_pointer);
			break;
		case update_enemy_death_or_move_ADDRESS:
			update_enemy_death_or_move(*p_object, p_speed_x, p_speed_y, p_speed_z, p_speeds, p_wave_data, p_tile_pointer);
			break;
		case wait_enemy_animation_end_ADDRESS:
			wait_enemy_animation_end(*p_object);
			break;
		case init_enemy_spawn_object_ADDRESS:
			init_enemy_spawn_object(*p_object);
			break;
		case start_scripted_enemy_animation_ADDRESS:
			start_scripted_enemy_animation(*p_object);
			break;
		case set_x_speed_and_advance_script_ADDRESS:
			set_x_speed_and_advance_script(*p_object);
			break;
		case set_object_state_four_ADDRESS:
			set_object_state_four(*p_object);
			break;
		case tick_wave_timer_and_load_ADDRESS:
			tick_wave_timer_and_load(*p_object, p_speed_x, p_return_value, p_extra_value, p_speed_y, p_speeds, p_wave_data, p_tile_pointer);
			break;
		case advance_wave_command_ADDRESS:
			advance_wave_command(*p_object, p_speed_x, p_return_value, p_extra_value, p_speed_y, p_speeds, p_wave_data, p_tile_pointer);
			break;
		case parse_delayed_wave_command_ADDRESS:
			parse_delayed_wave_command(*p_object, p_speed_x, p_return_value, p_extra_value, p_speed_y, p_speeds, p_wave_data, p_tile_pointer);
			break;
		case advance_frame_if_running_ADDRESS:
			advance_frame_if_running(*p_object);
			break;
		case initialise_wave_from_enemy_ADDRESS:
			initialise_wave_from_enemy(*p_object, p_speed_x, p_speed_y, p_speed_z, p_speeds, p_wave_data, p_tile_pointer);
			break;
		case clear_bit_four_advance_frame_ADDRESS:
			clear_bit_four_advance_frame(*p_object);
			break;
		case count_down_frame_delay_ADDRESS:
			count_down_frame_delay(*p_object);
			break;
		case check_flags_advance_frame_ADDRESS:
			check_flags_advance_frame(*p_object);
			break;
		case set_offsets_to_value_ADDRESS:
			*p_return_value = set_offsets_to_value(*p_object);
			break;
		case advance_script_on_animation_end_ADDRESS:
			advance_script_on_animation_end(*p_object);
			break;
		case advance_script_when_x_in_range_ADDRESS:
			advance_script_when_x_in_range(*p_object, p_speeds, p_wave_data);
			break;
		case pick_random_x_range_ADDRESS:
			*p_wave_data = pick_random_x_range(*p_wave_data, command_offset, *p_object);
			break;
		case tick_wave_facing_ADDRESS:
			tick_wave_facing(*p_object, p_speed_y, p_speed_z, p_speeds, p_wave_data);
			break;
		case advance_script_on_negative_state_ADDRESS:
			advance_script_on_negative_state(*p_object);
			break;
		case set_object_flag_and_step_timer_ADDRESS:
			set_object_flag_and_step_timer(*p_object);
			break;
		case advance_object_timer_ADDRESS:
			advance_object_timer(*p_object);
			break;
		case count_down_object_repeat_timer_ADDRESS:
			count_down_object_repeat_timer(*p_object);
			break;
		case dispatch_rider_state_machine_ADDRESS:
			dispatch_rider_state_machine(*p_object, p_speed_x, p_return_value, p_speed_y, p_speed_z, p_speeds, p_wave_data);
			break;
		case dispatch_object_state_machine_ADDRESS:
			dispatch_object_state_machine(*p_object, p_speed_x, p_speed_y, p_speed_z, p_speeds, p_wave_data, p_tile_pointer);
			break;
		case enemy_init_from_data_ADDRESS:
			enemy_init_from_data(*p_object, p_speed_x, p_wave_data);
			break;
		case dispatch_rider_phase_ADDRESS:
			dispatch_rider_phase(*p_object, p_speed_x, p_return_value, p_speed_y, p_speed_z, p_speeds, p_wave_data);
			break;
		case update_rider_main_state_ADDRESS:
			update_rider_main_state(*p_object, p_speed_x, p_return_value, p_extra_value, p_speed_y, p_speed_z, p_speeds, p_wave_data, p_tile_pointer);
			break;
		case dispatch_hit_effect_state_ADDRESS:
			dispatch_hit_effect_state(*p_object, p_speed_x, p_speed_y, p_speed_z, p_speeds, p_wave_data, p_tile_pointer);
			break;
		case advance_object_data_pointer_ADDRESS:
			advance_object_data_pointer(*p_object);
			break;
		case init_object_sprite_group_ADDRESS:
			*p_wave_data = init_object_sprite_group(*p_object);
			break;
		case setup_enemy_group_ADDRESS:
			*p_wave_data = setup_enemy_group(*p_object);
			break;
		case spawn_group_from_data_ADDRESS:
			spawn_group_from_data(command_offset, *p_object, p_speed_y, p_wave_data);
			break;
		case check_group_x_bounds_ADDRESS:
			*p_wave_data = check_group_x_bounds(*p_wave_data, *p_object);
			break;
		case check_group_x_and_advance_ADDRESS:
			*p_wave_data = check_group_x_and_advance(*p_wave_data, *p_object);
			break;
		case store_nearest_player_for_script_slot_ADDRESS:
			store_nearest_player_for_script_slot(*p_object, p_speed_x, p_speed_y, p_speed_z, p_speeds, p_wave_data);
			break;
		case group_check_member_flag_ADDRESS:
			group_check_member_flag(*p_object);
			break;
		case spawn_group_facing_player_ADDRESS:
			spawn_group_facing_player(*p_object, p_speeds, p_wave_data);
			break;
		case clear_group_member_flags_ADDRESS:
			clear_group_member_flags(*p_object);
			break;
		case group_check_member_flag_no_advance_ADDRESS:
			group_check_member_flag_no_advance(*p_object);
			break;
		case start_animation_from_script_ADDRESS:
			start_animation_from_script(*p_object);
			break;
		case set_object_script_flag_ADDRESS:
			set_object_script_flag(*p_object);
			break;
		case clear_object_flag_with_delay_ADDRESS:
			clear_object_flag_with_delay(*p_object);
			break;
		case clear_flag_advance_script_ADDRESS:
			clear_flag_advance_script(*p_object);
			break;
		case stagger_group_spacing_ADDRESS:
			stagger_group_spacing(*p_object, p_speeds, p_wave_data);
			break;
		case load_delay_and_count_down_ADDRESS:
			load_delay_and_count_down(*p_object);
			break;
		case update_sprite_direction_frame_ADDRESS:
			update_sprite_direction_frame(*p_object, p_speeds, p_wave_data);
			break;
		case dispatch_rider_physics_state_ADDRESS:
			dispatch_rider_physics_state(*p_object, p_speed_x, p_speed_y, p_speed_z, p_speeds, p_wave_data, p_tile_pointer);
			break;
		case route_rider_collision_state_ADDRESS:
			route_rider_collision_state(*p_object, p_speed_x, p_speed_y, p_speed_z, p_speeds, p_wave_data, p_tile_pointer);
			break;
		case dispatch_enemy_action_state_ADDRESS:
			dispatch_enemy_action_state(*p_object, p_speed_x, p_speed_y, p_speed_z, p_speeds, p_wave_data, p_tile_pointer);
			break;
		case dispatch_rider_state_collision_ADDRESS:
			dispatch_rider_state_collision(*p_object, p_speed_x, p_speed_y, p_speed_z, p_speeds, p_wave_data, p_tile_pointer);
			break;
		}
	} while ((object_script_continue & 1u) != 0u);
}

/* Loads the object's current animation frame: finds its data in the animations table by the animation
   number, then runs the animation stream (step_object_part_animation) for each of the object's parts,
   which are consecutive object slots. */
void apply_object_frame(uint32_t *p_flags, uint32_t *p_value, uint32_t *p_extra, uint32_t *p_extra_two, uint32_t *p_extra_three, uint32_t *p_extra_four, uint32_t *p_extra_five, uint32_t *p_object, uint32_t *p_data, uint32_t *p_frame_object, uint32_t *p_extra_six, uint32_t *p_extra_seven)
{
	uint32_t animation_data_pointer = 0, left_caller = 0;
	uint16_t parts_left = 0;
	uint32_t animations = 0;

	memory_sp = memory_sp - 4u;
	if (OBJECT(*p_object)->flags == 0u)
	{
		memory_sp = memory_sp + 4u;
		return;
	}
	animations = OBJECT(*p_object)->animations;
	animation_data_pointer = animations;
	if (animations == 0u)
	{
		memory_sp = memory_sp + 4u;
		return;
	}
	*p_data = ANIMATION_POINTERS(animation_data_pointer + (OBJECT(*p_object)->animation) * 0x4u);
	stage_script_place = *p_data;
	*p_flags = (*p_flags & ~0xFFu) | OBJECT(*p_object)->animation_flags;
	OBJECT(*p_object)->script_end &= ~0xFu;
	*p_value = OBJECT(*p_object)->parts;
	probe_y_0_15 = (uint16_t)(*p_value - 1u);
	*p_frame_object = *p_object;
	do
	{
		left_caller = 0u;
		step_object_part_animation(p_flags, p_value, p_extra, p_extra_two, p_extra_three, p_extra_four, p_extra_five, p_object, p_data, p_frame_object, p_extra_six, p_extra_seven, &left_caller);
		if (left_caller != 0u)
		{
			return;
		}
		parts_left = probe_y_0_15 - 1u;
		probe_y_0_15 = parts_left;
		*p_frame_object += 0x80u;
	} while (parts_left != 0xFFFFu);
	memory_sp = memory_sp + 4u;
}

/* Steps one part's animation: counts the frame time down and, when it runs out, reads the next entry of
   the animation stream; a frame is loaded with parse_stage_object_frame, while a command entry can
   switch animation, set the part's fields, call one of the stream handlers or jump in the stream. */
void step_object_part_animation(uint32_t *p_saved_d0, uint32_t *p_saved_d1, uint32_t *p_saved_d2, uint32_t *p_saved_d3, uint32_t *p_saved_d4, uint32_t *p_saved_d5, uint32_t *p_saved_d6, uint32_t *p_object, uint32_t *p_saved_a3, uint32_t *p_layer, uint32_t *p_stream_pointer, uint32_t *p_saved_a6, uint32_t *p_left_caller)
{
	uint8_t frame_time = 0;
	uint32_t frame_word_address = 0, frame_data_pointer = 0, flags_halfword = 0, jump_target = 0;

	memory_sp = memory_sp - 4u;
	if ((*p_saved_d0 & 8u) == 0u)
	{
		OBJECT(*p_object)->animation_flags |= 8u;
		*p_saved_a3 = (*p_saved_a3 & ~0xFFFFu) | (stage_script_place & 0xFFFFu);
		frame_word_address = *p_saved_a3;
		*p_saved_a3 += 2u;
		stage_script_place = *p_saved_a3;
		if ((int16_t)mem_read16(frame_word_address) >= 0)
		{
			OBJECT(*p_layer)->animation_flags = 8u;
			*p_saved_a3 -= 2u;
			frame_data_pointer = *p_saved_a3;
			*p_saved_a3 += 4u;
			stage_script_place = *p_saved_a3;
			OBJECT(*p_layer)->frame = mem_read32(frame_data_pointer) & 0xFFFFFFu;
			OBJECT(*p_layer)->frame_time = 1u;
		}
	}
	if ((OBJECT(*p_layer)->animation_flags & 4u) != 0u || OBJECT(*p_layer)->frame_time == 0u)
	{
		if ((OBJECT(*p_layer)->animation_flags & 3u) != 0u)
		{
			memory_sp = memory_sp + 4u;
			parse_stage_object_frame(*p_object, *p_layer, p_saved_d3, p_saved_d5, p_saved_d6, p_stream_pointer, p_saved_a6);
			return;
		}
		memory_sp = memory_sp + 4u;
	}
	else
	{
		frame_time = OBJECT(*p_layer)->frame_time;
		OBJECT(*p_layer)->frame_time = frame_time - 1u;
		if (frame_time != 1u)
		{
			if ((OBJECT(*p_layer)->animation_flags & 3u) != 0u)
			{
				memory_sp = memory_sp + 4u;
				parse_stage_object_frame(*p_object, *p_layer, p_saved_d3, p_saved_d5, p_saved_d6, p_stream_pointer, p_saved_a6);
				return;
			}
			memory_sp = memory_sp + 4u;
		}
		else
		{
			*p_saved_a6 = OBJECT(*p_layer)->frame;
			for (;;)
			{
				*p_saved_d3 = (*p_saved_d3 & ~0xFFu) | mem_read8(*p_saved_a6);
				(*p_saved_a6)++;
				*p_saved_d2 = (*p_saved_d2 & ~0xFFu) | mem_read8(*p_saved_a6);
				second_probe_x_0_15 = (second_probe_x_0_15 & ~0xFFu) | (*p_saved_d2 & 0xFFu);
				(*p_saved_a6)++;
				if ((uint8_t)*p_saved_d3 != 0u)
				{
					OBJECT(*p_layer)->part_animation = *p_saved_d2;
					OBJECT(*p_layer)->frame_time = *p_saved_d3;
					OBJECT(*p_layer)->frame = *p_saved_a6;
					parse_stage_object_frame(*p_object, *p_layer, p_saved_d3, p_saved_d5, p_saved_d6, p_stream_pointer, p_saved_a6);
					memory_sp = memory_sp + 4u;
					break;
				}
				OBJECT(*p_object)->script_end |= *p_saved_d2 & 7u;
				if ((*p_saved_d2 & 8u) != 0u)
				{
					OBJECT(*p_object)->animation = mem_read16(*p_saved_a6);
					OBJECT(*p_object)->animation_flags = 0u;
					memory_sp = memory_sp + 8u;
					*p_saved_a6 += 2u;
					apply_object_frame(p_saved_d0, p_saved_d1, p_saved_d2, p_saved_d3, p_saved_d4, p_saved_d5, p_saved_d6, p_object, p_saved_a3, p_layer, p_stream_pointer, p_saved_a6);
					*p_left_caller = 1u;
					break;
				}
				if ((*p_saved_d2 & 0x10u) != 0u)
				{
					flags_halfword = mem_read16(*p_saved_a6);
					OBJECT(*p_layer)->flags = (uint8_t)(flags_halfword >> 8u);
					OBJECT(*p_layer)->contact_mask = (uint8_t)flags_halfword;
					*p_saved_a6 += 2u;
					OBJECT(*p_layer)->draw_order = mem_read8(*p_saved_a6);
					(*p_saved_a6)++;
					OBJECT(*p_layer)->frame_extra = mem_read8(*p_saved_a6);
					(*p_saved_a6)++;
					OBJECT(*p_layer)->scale = mem_read16(*p_saved_a6);
					*p_saved_a6 += 2u;
					if ((OBJECT(*p_layer)->contact_mask & 0x80u) != 0u)
					{
						OBJECT(*p_layer)->box_width = (OBJECT(*p_layer)->box_width & 0xFF00u) | (mem_read8(*p_saved_a6) & 0xFFu);
						(*p_saved_a6)++;
						OBJECT(*p_layer)->record_pointer = (OBJECT(*p_layer)->record_pointer & 0xFF00FFFFu) | ((mem_read8(*p_saved_a6) & 0xFFu) << 16u);
						(*p_saved_a6)++;
					}
					if ((OBJECT(*p_layer)->contact_mask & 0x40u) != 0u)
					{
						OBJECT(*p_layer)->box_offset_x = (OBJECT(*p_layer)->box_offset_x & 0xFF00u) | (mem_read8(*p_saved_a6) & 0xFFu);
						(*p_saved_a6)++;
						OBJECT(*p_layer)->box_offset_y = (OBJECT(*p_layer)->box_offset_y & 0xFF00u) | (mem_read8(*p_saved_a6) & 0xFFu);
						(*p_saved_a6)++;
					}
					if ((OBJECT(*p_layer)->contact_mask & 0xC0u) != 0u)
					{
						OBJECT(*p_layer)->health = mem_read16(*p_saved_a6);
						*p_saved_a6 += 2u;
					}
					OBJECT(*p_layer)->sprite_zoom_x = 0u;
					OBJECT(*p_layer)->sprite_mirror = 0u;
				}
				if ((*p_saved_d2 & 0x20u) != 0u)
				{
					*p_saved_a6 += 4u;
					*p_saved_d0 = (*p_saved_d0 & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
					mem_write32(memory_sp - 0x2Cu, *p_saved_d0);
					*p_saved_d1 = (*p_saved_d1 & ~0xFFFFu) | (probe_y_0_15 & 0xFFFFu);
					mem_write32(memory_sp - 0x28u, *p_saved_d1);
					*p_saved_d2 = (*p_saved_d2 & ~0xFF00u) | (second_probe_x_0_15 & 0xFF00u);
					mem_write32(memory_sp - 0x24u, *p_saved_d2);
					*p_saved_d3 = (*p_saved_d3 & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
					mem_write32(memory_sp - 0x20u, *p_saved_d3);
					*p_saved_d4 = (*p_saved_d4 & ~0xFFFFu) | (probe_tile_kind_0_15 & 0xFFFFu);
					mem_write32(memory_sp - 0x1Cu, *p_saved_d4);
					mem_write32(memory_sp - 0x18u, *p_object);
					mem_write32(memory_sp - 0x14u, nearby_player);
					mem_write32(memory_sp - 0x10u, script_arguments);
					*p_saved_a3 = (*p_saved_a3 & ~0xFFFFu) | (stage_script_place & 0xFFFFu);
					mem_write32(memory_sp - 0xCu, *p_saved_a3);
					mem_write32(memory_sp - 8u, *p_layer);
					mem_write32(memory_sp - 4u, *p_stream_pointer);
					*p_left_caller = 0u;
					memory_sp = memory_sp - 0x2Cu;
					jump_target = mem_read32(*p_saved_a6 - 4u);
					switch (jump_target)
					{
					case frame_command_remove_object_ADDRESS:
						frame_command_remove_object(*p_object);
						break;
					case frame_command_set_sprite_zoom_ADDRESS:
						frame_command_set_sprite_zoom(*p_layer, p_stream_pointer, p_saved_a6);
						break;
					case frame_command_set_animation_flags_ADDRESS:
						*p_saved_a6 = frame_command_set_animation_flags(*p_layer, *p_saved_a6);
						break;
					case frame_command_clear_animation_flags_ADDRESS:
						*p_saved_a6 = frame_command_clear_animation_flags(*p_layer, *p_saved_a6);
						break;
					case frame_command_enable_hitting_and_being_hit_ADDRESS:
						frame_command_enable_hitting_and_being_hit(*p_layer);
						break;
					case frame_command_disable_hitting_and_being_hit_ADDRESS:
						frame_command_disable_hitting_and_being_hit(*p_layer);
						break;
					case frame_command_enable_being_hit_ADDRESS:
						frame_command_enable_being_hit(*p_layer);
						break;
					case frame_command_disable_being_hit_type_48_ADDRESS:
						frame_command_disable_being_hit_type_48(*p_layer);
						break;
					case frame_command_enable_hitting_ADDRESS:
						frame_command_enable_hitting(*p_layer);
						break;
					case frame_command_freeze_sprite_drift_ADDRESS:
						frame_command_freeze_sprite_drift(*p_layer);
						break;
					case frame_command_resume_sprite_drift_ADDRESS:
						frame_command_resume_sprite_drift(*p_layer);
						break;
					case frame_command_keep_sprite_offsets_ADDRESS:
						frame_command_keep_sprite_offsets(*p_layer);
						break;
					case frame_command_keep_sprite_scale_ADDRESS:
						frame_command_keep_sprite_scale(*p_layer);
						break;
					case frame_command_move_object_by_deltas_ADDRESS:
						*p_saved_a6 = frame_command_move_object_by_deltas(*p_object, *p_saved_a6);
						break;
					case frame_command_move_sprite_by_deltas_ADDRESS:
						*p_saved_a6 = frame_command_move_sprite_by_deltas(*p_layer, *p_saved_a6);
						break;
					case frame_command_play_sound_ADDRESS:
						frame_command_play_sound(p_stream_pointer, p_saved_a6);
						break;
					case frame_command_play_boss_sound_and_skip_link_ADDRESS:
						frame_command_play_boss_sound_and_skip_link(p_saved_d5, p_stream_pointer, p_saved_a6);
						break;
					case frame_command_set_sprite_mirror_ADDRESS:
						*p_saved_a6 = frame_command_set_sprite_mirror(*p_layer, *p_saved_a6);
						break;
					case frame_command_set_draw_order_ADDRESS:
						*p_saved_a6 = frame_command_set_draw_order(*p_layer, *p_saved_a6);
						break;
					case frame_command_ignore_colour_hold_ADDRESS:
						frame_command_ignore_colour_hold(*p_layer);
						break;
					case frame_command_obey_colour_hold_ADDRESS:
						frame_command_obey_colour_hold(*p_layer);
						break;
					case frame_command_set_four_part_base_offsets_ADDRESS:
						frame_command_set_four_part_base_offsets(*p_object, p_saved_d6, p_stream_pointer, p_saved_a6);
						break;
					case frame_command_set_five_part_base_offsets_ADDRESS:
						frame_command_set_five_part_base_offsets(*p_object, p_saved_d6, p_stream_pointer, p_saved_a6);
						break;
					case frame_command_clear_five_part_base_offsets_ADDRESS:
						frame_command_clear_five_part_base_offsets(*p_object);
						break;
					case frame_command_jump_by_part_animation_ADDRESS:
						frame_command_jump_by_part_animation(p_saved_d0, p_saved_d1, p_saved_d2, p_saved_d3, p_saved_d4, p_saved_d5, p_saved_d6, p_object, p_saved_a3, p_layer, p_stream_pointer, p_saved_a6, p_left_caller);
						break;
					case frame_command_set_two_part_base_offsets_ADDRESS:
						frame_command_set_two_part_base_offsets(*p_object, p_saved_d6, p_stream_pointer, p_saved_a6);
						break;
					case frame_command_unmirror_and_raise_colour_override_ADDRESS:
						frame_command_unmirror_and_raise_colour_override(*p_object, *p_layer);
						break;
					case frame_command_raise_colour_override_ADDRESS:
						frame_command_raise_colour_override(*p_layer);
						break;
					case frame_command_lower_colour_override_ADDRESS:
						frame_command_lower_colour_override(*p_layer);
						break;
					case frame_command_spawn_type_minus_71_child_ADDRESS:
						frame_command_spawn_type_minus_71_child(*p_object, p_saved_d0, p_saved_d3, p_saved_d4, p_saved_d5, p_saved_d6, p_saved_a3, p_layer, p_stream_pointer);
						break;
					case frame_command_copy_link_byte_to_colour_override_ADDRESS:
						frame_command_copy_link_byte_to_colour_override(*p_object, *p_layer);
						break;
					case frame_command_play_sound_and_clear_colour_override_ADDRESS:
						frame_command_play_sound_and_clear_colour_override(*p_layer, p_stream_pointer, p_saved_a6);
						break;
					case frame_command_clear_colour_override_ADDRESS:
						frame_command_clear_colour_override(*p_layer);
						break;
					case frame_command_disable_being_hit_ADDRESS:
						frame_command_disable_being_hit(*p_layer);
						break;
					case frame_command_turn_three_parts_around_ADDRESS:
						*p_saved_d0 = frame_command_turn_three_parts_around(*p_saved_d0, *p_object);
						break;
					case frame_command_attach_layer_beside_object_ADDRESS:
						*p_saved_d0 = frame_command_attach_layer_beside_object(*p_saved_d0, *p_object, *p_layer);
						break;
					case frame_command_set_draw_order_by_facing_ADDRESS:
						frame_command_set_draw_order_by_facing(*p_object, *p_layer);
						break;
					case frame_command_copy_draw_order_from_object_ADDRESS:
						frame_command_copy_draw_order_from_object(*p_object, *p_layer);
						break;
					case frame_command_raise_object_and_set_parts_colour_and_draw_order_ADDRESS:
						*p_saved_d0 = frame_command_raise_object_and_set_parts_colour_and_draw_order(*p_saved_d0, *p_object);
						break;
					case frame_command_set_parts_colour_and_draw_order_ADDRESS:
						*p_saved_d0 = frame_command_set_parts_colour_and_draw_order(*p_saved_d0, *p_object);
						break;
					case frame_command_spawn_rose_children_ADDRESS:
						frame_command_spawn_rose_children(*p_object, p_saved_d0, p_saved_d3, p_saved_d4, p_saved_d5, p_saved_d6, p_saved_a3, p_layer, p_stream_pointer);
						break;
					}
					if (*p_left_caller != 0u)
					{
						*p_left_caller = 0u;
						break;
					}
					*p_saved_d0 = mem_read32(memory_sp);
					probe_x_8_15 = *p_saved_d0;
					*p_saved_d1 = mem_read32(memory_sp + 4u);
					probe_y_0_15 = *p_saved_d1;
					*p_saved_d2 = mem_read32(memory_sp + 8u);
					second_probe_x_0_15 = *p_saved_d2;
					*p_saved_d3 = mem_read32(memory_sp + 0xCu);
					probe_tile_number_8_15 = *p_saved_d3;
					*p_saved_d4 = mem_read32(memory_sp + 0x10u);
					probe_tile_kind_0_15 = *p_saved_d4;
					*p_object = mem_read32(memory_sp + 0x14u);
					nearby_player = mem_read32(memory_sp + 0x18u);
					script_arguments = mem_read32(memory_sp + 0x1Cu);
					*p_saved_a3 = mem_read32(memory_sp + 0x20u);
					stage_script_place = *p_saved_a3;
					*p_layer = mem_read32(memory_sp + 0x24u);
					*p_stream_pointer = mem_read32(memory_sp + 0x28u);
					memory_sp = memory_sp + 0x2Cu;
				}
				if ((*p_saved_d2 & 0x40u) == 0u)
				{
					if ((*p_saved_d2 & 0x80u) != 0u)
						OBJECT(*p_layer)->animation_flags |= 4u;
					*p_saved_d3 = mem_read8(*p_saved_a6);
					(*p_saved_a6)++;
					*p_saved_d2 = (*p_saved_d2 & ~0xFFu) | mem_read8(*p_saved_a6);
					second_probe_x_0_15 = (second_probe_x_0_15 & ~0xFFu) | (*p_saved_d2 & 0xFFu);
					(*p_saved_a6)++;
					OBJECT(*p_layer)->part_animation = *p_saved_d2;
					OBJECT(*p_layer)->frame_time = *p_saved_d3;
					OBJECT(*p_layer)->frame = *p_saved_a6;
					parse_stage_object_frame(*p_object, *p_layer, p_saved_d3, p_saved_d5, p_saved_d6, p_stream_pointer, p_saved_a6);
					memory_sp = memory_sp + 4u;
					break;
				}
				*p_saved_a6 = mem_read32(*p_saved_a6);
			}
		}
	}
}

/* Loads one animation frame's data for an object part: the number of directions and the direction facing
   its angle (mirrored when needed), then the sprite flags, colour, sprite code, scale, sprite offsets
   and the hitbox size and offsets for that direction, advancing the data pointer. */
void parse_stage_object_frame(uint32_t level_data, uint32_t object, uint32_t *p_frame_offset, uint32_t *p_extra_offset, uint32_t *p_flags, uint32_t *p_next_data, uint32_t *p_last_block)
{
	uint8_t angle_direction_value = 0, direction_count = 0, directions = 0, sprite_flags = 0;
	uint16_t box_height = 0, box_offset_x = 0, box_width = 0, direction_offset = 0, direction_stride = 0, directions_2 = 0, double_stride = 0, extra_offset = 0, flag_slot_offset = 0, flags_field_offset = 0, sprite_offset_x = 0, sprite_offset_y = 0;
	uint32_t a6 = 0, frame_data_pointer = 0, frame_record_cursor = 0, object_data_cursor = 0;
	uint8_t directions_raw = 0, directions_3 = 0, colour_override = 0, colour_override_2 = 0;
	uint32_t flags_field_address = 0, flags_field_address_2 = 0;

	OBJECT(object)->animation_flags &= ~1u;
	*p_next_data = mem_read32(ANIMATION_POINTERS(OBJECT(level_data)->animations + (int16_t)(0u - ((OBJECT(object)->animation_flags & 0x10u) >> 2)) - 0x4u) + (OBJECT(object)->part_animation << 2));
	directions_raw = mem_read8(*p_next_data);
	directions = directions_raw;
	(*p_next_data)++;
	if ((int8_t)directions_raw < 0)
		directions = (uint8_t)(0u - directions);
	OBJECT(object)->directions = directions;
	OBJECT(object)->angle_offset = mem_read8(*p_next_data);
	directions_3 = OBJECT(object)->directions;
	direction_count = directions_3;
	(*p_next_data)++;
	if (directions_3 != 0u)
	{
		frame_data_pointer = direction_steps_ADDRESS + (uint16_t)(direction_count << 1);
		angle_direction_value = OBJECT(object)->angle;
		if (OBJECT(level_data)->mirrored != 0u)
			angle_direction_value = (uint8_t)(0u - angle_direction_value);
		*p_flags = (*p_flags & ~0xFFu) | DIRECTION_STEP(frame_data_pointer)->angle_shift;
		OBJECT(object)->direction = m68k_shift(M68K_LSR, (uint8_t)(angle_direction_value - OBJECT(object)->angle_offset + DIRECTION_STEP(frame_data_pointer)->half_step), *p_flags & 0x3Fu, 0u, 8);
	}
	*p_frame_offset = OBJECT(object)->direction;
	direction_offset = (uint16_t)(*p_frame_offset << 1);
	extra_offset = (uint16_t)(direction_offset << 1);
	if ((int8_t)mem_read8(*p_next_data - 2u) < 0)
	{
		directions_2 = OBJECT(object)->directions;
		direction_stride = (uint16_t)(directions_2 << 1);
		double_stride = (uint16_t)(direction_stride << 1);
		sprite_flags = mem_read8(*p_next_data + *p_frame_offset);
		if (OBJECT(level_data)->mirrored != 0u)
			sprite_flags ^= 0x10u;
		OBJECT(object)->sprite_flags = sprite_flags;
		*p_next_data += directions_2;
		a6 = *p_next_data;
		flags_field_offset = 0x19u;
		*p_flags = (*p_flags & ~0xFFu) | OBJECT(object)->combat_detail;
		if ((*p_flags & 0x10u) == 0u && (OBJECT(object)->contact_mask & 0x80u) == 0u && (OBJECT(object)->colour_hold != 0u || OBJECT(level_data)->colour_hold != 0u))
			flags_field_offset = 0xEu;
		if ((OBJECT(object)->animation_flags & 0x20u) != 0u)
			*p_flags = (*p_flags & ~0xFFu) | mem_read8(a6 + *p_frame_offset);
		else
		{
			colour_override = OBJECT(object)->colour_override;
			*p_flags = (*p_flags & ~0xFFu) | colour_override;
			if (colour_override == 0u)
				*p_flags = (*p_flags & ~0xFFu) | mem_read8(a6 + *p_frame_offset);
		}
		if ((OBJECT(level_data)->flags & 4u) != 0u)
		{
			flags_field_address = object + flags_field_offset;
			mem_write8(flags_field_address, mem_read8(flags_field_address) & 0x60u);
			*p_flags = *p_flags & ~0x60u;
			*p_flags = *p_flags | mem_read8(object + flags_field_offset);
		}
		mem_write8(object + flags_field_offset, *p_flags);
		*p_next_data += directions_2;
		OBJECT(object)->sprite_code = mem_read16(*p_next_data + direction_offset);
		*p_next_data += direction_stride;
		a6 = *p_next_data;
		if ((OBJECT(object)->animation_flags & 0x40u) == 0u)
			OBJECT(object)->scale = mem_read8(a6 + *p_frame_offset);
		*p_next_data += directions_2;
		OBJECT(object)->frame_extra = mem_read8(*p_next_data + *p_frame_offset);
		*p_next_data += directions_2;
		a6 = *p_next_data;
		if ((OBJECT(object)->animation_flags & 0x80u) == 0u)
		{
			sprite_offset_x = (uint16_t)(int8_t)mem_read8(a6 + direction_offset);
			if (OBJECT(level_data)->mirrored != 0u)
				sprite_offset_x = (uint16_t)(0u - sprite_offset_x);
			OBJECT(object)->sprite_offset_x = sprite_offset_x;
			sprite_offset_y = (uint16_t)(int8_t)mem_read8(a6 + 1u + direction_offset);
			OBJECT(object)->sprite_offset_y = sprite_offset_y;
			if (OBJECT(object)->scale != 0x20u)
			{
				fetch_x_offset_16_31 = 0u;
				*p_flags = OBJECT(object)->scale;
				OBJECT(object)->sprite_offset_y = ((int16_t)sprite_offset_y * *p_flags) >> 5;
				OBJECT(object)->sprite_offset_x = (OBJECT(object)->sprite_offset_x * *p_flags) >> 5;
			}
		}
		*p_next_data += direction_stride;
		if ((OBJECT(object)->sprite_flags & 0x40u) != 0u)
			OBJECT(object)->sprite_zoom_y = scale_table[OBJECT(object)->scale];
		*p_last_block = *p_next_data;
		box_width = mem_read8(*p_last_block + extra_offset);
		OBJECT(object)->box_width = box_width;
		box_height = mem_read8(*p_last_block + 1u + extra_offset);
		OBJECT(object)->box_height = box_height;
		box_offset_x = (uint16_t)(int8_t)mem_read8(*p_last_block + 2u + extra_offset);
		if (OBJECT(level_data)->mirrored != 0u)
			box_offset_x = (uint16_t)(0u - box_offset_x);
		OBJECT(object)->box_offset_x = box_offset_x;
		OBJECT(object)->box_offset_y = (int8_t)mem_read8(*p_last_block + 3u + extra_offset);
		*p_next_data += double_stride;
		second_probe_x_0_15 = double_stride;
		probe_tile_number_8_15 = *p_frame_offset;
		probe_tile_kind_0_15 = direction_offset;
		ground_distance_0_7 = extra_offset;
		fetch_x_offset_0_7 = *p_flags;
	}
	else
	{
		sprite_flags = mem_read8(mem_read32(*p_next_data) + *p_frame_offset);
		*p_next_data += 4u;
		if (OBJECT(level_data)->mirrored != 0u)
			sprite_flags ^= 0x10u;
		OBJECT(object)->sprite_flags = sprite_flags;
		object_data_cursor = mem_read32(*p_next_data);
		flag_slot_offset = 0x19u;
		*p_flags = (*p_flags & ~0xFFu) | OBJECT(object)->combat_detail;
		*p_next_data += 4u;
		if ((*p_flags & 0x10u) == 0u && (OBJECT(object)->contact_mask & 0x80u) == 0u && (OBJECT(object)->colour_hold != 0u || OBJECT(level_data)->colour_hold != 0u))
			flag_slot_offset = 0xEu;
		if ((OBJECT(object)->animation_flags & 0x20u) != 0u)
			*p_flags = (*p_flags & ~0xFFu) | mem_read8(object_data_cursor + *p_frame_offset);
		else
		{
			colour_override_2 = OBJECT(object)->colour_override;
			*p_flags = (*p_flags & ~0xFFu) | colour_override_2;
			if (colour_override_2 == 0u)
				*p_flags = (*p_flags & ~0xFFu) | mem_read8(object_data_cursor + *p_frame_offset);
		}
		if ((OBJECT(level_data)->flags & 4u) != 0u)
		{
			flags_field_address_2 = object + flag_slot_offset;
			mem_write8(flags_field_address_2, mem_read8(flags_field_address_2) & 0x60u);
			*p_flags = *p_flags & ~0x60u;
			*p_flags = *p_flags | mem_read8(object + flag_slot_offset);
		}
		mem_write8(object + flag_slot_offset, *p_flags);
		OBJECT(object)->sprite_code = mem_read16(mem_read32(*p_next_data) + direction_offset);
		*p_next_data += 4u;
		frame_record_cursor = mem_read32(*p_next_data);
		*p_next_data += 4u;
		if ((OBJECT(object)->animation_flags & 0x40u) == 0u)
			OBJECT(object)->scale = mem_read8(frame_record_cursor + *p_frame_offset);
		a6 = mem_read32(*p_next_data);
		*p_next_data += 4u;
		if ((OBJECT(object)->animation_flags & 0x80u) == 0u)
		{
			sprite_offset_x = (uint16_t)(int8_t)mem_read8(a6 + direction_offset);
			if (OBJECT(level_data)->mirrored != 0u)
				sprite_offset_x = (uint16_t)(0u - sprite_offset_x);
			OBJECT(object)->sprite_offset_x = sprite_offset_x;
			sprite_offset_y = (uint16_t)(int8_t)mem_read8(a6 + 1u + direction_offset);
			OBJECT(object)->sprite_offset_y = sprite_offset_y;
			if (OBJECT(object)->scale != 0x20u)
			{
				fetch_x_offset_16_31 = 0u;
				*p_flags = OBJECT(object)->scale;
				OBJECT(object)->sprite_offset_y = ((int16_t)sprite_offset_y * *p_flags) >> 5;
				OBJECT(object)->sprite_offset_x = (OBJECT(object)->sprite_offset_x * *p_flags) >> 5;
			}
		}
		if ((OBJECT(object)->sprite_flags & 0x40u) != 0u)
			OBJECT(object)->sprite_zoom_y = scale_table[OBJECT(object)->scale];
		OBJECT(object)->frame_extra = mem_read8(mem_read32(*p_next_data) + *p_frame_offset);
		*p_next_data += 4u;
		*p_last_block = mem_read32(*p_next_data);
		box_width = mem_read8(*p_last_block + extra_offset);
		OBJECT(object)->box_width = box_width;
		box_height = mem_read8(*p_last_block + 1u + extra_offset);
		OBJECT(object)->box_height = box_height;
		box_offset_x = (uint16_t)(int8_t)mem_read8(*p_last_block + 2u + extra_offset);
		*p_next_data += 4u;
		if (OBJECT(level_data)->mirrored != 0u)
			box_offset_x = (uint16_t)(0u - box_offset_x);
		OBJECT(object)->box_offset_x = box_offset_x;
		OBJECT(object)->box_offset_y = (int8_t)mem_read8(*p_last_block + 3u + extra_offset);
		probe_tile_number_8_15 = *p_frame_offset;
		probe_tile_kind_0_15 = direction_offset;
		ground_distance_0_7 = extra_offset;
		fetch_x_offset_0_7 = *p_flags;
	}
	*p_extra_offset = (*p_extra_offset & 0xFFFF0000u) | extra_offset;
}

/* Unused: Writes the given direction to the direction field of each of the object's parts, which are
   consecutive object slots counted by parts. */
void set_direction_of_every_part(uint8_t direction, uint32_t object)
{
	uint16_t count = 0;
	uint32_t member_pointer = 0;
	uint16_t members_remaining = 0;

	count = (uint16_t)(OBJECT(object)->parts - 1u);
	member_pointer = object;
	do
	{
		OBJECT(member_pointer)->direction = direction;
		members_remaining = count - 1u;
		count = members_remaining;
		member_pointer += 0x80u;
	} while (members_remaining != 0xFFFFu);
}

/* Unused: Recomputes the object's direction from its angle and angle_offset with the direction steps
   table and, when it differs from the direction field, stores it and sets bit 0 of animation_flags. */
void recompute_direction_from_angle_and_flag_frame_reparse(uint32_t object)
{
	uint8_t direction = 0, direction_count = 0;
	uint32_t member_base = 0, table_entry_pointer = 0;
	uint8_t direction_raw = 0;

	member_base = object;
	direction_raw = OBJECT(member_base)->directions;
	direction_count = direction_raw;
	if (direction_raw != 0u)
	{
		table_entry_pointer = direction_steps_ADDRESS + (uint16_t)(direction_count << 1);
		direction = m68k_shift(M68K_LSR, (uint8_t)(OBJECT(member_base)->angle - OBJECT(member_base)->angle_offset + DIRECTION_STEP(table_entry_pointer)->half_step), DIRECTION_STEP(table_entry_pointer)->angle_shift & 0x3Fu, 0u, 8);
		if (direction != OBJECT(member_base)->direction)
		{
			OBJECT(member_base)->animation_flags |= 1u;
			OBJECT(member_base)->direction = direction;
		}
	}
}

/* Unused: Sets bit 0 of animation_flags in each of the object's parts, which are consecutive object
   slots counted by parts. */
void flag_every_part_for_frame_reparse(uint32_t object)
{
	uint16_t count = 0;
	uint32_t member_pointer = 0;
	uint16_t members_remaining = 0;

	count = (uint16_t)(OBJECT(object)->parts - 1u);
	member_pointer = object;
	do
	{
		OBJECT(member_pointer)->animation_flags |= 1u;
		members_remaining = count - 1u;
		count = members_remaining;
		member_pointer += 0x80u;
	} while (members_remaining != 0xFFFFu);
}

/* Clears bit 2 of animation_flags in each of the object's parts (the bit that makes
   step_object_part_animation hold the frame), so their animation runs again. */
void clear_group_bullet_active(uint32_t object)
{
	uint16_t count = 0;
	uint32_t object_2 = 0;
	uint16_t slots_remaining = 0;

	object_2 = object;
	count = (uint16_t)(OBJECT(object)->parts - 1u);
	do
	{
		OBJECT(object_2)->animation_flags &= ~4u;
		slots_remaining = count - 1u;
		count = slots_remaining;
		object_2 += 0x80u;
	} while (slots_remaining != 0xFFFFu);
}

/* Resets the object by clearing its flags, contact_mask, rest_y, sprite_control, frame_extra and
   draw_order fields to zero. */
void frame_command_remove_object(uint32_t object)
{
	OBJECT(object)->flags = 0u;
	OBJECT(object)->contact_mask = 0u;
	OBJECT(object)->rest_y = 0u;
	OBJECT(object)->sprite_control = 0u;
	OBJECT(object)->frame_extra = 0u;
	OBJECT(object)->draw_order = 0u;
}

/* Reads two bytes from the stream, looks each up in scale_table and stores them as the object's
   sprite_zoom_x and sprite_zoom_y. */
void frame_command_set_sprite_zoom(uint32_t object, uint32_t *p_scale_table_pointer, uint32_t *p_data_pointer)
{
	*p_scale_table_pointer = scale_table_ADDRESS;
	OBJECT(object)->sprite_zoom_x = scale_table[mem_read8(*p_data_pointer)];
	(*p_data_pointer)++;
	OBJECT(object)->sprite_zoom_y = scale_table[mem_read8(*p_data_pointer)];
	(*p_data_pointer)++;
}

/* ORs a 16-bit mask from the stream into the object's animation_flags and advances the stream pointer by
   two. */
uint32_t frame_command_set_animation_flags(uint32_t object, uint32_t flag_data)
{
	OBJECT(object)->animation_flags |= mem_read16(flag_data);
	flag_data += 2u;
	return flag_data;
}

/* Clears in the object's animation_flags the bits of a 16-bit mask read from the stream and advances the
   stream pointer by two. */
uint32_t frame_command_clear_animation_flags(uint32_t object, uint32_t flag_data)
{
	OBJECT(object)->animation_flags &= ~mem_read16(flag_data);
	flag_data += 2u;
	return flag_data;
}

/* Sets bits 6 and 7 of the object's combat field. */
void frame_command_enable_hitting_and_being_hit(uint32_t object)
{
	OBJECT(object)->combat |= 0xC0u;
}

/* Clears bits 6 and 7 of the object's combat field. */
void frame_command_disable_hitting_and_being_hit(uint32_t object)
{
	OBJECT(object)->combat &= 0x3Fu;
}

/* Sets bit 7 of the object's combat field. */
void frame_command_enable_being_hit(uint32_t object)
{
	OBJECT(object)->combat |= 0x80u;
}

/* Clears bit 7 of the object's combat field. */
void frame_command_disable_being_hit_type_48(uint32_t object)
{
	OBJECT(object)->combat &= 0x7Fu;
}

/* Sets bit 6 of the object's combat field. */
void frame_command_enable_hitting(uint32_t object)
{
	OBJECT(object)->combat |= 0x40u;
}

/* Sets bit 6 of the object's flags field. */
void frame_command_freeze_sprite_drift(uint32_t object)
{
	OBJECT(object)->flags |= 0x40u;
}

/* Clears bit 6 of the object's flags field. */
void frame_command_resume_sprite_drift(uint32_t object)
{
	OBJECT(object)->flags &= 0xBFu;
}

/* Sets bit 7 of the object's animation_flags. */
void frame_command_keep_sprite_offsets(uint32_t object)
{
	OBJECT(object)->animation_flags |= 0x80u;
}

/* Sets bit 6 of the object's animation_flags. */
void frame_command_keep_sprite_scale(uint32_t object)
{
	OBJECT(object)->animation_flags |= 0x40u;
}

/* Reads two signed bytes from the stream and adds them to the object's x and y, returning the stream
   pointer advanced by two. */
uint32_t frame_command_move_object_by_deltas(uint32_t object, uint32_t data_pointer)
{
	OBJECT(object)->x += (int8_t)mem_read8(data_pointer);
	data_pointer++;
	OBJECT(object)->y += (int8_t)mem_read8(data_pointer);
	data_pointer++;
	return data_pointer;
}

/* Reads two signed bytes from the stream and adds them to the layer's sprite_x and sprite_y, returning
   the stream pointer advanced by two. */
uint32_t frame_command_move_sprite_by_deltas(uint32_t layer, uint32_t stream)
{
	OBJECT(layer)->sprite_x += (int8_t)mem_read8(stream);
	stream++;
	OBJECT(layer)->sprite_y += (int8_t)mem_read8(stream);
	stream++;
	return stream;
}

/* Reads a sound command word from the stream, plays its low byte through queue_or_play_sound and
   advances the stream pointer by two. */
void frame_command_play_sound(uint32_t *p_stream_read, uint32_t *p_stream_write)
{
	uint8_t sound_byte = 0;

	sound_byte = mem_read16(*p_stream_write);
	*p_stream_read = *p_stream_write + 2u;
	queue_or_play_sound(sound_byte, *p_stream_write);
	*p_stream_write = *p_stream_read;
}

/* Reads a sound command word from the stream, plays its low byte through queue_or_play_sound, resets the
   sprite write position and advances the stream pointer by six. */
void frame_command_play_boss_sound_and_skip_link(uint32_t *p_sprite_write_position, uint32_t *p_data_pointer, uint32_t *p_stream_data)
{
	uint8_t sound_byte = 0;

	sound_byte = mem_read16(*p_stream_data);
	*p_data_pointer = *p_stream_data + 2u;
	queue_or_play_sound(sound_byte, *p_stream_data);
	*p_data_pointer += 4u;
	*p_sprite_write_position = return_zero_in_ground_distance();
	*p_stream_data = *p_data_pointer;
}

/* Reads a word from the stream, stores its low byte as the layer's sprite_mirror and advances the stream
   pointer by two. */
uint32_t frame_command_set_sprite_mirror(uint32_t layer, uint32_t stream)
{
	OBJECT(layer)->sprite_mirror = mem_read16(stream);
	stream += 2u;
	return stream;
}

/* Reads a word from the stream, stores its low byte as the layer's draw_order and advances the stream
   pointer by two. */
uint32_t frame_command_set_draw_order(uint32_t layer, uint32_t stream)
{
	OBJECT(layer)->draw_order = mem_read16(stream);
	stream += 2u;
	return stream;
}

/* Sets bit 7 of the layer's contact_mask. */
void frame_command_ignore_colour_hold(uint32_t layer)
{
	OBJECT(layer)->contact_mask |= 0x80u;
}

/* Clears bit 7 of the layer's contact_mask. */
void frame_command_obey_colour_hold(uint32_t layer)
{
	OBJECT(layer)->contact_mask &= 0x7Fu;
}

/* Reads a word from the stream, multiplies it by four to index the offset table and writes base_offset_x
   of the layer and of the objects 2, 3 and 4 slots after it (when the layer's animation is 11 all four
   get that entry, otherwise the last two get the entry after it). */
void frame_command_set_four_part_base_offsets(uint32_t layer, uint32_t *p_result, uint32_t *p_table, uint32_t *p_stream)
{
	uint16_t result = 0;

	*p_table = part_wobble_offset_pairs_ADDRESS;
	result = (uint16_t)(mem_read16(*p_stream) << 2);
	*p_stream += 2u;
	if (OBJECT(layer)->animation == 0xBu)
	{
		OBJECT(layer)->base_offset_x = TABLE16(part_wobble_offset_pairs, (uint32_t)(int16_t)result);
		OBJECT(layer + 0x100u)->base_offset_x = TABLE16(part_wobble_offset_pairs, (uint32_t)(int16_t)result);
		OBJECT(layer + 0x180u)->base_offset_x = TABLE16(part_wobble_offset_pairs, (uint32_t)(int16_t)result);
		OBJECT(layer + 0x200u)->base_offset_x = TABLE16(part_wobble_offset_pairs, (uint32_t)(int16_t)result);
		fetch_x_offset_0_7 = result;
	}
	else
	{
		OBJECT(layer)->base_offset_x = TABLE16(part_wobble_offset_pairs, (uint32_t)(int16_t)result);
		OBJECT(layer + 0x100u)->base_offset_x = TABLE16(part_wobble_offset_pairs, (uint32_t)(int16_t)result);
		OBJECT(layer + 0x180u)->base_offset_x = TABLE16(part_wobble_offset_pairs, 0x2u + (uint32_t)(int16_t)result);
		OBJECT(layer + 0x200u)->base_offset_x = TABLE16(part_wobble_offset_pairs, 0x2u + (uint32_t)(int16_t)result);
		fetch_x_offset_0_7 = result;
	}
	*p_result = (*p_result & 0xFFFF0000u) | result;
}

/* Reads a word from the stream, multiplies it by four to index the offset table and writes base_offset_x
   of the object and of the objects 6, 7, 8 and 9 slots after it (when the object's animation is 10 all
   five get that entry, otherwise the last three get the entry after it). */
void frame_command_set_five_part_base_offsets(uint32_t object, uint32_t *p_scroll_index, uint32_t *p_table_address, uint32_t *p_data_stream)
{
	uint16_t scroll_index = 0;

	*p_table_address = part_wobble_offset_pairs_ADDRESS;
	scroll_index = (uint16_t)(mem_read16(*p_data_stream) << 2);
	*p_data_stream += 2u;
	if (OBJECT(object)->animation == 0xAu)
	{
		OBJECT(object)->base_offset_x = TABLE16(part_wobble_offset_pairs, (uint32_t)(int16_t)scroll_index);
		OBJECT(object + 0x300u)->base_offset_x = TABLE16(part_wobble_offset_pairs, (uint32_t)(int16_t)scroll_index);
		OBJECT(object + 0x380u)->base_offset_x = TABLE16(part_wobble_offset_pairs, (uint32_t)(int16_t)scroll_index);
		OBJECT(object + 0x400u)->base_offset_x = TABLE16(part_wobble_offset_pairs, (uint32_t)(int16_t)scroll_index);
		OBJECT(object + 0x480u)->base_offset_x = TABLE16(part_wobble_offset_pairs, (uint32_t)(int16_t)scroll_index);
		fetch_x_offset_0_7 = scroll_index;
	}
	else
	{
		OBJECT(object)->base_offset_x = TABLE16(part_wobble_offset_pairs, (uint32_t)(int16_t)scroll_index);
		OBJECT(object + 0x300u)->base_offset_x = TABLE16(part_wobble_offset_pairs, (uint32_t)(int16_t)scroll_index);
		OBJECT(object + 0x380u)->base_offset_x = TABLE16(part_wobble_offset_pairs, 0x2u + (uint32_t)(int16_t)scroll_index);
		OBJECT(object + 0x400u)->base_offset_x = TABLE16(part_wobble_offset_pairs, 0x2u + (uint32_t)(int16_t)scroll_index);
		OBJECT(object + 0x480u)->base_offset_x = TABLE16(part_wobble_offset_pairs, 0x2u + (uint32_t)(int16_t)scroll_index);
		fetch_x_offset_0_7 = scroll_index;
	}
	*p_scroll_index = (*p_scroll_index & 0xFFFF0000u) | scroll_index;
}

/* Clears base_offset_x of the object and of the objects 6, 7, 8 and 9 slots after it. */
void frame_command_clear_five_part_base_offsets(uint32_t object)
{
	OBJECT(object)->base_offset_x = 0;
	OBJECT(object + 0x300u)->base_offset_x = 0;
	OBJECT(object + 0x380u)->base_offset_x = 0;
	OBJECT(object + 0x400u)->base_offset_x = 0;
	OBJECT(object + 0x480u)->base_offset_x = 0;
}

/* Looks up the frame data for the next part's part_animation, pops the saved script context off the
   stack, stores the frame's first two bytes and the data pointer into the saved object's frame state,
   and continues with parse_stage_object_frame. */
void frame_command_jump_by_part_animation(uint32_t *p_saved_program_counter, uint32_t *p_saved_status_register, uint32_t *p_saved_data, uint32_t *p_frame_offset, uint32_t *p_saved_return_address, uint32_t *p_extra_offset, uint32_t *p_object_flags, uint32_t *p_object, uint32_t *p_saved_link, uint32_t *p_saved_object, uint32_t *p_frame_data_ptr, uint32_t *p_frame_data, uint32_t *p_left_caller)
{
	uint8_t object_byte = 0;
	uint32_t frame_data_pointer = 0;

	frame_data_pointer = mem_read32(*p_frame_data) + (int16_t)((OBJECT(*p_object + 0x80u)->part_animation - 8u) << 1);
	*p_saved_program_counter = mem_read32(memory_sp);
	probe_x_8_15 = *p_saved_program_counter;
	*p_saved_status_register = mem_read32(memory_sp + 4u);
	probe_y_0_15 = *p_saved_status_register;
	*p_saved_data = mem_read32(memory_sp + 8u);
	second_probe_x_0_15 = *p_saved_data;
	*p_saved_return_address = mem_read32(memory_sp + 0x10u);
	*p_object = mem_read32(memory_sp + 0x14u);
	nearby_player = mem_read32(memory_sp + 0x18u);
	script_arguments = mem_read32(memory_sp + 0x1Cu);
	*p_saved_link = mem_read32(memory_sp + 0x20u);
	stage_script_place = *p_saved_link;
	*p_saved_object = mem_read32(memory_sp + 0x24u);
	frame_data_pointer++;
	*p_saved_data = (*p_saved_data & ~0xFFu) | mem_read8(frame_data_pointer);
	second_probe_x_0_15 = (second_probe_x_0_15 & ~0xFFu) | (*p_saved_data & 0xFFu);
	object_byte = OBJECT(*p_object + 0x80u)->frame_time;
	memory_sp = memory_sp + 0x2Cu;
	frame_data_pointer++;
	OBJECT(*p_saved_object)->part_animation = *p_saved_data;
	OBJECT(*p_saved_object)->frame_time = object_byte;
	OBJECT(*p_saved_object)->frame = frame_data_pointer;
	parse_stage_object_frame(*p_object, *p_saved_object, p_frame_offset, p_extra_offset, p_object_flags, p_frame_data_ptr, p_frame_data);
	*p_left_caller = 1u;
	memory_sp = memory_sp + 4u;
}

/* Unused: Sets the object's byte at offset 0x36 to zero. */
void clear_terrain_flags_high_byte(uint32_t object)
{
	OBJECT(object)->terrain_flags &= 0xFFu;
}

/* Test mode setup: runs the handler picked by game_scene from a short table, which clears the display,
   clears the sprites, sets the layer values and then starts the menu. */
void dispatch_test_mode_setup_scene(void)
{
	uint32_t jump_target = 0;

	jump_target = code_table_0179e8[game_scene];
	switch (jump_target)
	{
	case clear_test_mode_display_ADDRESS:
		clear_test_mode_display();
		return;
	case clear_test_mode_sprites_ADDRESS:
		clear_test_mode_sprites();
		return;
	case apply_video_layer_settings_ADDRESS:
		apply_video_layer_settings();
		return;
	case start_test_menu_ADDRESS:
		start_test_menu();
		return;
	case run_test_main_menu_ADDRESS:
		run_test_main_menu();
		return;
	case run_wave_command_ADDRESS:
		run_wave_command();
		return;
	case run_coin_options_page_ADDRESS:
		run_coin_options_page();
		return;
	case run_rom_check_page_ADDRESS:
		run_rom_check_page();
		return;
	case run_screen_check_page_ADDRESS:
		run_screen_check_page();
		return;
	case run_color_check_page_ADDRESS:
		run_color_check_page();
		return;
	case run_io_check_page_ADDRESS:
		run_io_check_page();
		return;
	case dispatch_wave_editor_command_alt_ADDRESS:
		dispatch_wave_editor_command_alt();
		return;
	case queue_wave_command_job_ADDRESS:
		queue_wave_command_job();
		return;
	}
}

/* Test mode scene step: once the job queue is empty, sends sound board command 0xF9 with demo_sounds
   forced on, clears the display RAM and the scroll layer tiles, resets the scroll state and moves to the
   next scene. */
void clear_test_mode_display(void)
{
	uint8_t saved_demo_sounds = 0, sound_byte = 0;
	uint32_t cleared_byte_count = 0, ignored = 0, ignored_2 = 0;

	if (jobs_pending != 0u)
		return;
	game_scene++;
	saved_demo_sounds = demo_sounds;
	demo_sounds = 0xFFu;
	sound_byte = 0xF9u;
	send_sound_command_byte(sound_byte);
	demo_sounds = saved_demo_sounds;
	cleared_byte_count = clear_all_display_ram();
	clear_scroll_layer_tiles(cleared_byte_count);
	init_scroll_state(&ignored, &ignored_2);
}

/* Test mode scene step: moves to the next scene, zeroes the sprite RAM and queues job 7 (clears the tile
   layers) as pending. */
void clear_test_mode_sprites(void)
{
	uint16_t value = 0;

	game_scene++;
	clear_display_entry_table();
	jobs_pending++;
	value = 7u;
	enqueue_job_word(value);
}

/* Writes priority and tile configuration registers to set up the display layers, running once while a
   flag is clear. */
void apply_video_layer_settings(void)
{
	if (jobs_pending == 0u)
	{
		io_write8(PRIORITY_5C0709, 0x34u);
		io_write8(PRIORITY_5C0707, 0x2Cu);
		io_write8(TILES_603B00, 0x10u);
		io_write8(TILES_603E00, 0x32u);
		io_write8(PRIORITY_5C0713, 4u);
		io_write8(PRIORITY_5C0715, 0x25u);
		game_scene++;
	}
}

/* Test mode scene step: reads the dip switch settings, moves to the next mode step with the menu cursor
   on line 1 and clears mode_timer, game_scene, scene_timer and scene_step. */
void start_test_menu(void)
{
	uint32_t ignored = 0, ignored_2 = 0;

	read_settings_from_eeprom(&ignored, &ignored_2);
	mode_step = (mode_step & 0xFF00u) | ((uint8_t)mode_step + 1u & 0xFFu);
	test_menu_cursor = 1u;
	mode_timer = 0u;
	game_scene = 0u;
	scene_timer = 0u;
	scene_step = 0u;
	skip_wave_command();
}

/* An empty function that does nothing, present as a stub in the video setup area. */
void skip_wave_command(void)
{
}

/* Unused: Copies 32 longwords from a table in the program data into the work RAM block that starts at
   free_play. */
void load_default_settings_over_the_free_play_block(void)
{
	uint16_t count = 0;
	uint32_t table_cursor = 0, work_block_cursor = 0;
	uint16_t entries_remaining = 0;
	uint32_t work_block_entry_address = 0;

	work_block_cursor = free_play_ADDRESS;
	table_cursor = default_eeprom_image_ADDRESS;
	count = 0x1Fu;
	do
	{
		work_block_entry_address = work_block_cursor;
		work_block_cursor += 4u;
		mem_write32(work_block_entry_address, DEFAULT_EEPROM_BYTE_32(table_cursor));
		entries_remaining = count - 1u;
		count = entries_remaining;
		table_cursor += 4u;
	} while (entries_remaining != 0xFFFFu);
}

/* Test mode menu step: works out the player 1 controls newly pressed this frame, then runs the handler
   picked by game_scene from a table of the test screens, the main menu and the screens its eight lines
   lead to. */
void dispatch_test_mode_menu_scene(void)
{
	uint32_t jump_target = 0;

	compute_masked_value();
	jump_target = code_table_017aea[game_scene];
	switch (jump_target)
	{
	case clear_test_mode_display_ADDRESS:
		clear_test_mode_display();
		return;
	case clear_test_mode_sprites_ADDRESS:
		clear_test_mode_sprites();
		return;
	case apply_video_layer_settings_ADDRESS:
		apply_video_layer_settings();
		return;
	case start_test_menu_ADDRESS:
		start_test_menu();
		return;
	case run_test_main_menu_ADDRESS:
		run_test_main_menu();
		return;
	case run_wave_command_ADDRESS:
		run_wave_command();
		return;
	case run_coin_options_page_ADDRESS:
		run_coin_options_page();
		return;
	case run_rom_check_page_ADDRESS:
		run_rom_check_page();
		return;
	case run_screen_check_page_ADDRESS:
		run_screen_check_page();
		return;
	case run_color_check_page_ADDRESS:
		run_color_check_page();
		return;
	case run_io_check_page_ADDRESS:
		run_io_check_page();
		return;
	case dispatch_wave_editor_command_alt_ADDRESS:
		dispatch_wave_editor_command_alt();
		return;
	case queue_wave_command_job_ADDRESS:
		queue_wave_command_job();
		return;
	}
}

/* Stores in test_pressed_inputs the player 1 controls newly pressed this frame, those that changed since
   the last frame and are now down. */
void compute_masked_value(void)
{
	uint8_t current_input = 0;

	current_input = CONTROLS_BYTE(CONTROLS_BYTE_ADDRESS(0))->buttons;
	test_pressed_inputs = (CONTROLS_BYTE(CONTROLS_BYTE_ADDRESS(4))->buttons ^ current_input) & current_input;
}

/* Runs the test mode's main menu by scene_step: queue the job that clears the layers, draw the menu,
   then read the controls to move the cursor or open a screen. */
void run_test_main_menu(void)
{
	switch (scene_step)
	{
	case 1:
		draw_test_main_menu();
		return;
	case 2:
		handle_test_menu_input();
		return;
	case 0:
		advance_wave_counter_and_buffer();
		return;
	}
}

/* Once the job queue is empty, clears mode_timer and scene_timer, loads the menu's palette, queues the
   jobs that draw the menu's lines and the cursor line, and enqueues the sound board commands for the
   power-on sound and 0xF9. */
void draw_test_main_menu(void)
{
	uint8_t value_2 = 0;
	uint16_t cursor_line_job = 0, value = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, record = 0;

	if (jobs_pending != 0u)
		return;
	mode_timer = 0u;
	scene_timer = 0u;
	scene_step++;
	record = palette_record_00e19a_ADDRESS;
	copy_palette_from_record(record, &ignored, &ignored_2, &ignored_3);
	value = 0x1927u;
	enqueue_job_word(value);
	value = 0x1928u;
	enqueue_job_word(value);
	value = 0x192Au;
	enqueue_job_word(value);
	value = 0x192Cu;
	enqueue_job_word(value);
	value = 0x192Eu;
	enqueue_job_word(value);
	value = 0x1930u;
	enqueue_job_word(value);
	value = 0x1932u;
	enqueue_job_word(value);
	value = 0x1934u;
	enqueue_job_word(value);
	value = 0x1936u;
	enqueue_job_word(value);
	value_2 = 0xFAu;
	if (power_on_sound_setting != 0u)
		value_2 = 0xFBu;
	enqueue_sound_byte(value_2);
	value_2 = 0xF9u;
	enqueue_sound_byte(value_2);
	cursor_line_job = test_menu_cursor;
	cursor_line_job = (uint16_t)(((uint8_t)(cursor_line_job << 1) + 0x27u) | 0x1900u);
	enqueue_job_word(cursor_line_job);
}

/* Reads the controls newly pressed in the test menu: bit 4 opens the screen of the cursor's line by
   loading game_scene from test_menu_cursor, and the two direction bits move the cursor one line back or
   forward. */
void handle_test_menu_input(void)
{
	uint8_t command_bits = 0;

	command_bits = test_pressed_inputs & 0x1Cu;
	if ((command_bits & 0x10u) != 0u)
	{
		game_scene = test_menu_cursor;
		scene_step = 0u;
		return;
	}
	switch (command_bits & 0xCu)
	{
	case 0:
	case 12:
		skip_wave_command();
		return;
	case 4:
		move_test_cursor_back();
		return;
	case 8:
		move_test_cursor_forward();
		return;
	}
}

/* Moves the test menu's cursor one line back, wrapping from 1 to 8, and queues the jobs that draw the
   line it left and the line it moved to. */
void move_test_cursor_back(void)
{
	uint8_t command_value = 0;
	uint8_t cursor_before_move = 0;

	command_value = test_menu_cursor;
	cursor_before_move = test_menu_cursor;
	test_menu_cursor = cursor_before_move - 1u;
	if (cursor_before_move != 1u)
	{
		queue_test_cursor_jobs(command_value);
		return;
	}
	test_menu_cursor = 8u;
	queue_test_cursor_jobs(command_value);
}

/* Moves the test menu's cursor one line forward, wrapping from 8 to 1, and queues the jobs that draw the
   line it left and the line it moved to. */
void move_test_cursor_forward(void)
{
	uint8_t command_value = 0;

	command_value = test_menu_cursor;
	test_menu_cursor++;
	if (test_menu_cursor != 9u)
	{
		queue_test_cursor_jobs(command_value);
		return;
	}
	test_menu_cursor = 1u;
	queue_test_cursor_jobs(command_value);
}

/* Queues two screen jobs for the test menu, one built from the given previous cursor line and one from
   the current test_menu_cursor, for the line the cursor left and the line it moved to. */
void queue_test_cursor_jobs(uint16_t command_value)
{
	command_value = (uint16_t)(((uint8_t)(command_value << 1) + 0x26u) | 0x1900u);
	enqueue_job_word(command_value);
	command_value = (command_value & ~0xFFu) | test_menu_cursor;
	command_value = (uint16_t)((((command_value & ~0xFFu) | (uint8_t)(command_value << 1)) + 0x27u) | 0x1900u);
	enqueue_job_word(command_value);
}

/* Runs one step of one of the test mode's screens, waiting while the job queue is busy; otherwise it
   calls the step handler picked by scene_step from a table. */
void run_wave_command(void)
{
	uint32_t jump_target = 0;

	if (jobs_pending != 0u)
	{
		skip_wave_command();
		return;
	}
	jump_target = code_table_017c8c[scene_step];
	switch (jump_target)
	{
	case advance_wave_counter_and_buffer_ADDRESS:
		advance_wave_counter_and_buffer();
		return;
	case bump_wave_tick_counter_ADDRESS:
		bump_wave_tick_counter();
		return;
	case copy_settings_to_wave_block_ADDRESS:
		copy_settings_to_wave_block();
		return;
	case start_wave_loop_ADDRESS:
		start_wave_loop();
		return;
	case draw_game_option_lines_ADDRESS:
		draw_game_option_lines();
		return;
	case start_coin_options_page_ADDRESS:
		start_coin_options_page();
		return;
	case update_coin_options_page_ADDRESS:
		update_coin_options_page();
		return;
	case check_settings_changed_ADDRESS:
		check_settings_changed();
		return;
	case handle_save_prompt_input_ADDRESS:
		handle_save_prompt_input();
		return;
	case copy_edited_settings_to_use_ADDRESS:
		copy_edited_settings_to_use();
		return;
	case queue_settings_save_ADDRESS:
		queue_settings_save();
		return;
	case queue_settings_check_ADDRESS:
		queue_settings_check();
		return;
	case retry_or_finish_settings_save_ADDRESS:
		retry_or_finish_settings_save();
		return;
	case arm_page_exit_ADDRESS:
		arm_page_exit();
		return;
	case leave_page_when_timer_ends_ADDRESS:
		leave_page_when_timer_ends();
		return;
	case load_wave_palette_one_ADDRESS:
		load_wave_palette_one();
		return;
	case leave_page_on_button_ADDRESS:
		leave_page_on_button();
		return;
	case load_wave_palette_two_ADDRESS:
		load_wave_palette_two();
		return;
	case load_wave_palette_three_ADDRESS:
		load_wave_palette_three();
		return;
	case update_input_test_screen_ADDRESS:
		update_input_test_screen();
		return;
	case setup_sound_test_screen_ADDRESS:
		setup_sound_test_screen();
		return;
	case update_sound_test_ADDRESS:
		update_sound_test();
		return;
	}
}

/* Queues job 7 (clears the tile layers) as pending and moves to the next scene step. */
void advance_wave_counter_and_buffer(void)
{
	uint16_t value = 0;

	jobs_pending++;
	value = 7u;
	enqueue_job_word(value);
	scene_step++;
}

/* Moves to the next scene step and clears settings_changed. */
void bump_wave_tick_counter(void)
{
	scene_step++;
	settings_changed = 0u;
}

/* Moves to the next scene step and copies the 32 longwords of the block that starts at free_play into
   sound_wave_block(0). */
void copy_settings_to_wave_block(void)
{
	uint16_t count = 0;
	uint32_t dest_cursor = 0, source_cursor = 0;
	uint16_t entries_remaining = 0;
	uint32_t dest_address = 0;

	scene_step++;
	source_cursor = free_play_ADDRESS;
	dest_cursor = sound_wave_block_ADDRESS;
	count = 0x1Fu;
	do
	{
		dest_address = dest_cursor;
		dest_cursor += 4u;
		mem_write32(dest_address, mem_read32(source_cursor));
		entries_remaining = count - 1u;
		count = entries_remaining;
		source_cursor += 4u;
	} while (entries_remaining != 0xFFFFu);
}

/* Moves to the next scene step, puts the item cursor on line 0 and queues one screen job plus the two
   table jobs for item 0. */
void start_wave_loop(void)
{
	uint8_t wave_index = 0;
	uint16_t value = 0;

	scene_step++;
	test_item_cursor = 0u;
	value = 0x1940u;
	enqueue_job_word(value);
	wave_index = test_item_cursor;
	queue_game_options_cursor_jobs(wave_index);
}

/* Object script command: counts down the object's countdown_byte; when it runs out, loads the map block
   the script lists for the object's link index and moves the object to its next script position. */
void tick_wave_timer_and_load(uint32_t wave, uint32_t *p_table_base, uint32_t *p_column_count, uint32_t *p_row_count, uint32_t *p_copy_flags, uint32_t *p_tile_index, uint32_t *p_palette, uint32_t *p_source_data)
{
	uint8_t tile_offset = 0;
	uint32_t source_pointer = 0;
	uint8_t countdown_byte = 0;

	countdown_byte = OBJECT(wave)->countdown_byte;
	OBJECT(wave)->countdown_byte = countdown_byte - 1u;
	if (countdown_byte != 1u)
		return;
	source_pointer = mem_read32(SCRIPT_ARGUMENT_WORD_32(script_arguments) + ((uint8_t)OBJECT(wave)->link << 2));
	*p_palette = palettes_00fff0_ADDRESS;
	tile_offset = 0x20u;
	ground_distance_0_7 = 0u;
	script_arguments += 4u;
	load_wave_map_block(tile_offset, wave, p_table_base, p_column_count, p_row_count, p_copy_flags, p_tile_index, p_palette, p_source_data, &source_pointer);
	OBJECT(wave)->script_position++;
}

/* Reads the next wave command from the entity's command stream at the current index, parses it, and
   increments the command index for the next call. */
void advance_wave_command(uint32_t wave_entity, uint32_t *p_command_result, uint32_t *p_table_base, uint32_t *p_column_count, uint32_t *p_row_count, uint32_t *p_copy_flags, uint32_t *p_tile_index, uint32_t *p_source_data)
{
	uint32_t command_data = 0;

	*p_command_result = OBJECT(wave_entity)->counter;
	*p_command_result = (uint16_t)(*p_command_result << 2);
	command_data = mem_read32(SCRIPT_ARGUMENT_WORD_32(script_arguments) + *p_command_result);
	script_arguments += 4u;
	parse_wave_command(wave_entity, command_data, p_command_result, p_table_base, p_column_count, p_row_count, p_copy_flags, p_tile_index, p_source_data);
	OBJECT(wave_entity)->script_position++;
}

/* Decrements the wave entity's countdown counter and parses a wave command when the counter reaches one. */
void parse_delayed_wave_command(uint32_t wave_entity, uint32_t *p_table_base, uint32_t *p_column_count, uint32_t *p_row_count, uint32_t *p_copy_flags, uint32_t *p_copy_flags_2, uint32_t *p_tile_index, uint32_t *p_source_data)
{
	uint32_t link = 0;
	uint8_t countdown_byte = 0;

	countdown_byte = OBJECT(wave_entity)->countdown_byte;
	OBJECT(wave_entity)->countdown_byte = countdown_byte - 1u;
	if (countdown_byte != 1u)
		return;
	link = OBJECT(wave_entity)->link;
	parse_wave_command(wave_entity, link, p_table_base, p_column_count, p_row_count, p_copy_flags, p_copy_flags_2, p_tile_index, p_source_data);
}

/* Reads a wave command from the data stream, loads the map block, or ends the wave if the command is a
   terminator. */
void parse_wave_command(uint32_t wave, uint32_t command_data, uint32_t *p_table_base, uint32_t *p_column_count, uint32_t *p_row_count, uint32_t *p_copy_flags, uint32_t *p_tile_index, uint32_t *p_palette, uint32_t *p_source_data)
{
	uint8_t tile_offset = 0;

	*p_table_base = (*p_table_base & ~0xFFFFu) | mem_read16(command_data);
	OBJECT(wave)->countdown = *p_table_base;
	command_data += 2u;
	if ((uint8_t)*p_table_base == 0xFFu)
	{
		OBJECT(wave)->script_position++;
		probe_x_8_15 = *p_table_base;
		return;
	}
	*p_palette = (uint16_t)(int8_t)mem_read8(command_data);
	command_data++;
	tile_offset = (uint16_t)(int8_t)mem_read8(command_data);
	command_data++;
	ground_distance_0_7 = mem_read16(command_data);
	command_data += 2u;
	load_wave_map_block(tile_offset, wave, p_table_base, p_column_count, p_row_count, p_copy_flags, p_tile_index, p_palette, p_source_data, &command_data);
	OBJECT(wave)->link = command_data;
}

/* Reads the enemy's map offsets, combines them with the running tile offset, and loads a map block with
   copy flags set to two. */
void load_wave_map_block(uint8_t tile_offset, uint32_t enemy, uint32_t *p_table_base, uint32_t *p_column_count, uint32_t *p_row_count, uint32_t *p_copy_flags, uint32_t *p_tile_index, uint32_t *p_tile_offset_out, uint32_t *p_source_data_pointer, uint32_t *p_source_pointer)
{
	uint32_t saved_script_arguments = 0;

	saved_script_arguments = script_arguments;
	*p_tile_offset_out = (uint16_t)(*p_tile_offset_out + OBJECT(enemy)->x);
	tile_offset += OBJECT(enemy)->y;
	*p_tile_index = ground_distance_0_7 & 0xFFu;
	load_map_block_tiles_only(tile_offset, p_table_base, p_column_count, p_row_count, p_copy_flags, p_tile_index, p_tile_offset_out, p_source_data_pointer, p_source_pointer);
	script_arguments = saved_script_arguments;
}

/* Advances the object's script position once the camera has stopped and no boss is active. */
void advance_frame_if_running(uint32_t object)
{
	if (boss_active == 0u && camera_stopped != 0u)
		OBJECT(object)->script_position++;
}

/* Reads a table address from the script arguments, initialises a wave batch from it for the enemy, and
   advances the enemy's script position when the resulting wave mode is nonzero. */
void initialise_wave_from_enemy(uint32_t enemy, uint32_t *p_mode_out, uint32_t *p_y_position, uint32_t *p_speed_x, uint32_t *p_speed_y, uint32_t *p_speed_z, uint32_t *p_extend)
{
	uint32_t ignored = 0, ignored_2 = 0, mode_byte = 0, table_address = 0;
	uint32_t stack = 0;
	uint8_t wave_mode = 0;

	table_address = mem_read32(script_arguments);
	stack = script_arguments + 4u;
	initialise_wave_batch(enemy, table_address, &mode_byte, p_y_position, p_speed_x, p_speed_y, p_speed_z, &ignored, &ignored_2, p_extend);
	mode_byte = probe_x_0_7 & 0xFFu;
	script_arguments = stack;
	wave_mode = mode_byte & 0xFu;
	*p_mode_out = wave_mode;
	if (wave_mode != 0u)
		OBJECT(enemy)->script_position++;
}

/* Reads an offset word from the script arguments, advances the object's script position once if bit 4 of
   the byte at 0x39 plus that offset is set, clears that bit, then advances the script position once
   more. */
void clear_bit_four_advance_frame(uint32_t object)
{
	uint16_t flag_offset = 0;
	uint32_t flag_address = 0;

	flag_offset = SCRIPT_ARGUMENT_WORD(script_arguments);
	script_arguments += 2u;
	if ((mem_read8(object + 0x39u + (int16_t)flag_offset) & 0x10u) != 0u)
		OBJECT(object)->script_position++;
	flag_address = object + 0x39u + (int16_t)flag_offset;
	mem_write8(flag_address, mem_read8(flag_address) & 0xEFu);
	OBJECT(object)->script_position++;
}

/* Counts down the object's action time byte, loading it first from a table indexed by the difficulty
   rank when it is zero, and advances the script position when it reaches zero. */
void count_down_frame_delay(uint32_t object)
{
	uint8_t action_time_byte = 0;

	if (OBJECT(object)->action_time_byte == 0u)
	{
		OBJECT(object)->action_time_byte = TABLE8(rider_motion_records_71, 0x1u + (uint32_t)(int16_t)((uint32_t)(int8_t)difficulty_rank << 1));
		return;
	}
	action_time_byte = OBJECT(object)->action_time_byte;
	OBJECT(object)->action_time_byte = action_time_byte - 1u;
	if (action_time_byte == 1u)
		OBJECT(object)->script_position++;
}

/* Dispatches the object's state for a type 80 object to spawn it, update it, load the stage background,
   set walk or death states, check an explosion hit, or clear enemy slots. */
void dispatch_type_80_state(uint16_t state_index, uint32_t object, uint32_t *p_column_count, uint32_t *p_row_count, uint32_t *p_tile_number, uint32_t *p_collision_tile, uint32_t *p_tile_offset, uint32_t *p_spawn_type, uint32_t *p_source_data_pointer)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(type_minus_78_states, 0x18u + (uint32_t)(int16_t)state_index);
	switch (jump_target)
	{
	case spawn_type_80_with_activation_ADDRESS:
		*p_collision_tile = spawn_type_80_with_activation(object);
		break;
	case update_type_80_object_ADDRESS:
		update_type_80_object(object);
		break;
	case set_state_0x25_decrement_counter_ADDRESS:
		set_state_0x25_decrement_counter(object);
		break;
	case load_stage_background_ADDRESS:
		load_stage_background(object, p_column_count, p_row_count, p_tile_number, p_tile_offset, p_spawn_type, p_source_data_pointer);
		break;
	case set_enemy_walk_left_state_ADDRESS:
		set_enemy_walk_left_state(object);
		break;
	case set_enemy_death_state_ADDRESS:
		set_enemy_death_state(object);
		break;
	case check_explosion_hit_ADDRESS:
		check_explosion_hit(*p_tile_number, object, p_collision_tile, p_tile_offset, p_spawn_type, p_source_data_pointer);
		break;
	case clear_type_80_enemy_slots_ADDRESS:
		clear_type_80_enemy_slots(object);
		break;
	}
}

/* Dispatches a type-80 enemy's state to the matching handler, such as spawning, updating, walking left,
   or dying. */
void run_type_80_state_handler(uint16_t state_index, uint32_t object, uint32_t *p_column_count, uint32_t *p_row_count, uint32_t *p_copy_flags, uint32_t *p_result, uint32_t *p_tile_offset, uint32_t *p_source_data, uint32_t *p_target_slot)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(type_minus_79_states, 0x18u + (uint32_t)(int16_t)state_index);
	switch (jump_target)
	{
	case spawn_type_80_object_ADDRESS:
		*p_result = spawn_type_80_object(object);
		break;
	case update_type_80_object_ADDRESS:
		update_type_80_object(object);
		break;
	case set_state_0x25_decrement_counter_ADDRESS:
		set_state_0x25_decrement_counter(object);
		break;
	case load_stage_background_ADDRESS:
		load_stage_background(object, p_column_count, p_row_count, p_copy_flags, p_tile_offset, p_source_data, p_target_slot);
		break;
	case set_enemy_walk_left_state_ADDRESS:
		set_enemy_walk_left_state(object);
		break;
	case set_enemy_death_state_ADDRESS:
		set_enemy_death_state(object);
		break;
	case check_explosion_hit_ADDRESS:
		check_explosion_hit(*p_copy_flags, object, p_result, p_tile_offset, p_source_data, p_target_slot);
		break;
	case clear_type_80_enemy_slots_ADDRESS:
		clear_type_80_enemy_slots(object);
		break;
	}
}

/* Dispatches a flagged type-80 enemy's state to the matching handler, such as spawning with a flag,
   walking right, or dying. */
void run_type_80_flagged_state_handler(uint16_t state_index, uint32_t object, uint32_t *p_column_count, uint32_t *p_row_count, uint32_t *p_copy_flags, uint32_t *p_result, uint32_t *p_tile_offset, uint32_t *p_source_data, uint32_t *p_target_slot)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(type_minus_80_states, 0x18u + (uint32_t)(int16_t)state_index);
	switch (jump_target)
	{
	case spawn_type_80_with_flag_ADDRESS:
		*p_result = spawn_type_80_with_flag(object);
		break;
	case update_type_80_object_alt_ADDRESS:
		update_type_80_object_alt(object);
		break;
	case set_state_0x26_decrement_counter_ADDRESS:
		set_state_0x26_decrement_counter(object);
		break;
	case load_stage_background_ADDRESS:
		load_stage_background(object, p_column_count, p_row_count, p_copy_flags, p_tile_offset, p_source_data, p_target_slot);
		break;
	case set_enemy_walk_right_state_ADDRESS:
		set_enemy_walk_right_state(object);
		break;
	case set_enemy_death_state_ADDRESS:
		set_enemy_death_state(object);
		break;
	case check_explosion_hit_ADDRESS:
		check_explosion_hit(*p_copy_flags, object, p_result, p_tile_offset, p_source_data, p_target_slot);
		break;
	case clear_type_80_enemy_slots_ADDRESS:
		clear_type_80_enemy_slots(object);
		break;
	}
}

/* Sets the object's mirrored byte to 1 and initialises it as a type 80 object with animation 0x23. */
uint32_t spawn_type_80_with_activation(uint32_t object)
{
	uint8_t object_type = 0;

	OBJECT(object)->mirrored = 1u;
	object_type = 0x23u;
	return init_type_80_object(object_type, object);
}

/* Initialises the object as a type 80 object without changing any flags. */
uint32_t spawn_type_80_object(uint32_t object)
{
	uint8_t object_type = 0;

	object_type = 0x23u;
	return init_type_80_object(object_type, object);
}

/* Sets the object's sprite mirror byte to 1 and initialises it as a type 80 object with animation 0x24. */
uint32_t spawn_type_80_with_flag(uint32_t object)
{
	uint8_t object_type = 0;

	object_type = 0x24u;
	OBJECT(object)->sprite_mirror = 1u;
	return init_type_80_object(object_type, object);
}

/* Initialises a type 80 object with the given type, loads its sprite parts from the parts table, sets
   the animation timer, and advances the object state. */
uint32_t init_type_80_object(uint8_t object_type, uint32_t object)
{
	uint32_t data_pointer = 0, ignored = 0, parts_remaining = 0;

	OBJECT(object)->animations = common_type_minus_3_first_animation_ADDRESS;
	OBJECT(object)->animation = object_type;
	OBJECT(object)->draw_order = 0x10u;
	OBJECT(object + 0x80u)->draw_order = 0x10u;
	OBJECT(object + 0x100u)->draw_order = 0x10u;
	data_pointer = type_minus_80_parts_ADDRESS;
	load_object_data_from_table(object, &parts_remaining, &ignored, &data_pointer);
	OBJECT(object)->wait = 0xC0u;
	OBJECT(object)->state++;
	return parts_remaining;
}

/* Sets the flash flag and clears animation flags for a type 80 object, then checks if the active enemy
   is in state 1 and forces the object state to 0xFD. */
void update_type_80_object(uint32_t object)
{
	uint32_t enemy_object = 0;

	set_combat_flag_if_camera_stopped(object);
	clear_animation_flags_and_tick_timer(object);
	if (featured_object != 0u)
	{
		enemy_object = featured_object;
		nearby_player = enemy_object;
		if ((uint8_t)(OBJECT(enemy_object)->link >> 16u) == 1u)
			OBJECT(object)->state = 0xFDu;
	}
}

/* Sets the object's combat byte to 0x40 once the camera has stopped. */
void set_combat_flag_if_camera_stopped(uint32_t object)
{
	if (camera_stopped != 0u)
		OBJECT(object)->combat = 0x40u;
}

/* Sets the flash flag and clears the animation flag for a type 80 object, then checks if the active
   enemy is in state 1 and forces the object state to 0xFD. */
void update_type_80_object_alt(uint32_t object)
{
	uint32_t enemy_object = 0;

	set_combat_flag_if_camera_stopped(object);
	clear_anim_flag_and_tick_timer(object);
	if (featured_object != 0u)
	{
		enemy_object = featured_object;
		nearby_player = enemy_object;
		if ((uint8_t)(OBJECT(enemy_object)->link >> 16u) == 1u)
			OBJECT(object)->state = 0xFDu;
	}
}

/* Unless the object's wait is below its health, lowers wait by 0x20, clearing animation flag bit 2 on
   the object when wait is 0xC0 and on the object two slots later on every call. */
void clear_animation_flags_and_tick_timer(uint32_t object)
{
	uint16_t wait = 0;

	wait = OBJECT(object)->wait;
	if (wait < OBJECT(object)->health)
		return;
	if (wait == 0xC0u)
		OBJECT(object)->animation_flags &= ~4u;
	OBJECT(object + 0x100u)->animation_flags &= ~4u;
	OBJECT(object)->wait -= 0x20u;
}

/* Unless the object's wait is below its health, lowers wait by 0x20, clearing animation flag bit 2 on
   the next object when wait is 0xC0. */
void clear_anim_flag_and_tick_timer(uint32_t object)
{
	uint16_t wait = 0;

	wait = OBJECT(object)->wait;
	if (wait < OBJECT(object)->health)
		return;
	if (wait == 0xC0u)
		OBJECT(object + 0x80u)->animation_flags &= ~4u;
	OBJECT(object)->wait -= 0x20u;
}

/* Sets the object's animation to 0x25, clears its animation flags and steps its state back by one. */
void set_state_0x25_decrement_counter(uint32_t object)
{
	OBJECT(object)->animation = 0x25u;
	OBJECT(object)->animation_flags = 0u;
	OBJECT(object)->state--;
}

/* Sets the object's animation to 0x26, clears its animation flags and steps its state back by one. */
void set_state_0x26_decrement_counter(uint32_t object)
{
	OBJECT(object)->animation = 0x26u;
	OBJECT(object)->animation_flags = 0u;
	OBJECT(object)->state--;
}

/* Marks the featured object's byte 0x41 as 1, loads three map blocks from fixed data for the stage
   background and sets the object's state to 0xFA. */
void load_stage_background(uint32_t object, uint32_t *p_column_count, uint32_t *p_row_count, uint32_t *p_copy_flags, uint32_t *p_table_index, uint32_t *p_tile_offset, uint32_t *p_source_data_pointer)
{
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0, source_pointer = 0, tile_index = 0, tile_offset = 0;

	OBJECT(featured_object)->link = (OBJECT(featured_object)->link & 0xFF00FFFFu) | 0x10000u;
	source_pointer = stage_background_map_header_ADDRESS;
	tile_index = 0xC8u;
	tile_offset = 0x20u;
	load_map_block_attributes_only(source_pointer, &ignored, &ignored_2, &ignored_3, &ignored_4, &ignored_5, &tile_index, &tile_offset, &ignored_6);
	source_pointer = stage_background_map_header_2_ADDRESS;
	tile_index = 0xC8u;
	tile_offset = 0xE0u;
	load_map_block_attributes_only(source_pointer, &ignored, &ignored_2, &ignored_3, &ignored_4, &ignored_5, &tile_index, &tile_offset, &ignored_6);
	source_pointer = stage_background_map_header_2_ADDRESS;
	*p_tile_offset = 0x128u;
	tile_offset = 0xE0u;
	load_map_block_attributes_only(source_pointer, &ignored, p_column_count, p_row_count, p_copy_flags, p_table_index, p_tile_offset, &tile_offset, p_source_data_pointer);
	OBJECT(object)->state = 0xFAu;
}

/* Sets the enemy's animation to the left-walk frames, clears its action flag, and decrements its state
   timer. */
void set_enemy_walk_left_state(uint32_t enemy)
{
	OBJECT(enemy)->animation = 0x27u;
	OBJECT(enemy)->animation_flags = 0u;
	OBJECT(enemy)->state--;
}

/* Sets the enemy's animation to the right-walk frames, clears its action flag, and decrements its state
   timer. */
void set_enemy_walk_right_state(uint32_t enemy)
{
	OBJECT(enemy)->animation = 0x28u;
	OBJECT(enemy)->animation_flags = 0u;
	OBJECT(enemy)->state--;
}

/* Steps the enemy's state back by one, sets bit 7 of its combat byte, gives it an upward y acceleration,
   sets the draw order of its three sprite parts to 0x40 and sets its wait to 8. */
void set_enemy_death_state(uint32_t enemy)
{
	OBJECT(enemy)->state--;
	OBJECT(enemy)->combat |= 0x80u;
	OBJECT(enemy)->y_acceleration = -0x30;
	OBJECT(enemy)->draw_order = 0x40u;
	OBJECT(enemy + 0x80u)->draw_order = 0x40u;
	OBJECT(enemy + 0x100u)->draw_order = 0x40u;
	OBJECT(enemy)->wait = 8u;
}

/* Keeps the object's y clamped and, once its wait has counted down (or at once when it is zero), tests
   it against the ground; on landing it moves y to the ground, clears its velocities and its three parts'
   animation flag bit 2, steps its state back and sets attack to 4. */
void check_explosion_hit(uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t ground_found = 0, ignored = 0;
	uint32_t y_position = 0;
	uint8_t wait = 0;

	limit_object_fall_speed(object);
	if (OBJECT(object)->wait != 0u)
	{
		wait = OBJECT(object)->wait;
		OBJECT(object)->wait = wait - 1u;
		if (wait == 1u)
		{
			*p_y_position = 0u;
			fetch_x_offset_0_7 = 0u;
			fetch_x_offset_16_31 = 0u;
			y_position = palettes_00fff0_ADDRESS;
			check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, p_y_position, &y_position, p_target_slot, &ground_found, &ignored);
			probe_tile_kind_0_15 = *p_collision_tile;
			if (ground_found && (probe_tile_kind_0_15 & 0x800u) == 0u)
			{
				*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
				OBJECT(object)->y += *p_y_distance;
				clear_object_velocities(object);
				OBJECT(object)->animation_flags &= ~4u;
				OBJECT(object + 0x80u)->animation_flags &= ~4u;
				OBJECT(object + 0x100u)->animation_flags &= ~4u;
				OBJECT(object)->state--;
				OBJECT(object)->attack = 4u;
			}
		}
		return;
	}
	*p_y_position = 0u;
	fetch_x_offset_0_7 = 0u;
	fetch_x_offset_16_31 = 0u;
	y_position = palettes_00fff0_ADDRESS;
	check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, p_y_position, &y_position, p_target_slot, &ground_found, &ignored);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (ground_found && (probe_tile_kind_0_15 & 0x800u) == 0u)
	{
		*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		OBJECT(object)->y += *p_y_distance;
		clear_object_velocities(object);
		OBJECT(object)->animation_flags &= ~4u;
		OBJECT(object + 0x80u)->animation_flags &= ~4u;
		OBJECT(object + 0x100u)->animation_flags &= ~4u;
		OBJECT(object)->state--;
		OBJECT(object)->attack = 4u;
	}
}

/* Clears the enemy slot table for the object when its animation flag bit 2 is set. */
void clear_type_80_enemy_slots(uint32_t object)
{
	if ((OBJECT(object)->animation_flags & 4u) == 0u)
		return;
	clear_enemy_slot_table(object);
}

/* Dispatches the wave entity's current state to the matching handler, which initialises the object,
   finds a nearby sprite, spawns a batch of enemies, or scrolls the background. */
void dispatch_wave_state_handler(uint16_t state, uint32_t object, uint32_t *p_result, uint32_t *p_flags, uint32_t *p_tile_index, uint32_t *p_tile_index_2, uint32_t *p_tile_offset, uint32_t *p_source_data, uint32_t *p_source_data_2)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(type_minus_81_states, 0x8u + (uint32_t)(int16_t)state);
	switch (jump_target)
	{
	case init_type_81_object_ADDRESS:
		*p_tile_index_2 = init_type_81_object(object);
		return;
	case find_sprite_in_window_if_close_ADDRESS:
		find_sprite_in_window_if_close(object, p_tile_index, p_tile_offset, p_source_data, p_source_data_2);
		return;
	case spawn_wave_batch_three_ADDRESS:
		spawn_wave_batch_three(object, p_tile_index, p_tile_index_2, p_tile_offset, p_source_data, p_source_data_2);
		return;
	case start_wave_scroll_sequence_ADDRESS:
		start_wave_scroll_sequence(object, p_result, p_flags, p_tile_index, p_tile_offset, p_source_data, p_source_data_2);
		return;
	}
}

/* Initialises a type 81 object with type 0x29, loads its sprite parts from the parts table, and advances
   the object state. */
uint32_t init_type_81_object(uint32_t object)
{
	uint32_t data_pointer = 0, ignored = 0, parts_remaining = 0;

	OBJECT(object)->animations = common_type_minus_3_first_animation_ADDRESS;
	OBJECT(object)->animation = 0x29u;
	OBJECT(object)->draw_order = 2u;
	OBJECT(object + 0x80u)->draw_order = 2u;
	OBJECT(object + 0x100u)->draw_order = 2u;
	data_pointer = type_minus_81_parts_ADDRESS;
	load_object_data_from_table(object, &parts_remaining, &ignored, &data_pointer);
	OBJECT(object)->state++;
	return parts_remaining;
}

/* Finds a visible sprite in the object's window if the object is close enough to the screen edge, and
   copies the results back. */
void find_sprite_in_window_if_close(uint32_t object, uint32_t *p_y_range, uint32_t *p_x_range, uint32_t *p_y_distance, uint32_t *p_sprite_slot)
{
	uint32_t window = 0;

	if (X_BETWEEN(OBJECT(object)->x, PAST_LEFT(0x70), PAST_RIGHT(8)))
	{
		window = object;
		find_visible_sprite_in_window(window, p_y_range, p_x_range, p_y_distance, p_sprite_slot);
	}
}

/* Sets the entity's wait to 12, marks a boss as active, spawns three wave entities from child scripts
   and steps the entity's state back by one. */
void spawn_wave_batch_three(uint32_t entity, uint32_t *p_wave_data, uint32_t *p_speed_x, uint32_t *p_speed_y, uint32_t *p_speed_z, uint32_t *p_object_pointer)
{
	uint32_t entity_2 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, table_address = 0;

	OBJECT(entity)->wait = 0xCu;
	boss_death_cleanup = 1u;
	boss_active = 1u;
	table_address = child_script_02503e_ADDRESS;
	entity_2 = entity;
	spawn_wave_from_entity(entity_2, &ignored, p_wave_data, p_speed_x, p_speed_y, p_speed_z, &ignored_2, &ignored_3, &ignored_4, &table_address);
	table_address = wave_batch_three_child_type_minus_96_x_32_y_minus_64_ADDRESS;
	entity_2 = entity;
	spawn_wave_from_entity(entity_2, &ignored, p_wave_data, p_speed_x, p_speed_y, p_speed_z, &ignored_2, &ignored_3, &ignored_4, &table_address);
	table_address = wave_batch_three_child_type_minus_96_x_64_y_minus_96_ADDRESS;
	entity_2 = entity;
	spawn_wave_from_entity(entity_2, &ignored, p_wave_data, p_speed_x, p_speed_y, p_speed_z, &ignored_2, &ignored_3, p_object_pointer, &table_address);
	OBJECT(entity)->state--;
}

/* Ticks the wave timer and, when it expires, scrolls the background, loads the map block, clears the
   enemy table, and flashes sprites. */
void start_wave_scroll_sequence(uint32_t wave, uint32_t *p_result, uint32_t *p_flags, uint32_t *p_tile_index, uint32_t *p_tile_index_2, uint32_t *p_tile_offset, uint32_t *p_source_data)
{
	uint8_t colour = 0, tile_offset = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0, source_pointer = 0, tile_offset_out = 0;
	uint8_t wait = 0;

	wait = OBJECT(wave)->wait;
	OBJECT(wave)->wait = wait - 1u;
	if (wait != 1u)
		return;
	source_pointer = wave_scroll_map_header_ADDRESS;
	tile_offset_out = 0u;
	tile_offset = 0x10u;
	scroll_map_block(tile_offset, wave, source_pointer, &ignored, &ignored_2, &ignored_3, &tile_offset_out, &ignored_4);
	source_pointer = wave_map_block_header_ADDRESS;
	*p_tile_offset = 0x60u;
	tile_offset = 0xD0u;
	load_wave_map_block(tile_offset, wave, &ignored_5, &ignored_6, &ignored, p_tile_index, p_tile_index_2, p_tile_offset, p_source_data, &source_pointer);
	clear_enemy_slot_table(wave);
	boss_death_cleanup = 0u;
	colour = 1u;
	second_probe_x_0_15 = 0x20u;
	*p_flags = 0x20u;
	*p_result = flash_four_player_sprites(colour, *p_flags);
}

/* Writes a colour into the x acceleration high byte of the second part of each active player object in
   the four player slots, and ORs the given flags into the layer A scroll flags. */
uint32_t flash_four_player_sprites(uint8_t colour, uint8_t flags)
{
	uint32_t count = 0, object = 0;
	uint16_t sprites_remaining = 0;

	count = 3u;
	object = SPRITE_RAM + 0x1C80u;
	do
	{
		if (OBJECT(object)->flags != 0u)
			OBJECT(object + 0x80u)->x_acceleration = (OBJECT(object + 0x80u)->x_acceleration & 0xFFu) | ((colour & 0xFFu) << 8u);
		object += 0x300u;
		sprites_remaining = count - 1u;
		count = sprites_remaining;
	} while (sprites_remaining != 0xFFFFu);
	layer_a_scroll_flags |= flags;
	nearby_player = object;
	probe_y_0_15 = count;
	return count;
}

/* Adds the object's horizontal and vertical scroll offsets to the tile position and loads a map block
   with source data for a scrolling background section. */
void scroll_map_block(uint32_t tile_offset, uint32_t object, uint32_t source_pointer, uint32_t *p_row_count, uint32_t *p_copy_flags, uint32_t *p_table_index, uint32_t *p_tile_offset_out, uint32_t *p_source_data_pointer)
{
	uint32_t ignored = 0, ignored_2 = 0;

	*p_tile_offset_out = (uint16_t)(*p_tile_offset_out + OBJECT(object)->x);
	tile_offset = (uint16_t)(tile_offset + OBJECT(object)->y);
	load_map_block_attributes_only(source_pointer, &ignored, &ignored_2, p_row_count, p_copy_flags, p_table_index, p_tile_offset_out, &tile_offset, p_source_data_pointer);
}

/* Dispatches a type 82 object's state through its handler table, calling init, sprite search, wave
   spawn, countdown, or slot clear. */
void dispatch_type_82_handler(uint16_t state_index, uint32_t object, uint32_t *p_flash_result, uint32_t *p_flash_flags, uint32_t *p_y_range, uint32_t *p_spawn_result, uint32_t *p_x_range, uint32_t *p_y_distance, uint32_t *p_sprite_slot)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(type_minus_82_states, 0xCu + (uint32_t)(int16_t)state_index);
	switch (jump_target)
	{
	case init_type_82_object_ADDRESS:
		*p_spawn_result = init_type_82_object(object);
		return;
	case find_sprite_in_window_ADDRESS:
		find_sprite_in_window(object, p_y_range, p_x_range, p_y_distance, p_sprite_slot);
		return;
	case spawn_wave_batch_two_ADDRESS:
		spawn_wave_batch_two(object, p_y_range, p_spawn_result, p_x_range, p_y_distance, p_sprite_slot);
		return;
	case countdown_load_scroll_map_ADDRESS:
		countdown_load_scroll_map(object, p_flash_result, p_flash_flags, p_y_range, p_x_range, p_y_distance, p_sprite_slot);
		return;
	case clear_enemy_slots_if_flag_ADDRESS:
		clear_enemy_slots_if_flag(object);
		return;
	}
}

/* Initialises a type 82 object with animation 0x2A: adds the layer A base-to-current y scroll difference
   to its y, stores it as the shared object, loads its four sprite parts from the parts table and
   advances its state. */
uint32_t init_type_82_object(uint32_t object)
{
	uint32_t data_pointer = 0, ignored = 0, parts_remaining = 0;

	OBJECT(object)->y += (uint16_t)(layer_a_base_y >> 16u) - (uint16_t)(layer_a_y >> 16u);
	shared_object = object;
	OBJECT(object)->animations = common_type_minus_3_first_animation_ADDRESS;
	OBJECT(object)->animation = 0x2Au;
	OBJECT(object)->draw_order = 2u;
	OBJECT(object + 0x80u)->draw_order = 2u;
	OBJECT(object + 0x100u)->draw_order = 2u;
	OBJECT(object + 0x180u)->draw_order = 2u;
	data_pointer = type_minus_82_parts_ADDRESS;
	load_object_data_from_table(object, &parts_remaining, &ignored, &data_pointer);
	OBJECT(object)->state++;
	return parts_remaining;
}

/* Finds a visible sprite matching the object's window criteria and copies the y range, x range, y
   distance, and sprite slot back to the caller. */
void find_sprite_in_window(uint32_t object, uint32_t *p_y_range, uint32_t *p_x_range, uint32_t *p_y_distance, uint32_t *p_sprite_slot)
{
	uint32_t window = 0;

	window = object;
	find_visible_sprite_in_window(window, p_y_range, p_x_range, p_y_distance, p_sprite_slot);
}

/* Sets the entity's wait to 12, marks a boss as active, spawns two wave entities from child scripts and
   steps the entity's state back by one. */
void spawn_wave_batch_two(uint32_t entity, uint32_t *p_wave_data, uint32_t *p_speed_x, uint32_t *p_speed_y, uint32_t *p_speed_z, uint32_t *p_object_pointer)
{
	uint32_t entity_2 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, table_address = 0;

	OBJECT(entity)->wait = 0xCu;
	boss_death_cleanup = 1u;
	boss_active = 1u;
	table_address = child_script_0251a4_ADDRESS;
	entity_2 = entity;
	spawn_wave_from_entity(entity_2, &ignored, p_wave_data, p_speed_x, p_speed_y, p_speed_z, &ignored_2, &ignored_3, &ignored_4, &table_address);
	table_address = wave_batch_two_child_type_minus_96_x_minus_32_y_minus_64_ADDRESS;
	entity_2 = entity;
	spawn_wave_from_entity(entity_2, &ignored, p_wave_data, p_speed_x, p_speed_y, p_speed_z, &ignored_2, &ignored_3, p_object_pointer, &table_address);
	OBJECT(entity)->state--;
}

/* Decrements the object's countdown byte, and when it reaches one clears flags, loads two scroll map
   blocks, resets the scroll trigger, and flashes sprites. */
void countdown_load_scroll_map(uint32_t object, uint32_t *p_flash_result, uint32_t *p_flash_flags, uint32_t *p_row_count, uint32_t *p_copy_flags, uint32_t *p_tile_offset, uint32_t *p_source_data)
{
	uint8_t colour = 0, tile_offset = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, source_pointer = 0, tile_offset_out = 0;
	uint8_t wait = 0;

	wait = OBJECT(object)->wait;
	OBJECT(object)->wait = wait - 1u;
	if (wait != 1u)
		return;
	OBJECT(object)->flags &= 0x7Fu;
	OBJECT(object + 0x80u)->flags &= 0x7Fu;
	OBJECT(object + 0x100u)->flags &= 0x7Fu;
	OBJECT(object + 0x180u)->flags &= 0x7Fu;
	source_pointer = countdown_scroll_map_header_ADDRESS;
	tile_offset_out = palettes_00ff70_ADDRESS;
	tile_offset = 0xC8u;
	scroll_map_block(tile_offset, object, source_pointer, &ignored, &ignored_2, &ignored_3, &tile_offset_out, &ignored_4);
	source_pointer = type_minus_82_cleared_map_block_ADDRESS;
	*p_tile_offset = 0x10u;
	tile_offset = 0x28u;
	scroll_map_block(tile_offset, object, source_pointer, &ignored, p_row_count, p_copy_flags, p_tile_offset, p_source_data);
	boss_death_cleanup = 0u;
	OBJECT(object)->state--;
	colour = 2u;
	second_probe_x_0_15 = (second_probe_x_0_15 & ~0xFFu) | 0x10u;
	*p_flash_flags = second_probe_x_0_15 & 0xFFu;
	*p_flash_result = flash_four_player_sprites(colour, *p_flash_flags);
}

/* When bit 4 of the layer A scroll flags is clear, clears the shared object pointer and the enemy slot
   table. */
void clear_enemy_slots_if_flag(uint32_t table)
{
	if ((layer_a_scroll_flags & 0x10u) == 0u)
	{
		shared_object = 0u;
		clear_enemy_slot_table(table);
	}
}

/* Dispatches an enemy object's state, spawning enemy type 44, updating its blink cycle, or spawning
   waves and loading map blocks. */
void dispatch_enemy_44_handler(uint16_t state_index, uint32_t object, uint32_t *p_column_count, uint32_t *p_row_count, uint32_t *p_copy_flags, uint32_t *p_spawn_result, uint32_t *p_speed_x, uint32_t *p_table_index, uint32_t *p_tile_offset)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(type_minus_84_states, 0x4u + (uint32_t)(int16_t)state_index);
	switch (jump_target)
	{
	case spawn_enemy_type_44_ADDRESS:
		*p_spawn_result = spawn_enemy_type_44(object);
		break;
	case update_enemy_blink_cycle_ADDRESS:
		update_enemy_blink_cycle(object);
		break;
	case spawn_wave_and_load_map_ADDRESS:
		spawn_wave_and_load_map(object, p_column_count, p_row_count, p_copy_flags, p_spawn_result, p_speed_x, p_table_index, p_tile_offset);
		break;
	}
}

/* Dispatches a flagged enemy object's state, spawning enemy type 44 with a flag set, updating its blink
   cycle, or spawning waves and loading map blocks. */
void dispatch_flagged_enemy_handler(uint16_t state_index, uint32_t object, uint32_t *p_column_count, uint32_t *p_row_count, uint32_t *p_copy_flags, uint32_t *p_spawn_result, uint32_t *p_speed_x, uint32_t *p_table_index, uint32_t *p_tile_offset)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(type_minus_85_states, 0x4u + (uint32_t)(int16_t)state_index);
	switch (jump_target)
	{
	case spawn_enemy_44_with_flag_ADDRESS:
		*p_spawn_result = spawn_enemy_44_with_flag(object);
		break;
	case update_enemy_blink_cycle_ADDRESS:
		update_enemy_blink_cycle(object);
		break;
	case spawn_wave_and_load_map_ADDRESS:
		spawn_wave_and_load_map(object, p_column_count, p_row_count, p_copy_flags, p_spawn_result, p_speed_x, p_table_index, p_tile_offset);
		break;
	}
}

/* Sets the top byte of the object's link field to 1 and then spawns enemy type 44. */
uint32_t spawn_enemy_44_with_flag(uint32_t object)
{
	OBJECT(object)->link = (OBJECT(object)->link & 0xFFFFFFu) | 0x1000000u;
	return spawn_enemy_type_44(object);
}

/* Initialises the object as enemy type 44 (animation 0x2C), loads its sprite parts from the parts table
   and advances its state. */
uint32_t spawn_enemy_type_44(uint32_t object)
{
	uint32_t data_pointer = 0, ignored = 0, parts_remaining = 0;

	OBJECT(object)->animations = common_type_minus_3_first_animation_ADDRESS;
	OBJECT(object)->animation = 0x2Cu;
	OBJECT(object)->draw_order = 0x10u;
	OBJECT(object + 0x80u)->draw_order = 0x10u;
	data_pointer = part_records_0252aa_ADDRESS;
	load_object_data_from_table(object, &parts_remaining, &ignored, &data_pointer);
	OBJECT(object)->state++;
	return parts_remaining;
}

/* Sets the enemy's combat byte to 0x40 when its x is below 0x180, advances its wait, and clears bit 7 of
   its second part's flags for four steps and sets it for the next four, making the part blink. */
void update_enemy_blink_cycle(uint32_t enemy)
{
	if (X_BETWEEN(OBJECT(enemy)->x, PAST_LEFT(0x70), PAST_RIGHT(-0x10)))
		OBJECT(enemy)->combat = 0x40u;
	OBJECT(enemy)->wait++;
	if ((OBJECT(enemy)->wait & 7u) < 4u)
	{
		OBJECT(enemy + 0x80u)->flags &= 0x7Fu;
		return;
	}
	OBJECT(enemy + 0x80u)->flags |= 0x80u;
}

/* Spawns multiple enemy waves from entity tables and loads map blocks, with a conditional branch that
   skips some waves and loads a different map block set. */
void spawn_wave_and_load_map(uint32_t object, uint32_t *p_column_count, uint32_t *p_row_count, uint32_t *p_copy_flags, uint32_t *p_speed_x, uint32_t *p_table_index, uint32_t *p_tile_offset, uint32_t *p_source_data)
{
	uint8_t tile_offset = 0;
	uint32_t entity = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0, ignored_7 = 0, ignored_8 = 0, ignored_9 = 0, source_pointer = 0, table_address = 0, tile_offset_out = 0;

	carried_part_flags = OBJECT(object)->combat_detail & 0xFu;
	table_address = child_script_0253da_ADDRESS;
	entity = object;
	spawn_wave_from_entity(entity, &ignored, &ignored_2, p_speed_x, &ignored_3, &ignored_4, &ignored_5, &ignored_6, &ignored_7, &table_address);
	table_address = map_wave_child_type_minus_97_x_0_y_0_ADDRESS;
	entity = object;
	spawn_wave_from_entity(entity, &ignored, &ignored_2, p_speed_x, &ignored_3, &ignored_4, &ignored_5, &ignored_6, &ignored_7, &table_address);
	table_address = map_wave_child_type_minus_97_x_48_y_0_ADDRESS;
	entity = object;
	spawn_wave_from_entity(entity, &ignored, &ignored_2, p_speed_x, &ignored_3, &ignored_4, &ignored_5, &ignored_6, &ignored_7, &table_address);
	table_address = map_wave_child_type_minus_87_ADDRESS;
	entity = object;
	spawn_wave_from_entity(entity, &ignored, &ignored_2, p_speed_x, &ignored_3, &ignored_4, &ignored_5, &ignored_6, &ignored_7, &table_address);
	table_address = map_wave_child_type_minus_88_ADDRESS;
	entity = object;
	spawn_wave_from_entity(entity, &ignored, &ignored_2, p_speed_x, &ignored_3, &ignored_4, &ignored_5, &ignored_6, &ignored_7, &table_address);
	table_address = map_wave_child_type_minus_89_ADDRESS;
	entity = object;
	spawn_wave_from_entity(entity, &ignored, &ignored_2, p_speed_x, &ignored_3, &ignored_4, &ignored_5, &ignored_6, &ignored_7, &table_address);
	table_address = map_wave_child_type_minus_90_ADDRESS;
	entity = object;
	spawn_wave_from_entity(entity, &ignored, &ignored_2, p_speed_x, &ignored_3, &ignored_4, &ignored_5, &ignored_6, &ignored_7, &table_address);
	if ((uint8_t)(OBJECT(object)->link >> 24u) != 0u)
	{
		table_address = map_wave_child_type_minus_92_ADDRESS;
		entity = object;
		spawn_wave_from_entity(entity, &ignored, &ignored_2, p_speed_x, &ignored_3, &ignored_4, &ignored_5, &ignored_6, &ignored_7, &table_address);
		source_pointer = type_minus_85_flagged_map_block_ADDRESS;
		*p_tile_offset = 0xFFC0u;
		tile_offset = 0x88u;
		scroll_map_block_no_base(tile_offset, object, source_pointer, p_column_count, p_row_count, p_copy_flags, p_table_index, p_tile_offset, p_source_data);
		clear_enemy_slot_table(object);
		return;
	}
	table_address = map_wave_child_type_minus_86_ADDRESS;
	entity = object;
	spawn_wave_from_entity(entity, &ignored, &ignored_2, p_speed_x, &ignored_3, &ignored_4, &ignored_5, &ignored_6, &ignored_7, &table_address);
	table_address = map_wave_child_type_minus_91_ADDRESS;
	entity = object;
	spawn_wave_from_entity(entity, &ignored, &ignored_2, p_speed_x, &ignored_3, &ignored_4, &ignored_5, &ignored_6, &ignored_7, &table_address);
	source_pointer = spawn_wave_scroll_map_header_ADDRESS;
	tile_offset_out = 0xFFC0u;
	tile_offset = 0x88u;
	scroll_map_block_no_base(tile_offset, object, source_pointer, &ignored_8, &ignored_9, &ignored_2, &ignored_3, &tile_offset_out, &ignored_7);
	source_pointer = spawn_wave_map_block_header_ADDRESS;
	*p_tile_offset = 0xFFE0u;
	tile_offset = 0x28u;
	scroll_map_block_no_base(tile_offset, object, source_pointer, p_column_count, p_row_count, p_copy_flags, p_table_index, p_tile_offset, p_source_data);
	clear_enemy_slot_table(object);
}

/* Adds the object's scroll offsets to the tile offset and loads a map block without a base address for a
   scrolling background section. */
void scroll_map_block_no_base(uint8_t tile_offset, uint32_t object, uint32_t source_pointer, uint32_t *p_column_count, uint32_t *p_row_count, uint32_t *p_copy_flags, uint32_t *p_table_index, uint32_t *p_tile_offset_out, uint32_t *p_source_data_pointer)
{
	*p_tile_offset_out = (uint16_t)(*p_tile_offset_out + OBJECT(object)->x);
	tile_offset += OBJECT(object)->y;
	load_map_block_tiles_and_attributes(tile_offset, source_pointer, p_column_count, p_row_count, p_copy_flags, p_table_index, p_tile_offset_out, p_source_data_pointer);
}

/* Stores the given status value (plus one when the carry is set) as the settings write status, clears
   the interrupt mask, sets bit 2 of the tile chip control so its interrupt gets through, and clears the
   pending jobs flag. */
void store_settings_status_and_enable_tile_interrupt(uint8_t priority, uint32_t carry)
{
	if (carry)
		priority++;
	settings_write_status = priority;
	set_interrupt_mask_zero();
	tile_chip_control |= 4u;
	io_write8(TILES_603A00, tile_chip_control);
	jobs_pending = 0u;
}

/* Runs the display reset and setup routine and then continues into dispatch_wave_command_phase. */
void dispatch_wave_setup_phase(uint32_t *p_command_stream, uint32_t *p_table_address, uint32_t *p_result)
{
	if (1u)
		reset_and_run_hardware_test(p_command_stream, p_table_address);
	dispatch_wave_command_phase(p_command_stream, p_table_address, p_result);
}

/* Runs the wave command pre-check and then calls dispatch_wave_command to process the current wave
   command. */
void dispatch_wave_command_phase(uint32_t *p_command_stream, uint32_t *p_table_address, uint32_t *p_result)
{
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0;

	if (1u)
		reset_and_run_game_init(p_command_stream, p_table_address);
	dispatch_wave_command(p_command_stream, &ignored, &ignored_2, &ignored_3, p_table_address, p_result);
}

/* Looks up the wave command from the current command index and dispatches to the matching sub-handler
   for spawning, counting, or sprite management. */
void dispatch_wave_command(uint32_t *p_command_stream, uint32_t *p_wave_state, uint32_t *p_speed_x, uint32_t *p_speed_y, uint32_t *p_table_address, uint32_t *p_result)
{
	*p_result = TABLE32(code_table_05b03e, (uint32_t)(int16_t)((uint32_t)(int8_t)scene_subsubstep << 2));
	switch (*p_result)
	{
	case spawn_wave_boss_group_ADDRESS:
		*p_result = spawn_wave_boss_group(*p_result);
		break;
	case spawn_wave_from_table_ADDRESS:
		spawn_wave_from_table(p_command_stream, p_wave_state, p_speed_x, p_speed_y, p_table_address, p_result);
		break;
	case advance_wave_editor_frame_ADDRESS:
		advance_wave_editor_frame();
		break;
	case check_object_and_increment_ADDRESS:
		check_object_and_increment();
		break;
	case update_wave_sprite_counter_ADDRESS:
		update_wave_sprite_counter();
		break;
	case check_enemy_state_seven_ADDRESS:
		check_enemy_state_seven();
		break;
	case reset_sprite_states_ADDRESS:
		reset_sprite_states();
		break;
	case clear_ready_sprite_flag_ADDRESS:
		clear_ready_sprite_flag();
		break;
	}
}

/* Sets boss_encounter_state to 1, puts each active player object into state 5 with counter 0x1A,
   advances the scene step and queues sound 0x8D. */
uint32_t spawn_wave_boss_group(uint32_t unused_data)
{
	uint8_t sound_byte = 0;
	uint32_t object = 0;

	boss_encounter_state = 1u;
	object = SPRITE_RAM + 0x1C80u;
	set_object_sprite_config(object);
	object = SPRITE_RAM + 0x1F80u;
	set_object_sprite_config(object);
	object = SPRITE_RAM + 0x2280u;
	set_object_sprite_config(object);
	nearby_player = SPRITE_RAM + 0x2580u;
	object = SPRITE_RAM + 0x2580u;
	set_object_sprite_config(object);
	scene_subsubstep++;
	sound_byte = 0x8Du;
	return queue_or_play_sound(sound_byte, unused_data);
}

/* Puts the object into state 5 with counter 0x1A when its flags are nonzero. */
void set_object_sprite_config(uint32_t object)
{
	if (OBJECT(object)->flags != 0u)
	{
		OBJECT(object)->state = 5u;
		OBJECT(object)->counter = 0x1Au;
	}
}

/* Reads the wave entity table, and when it is non-zero spawns a wave of enemies from it, increments the
   stage counter and stores the updated spawn data; when zero, clears the wave-spawn flag. */
void spawn_wave_from_table(uint32_t *p_wave_index, uint32_t *p_spawn_data, uint32_t *p_speed_x, uint32_t *p_speed_y, uint32_t *p_table_address, uint32_t *p_command_stream)
{
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, wave_entity = 0;

	wave_entity = shared_object;
	*p_wave_index = wave_entity;
	probe_x_0_7 = *p_wave_index;
	probe_x_8_15 = *p_wave_index;
	if (wave_entity == 0u)
	{
		boss_encounter_state = 0u;
		tile_ram_cursor = wave_entity;
		return;
	}
	*p_command_stream = child_script_05b0ca_ADDRESS;
	spawn_wave_from_entity(wave_entity, p_wave_index, p_spawn_data, p_speed_x, p_speed_y, &ignored, &ignored_2, &ignored_3, p_table_address, p_command_stream);
	scene_subsubstep++;
	tile_ram_cursor = wave_entity;
}

/* Advances the scene step. */
void advance_wave_editor_frame(void)
{
	scene_subsubstep++;
}

/* Advances the scene step when the featured object's byte 0x31 equals 3, and leaves that object in the
   nearby player pointer. */
void check_object_and_increment(void)
{
	uint32_t enemy_object = 0;

	enemy_object = featured_object;
	if (OBJECT(enemy_object)->state == 3u)
		scene_subsubstep++;
	nearby_player = enemy_object;
}

/* Finds an idle sprite slot and advances the wave sprite's animation counter, resetting the wave state
   when no slot is found. */
void update_wave_sprite_counter(void)
{
	uint32_t object_idle = 0;
	uint32_t sprite_slot = 0;

	find_idle_sprite_slot(&sprite_slot, &object_idle);
	nearby_player = sprite_slot;
	if (object_idle)
	{
		boss_encounter_state = 0u;
		return;
	}
	if ((OBJECT(nearby_player)->terrain_flags & 0x800u) != 0u)
		OBJECT(nearby_player)->counter = 0x28u;
	OBJECT(nearby_player)->counter++;
	scene_subsubstep++;
}

/* Searches four sprite RAM slots in order and stores the first idle one found, or the last slot if all
   are busy. */
void find_idle_sprite_slot(uint32_t *p_sprite_slot, uint32_t *p_object_idle)
{
	*p_sprite_slot = SPRITE_RAM + 0x1F80u;
	*p_object_idle = is_object_idle(*p_sprite_slot);
	if (*p_object_idle)
	{
		*p_sprite_slot = SPRITE_RAM + 0x1C80u;
		*p_object_idle = is_object_idle(*p_sprite_slot);
		if (*p_object_idle)
		{
			*p_sprite_slot = SPRITE_RAM + 0x2280u;
			*p_object_idle = is_object_idle(*p_sprite_slot);
			if (*p_object_idle)
			{
				*p_sprite_slot = SPRITE_RAM + 0x2580u;
				*p_object_idle = is_object_idle(*p_sprite_slot);
			}
		}
	}
}

/* Returns whether the object is idle by checking that its active flag is zero or its secondary state is
   zero. */
uint32_t is_object_idle(uint32_t object)
{
	uint32_t object_idle = 0;
	uint8_t flags = 0;

	flags = OBJECT(object)->flags;
	object_idle = flags == 0u;
	if (flags != 0u)
		object_idle = (uint8_t)(OBJECT(object + 0x80u)->link >> 16u) == 0u;
	return object_idle;
}

/* Advances the scene step when the featured object's byte 0x31 equals 7, and leaves that object in the
   nearby player pointer. */
void check_enemy_state_seven(void)
{
	uint32_t enemy_object_address = 0;

	enemy_object_address = featured_object;
	if (OBJECT(enemy_object_address)->state == 7u)
		scene_subsubstep++;
	nearby_player = enemy_object_address;
}

/* Sets the counter of each active player object to 0x23 and advances the scene step. */
void reset_sprite_states(void)
{
	uint32_t enemy = 0;

	enemy = SPRITE_RAM + 0x1C80u;
	set_enemy_state_byte_35(enemy);
	enemy = SPRITE_RAM + 0x1F80u;
	set_enemy_state_byte_35(enemy);
	enemy = SPRITE_RAM + 0x2280u;
	set_enemy_state_byte_35(enemy);
	nearby_player = SPRITE_RAM + 0x2580u;
	enemy = SPRITE_RAM + 0x2580u;
	set_enemy_state_byte_35(enemy);
	scene_subsubstep++;
}

/* Sets the counter of the object to 0x23 when the object's flags are nonzero. */
void set_enemy_state_byte_35(uint32_t enemy)
{
	if (OBJECT(enemy)->flags != 0u)
		OBJECT(enemy)->counter = 0x23u;
}

/* Looks for an active player object whose counter is still below 0x28, leaving it in the nearby player
   pointer, and sets boss_encounter_state to 0 when none is left. */
void clear_ready_sprite_flag(void)
{
	uint32_t carry = 0;
	uint32_t enemy = 0;

	nearby_player = SPRITE_RAM + 0x1C80u;
	enemy = SPRITE_RAM + 0x1C80u;
	carry = check_enemy_below_threshold(enemy);
	if (carry == 0u)
	{
		nearby_player = SPRITE_RAM + 0x1F80u;
		enemy = SPRITE_RAM + 0x1F80u;
		carry = check_enemy_below_threshold(enemy);
		if (carry == 0u)
		{
			nearby_player = SPRITE_RAM + 0x2280u;
			enemy = SPRITE_RAM + 0x2280u;
			carry = check_enemy_below_threshold(enemy);
			if (carry == 0u)
			{
				nearby_player = SPRITE_RAM + 0x2580u;
				enemy = SPRITE_RAM + 0x2580u;
				carry = check_enemy_below_threshold(enemy);
				if (carry == 0u)
					boss_encounter_state = 0u;
			}
		}
	}
}

/* Returns whether the object's counter is below 0x28, but only when the object's flags are nonzero. */
uint32_t check_enemy_below_threshold(uint32_t enemy)
{
	uint32_t carry = 0;

	carry = 0u;
	if (OBJECT(enemy)->flags != 0u)
		carry = OBJECT(enemy)->counter < 0x28u;
	return carry;
}

/* Dispatches the current wave state handler by index, then updates the scroll accumulators and active
   sprite objects. */
void dispatch_wave_sequence(void)
{
	switch (scene_subsubstep)
	{
	case 0:
		play_round_start_sequence();
		break;
	case 1:
	case 12:
	case 19:
	case 25:
	case 31:
	case 37:
	case 43:
	case 49:
	case 55:
	case 64:
	case 70:
	case 78:
	case 88:
	case 96:
	case 104:
		queue_wave_six_and_advance();
		break;
	case 2:
	case 13:
	case 20:
	case 26:
	case 32:
	case 38:
	case 44:
	case 50:
	case 56:
	case 65:
	case 71:
	case 79:
	case 89:
	case 97:
	case 105:
		reset_timer_if_stopped();
		break;
	case 3:
	case 14:
	case 21:
	case 27:
	case 33:
	case 39:
	case 45:
	case 51:
	case 57:
	case 66:
	case 72:
	case 80:
	case 90:
	case 98:
	case 106:
		advance_boss_palette_phase();
		break;
	case 4:
	case 15:
	case 22:
	case 28:
	case 34:
	case 40:
	case 46:
	case 52:
	case 58:
	case 67:
	case 73:
	case 81:
	case 91:
	case 99:
	case 107:
		play_wave_completion_sound();
		break;
	case 5:
		load_wave_fade_palette();
		break;
	case 6:
		flush_sprites_and_set_delay();
		break;
	case 7:
		start_wave_scene();
		break;
	case 8:
		advance_boss_countdown_timer();
		break;
	case 9:
		start_picture_script_step();
		break;
	case 10:
		advance_wave_step_or_reset();
		break;
	case 11:
	case 18:
	case 24:
	case 30:
	case 63:
	case 77:
	case 87:
	case 95:
		advance_wave_timer();
		break;
	case 16:
		start_wave_timer();
		break;
	case 17:
		tick_wave_timer();
		break;
	case 23:
		wait_for_screen_then_long_delay();
		break;
	case 29:
		play_stage_clear_sound();
		break;
	case 35:
	case 74:
	case 82:
	case 92:
		advance_scene_step_when_screen_built();
		break;
	case 36:
		advance_wave_step_and_sound();
		break;
	case 41:
	case 68:
		start_minor_step_timer_when_screen_built();
		break;
	case 42:
	case 69:
		run_wave_sequence_step();
		break;
	case 47:
		start_opposite_layer_scroll_when_screen_built();
		break;
	case 48:
		update_wave_countdown();
		break;
	case 53:
		launch_scene_objects_when_screen_built();
		break;
	case 54:
		run_wave_substate();
		break;
	case 59:
		wait_for_screen_then_delay_66_frames();
		break;
	case 60:
		start_second_script_step();
		break;
	case 61:
		advance_wave_step_or_fade();
		break;
	case 62:
		draw_steve_name_text();
		break;
	case 75:
		run_wave_step_one();
		break;
	case 76:
		draw_billy_name_text();
		break;
	case 83:
		advance_wave_sequence_two();
		break;
	case 84:
		draw_bob_name_text();
		break;
	case 85:
		clear_bob_name_and_change_palette();
		break;
	case 86:
		flush_sprites_and_set_short_delay();
		break;
	case 93:
		run_map_commands_then_change_palette();
		break;
	case 94:
		draw_cormano_name_text();
		break;
	case 100:
		start_colour_cycle_phase();
		break;
	case 101:
		tick_wave_display_sequence();
		break;
	case 102:
		stop_wave_scroll_and_objects();
		break;
	case 103:
		end_colour_cycle_phase();
		break;
	case 108:
		init_scroll_layer_pointers();
		break;
	case 109:
		advance_boss_countdown_phase();
		break;
	case 110:
		speed_up_countdown_scroll();
		break;
	case 111:
		play_countdown_and_advance_wave();
		break;
	case 112:
		play_countdown_and_advance_wave_variant();
		break;
	case 113:
		end_countdown_and_stop_cycles();
		break;
	}
	update_scroll_accumulators();
	update_active_sprite_objects();
}

/* Plays the round-start sound, sets the animation table, plays wave sound zero, and increments the game
   state counter. */
void play_round_start_sequence(void)
{
	uint8_t sound_byte = 0;
	uint16_t sound_number = 0;

	sound_byte = 0x5Cu;
	queue_or_play_sound(sound_byte, 0u);
	shared_object = object_frames_07086e_ADDRESS;
	boss_encounter_state = 1u;
	sound_number = 0u;
	queue_screen_fill_job(sound_number);
	scene_subsubstep++;
}

/* When no job is pending, resets the palette load step and advances the scene step. */
void reset_timer_if_stopped(void)
{
	if (jobs_pending == 0u)
	{
		palette_load_step = 0u;
		scene_subsubstep++;
	}
}

/* Unused: Copies the next palette record, writes the palette index and a protection register value,
   queues a wave data word, and advances the boss sub-state when the palette cycle completes. */
void boss_palette_cycle_step_with_protection_wave_write(void)
{
	uint32_t more_palette_records = 0;
	uint16_t wave_value = 0;
	uint32_t palette_cycle_index = 0;

	palette_cycle_index = boss_encounter_state;
	copy_next_palette_record(&palette_cycle_index, &more_palette_records);
	if (more_palette_records == 0u)
	{
		palette_cycle_index = (palette_cycle_index & ~0xFFu) | boss_encounter_state;
		protection_argument = palette_cycle_index;
		protection_command = 0x6007u;
		wave_value = io_read16(PROTECTION_1C0800);
		queue_scene_setup_job(wave_value);
		scene_subsubstep++;
	}
}

/* Decodes the fade palette entries into video RAM when the wave is not active. */
void load_wave_fade_palette(void)
{
	uint32_t entry_list = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;

	if (screen_building == 0u)
	{
		entry_list = fade_06d83a_ADDRESS;
		start_palette_fade(entry_list, &ignored, &ignored_2, &ignored_3, &ignored_4);
		scene_subsubstep++;
	}
}

/* Flushes the sprite RAM buffer and, when it was pending, sets a delay counter to fifty-six and advances
   the scene step. */
void flush_sprites_and_set_delay(void)
{
	uint32_t update_complete = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0;

	step_palette_fade(&ignored, &ignored_2, &ignored_3, &update_complete);
	if (update_complete)
	{
		substep_timer = 0x38u;
		scene_subsubstep++;
	}
}

/* Counts down to the end of the wave and then starts the wave scene, setting up the scroll lists and
   playing a sound. */
void start_wave_scene(void)
{
	uint8_t sound_byte = 0;
	uint8_t timer_countdown = 0;

	timer_countdown = substep_timer;
	substep_timer = timer_countdown - 1u;
	if (timer_countdown == 1u)
	{
		sound_byte = 0x93u;
		play_sound_if_enabled(sound_byte, 0u);
		layer_a_speed_x = -0x33400;
		layer_b_speed_x = -0x33400;
		AT32(layer_a_progress, -2) = scroll_list_07039e_ADDRESS;
		layer_b_progress = scroll_list_0703ea_ADDRESS;
		substep_timer = 0x5Au;
		scene_subsubstep++;
	}
}

/* Renders the scroll tile layers and counts down a frame timer; when it expires it clears the scroll
   positions and text pointers, reloads the timer, and advances the boss sub-state. */
void advance_boss_countdown_timer(void)
{
	uint8_t timer_countdown = 0;

	render_scroll_tile_layers();
	timer_countdown = substep_timer;
	substep_timer = timer_countdown - 1u;
	if (timer_countdown == 1u)
	{
		layer_a_speed_x = 0;
		layer_b_speed_x = 0;
		layer_a_x &= 0xFFFF0000u;
		layer_b_x &= 0xFFFF0000u;
		substep_timer = 0x1Eu;
		scene_subsubstep++;
	}
}

/* Unused: Sets the x speed of the second sprite RAM object to -0x100 when its sprite code is nonzero. */
void push_second_sprite_left_when_active(void)
{
	uint32_t object = 0;

	object = SPRITE_RAM + 0x80u;
	if (OBJECT(SPRITE_RAM + 0x80u)->sprite_code != 0u)
		OBJECT(object)->x_speed = -0x100;
}

/* Unused: Clears the x speed of the first two sprite RAM objects when their frame time is zero. */
void clear_first_two_sprites_if_inactive(void)
{
	uint32_t object = 0;

	object = 0x180000u;
	clear_sprite_if_inactive(object);
	object = SPRITE_RAM + 0x80u;
	clear_sprite_if_inactive(object);
}

/* Clears the object's x speed when its frame time is zero. */
void clear_sprite_if_inactive(uint32_t object)
{
	if (OBJECT(object)->frame_time == 0u)
		OBJECT(object)->x_speed = 0;
}

/* Decrements the wave step counter and, when it reaches one, parses the next command from the first
   picture script and advances the step index. */
void start_picture_script_step(void)
{
	uint32_t command_stream = 0, ignored = 0, ignored_2 = 0;
	uint8_t timer_countdown = 0;

	timer_countdown = substep_timer;
	substep_timer = timer_countdown - 1u;
	if (timer_countdown == 1u)
	{
		command_stream = picture_script_06fc9c_ADDRESS;
		parse_map_block_command(&ignored, &ignored_2, &command_stream);
		scene_subsubstep++;
	}
}

/* Executes the next map command and, once no map command delay is pending, sets the substep timer to
   0x1C and advances the scene step. */
void advance_wave_step_or_reset(void)
{
	execute_next_map_command();
	if ((uint8_t)map_command_delay == 0u)
	{
		substep_timer = 0x1Cu;
		scene_subsubstep++;
	}
}

/* Runs the handler for the current scene minor step, then ticks the substep timer, which advances the
   scene step and plays wave sound zero when it runs out. */
void run_wave_substate(void)
{
	dispatch_wave_substate();
	advance_wave_timer();
}

/* Counts down to the end of the wave and then increments the wave counter and plays a wave sound. */
void advance_wave_timer(void)
{
	uint16_t sound_number = 0;
	uint8_t timer_countdown = 0;

	timer_countdown = substep_timer;
	substep_timer = timer_countdown - 1u;
	if (timer_countdown == 1u)
	{
		boss_encounter_state++;
		sound_number = 0u;
		queue_screen_fill_job(sound_number);
		scene_subsubstep++;
	}
}

/* When no scene transition is pending, queues the wave value six into the wave buffer and advances the
   scene step. */
void queue_wave_six_and_advance(void)
{
	uint16_t value = 0;

	if (screen_building != 0u || jobs_pending != 0u)
		return;
	jobs_pending++;
	value = 6u;
	enqueue_job_word(value);
	scene_subsubstep++;
}

/* Copies the next palette record, writes the palette index and a protection register value, queues a
   wave data word, and advances the boss sub-state when the palette cycle completes. */
void advance_boss_palette_phase(void)
{
	uint32_t more_palette_records = 0;
	uint16_t wave_value = 0;
	uint32_t palette_cycle_index = 0;

	palette_cycle_index = boss_encounter_state;
	copy_next_palette_record(&palette_cycle_index, &more_palette_records);
	if (more_palette_records == 0u)
	{
		palette_cycle_index = (palette_cycle_index & ~0xFFu) | boss_encounter_state;
		protection_argument = palette_cycle_index;
		protection_command = 0x6007u;
		wave_value = io_read16(PROTECTION_1C0800);
		queue_scene_setup_job(wave_value);
		scene_subsubstep++;
	}
}

/* Once the screen is built, plays wave sound 1 and advances the scene step. */
void play_wave_completion_sound(void)
{
	uint16_t sound_number = 0;

	if (screen_building == 0u)
	{
		sound_number = 1u;
		queue_screen_fill_job(sound_number);
		scene_subsubstep++;
	}
}

/* Once the screen is built, scrolls both layers vertically at 23,552, sets the substep timer to 0x5A and
   advances the scene step. */
void start_wave_timer(void)
{
	if (screen_building == 0u)
	{
		layer_a_speed_y = 0x5C00;
		layer_b_speed_y = 0x5C00u;
		substep_timer = 0x5Au;
		scene_subsubstep++;
	}
}

/* Counts the substep timer down and, when it expires, stops both layers' vertical scroll, sets the timer
   to 0x3C and advances the scene step. */
void tick_wave_timer(void)
{
	uint8_t timer_countdown = 0;

	timer_countdown = substep_timer;
	substep_timer = timer_countdown - 1u;
	if (timer_countdown == 1u)
	{
		layer_a_speed_y = 0;
		layer_b_speed_y = 0u;
		substep_timer = 0x3Cu;
		scene_subsubstep++;
	}
}

/* Once the screen is built, sets the substep timer to 0x78 and advances the scene step. */
void wait_for_screen_then_long_delay(void)
{
	if (screen_building == 0u)
	{
		substep_timer = 0x78u;
		scene_subsubstep++;
	}
}

/* Once the screen is built, queues sound 0x5A, sets the substep timer to 0xB4 and advances the scene
   step. */
void play_stage_clear_sound(void)
{
	uint8_t sound_byte = 0;

	if (screen_building == 0u)
	{
		sound_byte = 0x5Au;
		queue_or_play_sound(sound_byte, 0u);
		substep_timer = 0xB4u;
		scene_subsubstep++;
	}
}

/* Once the screen is built, advances the scene step. */
void advance_scene_step_when_screen_built(void)
{
	if (screen_building == 0u)
		scene_subsubstep++;
}

/* Executes the next map command and triggers a wave sound effect. */
void advance_wave_step_and_sound(void)
{
	execute_next_map_command();
	start_wave_sound();
}

/* Executes the next map command, runs the wave command list for palette and priority changes, then
   triggers a wave sound. */
void run_wave_sequence_step(void)
{
	uint32_t command_list = 0;

	execute_next_map_command();
	command_list = wave_sequence_priority_flicker_steps_ADDRESS;
	run_wave_command_list(command_list);
	start_wave_sound();
}

/* When no map command delay is pending, increments boss_encounter_state, plays wave sound zero and
   advances the scene step. */
void start_wave_sound(void)
{
	uint16_t sound_number = 0;

	if ((uint8_t)map_command_delay != 0u)
		return;
	boss_encounter_state++;
	sound_number = 0u;
	queue_screen_fill_job(sound_number);
	scene_subsubstep++;
}

/* Once the screen is built, advances the scene step, clears the minor step and sets the minor step timer
   to 6. */
void start_minor_step_timer_when_screen_built(void)
{
	if (screen_building == 0u)
	{
		scene_subsubstep++;
		scene_minor_step = 0u;
		subsubstep_timer = 6u;
	}
}

/* Once the screen is built, scrolls layer A left and layer B right, sets the substep timer to 0x5A and
   advances the scene step. */
void start_opposite_layer_scroll_when_screen_built(void)
{
	if (screen_building == 0u)
	{
		layer_a_speed_x = -0x5C00;
		layer_b_speed_x = 0x200000;
		substep_timer = 0x5Au;
		scene_subsubstep++;
	}
}

/* Counts the substep timer down; when it expires, stops both layers' horizontal scroll, increments
   boss_encounter_state, plays wave sound zero and advances the scene step. */
void update_wave_countdown(void)
{
	uint16_t sound_number = 0;
	uint8_t timer_countdown = 0;

	timer_countdown = substep_timer;
	substep_timer = timer_countdown - 1u;
	if (timer_countdown != 1u)
		return;
	layer_a_speed_x = 0;
	layer_b_speed_x = 0;
	boss_encounter_state++;
	sound_number = 0u;
	queue_screen_fill_job(sound_number);
	scene_subsubstep++;
}

/* Once the screen is built, sets the timers, gives the fourth and fifth sprite RAM objects an x speed,
   an upward y acceleration, action 1 and a countdown of 10, and advances the scene step. */
void launch_scene_objects_when_screen_built(void)
{
	if (screen_building == 0u)
	{
		substep_timer = 0xB4u;
		scene_minor_step = 0u;
		subsubstep_timer = 0x78u;
		OBJECT(SPRITE_RAM + 0x180u)->x_speed = 0x180;
		OBJECT(SPRITE_RAM + 0x200u)->x_speed = 0x180;
		OBJECT(SPRITE_RAM + 0x180u)->y_acceleration = -0x40;
		OBJECT(SPRITE_RAM + 0x200u)->y_acceleration = -0x40;
		scene_subsubstep++;
		OBJECT(SPRITE_RAM + 0x180u)->action = 1u;
		OBJECT(SPRITE_RAM + 0x200u)->action = 1u;
		OBJECT(SPRITE_RAM + 0x180u)->countdown_byte = 0xAu;
		OBJECT(SPRITE_RAM + 0x200u)->countdown_byte = 0xAu;
	}
}

/* Once the screen is built, sets the substep timer to 0x42 and advances the scene step. */
void wait_for_screen_then_delay_66_frames(void)
{
	if (screen_building == 0u)
	{
		substep_timer = 0x42u;
		scene_subsubstep++;
	}
}

/* Decrements the wave step counter and, when it reaches one, parses the next command from the second
   picture script and advances the step index. */
void start_second_script_step(void)
{
	uint32_t command_stream = 0, ignored = 0, ignored_2 = 0;
	uint8_t timer_countdown = 0;

	timer_countdown = substep_timer;
	substep_timer = timer_countdown - 1u;
	if (timer_countdown == 1u)
	{
		command_stream = picture_script_06fcee_ADDRESS;
		parse_map_block_command(&ignored, &ignored_2, &command_stream);
		scene_subsubstep++;
	}
}

/* Executes the next map command and, once no map command delay is pending, decompresses the palette
   records of a fade table and advances the scene step. */
void advance_wave_step_or_fade(void)
{
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, source = 0;

	execute_next_map_command();
	if ((uint8_t)map_command_delay == 0u)
	{
		source = fade_06ee64_ADDRESS;
		start_palette_fade_from_records(source, &ignored, &ignored_2, &ignored_3, &ignored_4);
		scene_subsubstep++;
	}
}

/* Executes the next map command, runs a wave command list and, once no map command delay is pending,
   decompresses the palette records of a fade table and advances the scene step. */
void run_wave_step_one(void)
{
	uint32_t command_list = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, source = 0;

	execute_next_map_command();
	command_list = wave_sequence_triple_flash_steps_ADDRESS;
	run_wave_command_list(command_list);
	if ((uint8_t)map_command_delay == 0u)
	{
		source = fade_06ee7a_ADDRESS;
		start_palette_fade_from_records(source, &ignored, &ignored_2, &ignored_3, &ignored_4);
		scene_subsubstep++;
	}
}

/* Executes the next map command, runs a second wave command list and, once no map command delay is
   pending, decompresses the palette records of a fade table and advances the scene step. */
void advance_wave_sequence_two(void)
{
	uint32_t command_list = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, source = 0;

	execute_next_map_command();
	command_list = wave_sequence_double_flash_steps_ADDRESS;
	run_wave_command_list(command_list);
	if ((uint8_t)map_command_delay == 0u)
	{
		source = fade_06eea2_ADDRESS;
		start_palette_fade_from_records(source, &ignored, &ignored_2, &ignored_3, &ignored_4);
		scene_subsubstep++;
	}
}

/* Starts a stage object batch at the first sprite RAM object with a starting sprite priority of 1 and
   loads it from the given object table. */
void load_stage_object_batch_setup(uint32_t object_table, uint32_t *p_speed_result, uint32_t *p_data_pointer)
{
	uint32_t object_ram_base = 0;

	object_ram_base = 0x180000u;
	fetch_x_offset_16_31 = 1u;
	tile_ram_cursor = 0x180000u;
	fetch_x_offset_0_7 = 1u;
	load_stage_object_batch(object_table, object_ram_base, p_speed_result, p_data_pointer);
}

/* Loads a batch of stage objects from a table, writing their positions and speeds into sprite RAM and
   advancing the object pointer. */
void load_stage_object_batch(uint32_t object_table, uint32_t object_ram_base, uint32_t *p_speed_result, uint32_t *p_data_pointer)
{
	uint32_t count = 0, object = 0;
	uint16_t remaining_objects = 0;

	count = STAGE_OBJECT_WORDS(object_table);
	object_table += 2u;
	do
	{
		object_ram_base = LINKED(object_ram_base, tile_ram_cursor & 0xFFFFu);
		OBJECT(object_ram_base)->x = STAGE_OBJECT_WORDS(object_table);
		object_table += 2u;
		OBJECT(object_ram_base)->y = STAGE_OBJECT_WORDS(object_table);
		OBJECT(object_ram_base)->flags = 1u;
		object_table += 2u;
		*p_data_pointer = STAGE_OBJECT_WORDS_32(object_table);
		object_ram_base = LINKED(object_ram_base, tile_ram_cursor & 0xFFFFu);
		object_table += 4u;
		load_stage_object_entry(object_ram_base, &count, p_data_pointer);
		object_ram_base = LINKED(object_ram_base, tile_ram_cursor & 0xFFFFu);
		OBJECT(object_ram_base)->sprite_priority = fetch_x_offset_0_7;
		fetch_x_offset_0_7 = (uint8_t)(fetch_x_offset_0_7 + 1u);
		object = object_ram_base;
		*p_speed_result = update_object_sprite_zoom_and_position(object);
		object_ram_base = LINKED(object_ram_base, tile_ram_cursor & 0xFFFFu) + 0x80u;
		tile_ram_cursor = object_ram_base;
		if (object_ram_base >= SPRITE_RAM + 0x1C80u)
			break;
		remaining_objects = count - 1u;
		count = remaining_objects;
	} while (remaining_objects != 0xFFFFu);
	stage_script_place = object_table;
}

/* Iterates over all sprite RAM slots and for each active object applies its group speed offset, moves it
   by its speed, ticks its spawn timer, and updates its speed fields. */
void update_active_sprite_objects(void)
{
	uint32_t ignored = 0, object = 0;

	object = SPRITE_RAM;
	do
	{
		if (OBJECT(object)->flags != 0u)
		{
			apply_scroll_movement_to_object(ignored, object);
			move_object_by_speed(object);
			tick_object_frame_time(object);
			update_object_sprite_zoom_and_position(object);
		}
		object += 0x80u;
	} while (object < SPRITE_RAM + 0x1C80u);
}

/* Adds the object's speeds to its x and y, applying the accelerations on every call, or only on every
   tenth call with the speeds divided by ten when its action byte is nonzero. */
void move_object_by_speed(uint32_t object)
{
	uint16_t speed_divisor = 0;
	uint32_t scaled_y_speed = 0, y_step = 0;
	uint8_t countdown_byte = 0;
	uint32_t x_position_fixed = 0, y_position_fixed = 0;

	speed_divisor = 1u;
	if (OBJECT(object)->action == 0u)
	{
		OBJECT(object)->x_speed += OBJECT(object)->x_acceleration;
		OBJECT(object)->y_speed += OBJECT(object)->y_acceleration;
	}
	else
	{
		speed_divisor = 0xAu;
		countdown_byte = OBJECT(object)->countdown_byte;
		OBJECT(object)->countdown_byte = countdown_byte - 1u;
		if (countdown_byte == 1u)
		{
			OBJECT(object)->countdown_byte = 0xAu;
			OBJECT(object)->x_speed += OBJECT(object)->x_acceleration;
			OBJECT(object)->y_speed += OBJECT(object)->y_acceleration;
			y_step = OBJECT(object)->x_speed;
			y_step = speed_divisor == 0u ? y_step : m68k_divs(y_step, speed_divisor);
			if (speed_divisor == 0u)
				halt_forever();
			x_position_fixed = OBJECT(object)->x_fixed + ((uint32_t)(int16_t)y_step << 8);
			OBJECT(object)->x_fraction = x_position_fixed;
			OBJECT(object)->x = x_position_fixed >> 16;
			scaled_y_speed = OBJECT(object)->y_speed;
			scaled_y_speed = speed_divisor == 0u ? scaled_y_speed : m68k_divs(scaled_y_speed, speed_divisor);
			if (speed_divisor == 0u)
				halt_forever();
			y_position_fixed = OBJECT(object)->y_fixed + ((uint32_t)(int16_t)scaled_y_speed << 8);
			OBJECT(object)->y_fraction = y_position_fixed;
			OBJECT(object)->y = y_position_fixed >> 16;
			return;
		}
	}
	y_step = OBJECT(object)->x_speed;
	y_step = speed_divisor == 0u ? y_step : m68k_divs(y_step, speed_divisor);
	if (speed_divisor == 0u)
		halt_forever();
	x_position_fixed = OBJECT(object)->x_fixed + ((uint32_t)(int16_t)y_step << 8);
	OBJECT(object)->x_fraction = x_position_fixed;
	OBJECT(object)->x = x_position_fixed >> 16;
	scaled_y_speed = OBJECT(object)->y_speed;
	scaled_y_speed = speed_divisor == 0u ? scaled_y_speed : m68k_divs(scaled_y_speed, speed_divisor);
	if (speed_divisor == 0u)
		halt_forever();
	y_position_fixed = OBJECT(object)->y_fixed + ((uint32_t)(int16_t)scaled_y_speed << 8);
	OBJECT(object)->y_fraction = y_position_fixed;
	OBJECT(object)->y = y_position_fixed >> 16;
}

/* Counts the object's frame time down and, when it expires, reads the object's next animation entry from
   its frame pointer. */
void tick_object_frame_time(uint32_t object)
{
	uint32_t data_pointer = 0, ignored = 0, object_2 = 0;
	uint8_t frame_time = 0;

	frame_time = OBJECT(object)->frame_time;
	OBJECT(object)->frame_time = frame_time - 1u;
	if (frame_time != 1u)
		return;
	data_pointer = OBJECT(object)->frame;
	object_2 = object;
	load_stage_object_entry(object_2, &ignored, &data_pointer);
}

/* Reads the next animation entry at the data pointer, following jump entries: sets the object's
   animation flags and frame time, queues a sound when flagged, and unless the entry ends the animation
   loads the sprite flags, scale, code, attributes and offsets from the shared frame table and stores the
   new frame pointer. */
void load_stage_object_entry(uint32_t object, uint32_t *p_sound_number, uint32_t *p_data_pointer)
{
	uint16_t sound_number = (uint16_t)*p_sound_number;
	uint8_t animation_flags = 0, frame_time = 0, scale = 0;
	uint32_t sprite_data_cursor = 0;
	uint32_t stack = 0;
	uint32_t sprite_flags_pointer = 0, scale_pointer = 0;

	for (;;)
	{
		animation_flags = mem_read8(*p_data_pointer);
		(*p_data_pointer)++;
		frame_time = mem_read8(*p_data_pointer);
		(*p_data_pointer)++;
		if ((animation_flags & 0x40u) == 0u)
			break;
		*p_data_pointer = mem_read32(*p_data_pointer);
	}
	if ((animation_flags & 0x20u) != 0u)
	{
		sound_number = mem_read16(*p_data_pointer);
		stack = *p_data_pointer + 2u;
		queue_or_play_sound(sound_number, *p_data_pointer);
		*p_data_pointer = stack;
	}
	OBJECT(object)->animation_flags = animation_flags;
	OBJECT(object)->frame_time = frame_time;
	if ((animation_flags & 0x80u) == 0u)
	{
		sprite_data_cursor = shared_object + (int16_t)(mem_read16(*p_data_pointer) << 3);
		sprite_flags_pointer = sprite_data_cursor;
		sprite_data_cursor++;
		OBJECT(object)->sprite_flags = SPRITE_CELL_RECORD(sprite_flags_pointer)->sprite_flags;
		scale_pointer = sprite_data_cursor;
		sprite_data_cursor++;
		scale = SPRITE_CELL_RECORD(scale_pointer - 0x1u)->scale;
		*p_data_pointer += 2u;
		if (scale == 0x20u)
			OBJECT(object)->scale = scale;
		OBJECT(object)->sprite_code = SPRITE_CELL_RECORD(sprite_data_cursor - 0x2u)->sprite_code;
		sprite_data_cursor += 2u;
		OBJECT(object)->sprite_attributes = SPRITE_CELL_RECORD(sprite_data_cursor - 0x4u)->sprite_attributes;
		sprite_data_cursor += 2u;
		OBJECT(object)->sprite_offset_x = SPRITE_CELL_RECORD(sprite_data_cursor - 0x6u)->offset_x;
		OBJECT(object)->sprite_offset_y = SPRITE_CELL_RECORD(sprite_data_cursor - 0x6u)->offset_y;
		OBJECT(object)->frame = *p_data_pointer;
	}
	probe_x_0_7 = animation_flags;
	probe_y_0_15 = frame_time;
	*p_sound_number = (*p_sound_number & 0xFFFF0000u) | sound_number;
}

/* Sets both sprite zoom values from the object's scale and sets the sprite x and y to the object's x and
   y plus the sprite offsets scaled by the object's scale. */
uint32_t update_object_sprite_zoom_and_position(uint32_t object)
{
	uint16_t scale_factor = 0, sprite_y = 0, x = 0;
	uint32_t offset_y_scaled = 0, scale_table_base = 0, sprite_offset_y_scaled = 0;

	scale_table_base = scale_table_ADDRESS;
	scale_factor = scale_table[OBJECT(object)->scale];
	OBJECT(object)->sprite_zoom_y = scale_factor;
	OBJECT(object)->sprite_zoom_x = scale_factor;
	x = OBJECT(object)->x;
	offset_y_scaled = (uint16_t)OBJECT(object)->sprite_offset_x;
	probe_tile_number_8_15 = offset_y_scaled;
	offset_y_scaled = scale_offset_by_object_scale(offset_y_scaled, object);
	offset_y_scaled = (offset_y_scaled & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
	OBJECT(object)->sprite_x = x + offset_y_scaled;
	sprite_y = OBJECT(object)->y;
	sprite_offset_y_scaled = (uint16_t)OBJECT(object)->sprite_offset_y;
	probe_tile_number_8_15 = sprite_offset_y_scaled;
	sprite_offset_y_scaled = scale_offset_by_object_scale(sprite_offset_y_scaled, object);
	sprite_offset_y_scaled = (sprite_offset_y_scaled & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
	sprite_y += sprite_offset_y_scaled;
	OBJECT(object)->sprite_y = sprite_y;
	second_probe_x_0_15 = sprite_y;
	return scale_table_base;
}

/* Scales an offset by the object's scale divided by 32 (unchanged when the scale is 32), leaving the
   result and the scale in the probe variables. */
uint32_t scale_offset_by_object_scale(uint32_t speed, uint32_t object)
{
	uint16_t scale = 0;

	scale = OBJECT(object)->scale;
	if (scale != 0x20u)
	{
		speed = ((uint32_t)(int16_t)((speed & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u)) * scale) >> 5;
		probe_tile_number_8_15 = speed;
	}
	probe_tile_kind_0_15 = scale;
	return speed;
}

/* Dispatches to the current wave sub-state handler: sprite scroll timer, wave respawn, sprite position
   reset, or a no-op. */
void dispatch_wave_substate(void)
{
	switch (scene_minor_step)
	{
	case 0:
		tick_sprite_scroll_timer();
		return;
	case 1:
		respawn_wave_object_batch();
		return;
	case 2:
		reset_sprite_positions();
		return;
	case 3:
		empty_handler_placeholder();
		return;
	}
}

/* Counts down the minor step timer and, when it expires, clears the action byte of the fourth and fifth
   sprite RAM objects and advances the scene minor step. */
void tick_sprite_scroll_timer(void)
{
	uint8_t scroll_ticks_remaining = 0;

	scroll_ticks_remaining = subsubstep_timer;
	subsubstep_timer = scroll_ticks_remaining - 1u;
	if (scroll_ticks_remaining == 1u)
	{
		OBJECT(SPRITE_RAM + 0x180u)->action = 0u;
		OBJECT(SPRITE_RAM + 0x200u)->action = 0u;
		scene_minor_step++;
	}
}

/* When the fourth sprite RAM object's y is at most 0x70, zeroes its and the next object's speeds, loads
   a new batch of stage objects from an object list, pins both at y 0x70 with an upward speed and
   acceleration, and advances the scene minor step. */
void respawn_wave_object_batch(void)
{
	uint32_t ignored = 0, ignored_2 = 0, object = 0, object_table = 0, spawn_slot_base = 0;

	object = SPRITE_RAM + 0x180u;
	if ((int16_t)OBJECT(SPRITE_RAM + 0x180u)->y <= 0x70)
	{
		OBJECT(object)->x_speed = 0;
		OBJECT(object)->y_acceleration = 0;
		OBJECT(object)->y_speed = 0;
		OBJECT(object + 0x80u)->x_speed = 0;
		OBJECT(object + 0x80u)->y_acceleration = 0;
		OBJECT(object + 0x80u)->y_speed = 0;
		object_table = object_list_070c3c_ADDRESS;
		OBJECT(object)->link = (OBJECT(object)->link & 0xFFFFu) | ((OBJECT(object)->x & 0xFFFFu) << 16u);
		spawn_slot_base = object;
		tile_ram_cursor = spawn_slot_base;
		fetch_x_offset_0_7 = 4u;
		load_stage_object_batch(object_table, spawn_slot_base, &ignored, &ignored_2);
		OBJECT(SPRITE_RAM + 0x180u)->y = 0x70u;
		OBJECT(SPRITE_RAM + 0x200u)->y = 0x70u;
		OBJECT(SPRITE_RAM + 0x180u)->x = (uint16_t)(OBJECT(SPRITE_RAM + 0x180u)->link >> 16u);
		OBJECT(SPRITE_RAM + 0x200u)->x = (uint16_t)(OBJECT(SPRITE_RAM + 0x180u)->link >> 16u);
		OBJECT(SPRITE_RAM + 0x180u)->y_speed = 0x240;
		OBJECT(SPRITE_RAM + 0x200u)->y_speed = 0x240;
		OBJECT(SPRITE_RAM + 0x180u)->y_acceleration = -0x40;
		OBJECT(SPRITE_RAM + 0x200u)->y_acceleration = -0x40;
		scene_minor_step++;
	}
}

/* When the fourth sprite RAM object's y has come down to 0x70 or less, pins it and the next object at y
   0x70, zeroes their speeds and advances the scene minor step. */
void reset_sprite_positions(void)
{
	uint32_t object = 0;

	object = SPRITE_RAM + 0x180u;
	if ((int16_t)OBJECT(SPRITE_RAM + 0x180u)->y > 0x70)
	{
		empty_handler_placeholder();
		return;
	}
	OBJECT(object)->y = 0x70u;
	OBJECT(object + 0x80u)->y = 0x70u;
	OBJECT(object)->x_speed = 0;
	OBJECT(object)->y_acceleration = 0;
	OBJECT(object)->y_speed = 0;
	OBJECT(object + 0x80u)->x_speed = 0;
	OBJECT(object + 0x80u)->y_acceleration = 0;
	OBJECT(object + 0x80u)->y_speed = 0;
	scene_minor_step++;
	empty_handler_placeholder();
}

/* This handler holds no code at all, so it leaves the game state exactly as it was. */
void empty_handler_placeholder(void)
{
}

/* Sets boss_encounter_state to 0x10, clears boss_helper_count, points the shared object at a frame
   table, queues sound 0x94, plays wave sound zero and advances the scene step. */
void play_stage_start_cue(void)
{
	uint8_t sound_byte = 0;
	uint16_t sound_number = 0;

	boss_encounter_state = 0x10u;
	boss_helper_count = 0u;
	shared_object = object_frames_06afc0_ADDRESS;
	sound_byte = 0x94u;
	queue_or_play_sound(sound_byte, 0u);
	sound_number = 0u;
	queue_screen_fill_job(sound_number);
	scene_subsubstep++;
}

/* Once the screen is built, marks a job pending, writes the value six into the wave buffer and advances
   the scene step. */
void append_wave_stop_command(void)
{
	uint16_t value = 0;

	if (screen_building == 0u)
	{
		jobs_pending++;
		value = 6u;
		enqueue_job_word(value);
		scene_subsubstep++;
	}
}

/* When no job is pending, resets the palette load step and advances the scene step. */
void clear_frame_transition_flag(void)
{
	if (jobs_pending == 0u)
	{
		palette_load_step = 0u;
		scene_subsubstep++;
	}
}

/* Advances the palette wave index, copying the next palette record, and queues new wave data when the
   record wraps around. */
void advance_palette_wave(void)
{
	uint32_t more_palette_records = 0;
	uint16_t wave_value = 0;
	uint32_t palette_record_index = 0;

	palette_record_index = boss_encounter_state;
	copy_next_palette_record(&palette_record_index, &more_palette_records);
	if (more_palette_records == 0u)
	{
		wave_value = boss_encounter_state;
		queue_scene_setup_job(wave_value);
		scene_subsubstep++;
	}
}

/* Once the screen is built, plays wave sound 0x81 and advances the scene step. */
void play_wave_sound_command(void)
{
	uint16_t sound_number = 0;

	if (screen_building == 0u)
	{
		sound_number = 0x81u;
		queue_screen_fill_job(sound_number);
		scene_subsubstep++;
	}
}

/* Decodes palette entries from the fade table when the wave is not busy and advances the wave step
   counter. */
void apply_wave_fade_palette(void)
{
	uint32_t entry_list = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;

	if (screen_building == 0u)
	{
		entry_list = fade_06f27e_ADDRESS;
		start_palette_fade(entry_list, &ignored, &ignored_2, &ignored_3, &ignored_4);
		scene_subsubstep++;
	}
}

/* Copies sprite RAM words into video RAM and, when all are flushed, builds the palette lookup table and
   starts the colour cycle countdown. */
void flush_wave_sprite_ram(void)
{
	uint32_t update_complete = 0;
	uint32_t entry_list = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;

	step_palette_fade(&ignored, &ignored_2, &ignored_3, &update_complete);
	if (update_complete)
	{
		entry_list = colour_cycles_010f7a_ADDRESS;
		start_colour_cycles(entry_list);
		substep_timer = 0xB0u;
		scene_subsubstep++;
	}
}

/* Processes the display list, and when the colour cycle countdown expires, removes the palette lookup
   entry, plays a sound, and advances the wave step. */
void finish_wave_colour_cycle(void)
{
	uint16_t sound_number = 0;
	uint32_t entry_list = 0;
	uint8_t colour_ticks_remaining = 0;

	step_colour_cycles(0u);
	colour_ticks_remaining = substep_timer;
	substep_timer = colour_ticks_remaining - 1u;
	if (colour_ticks_remaining != 1u)
		return;
	entry_list = colour_cycles_010f7a_ADDRESS;
	stop_colour_cycles(entry_list);
	boss_encounter_state++;
	sound_number = 0u;
	queue_screen_fill_job(sound_number);
	scene_subsubstep++;
}

/* Once the screen is built, builds the palette lookup table from the colour cycle table, sets the minor
   step timer to 1 and the minor step to 0x42, and advances the scene step. */
void start_wave_colour_cycle(void)
{
	uint32_t entry_list = 0;

	if (screen_building == 0u)
	{
		entry_list = wave_fade_colour_cycles_ADDRESS;
		start_colour_cycles(entry_list);
		subsubstep_timer = 1u;
		scene_minor_step = 0x42u;
		scene_subsubstep++;
	}
}

/* Processes the display list, sets scroll speeds and enemy facing, then loads the next stage object
   batch and resets the wave countdown when it expires. */
void run_stage_wave_handler(void)
{
	uint32_t display_base = 0, enemy = 0, ignored = 0, ignored_3 = 0, object_ram_base = 0, object_table = 0;
	uint8_t wave_ticks_remaining = 0;

	step_colour_cycles(0u);
	scale_four_objects_by_height();
	enemy = 0x180000u;
	decelerate_object_and_clear_at_bottom(enemy);
	enemy = SPRITE_RAM + 0x180u;
	decelerate_object_and_clear_at_bottom(enemy);
	enemy = SPRITE_RAM + 0x300u;
	decelerate_object_and_clear_at_bottom(enemy);
	enemy = SPRITES_180480_ADDRESS;
	decelerate_object_and_clear_at_bottom(enemy);
	wave_ticks_remaining = substep_timer;
	substep_timer = wave_ticks_remaining - 1u;
	if (wave_ticks_remaining == 1u)
	{
		object_table = object_list_069dc0_ADDRESS;
		object_ram_base = SPRITE_RAM + 0x300u;
		tile_ram_cursor = SPRITE_RAM + 0x300u;
		fetch_x_offset_0_7 = 7u;
		load_stage_object_batch(object_table, object_ram_base, &ignored, &ignored_3);
		display_base = SPRITE_RAM + 0x300u;
		set_three_objects_y_speed(display_base);
		scale_four_objects_by_height();
		scene_subsubstep++;
		substep_timer = 0x1Fu;
	}
}

/* Processes the display list, sets scroll speeds and enemy facing for sprite rows, then when the
   countdown expires loads a new object batch and clears the text rows. */
void tick_wave_scroll_sequence(void)
{
	uint32_t display_base = 0, enemy = 0, ignored = 0, ignored_3 = 0, object_table = 0;
	uint8_t substep_countdown = 0;

	step_colour_cycles(0u);
	scale_four_objects_by_height();
	enemy = 0x180000u;
	decelerate_object_and_clear_at_bottom(enemy);
	enemy = SPRITE_RAM + 0x180u;
	decelerate_object_and_clear_at_bottom(enemy);
	enemy = SPRITE_RAM + 0x300u;
	decelerate_object_and_clear_at_bottom(enemy);
	enemy = SPRITES_180480_ADDRESS;
	decelerate_object_and_clear_at_bottom(enemy);
	substep_countdown = substep_timer;
	substep_timer = substep_countdown - 1u;
	if (substep_countdown == 1u)
	{
		object_table = object_list_069d8c_ADDRESS;
		load_stage_object_batch_setup(object_table, &ignored, &ignored_3);
		display_base = 0x180000u;
		set_three_objects_y_speed(display_base);
		scale_four_objects_by_height();
		scene_subsubstep++;
		substep_timer = 0x23u;
	}
}

/* Processes the display list, sets scroll speeds and enemy facing, then loads the next stage object
   batch and resets the wave countdown when it expires. */
void run_stage_wave_handler_alt(void)
{
	uint32_t display_base = 0, enemy = 0, ignored = 0, ignored_3 = 0, object_ram_base = 0, object_table = 0;
	uint8_t substep_countdown = 0;

	step_colour_cycles(0u);
	scale_four_objects_by_height();
	enemy = 0x180000u;
	decelerate_object_and_clear_at_bottom(enemy);
	enemy = SPRITE_RAM + 0x180u;
	decelerate_object_and_clear_at_bottom(enemy);
	enemy = SPRITE_RAM + 0x300u;
	decelerate_object_and_clear_at_bottom(enemy);
	enemy = SPRITES_180480_ADDRESS;
	decelerate_object_and_clear_at_bottom(enemy);
	substep_countdown = substep_timer;
	substep_timer = substep_countdown - 1u;
	if (substep_countdown == 1u)
	{
		object_table = object_list_069dda_ADDRESS;
		object_ram_base = SPRITES_180480_ADDRESS;
		tile_ram_cursor = SPRITES_180480_ADDRESS;
		fetch_x_offset_0_7 = 0xAu;
		load_stage_object_batch(object_table, object_ram_base, &ignored, &ignored_3);
		display_base = SPRITES_180480_ADDRESS;
		set_three_objects_y_speed(display_base);
		scale_four_objects_by_height();
		scene_subsubstep++;
		substep_timer = 0x3Cu;
	}
}

/* Processes the display list and updates sprites, then when the countdown expires and a sprite slot is
   clear, clears sprite RAM and loads a new object batch. */
void tick_wave_wait_clear(void)
{
	uint32_t enemy = 0, ignored = 0, ignored_3 = 0, object_table = 0;
	uint8_t substep_countdown = 0;

	step_colour_cycles(0u);
	scale_four_objects_by_height();
	enemy = 0x180000u;
	decelerate_object_and_clear_at_bottom(enemy);
	enemy = SPRITE_RAM + 0x180u;
	decelerate_object_and_clear_at_bottom(enemy);
	enemy = SPRITE_RAM + 0x300u;
	decelerate_object_and_clear_at_bottom(enemy);
	enemy = SPRITES_180480_ADDRESS;
	decelerate_object_and_clear_at_bottom(enemy);
	if (OBJECT(SPRITES_180480_ADDRESS)->sprite_flags == 0u)
	{
		substep_countdown = substep_timer;
		substep_timer = substep_countdown - 1u;
		if (substep_countdown == 1u)
		{
			clear_all_sprite_ram();
			object_table = object_list_069df4_ADDRESS;
			load_stage_object_batch_setup(object_table, &ignored, &ignored_3);
			OBJECT(SPRITE_RAM)->scale = 4u;
			OBJECT(SPRITE_RAM)->wait = 4u;
			OBJECT(SPRITE_RAM)->step = 0u;
			substep_timer = 0xFFu;
			scene_subsubstep++;
		}
	}
}

/* Applies the height scaling to the four multi-part objects at the start of sprite RAM. */
void scale_four_objects_by_height(void)
{
	uint32_t scroll_object = 0;

	scroll_object = 0x180000u;
	scale_object_by_height(scroll_object);
	scroll_object = SPRITE_RAM + 0x180u;
	scale_object_by_height(scroll_object);
	scroll_object = SPRITE_RAM + 0x300u;
	scale_object_by_height(scroll_object);
	nearby_player = SPRITES_180480_ADDRESS;
	scroll_object = SPRITES_180480_ADDRESS;
	scale_object_by_height(scroll_object);
}

/* Skips an object whose sprite flags are zero; otherwise takes how far its y is above 0x58 (at most
   0x58), looks up the scale for that distance in a table, sets it on the object and its next two parts,
   and sets their x to the base x kept in the object's wait and step bytes plus its scroll speed times
   that distance. */
void scale_object_by_height(uint32_t scroll_object)
{
	uint8_t scale = 0;
	uint16_t ground_offset = 0;
	uint32_t scroll_pixel_delta = 0, x_fixed = 0;
	uint16_t y = 0;

	if (OBJECT(scroll_object)->sprite_flags == 0u)
		return;
	y = OBJECT(scroll_object)->y;
	ground_offset = (uint16_t)(y - 0x58u);
	if (y >= 0x58u)
		ground_offset = 0u;
	ground_offset = (uint16_t)(0u - ground_offset);
	ground_distance_0_7 = ground_offset;
	if (ground_offset >= 0x59u)
	{
		ground_offset = 0x58u;
		ground_distance_0_7 = 0x58u;
	}
	script_arguments = scale_by_height_offset_ADDRESS;
	scale = TABLE8(scale_by_height_offset, (uint32_t)(int16_t)ground_offset);
	OBJECT(scroll_object)->scale = scale;
	OBJECT(scroll_object + 0x80u)->scale = scale;
	OBJECT(scroll_object + 0x100u)->scale = scale;
	scroll_pixel_delta = ((uint32_t)OBJECT(scroll_object)->scroll_speed * (int16_t)ground_offset) << 8;
	probe_y_0_15 = scroll_pixel_delta;
	x_fixed = (((uint32_t)OBJECT(scroll_object)->wait << 8u) | OBJECT(scroll_object)->step);
	x_fixed = ((x_fixed << 16) | (x_fixed >> 16)) + scroll_pixel_delta;
	probe_tile_kind_0_15 = x_fixed;
	OBJECT(scroll_object)->x_fixed = x_fixed;
	OBJECT(scroll_object + 0x80u)->x_fixed = x_fixed;
	OBJECT(scroll_object + 0x100u)->x_fixed = x_fixed;
}

/* Skips an object whose sprite flags are zero; for an object at y 0x10 or more, sets the y acceleration
   of it and its next two parts to 0 when its y speed is below 0x31, else to -1 at y 0x20 or more and -2
   below that, and wipes the three parts' memory once y has reached 0x58. */
void decelerate_object_and_clear_at_bottom(uint32_t enemy)
{
	uint16_t count = 0;
	uint32_t cleared_address = 0;
	uint16_t words_remaining = 0;

	if (OBJECT(enemy)->sprite_flags == 0u)
		return;
	if (OBJECT(enemy)->y < 0x10u)
	{
		if (OBJECT(enemy)->y < 0x58u)
			return;
		cleared_address = enemy;
		count = 0x5Fu;
		do
		{
			mem_write16(cleared_address + 2u, 0u);
			mem_write16(cleared_address, 0u);
			words_remaining = count - 1u;
			count = words_remaining;
			cleared_address += 4u;
		} while (words_remaining != 0xFFFFu);
		return;
	}
	if ((uint16_t)OBJECT(enemy)->y_speed < 0x31u)
	{
		OBJECT(enemy)->y_acceleration = 0;
		OBJECT(enemy + 0x80u)->y_acceleration = 0;
		OBJECT(enemy + 0x100u)->y_acceleration = 0;
		if (OBJECT(enemy)->y < 0x58u)
			return;
		cleared_address = enemy;
		count = 0x5Fu;
		do
		{
			mem_write16(cleared_address + 2u, 0u);
			mem_write16(cleared_address, 0u);
			words_remaining = count - 1u;
			count = words_remaining;
			cleared_address += 4u;
		} while (words_remaining != 0xFFFFu);
		return;
	}
	if (OBJECT(enemy)->y >= 0x20u)
	{
		OBJECT(enemy)->y_acceleration = -1;
		OBJECT(enemy + 0x80u)->y_acceleration = -1;
		OBJECT(enemy + 0x100u)->y_acceleration = -1;
		if (OBJECT(enemy)->y < 0x58u)
			return;
		cleared_address = enemy;
		count = 0x5Fu;
		do
		{
			mem_write16(cleared_address + 2u, 0u);
			mem_write16(cleared_address, 0u);
			words_remaining = count - 1u;
			count = words_remaining;
			cleared_address += 4u;
		} while (words_remaining != 0xFFFFu);
		return;
	}
	OBJECT(enemy)->y_acceleration = -2;
	OBJECT(enemy + 0x80u)->y_acceleration = -2;
	OBJECT(enemy + 0x100u)->y_acceleration = -2;
	if (OBJECT(enemy)->y < 0x58u)
		return;
	cleared_address = enemy;
	count = 0x5Fu;
	do
	{
		mem_write16(cleared_address + 2u, 0u);
		mem_write16(cleared_address, 0u);
		words_remaining = count - 1u;
		count = words_remaining;
		cleared_address += 4u;
	} while (words_remaining != 0xFFFFu);
}

/* Processes the display list and grows the first sprite RAM object's scale in steps of 0x40 (as a 16-bit
   fraction) until it reaches 0x20, then counts the substep timer down and on expiry removes the palette
   lookup entry and advances the scene substep. */
void update_wave_sprite_scroll(void)
{
	uint32_t entry_list = 0, object = 0;
	uint8_t substep_countdown = 0;
	uint32_t wait_halfword = 0;

	step_colour_cycles(0u);
	object = SPRITE_RAM;
	if (OBJECT(SPRITE_RAM)->scale < 0x20u)
	{
		wait_halfword = (((uint32_t)OBJECT(object)->wait << 8u) | OBJECT(object)->step) + 0x40u;
		OBJECT(object)->wait = (uint8_t)(wait_halfword >> 8u);
		OBJECT(object)->step = (uint8_t)wait_halfword;
		OBJECT(object)->scale = OBJECT(object)->wait;
		return;
	}
	substep_countdown = substep_timer;
	substep_timer = substep_countdown - 1u;
	if (substep_countdown != 1u)
		return;
	entry_list = wave_display_colour_cycles_ADDRESS;
	stop_colour_cycles(entry_list);
	scene_substep++;
}
