/**
 *    Name:        bosses/bosses.c
 *    Description: the bosses: their states, actions and battles
 *    Version:     0.1.0
 *    Created:     29-11-2026
 *    Modified:    10-12-2026
 *    Author:      Sebastian Toyos
 *
 *    Sunset Riders (arcade, Konami 1991): the game's 68000 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Runs the boss's state machine, dispatching to the correct handler for score display, flag clearing, or
   timer decrement based on the state. */
uint32_t run_boss_state(uint16_t state, uint32_t object, uint32_t return_value)
{
	switch (state)
	{
	case 0:
		return setup_boss_score_display(object);
	case 4:
		idle_boss_score_display_state();
		return return_value;
	case 8:
		return setup_boss_score_display_second(object);
	case 12:
		boss_rider_tick_timer(object);
		return return_value;
	}
	unreachable();
}

/* Sets up the boss's score display by reading animation and score data from the object, writing the
   score digit with priority, and incrementing the digit counter. */
uint32_t setup_boss_score_display(uint32_t object)
{
	uint8_t bcd_count = 0, digit_value = 0;
	uint32_t score_data_ptr = 0, score_digit_count = 0, vram_base = 0;

	OBJECT(object)->animations = TABLE32(animation_bases_007d22, (uint32_t)(int16_t)(OBJECT(object)->speed << 2));
	score_data_ptr = TABLE32(boss_score_places, (uint32_t)(int16_t)(OBJECT(object)->status << 2));
	OBJECT(object)->parts = 2u;
	OBJECT(object)->x = BOSS_SCORE_PLACE(score_data_ptr)->x;
	score_data_ptr += 2u;
	OBJECT(object)->y = BOSS_SCORE_PLACE(score_data_ptr - 0x2u)->y;
	OBJECT(object)->draw_order = 0x80u;
	OBJECT(object + 0x80u)->draw_order = 0x80u;
	score_data_ptr += 2u;
	vram_base = BOSS_SCORE_PLACE(score_data_ptr - 0x4u)->vram_base;
	probe_tile_kind_0_15 = BOSS_SCORE_PLACE(score_data_ptr - 0x4u)->digit_style;
	bcd_count = 0u;
	digit_value = probe_tile_kind_0_15 & 0xFFu;
	score_digit_count = draw_two_digit_row_with_priority(digit_value, bcd_count, vram_base);
	OBJECT(object)->state++;
	return score_digit_count;
}

/* Does nothing: it is the empty handler of the fourth state of the boss state dispatch. */
void idle_boss_score_display_state(void)
{
}

/* Writes the second score digit with priority from the object's status table entry, sets a colour
   override on the object and the one after it, sets bit 1 of their animation flags, starts a 12 frame
   timer and advances the state. */
uint32_t setup_boss_score_display_second(uint32_t object)
{
	uint8_t digit_value = 0, hits = 0;
	uint16_t status_shifted = 0;
	uint32_t display_result = 0, score_table_entry = 0, vram_base = 0;

	status_shifted = (uint16_t)(OBJECT(object)->status << 2);
	score_table_entry = TABLE32(boss_score_places, (uint32_t)(int16_t)status_shifted) + 4u;
	vram_base = BOSS_SCORE_PLACE(score_table_entry - 0x4u)->vram_base;
	probe_tile_kind_0_15 = BOSS_SCORE_PLACE(score_table_entry - 0x4u)->digit_style;
	hits = BONUS_HIT_COUNTER(TABLE32(bonus_hit_counters, (uint32_t)(int16_t)status_shifted))->hits;
	digit_value = probe_tile_kind_0_15 & 0xFFu;
	display_result = draw_two_digit_row_with_priority(digit_value, hits, vram_base);
	OBJECT(object)->colour_override = 0x2Cu;
	OBJECT(object + 0x80u)->colour_override = 0x2Cu;
	OBJECT(object)->animation_flags |= 1u;
	OBJECT(object + 0x80u)->animation_flags |= 1u;
	OBJECT(object)->timer = 0xCu;
	OBJECT(object)->state++;
	return display_result;
}

/* Counts the object's timer down and, when it reaches one, clears two fields, sets a flag bit in two
   places and starts the object's next state. */
void boss_rider_tick_timer(uint32_t object)
{
	uint8_t timer = 0;

	timer = OBJECT(object)->timer;
	OBJECT(object)->timer = timer - 1u;
	if (timer == 1u)
	{
		OBJECT(object)->colour_override = 0u;
		OBJECT(object + 0x80u)->colour_override = 0u;
		OBJECT(object)->animation_flags |= 1u;
		OBJECT(object + 0x80u)->animation_flags |= 1u;
		OBJECT(object)->state = 1u;
	}
}

/* Dispatches the boss phase through a jump table, handling Simon Greedwell spawning, boss entry sound,
   and sprite death. */
uint32_t dispatch_boss_phase(uint32_t return_value, uint16_t boss_step, uint32_t boss_object)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(simon_greedwell_states, 0x8u + (uint32_t)(int16_t)boss_step);
	switch (jump_target)
	{
	case spawn_boss_simon_greedwell_ADDRESS:
		return spawn_boss_simon_greedwell(boss_object);
	case play_boss_entry_sound_ADDRESS:
		play_boss_entry_sound(boss_object);
		return return_value;
	case trigger_simon_greedwell_defeat_ADDRESS:
		trigger_simon_greedwell_defeat(boss_object);
		return return_value;
	case skip_boss_phase_step_ADDRESS:
		skip_boss_phase_step();
		return return_value;
	}
	unreachable();
}

/* Loads Simon Greedwell's parts from the ROM table, sets his initial direction, increments the part
   counter, and triggers the boss appearance sequence. */
uint32_t spawn_boss_simon_greedwell(uint32_t wave_data)
{
	uint32_t ignored = 0, parts_table_address = 0, parts_table_offset = 0;

	OBJECT(wave_data)->animations = simon_greedwell_first_animation_ADDRESS;
	parts_table_address = simon_greedwell_parts_ADDRESS;
	load_object_data_from_table(wave_data, &parts_table_offset, &ignored, &parts_table_address);
	set_boss_health_by_player_count(wave_data, parts_table_address);
	OBJECT(wave_data)->state++;
	start_boss_appearance(wave_data);
	return parts_table_offset;
}

/* Sets the boss's entry_timer to 128 frames, clears stage_music and queues sound number 253. */
void start_boss_appearance(uint32_t boss)
{
	uint8_t sound_byte = 0;

	OBJECT(boss)->entry_timer = 0x80u;
	stage_music = 0u;
	sound_byte = 0xFDu;
	queue_or_play_sound(sound_byte, 0u);
}

/* Counts down the boss's entry timer each frame and plays the stored sound when the timer reaches one. */
void tick_boss_entry_timer(uint8_t sound_number, uint32_t boss)
{
	uint8_t entry_timer = 0;

	if (OBJECT(boss)->entry_timer != 0u)
	{
		entry_timer = OBJECT(boss)->entry_timer;
		OBJECT(boss)->entry_timer = entry_timer - 1u;
		if (entry_timer == 1u)
		{
			stage_music = sound_number;
			queue_or_play_sound(sound_number, 0u);
			return;
		}
	}
}

/* Ticks the boss's entry timer with sound number 131, which the timer plays when it expires. */
void play_boss_entry_sound(uint32_t boss)
{
	uint8_t sound_number = 0;

	sound_number = 0x83u;
	tick_boss_entry_timer(sound_number, boss);
}

/* Marks the boss as defeated: steps its state back one, sets boss_death_cleanup and boss_defeated,
   advances scene_step and puts the object in action 3 at step 0. */
void trigger_simon_greedwell_defeat(uint32_t object)
{
	OBJECT(object)->state--;
	boss_death_cleanup = 1u;
	boss_defeated = 1u;
	scene_step++;
	OBJECT(object)->action = 3u;
	OBJECT(object)->step = 0u;
}

/* An empty function body that performs no operations on any object or board state. */
void skip_boss_phase_step(void)
{
}

/* Dispatches the boss's per-frame step by its state byte to the boss state machine, state step, wave
   phase, or step dispatch handler. */
void dispatch_boss_step_state(uint32_t boss, uint32_t *p_speed_x, uint32_t *p_speed_y, uint32_t *p_speed_z, uint32_t *p_speed_flag, uint32_t *p_wave_data, uint32_t *p_tile_pointer)
{
	switch (OBJECT(boss)->action)
	{
	case 0:
		run_boss_state_machine(boss, p_speed_y, p_speed_flag, p_wave_data, p_tile_pointer);
		return;
	case 1:
		run_boss_state_step(boss, p_speed_x, p_speed_y, p_speed_z, p_speed_flag, p_wave_data);
		return;
	case 2:
		dispatch_boss_wave_phase(boss, p_speed_x, p_speed_y, p_speed_z, p_speed_flag, p_wave_data, p_tile_pointer);
		return;
	case 3:
		boss_step_dispatch(boss, p_speed_x, p_speed_y, p_speed_z, p_speed_flag, p_wave_data, p_tile_pointer);
		return;
	}
}

/* Runs the boss's action 0 sequence by its step: waits for the boss to reach its x, fades the palette,
   updates sprite RAM, begins the walk cycle, then starts the wave phases. */
void run_boss_state_machine(uint32_t boss, uint32_t *p_count, uint32_t *p_speed, uint32_t *p_last_palette_word, uint32_t *p_tile_pointer)
{
	switch (OBJECT(boss)->step)
	{
	case 0:
		advance_step_at_entry_x(boss);
		return;
	case 1:
		update_fade_palette(boss, p_count, p_speed, p_last_palette_word, p_tile_pointer);
		return;
	case 2:
		update_object_sprite_carry(boss, p_count, p_last_palette_word, p_tile_pointer);
		return;
	case 3:
		*p_speed = begin_boss_walk_cycle(*p_speed, boss);
		return;
	case 4:
		*p_speed = start_boss_wave_phases(*p_speed, boss);
		return;
	}
}

/* Once the object's x is 266 or less, sets its wait to 16 and advances its step. */
void advance_step_at_entry_x(uint32_t object)
{
	if (OBJECT(object)->x <= 0x10Au)
	{
		OBJECT(object)->wait = 0x10u;
		OBJECT(object)->step++;
	}
}

/* Counts down the object's wait and, when it expires, advances its step, sets y_speed to the negative of
   its speed and decodes a fixed list of palette entries. */
void update_fade_palette(uint32_t object, uint32_t *p_count, uint32_t *p_last_palette_word, uint32_t *p_last_shifted_word, uint32_t *p_tile_pointer)
{
	uint32_t entry_list = 0;
	uint8_t wait = 0;

	wait = OBJECT(object)->wait;
	OBJECT(object)->wait = wait - 1u;
	if (wait == 1u)
	{
		OBJECT(object)->step++;
		OBJECT(object)->y_speed = 0u - OBJECT(object)->speed;
		entry_list = fade_00e542_ADDRESS;
		start_palette_fade(entry_list, p_count, p_last_palette_word, p_last_shifted_word, p_tile_pointer);
	}
}

/* Runs one pass of the sprite RAM word update and advances the object's step when that update reports it
   is complete. */
void update_object_sprite_carry(uint32_t object, uint32_t *p_count, uint32_t *p_packed_nybbles, uint32_t *p_next_write_ptr)
{
	uint32_t update_complete = 0;

	step_palette_fade(p_count, p_packed_nybbles, p_next_write_ptr, &update_complete);
	if (update_complete)
		OBJECT(object)->step++;
}

/* Once the boss's y is 192 or less, zeroes its speeds and accelerations, advances its step, starts
   animation 1 with a 108 frame wait, resets the sprite write position and queues sound number 38. */
uint32_t begin_boss_walk_cycle(uint32_t return_value, uint32_t boss)
{
	uint8_t sound_byte = 0;
	uint32_t sprite_write_position = 0;

	if (OBJECT(boss)->y > 0xC0u)
		return return_value;
	OBJECT(boss)->x_acceleration = 0;
	OBJECT(boss)->x_speed = 0;
	OBJECT(boss)->y_acceleration = 0;
	OBJECT(boss)->y_speed = 0;
	OBJECT(boss)->step++;
	OBJECT(boss)->animation = 1u;
	OBJECT(boss)->animation_flags = 0u;
	OBJECT(boss)->wait = 0x6Cu;
	sprite_write_position = return_zero_in_ground_distance();
	sound_byte = 0x26u;
	queue_or_play_sound(sound_byte, 0u);
	return sprite_write_position;
}

/* When the object's wait expires, sets combat bit 64, moves it to action 2 at step 0, clears both enemy
   group counts, sets the angle of its three parts, takes substep from the player count (4 in the second
   loop), sets wait from the difficulty rank, sets the draw orders, clears boss_active and sets the
   sprite write position to maximum. */
uint32_t start_boss_wave_phases(uint32_t result, uint32_t object)
{
	uint16_t player_count_index = 0;
	uint8_t wait = 0;

	wait = OBJECT(object)->wait;
	OBJECT(object)->wait = wait - 1u;
	if (wait != 1u)
		return result;
	OBJECT(object)->combat |= 0x40u;
	OBJECT(object)->action = 2u;
	OBJECT(object)->step = 0u;
	group1_enemy_count = 0u;
	group2_enemy_count = 0u;
	OBJECT(object)->angle = 0x80u;
	OBJECT(object + 0x80u)->angle = 0x80u;
	OBJECT(object + 0x100u)->angle = 0x80u;
	player_count_index = player_count;
	if (second_loop != 0u)
		player_count_index = 4u;
	OBJECT(object)->sub_step = boss_substep_by_player_count[player_count_index];
	OBJECT(object)->table = object_death_part_record_ADDRESS;
	OBJECT(object)->wait = TABLE8(rider_motion_records_71, (uint32_t)(int16_t)((uint32_t)(int8_t)difficulty_rank << 1));
	OBJECT(object)->draw_order = 8u;
	OBJECT(object + 0x80u)->draw_order = 0x20u;
	OBJECT(object + 0x100u)->draw_order = 0x20u;
	boss_active = 0u;
	result = return_minus_one_in_ground_distance();
	return result;
}

/* Reads the boss's animation state and dispatches to the matching handler to update its sprite frame,
   walk, attack, timer, delay, or jump. */
void run_boss_state_step(uint32_t boss, uint32_t *p_x_position, uint32_t *p_y_position, uint32_t *p_speed_flag, uint32_t *p_facing_angle, uint32_t *p_facing_vector)
{
	uint16_t step_jump_offset = 0;

	step_jump_offset = (uint16_t)((uint32_t)(int8_t)OBJECT(boss)->step << 2);
	switch (step_jump_offset)
	{
	case 0:
		boss_move_or_resume_waves(step_jump_offset, boss, p_x_position, p_y_position, p_speed_flag, p_facing_angle, p_facing_vector);
		break;
	case 4:
		aim_boss_and_count_wait(boss, p_facing_angle, p_facing_vector);
		break;
	case 8:
		handle_boss_attack_transition(boss);
		break;
	case 12:
		set_step_four_on_animation_flag(boss);
		break;
	case 16:
		restart_step_on_animation_flag(boss);
		break;
	case 20:
		update_boss_delay_timer(step_jump_offset, boss, p_x_position, p_y_position, p_speed_flag, p_facing_angle, p_facing_vector);
		break;
	case 24:
		start_boss_jump_attack(boss, p_facing_angle, p_facing_vector);
		break;
	}
}

/* While no waves remain or both enemy groups still have members, computes the speeds toward the target
   and advances the boss's step if the returned object's mode is set; otherwise puts the boss back in
   action 2 at step 0. */
void boss_move_or_resume_waves(uint32_t speed_z, uint32_t boss_object, uint32_t *p_x_position, uint32_t *p_y_position, uint32_t *p_speed_flag, uint32_t *p_speed_x, uint32_t *p_speed_y)
{
	uint32_t object = 0;

	if (OBJECT(boss_object)->sub_step == 0u || (group1_enemy_count != 0u && group2_enemy_count != 0u))
	{
		update_nearest_player(boss_object, p_x_position, p_y_position, p_speed_flag, p_speed_x, p_speed_y, &speed_z, &object);
		if (OBJECT(object)->mode != 0u)
			OBJECT(boss_object)->step++;
	}
	else
	{
		OBJECT(boss_object)->action = 2u;
		OBJECT(boss_object)->step = 0u;
	}
}

/* Computes the boss's facing toward its target, clamps its aim angle to 80..176 and copies it to the
   angle of its three parts, then counts down wait: when it expires it advances the step and sets script
   flag 16, otherwise it holds the step and sets bit 1 of the animation flags of the three parts. */
void aim_boss_and_count_wait(uint32_t boss, uint32_t *p_facing_angle, uint32_t *p_facing_vector)
{
	uint32_t ignored_2 = 0;
	uint8_t clamped_aim_angle = 0;
	uint32_t boss_object = 0, ignored = 0, sprite_offset = 0;
	uint8_t wait = 0;

	boss_object = boss;
	get_nearest_player_object(boss_object, &ignored, &sprite_offset, &ignored_2);
	compute_sprite_facing_from_offset(boss, boss_object, sprite_offset, p_facing_angle, p_facing_vector, &ignored);
	clamped_aim_angle = OBJECT(boss)->aim_angle;
	if (clamped_aim_angle < 0x50u)
		clamped_aim_angle = 0x50u;
	if (clamped_aim_angle > 0xB0u)
		clamped_aim_angle = 0xB0u;
	OBJECT(boss)->aim_angle = clamped_aim_angle;
	OBJECT(boss)->angle = clamped_aim_angle;
	OBJECT(boss + 0x80u)->angle = clamped_aim_angle;
	OBJECT(boss + 0x100u)->angle = clamped_aim_angle;
	wait = OBJECT(boss)->wait;
	OBJECT(boss)->wait = wait - 1u;
	if (wait == 1u)
	{
		OBJECT(boss)->step++;
		OBJECT(boss)->script_flags |= 0x10u;
		return;
	}
	OBJECT(boss)->step--;
	OBJECT(boss)->animation_flags |= 1u;
	OBJECT(boss + 0x80u)->animation_flags |= 1u;
	OBJECT(boss + 0x100u)->animation_flags |= 1u;
}

/* Reads and clears the boss's script flags: flag 2 sends it to step 4; flag 1 clears bit 2 of the
   animation flags of its three parts, queues sound number 10 and sends it to step 5 with a difficulty
   based wait if flag 16 was set, otherwise to the next step. */
void handle_boss_attack_transition(uint32_t boss)
{
	uint8_t sound_byte = 0;
	uint8_t script_flags_bit2_read = 0, script_flags_bit1_read = 0, script_flags_bit16_read = 0;

	script_flags_bit2_read = OBJECT(boss)->script_flags;
	OBJECT(boss)->script_flags = script_flags_bit2_read & ~2u;
	if ((script_flags_bit2_read & 2u) != 0u)
	{
		OBJECT(boss)->step = 4u;
		return;
	}
	script_flags_bit1_read = OBJECT(boss)->script_flags;
	OBJECT(boss)->script_flags = script_flags_bit1_read & ~1u;
	if ((script_flags_bit1_read & 1u) == 0u)
		return;
	OBJECT(boss)->animation_flags &= ~4u;
	OBJECT(boss + 0x80u)->animation_flags &= ~4u;
	OBJECT(boss + 0x100u)->animation_flags &= ~4u;
	sound_byte = 0xAu;
	queue_or_play_sound(sound_byte, 0u);
	script_flags_bit16_read = OBJECT(boss)->script_flags;
	OBJECT(boss)->script_flags = script_flags_bit16_read & 0xEFu;
	if ((script_flags_bit16_read & 0x10u) != 0u)
	{
		OBJECT(boss)->step = 5u;
		OBJECT(boss)->wait = TABLE8(rider_motion_records_71, 0x1u + (uint32_t)(int16_t)((uint32_t)(int8_t)difficulty_rank << 1));
		return;
	}
	OBJECT(boss)->step++;
}

/* When bit 2 of the object's animation flags is set, sets its step to 4. */
void set_step_four_on_animation_flag(uint32_t object)
{
	if ((OBJECT(object)->animation_flags & 4u) != 0u)
		OBJECT(object)->step = 4u;
}

/* When bit 2 of the object's animation flags is set, sets its step to 0 and its wait from the difficulty
   rank table. */
void restart_step_on_animation_flag(uint32_t object)
{
	if ((OBJECT(object)->animation_flags & 4u) != 0u)
	{
		OBJECT(object)->step = 0u;
		OBJECT(object)->wait = TABLE8(rider_motion_records_71, (uint32_t)(int16_t)((uint32_t)(int8_t)difficulty_rank << 1));
	}
}

/* Decrements the boss delay timer; when it reaches one, increments the animation frame and resets it to
   four if the sprite is no longer active. */
void update_boss_delay_timer(uint32_t speed_z, uint32_t boss_object, uint32_t *p_x_position, uint32_t *p_y_position, uint32_t *p_speed_flag, uint32_t *p_speed_x, uint32_t *p_speed_y)
{
	uint32_t object = 0;
	uint8_t wait = 0;

	wait = OBJECT(boss_object)->wait;
	OBJECT(boss_object)->wait = wait - 1u;
	if (wait == 1u)
	{
		OBJECT(boss_object)->step++;
		update_nearest_player(boss_object, p_x_position, p_y_position, p_speed_flag, p_speed_x, p_speed_y, &speed_z, &object);
		if (OBJECT(object)->mode == 0u)
			OBJECT(boss_object)->step = 4u;
	}
}

/* Computes the boss's facing toward its target, clamps its aim angle to 80..176 on its three parts, then
   starts animation 4, sets step 2 and sets script flag 16. */
void start_boss_jump_attack(uint32_t boss, uint32_t *p_facing_angle, uint32_t *p_facing_vector)
{
	uint32_t ignored_2 = 0;
	uint8_t clamped_aim_angle = 0;
	uint32_t boss_object = 0, ignored = 0, sprite_frame = 0;

	boss_object = boss;
	get_nearest_player_object(boss_object, &ignored, &sprite_frame, &ignored_2);
	compute_sprite_facing_from_offset(boss, boss_object, sprite_frame, p_facing_angle, p_facing_vector, &ignored);
	clamped_aim_angle = OBJECT(boss)->aim_angle;
	if (clamped_aim_angle < 0x50u)
		clamped_aim_angle = 0x50u;
	if (clamped_aim_angle > 0xB0u)
		clamped_aim_angle = 0xB0u;
	OBJECT(boss)->aim_angle = clamped_aim_angle;
	OBJECT(boss)->angle = clamped_aim_angle;
	OBJECT(boss + 0x80u)->angle = clamped_aim_angle;
	OBJECT(boss + 0x100u)->angle = clamped_aim_angle;
	OBJECT(boss)->animation = 4u;
	OBJECT(boss)->animation_flags = 0u;
	OBJECT(boss)->step = 2u;
	OBJECT(boss)->script_flags |= 0x10u;
}

/* Dispatches the boss's action 2 by its step: starts a wave batch, waits for the spawner to finish with
   a delay, or steps back and spawns the batch of the empty enemy group. */
void dispatch_boss_wave_phase(uint32_t boss_object, uint32_t *p_spawn_result, uint32_t *p_y_position, uint32_t *p_speed_x, uint32_t *p_speed_y, uint32_t *p_speed_z, uint32_t *p_wave_data_out)
{
	switch (OBJECT(boss_object)->step)
	{
	case 0:
		advance_boss_wave_phase(boss_object, p_spawn_result, p_y_position, p_speed_x, p_speed_y, p_speed_z, p_wave_data_out);
		return;
	case 1:
		advance_wave_spawner_with_delay(boss_object, p_spawn_result, p_y_position, p_speed_x, p_speed_y, p_speed_z, p_wave_data_out);
		return;
	case 2:
		retreat_boss_wave_phase(boss_object, p_spawn_result, p_y_position, p_speed_x, p_speed_y, p_speed_z, p_wave_data_out);
		return;
	}
}

/* Picks the enemy script of the missing group; if both groups still have members it sends the boss back
   to action 1, otherwise it advances the step, starts animation 3, sets the draw orders of its three
   parts and initialises the wave batch. */
void advance_boss_wave_phase(uint32_t boss, uint32_t *p_sub_state, uint32_t *p_count, uint32_t *p_y_position, uint32_t *p_speed_x, uint32_t *p_speed_y, uint32_t *p_object_pointer)
{
	uint32_t ignored = 0, ignored_2 = 0, table_address = 0;

	table_address = child_script_0212c6_ADDRESS;
	if (group1_enemy_count != 0u)
	{
		table_address = child_script_0212d8_ADDRESS;
		if (group2_enemy_count != 0u)
		{
			OBJECT(boss)->action = 1u;
			return;
		}
	}
	OBJECT(boss)->step++;
	OBJECT(boss)->animation = 3u;
	OBJECT(boss)->animation_flags = 0u;
	OBJECT(boss)->draw_order = 8u;
	OBJECT(boss + 0x80u)->draw_order = 8u;
	OBJECT(boss + 0x100u)->draw_order = 8u;
	initialise_wave_batch(boss, table_address, p_sub_state, p_count, p_y_position, p_speed_x, p_speed_y, &ignored, &ignored_2, p_object_pointer);
}

/* When bit 2 of the animation flags is set, advances the wave spawner and, if it reports 15, consumes
   one wave: the boss returns to attack when no waves remain or both enemy groups are alive, otherwise it
   moves to the next step. */
void advance_wave_spawner_with_delay(uint32_t object, uint32_t *p_spawn_result, uint32_t *p_spawn_data, uint32_t *p_speed_x, uint32_t *p_speed_y, uint32_t *p_speed_z, uint32_t *p_wave_data_pointer)
{
	uint32_t ignored = 0;

	if ((OBJECT(object)->animation_flags & 4u) != 0u)
	{
		advance_wave_spawner_direct(object, &ignored, p_spawn_data, p_speed_x, p_speed_y, p_speed_z, p_wave_data_pointer);
		*p_spawn_result = probe_x_0_7 & 0xFFu;
		if (*p_spawn_result == 0xFu)
		{
			OBJECT(object)->sub_step--;
			if (OBJECT(object)->sub_step == 0u || (group1_enemy_count != 0u && group2_enemy_count != 0u))
				resume_boss_attack(object);
			else
				OBJECT(object)->step++;
		}
	}
}

/* Puts the boss back into action 1 at step 0, starts animation 4 and sets the draw order of its three
   parts to 8, 32 and 32. */
void resume_boss_attack(uint32_t object)
{
	OBJECT(object)->action = 1u;
	OBJECT(object)->step = 0u;
	OBJECT(object)->animation = 4u;
	OBJECT(object)->animation_flags = 0u;
	OBJECT(object)->draw_order = 8u;
	OBJECT(object + 0x80u)->draw_order = 0x20u;
	OBJECT(object + 0x100u)->draw_order = 0x20u;
}

/* Steps the boss back one phase and initialises the wave batch of whichever enemy group is empty (the
   first group's script first); when both groups have members it returns the boss to attack. */
void retreat_boss_wave_phase(uint32_t boss, uint32_t *p_sub_state, uint32_t *p_count, uint32_t *p_y_position, uint32_t *p_speed_x, uint32_t *p_speed_y, uint32_t *p_object_pointer)
{
	uint32_t ignored = 0, ignored_2 = 0, incoming_object_pointer = 0, incoming_sub_state = 0, table_address = 0;

	table_address = child_script_0212c6_ADDRESS;
	if (group1_enemy_count != 0u)
	{
		table_address = child_script_0212d8_ADDRESS;
		if (group2_enemy_count != 0u)
		{
			resume_boss_attack(boss);
			return;
		}
	}
	OBJECT(boss)->step--;
	*p_sub_state = incoming_sub_state;
	*p_object_pointer = incoming_object_pointer;
	initialise_wave_batch(boss, table_address, p_sub_state, p_count, p_y_position, p_speed_x, p_speed_y, &ignored, &ignored_2, p_object_pointer);
}

/* Runs the boss's action 3 sequence by its step: spawns a batch with animation 5, starts the fall,
   checks the landing hits, waits, plays animation 6 and finally raises scene_step. */
void boss_step_dispatch(uint32_t boss, uint32_t *p_sound_byte, uint32_t *p_tile_number, uint32_t *p_collision_tile, uint32_t *p_speed, uint32_t *p_y_distance, uint32_t *p_target_slot)
{
	uint32_t tile_number = *p_tile_number;

	switch (OBJECT(boss)->step)
	{
	case 0:
		spawn_boss_attack_wave(boss, p_sound_byte, &tile_number, p_collision_tile, p_speed, p_y_distance, p_target_slot);
		break;
	case 1:
		set_y_acceleration_on_animation_flag(boss);
		break;
	case 2:
		boss_stomp_hit_check(tile_number, boss, p_collision_tile, p_speed, p_y_distance, p_target_slot);
		break;
	case 3:
		boss_downward_hit_check(tile_number, boss, p_collision_tile, p_speed, p_y_distance, p_target_slot);
		break;
	case 4:
		*p_speed = begin_boss_wait_after_landing(*p_speed, boss);
		break;
	case 5:
		decrement_enemy_delay_timer(boss);
		break;
	case 6:
		*p_speed = arm_boss_phase_with_wait_after_animation(*p_speed, boss);
		break;
	case 7:
		decrement_delay_trigger_event(boss);
		break;
	case 8:
		empty_boss_final_step();
		break;
	}
	*p_tile_number = (*p_tile_number & 0xFFFF0000u) | (tile_number & 0xFFFFu);
}

/* Increments the boss's wave phase, resets its animation fields, spawns a batch of enemies, and queues
   two attack sounds. */
void spawn_boss_attack_wave(uint32_t boss, uint32_t *p_sound_byte, uint32_t *p_count, uint32_t *p_y_position, uint32_t *p_speed_x, uint32_t *p_speed_y, uint32_t *p_object_pointer)
{
	uint8_t sound_byte = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, spawn_script = 0;

	OBJECT(boss)->step++;
	OBJECT(boss)->animation = 5u;
	OBJECT(boss)->animation_flags = 0u;
	OBJECT(boss)->draw_order = 8u;
	OBJECT(boss + 0x80u)->draw_order = 8u;
	OBJECT(boss + 0x100u)->draw_order = 8u;
	spawn_script = child_script_0213e4_ADDRESS;
	initialise_wave_batch(boss, spawn_script, &ignored, p_count, p_y_position, p_speed_x, p_speed_y, &ignored_2, &ignored_3, p_object_pointer);
	*p_sound_byte = probe_x_0_7 & 0xFFu;
	sound_byte = 0xFEu;
	queue_or_play_sound(sound_byte, spawn_script);
	sound_byte = 9u;
	queue_or_play_sound(sound_byte, spawn_script);
}

/* When bit 2 of the object's animation flags is set, sets its y_acceleration to -48 and advances its
   step. */
void set_y_acceleration_on_animation_flag(uint32_t object)
{
	if ((OBJECT(object)->animation_flags & 4u) != 0u)
	{
		OBJECT(object)->y_acceleration = -0x30;
		OBJECT(object)->step++;
	}
}

/* Caps the fall speed; when the boss hits the ground it snaps its y to it, zeroes its speeds, clears bit
   2 of the animation flags of its three parts, advances its step, sets a y_acceleration of -64, launches
   itself again with a direction vector and queues sound number 78. */
void boss_stomp_hit_check(uint32_t tile_number, uint32_t boss, uint32_t *p_collision_tile, uint32_t *p_collision_distance, uint32_t *p_y_distance, uint32_t *p_target_slot)
{
	uint32_t ground_found = 0, ignored = 0;
	uint8_t sound_byte = 0;
	uint32_t object = 0, y_position = 0;

	if (OBJECT(boss)->y_speed < -0x700)
	{
		OBJECT(boss)->y_speed = -0x700;
		OBJECT(boss)->y_acceleration = 0;
	}
	*p_y_distance = 0u;
	fetch_x_offset_0_7 = 0u;
	fetch_x_offset_16_31 = 0u;
	y_position = 0xFFE0u;
	check_sprite_collision(tile_number, boss, 0u, p_collision_tile, p_collision_distance, p_y_distance, &y_position, p_target_slot, &ground_found, &ignored);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (ground_found)
	{
		*p_collision_distance = (*p_collision_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		OBJECT(boss)->y += *p_collision_distance;
		OBJECT(boss)->x_acceleration = 0;
		OBJECT(boss)->x_speed = 0;
		OBJECT(boss)->y_acceleration = 0;
		OBJECT(boss)->y_speed = 0;
		OBJECT(boss)->animation_flags &= ~4u;
		OBJECT(boss + 0x80u)->animation_flags &= ~4u;
		OBJECT(boss + 0x100u)->animation_flags &= ~4u;
		OBJECT(boss)->step++;
		OBJECT(boss)->y_acceleration = -0x40;
		*p_collision_tile &= ~0xFFu;
		*p_collision_distance = (*p_collision_distance & ~0xFFFFu) | 0x480u;
		ground_distance_0_7 = *p_collision_distance;
		object = boss;
		*p_y_distance = set_sprite_direction_vector(*p_collision_tile, *p_collision_distance, object);
		sound_byte = 0x4Eu;
		queue_or_play_sound(sound_byte, 0u);
	}
}

/* Checks for a collision below a falling boss and on hit advances the boss's state to the next animation
   step. */
void boss_downward_hit_check(uint32_t tile_number, uint32_t boss, uint32_t *p_collision_tile, uint32_t *p_collision_distance, uint32_t *p_y_distance, uint32_t *p_target_slot)
{
	uint32_t ground_found = 0, ignored = 0;
	uint32_t y_position = 0;

	if (OBJECT(boss)->y_speed < -0x700)
	{
		OBJECT(boss)->y_speed = -0x700;
		OBJECT(boss)->y_acceleration = 0;
	}
	if ((int8_t)(uint8_t)(OBJECT(boss)->y_speed >> 8u) >= 0)
		return;
	*p_y_distance = 0u;
	fetch_x_offset_0_7 = 0u;
	fetch_x_offset_16_31 = 0u;
	y_position = 0xFFE0u;
	check_sprite_collision(tile_number, boss, 0u, p_collision_tile, p_collision_distance, p_y_distance, &y_position, p_target_slot, &ground_found, &ignored);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (ground_found == 0u)
	{
		return;
	}
	*p_collision_distance = (*p_collision_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
	OBJECT(boss)->y += *p_collision_distance;
	OBJECT(boss)->x_acceleration = 0;
	OBJECT(boss)->x_speed = 0;
	OBJECT(boss)->y_acceleration = 0;
	OBJECT(boss)->y_speed = 0;
	OBJECT(boss)->animation_flags &= ~4u;
	OBJECT(boss + 0x80u)->animation_flags &= ~4u;
	OBJECT(boss + 0x100u)->animation_flags &= ~4u;
	OBJECT(boss)->step++;
}

/* When bit 2 of its animation flags is set, clears that bit on the boss's three parts, sets wait to 132,
   advances the step, resets the sprite write position and queues sound number 39. */
uint32_t begin_boss_wait_after_landing(uint32_t return_value, uint32_t object)
{
	uint8_t sound_byte = 0;
	uint32_t sprite_write_position = 0;

	if ((OBJECT(object)->animation_flags & 4u) == 0u)
		return return_value;
	OBJECT(object)->animation_flags &= ~4u;
	OBJECT(object + 0x80u)->animation_flags &= ~4u;
	OBJECT(object + 0x100u)->animation_flags &= ~4u;
	OBJECT(object)->wait = 0x84u;
	OBJECT(object)->step++;
	sprite_write_position = return_zero_in_ground_distance();
	sound_byte = 0x27u;
	queue_or_play_sound(sound_byte, 0u);
	return sprite_write_position;
}

/* Decrements the enemy's delay counter and when it reaches zero increments the step counter and resets
   the animation frame. */
void decrement_enemy_delay_timer(uint32_t enemy)
{
	uint8_t wait = 0;

	wait = OBJECT(enemy)->wait;
	OBJECT(enemy)->wait = wait - 1u;
	if (wait == 1u)
	{
		OBJECT(enemy)->step++;
		OBJECT(enemy)->animation = 6u;
		OBJECT(enemy)->animation_flags = 0u;
	}
}

/* When bit 2 of the animation flags is set, advances the step, sets wait to 128, sets boss_phase_armed
   and sets the sprite write position to maximum. */
uint32_t arm_boss_phase_with_wait_after_animation(uint32_t result, uint32_t object)
{
	if ((OBJECT(object)->animation_flags & 4u) != 0u)
	{
		OBJECT(object)->step++;
		OBJECT(object)->wait = 0x80u;
		boss_phase_armed = 1u;
		result = return_minus_one_in_ground_distance();
	}
	return result;
}

/* Decrements the enemy's delay counter and when it reaches zero increments the step counter and signals
   a global event. */
void decrement_delay_trigger_event(uint32_t enemy)
{
	uint8_t wait = 0;

	wait = OBJECT(enemy)->wait;
	OBJECT(enemy)->wait = wait - 1u;
	if (wait == 1u)
	{
		OBJECT(enemy)->step++;
		scene_step++;
	}
}

/* Does nothing: it is the empty last step of the boss's action 3 sequence. */
void empty_boss_final_step(void)
{
}

/* Dispatches the boss to its state handler (entry, spawn, or stub) based on the current state index. */
uint32_t dispatch_boss_state(uint32_t return_value, uint16_t state, uint32_t boss)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(paco_loco_states, 0x8u + (uint32_t)(int16_t)state);
	switch (jump_target)
	{
	case init_paco_loco_boss_ADDRESS:
		return init_paco_loco_boss(boss);
	case tick_paco_loco_entry_ADDRESS:
		tick_paco_loco_entry(boss);
		return return_value;
	case trigger_paco_loco_defeat_ADDRESS:
		trigger_paco_loco_defeat(boss);
		return return_value;
	case skip_boss_state_step_ADDRESS:
		skip_boss_state_step();
		return return_value;
	}
	unreachable();
}

/* Loads Paco Loco's parts data, sets the boss's initial direction, increments its part counter, and
   starts its appearance sequence. */
uint32_t init_paco_loco_boss(uint32_t boss)
{
	uint32_t ignored = 0, parts_data_address = 0, parts_data_return = 0;

	OBJECT(boss)->animations = paco_loco_first_animation_ADDRESS;
	parts_data_address = paco_loco_parts_ADDRESS;
	load_object_data_from_table(boss, &parts_data_return, &ignored, &parts_data_address);
	set_boss_health_by_player_count(boss, parts_data_address);
	OBJECT(boss)->state++;
	start_boss_appearance(boss);
	return parts_data_return;
}

/* Ticks Paco Loco's boss entry timer, playing the stored sound when the countdown finishes. */
void tick_paco_loco_entry(uint32_t boss)
{
	uint8_t sound_number = 0;

	sound_number = 0x91u;
	tick_boss_entry_timer(sound_number, boss);
}

/* Marks the boss as defeated: steps its state back one, sets boss_death_cleanup and boss_defeated,
   advances scene_step, sets action 2 at step 0 and zeroes its speeds and accelerations. */
void trigger_paco_loco_defeat(uint32_t enemy)
{
	OBJECT(enemy)->state--;
	boss_death_cleanup = 1u;
	boss_defeated = 1u;
	scene_step++;
	OBJECT(enemy)->action = 2u;
	OBJECT(enemy)->step = 0u;
	OBJECT(enemy)->x_acceleration = 0;
	OBJECT(enemy)->x_speed = 0;
	OBJECT(enemy)->y_acceleration = 0;
	OBJECT(enemy)->y_speed = 0;
	skip_boss_state_step();
}

/* Empty function that performs no operations. */
void skip_boss_state_step(void)
{
}

/* Dispatches the enemy's combat action by its state byte to the shoot sequence, enemy action dispatch,
   or group part state machine handler. */
void dispatch_enemy_combat_action(uint32_t tile_number, uint32_t enemy, uint32_t *p_collision_tile, uint32_t *p_speed, uint32_t *p_target_slot, uint32_t *p_sprite_flags)
{
	switch (OBJECT(enemy)->action)
	{
	case 0:
		*p_speed = enemy_shoot_sequence(*p_speed, enemy);
		return;
	case 1:
		*p_target_slot = dispatch_enemy_action(*p_target_slot, enemy);
		return;
	case 2:
		run_group_part_state_machine(tile_number, enemy, p_collision_tile, p_speed, p_target_slot, p_sprite_flags);
		return;
	}
}

/* Runs the enemy's shooting state machine: starts a fade-in, updates the bullet timer, shot delay, and
   finishes the fade-in and transition. */
uint32_t enemy_shoot_sequence(uint32_t count, uint32_t enemy)
{
	switch (OBJECT(enemy)->step)
	{
	case 0:
		start_object_fade_in(enemy);
		return count;
	case 1:
		update_enemy_bullet_timer(enemy);
		return count;
	case 2:
		return update_enemy_shot_delay(count, enemy);
	case 3:
		finish_object_fade_in(enemy);
		return count;
	case 4:
		check_fade_in_done(enemy);
		return count;
	case 5:
		finish_object_transition(enemy);
		return count;
	}
	unreachable();
}

/* Sets the object's wait to 128, advances its step and sets its draw order to 2. */
void start_object_fade_in(uint32_t object)
{
	OBJECT(object)->wait = 0x80u;
	OBJECT(object)->step++;
	OBJECT(object)->draw_order = 2u;
}

/* Counts down wait and, when it expires, advances the step, clears the bullet active flags of the group
   and sets wait to 109. */
void update_enemy_bullet_timer(uint32_t enemy)
{
	uint8_t wait = 0;

	wait = OBJECT(enemy)->wait;
	OBJECT(enemy)->wait = wait - 1u;
	if (wait == 1u)
	{
		OBJECT(enemy)->step++;
		clear_group_bullet_active(enemy);
		OBJECT(enemy)->wait = 0x6Du;
	}
}

/* Counts down wait and, when it expires, advances the step, sets wait to 112, starts animation 1 and
   sets the sprite write position to maximum, returning it. */
uint32_t update_enemy_shot_delay(uint32_t sprite_position, uint32_t enemy)
{
	uint8_t wait = 0;

	wait = OBJECT(enemy)->wait;
	OBJECT(enemy)->wait = wait - 1u;
	if (wait == 1u)
	{
		OBJECT(enemy)->step++;
		OBJECT(enemy)->wait = 0x70u;
		OBJECT(enemy)->animation = 1u;
		OBJECT(enemy)->animation_flags = 0u;
		sprite_position = return_minus_one_in_ground_distance();
	}
	return sprite_position;
}

/* Counts down wait and, when it expires, advances the step, sets the angle of the object and the next
   seven to 160 and starts animation 2. */
void finish_object_fade_in(uint32_t object)
{
	uint8_t wait = 0;

	wait = OBJECT(object)->wait;
	OBJECT(object)->wait = wait - 1u;
	if (wait == 1u)
	{
		OBJECT(object)->step++;
		OBJECT(object)->angle = 0xA0u;
		OBJECT(object + 0x80u)->angle = 0xA0u;
		OBJECT(object + 0x100u)->angle = 0xA0u;
		OBJECT(object + 0x180u)->angle = 0xA0u;
		OBJECT(object + 0x200u)->angle = 0xA0u;
		OBJECT(object + 0x280u)->angle = 0xA0u;
		OBJECT(object + 0x300u)->angle = 0xA0u;
		OBJECT(object + 0x380u)->angle = 0xA0u;
		OBJECT(object)->animation = 2u;
		OBJECT(object)->animation_flags = 0u;
	}
}

/* When bit 2 of the animation flags of the object's second part is set, advances the step, sets wait to
   1 and clears boss_active. */
void check_fade_in_done(uint32_t object)
{
	if ((OBJECT(object + 0x80u)->animation_flags & 4u) != 0u)
	{
		OBJECT(object)->step++;
		OBJECT(object)->wait = 1u;
		boss_active = 0u;
	}
}

/* Counts down a timer and, when it expires, sets the object's state to 1, resets the frame index, and
   sets a speed or direction byte. */
void finish_object_transition(uint32_t object)
{
	uint8_t wait = 0;

	wait = OBJECT(object)->wait;
	OBJECT(object)->wait = wait - 1u;
	if (wait == 1u)
	{
		OBJECT(object)->action = 1u;
		OBJECT(object)->step = 0u;
		OBJECT(object)->countdown_byte = 0x40u;
	}
}

/* Dispatches the enemy's action 1 by its step (fade-out start, sprite frame, part deactivation, fade-out
   reset, dismount check); while combat flag 2 is set it holds the object in animation 4. */
uint32_t dispatch_enemy_action(uint32_t seed, uint32_t enemy)
{
	if ((OBJECT(enemy)->combat & 2u) != 0u)
	{
		OBJECT(enemy)->animation = 4u;
		OBJECT(enemy)->animation_flags = 0u;
	}
	switch (OBJECT(enemy)->step)
	{
	case 0:
		begin_object_fade_out(enemy);
		return seed;
	case 1:
		return load_enemy_sprite_frame(seed, enemy);
	case 2:
		handle_group_part_deactivate(enemy);
		return seed;
	case 3:
		reset_step_when_animation_ends(enemy);
		return seed;
	case 4:
		jump_to_step_2_on_animation_end(enemy);
		return seed;
	}
	unreachable();
}

/* Sets the object's table pointer to a fixed value, clears the high byte of its terrain flags and
   advances its step. */
void begin_object_fade_out(uint32_t object)
{
	OBJECT(object)->table = object_fade_out_part_record_ADDRESS;
	OBJECT(object)->terrain_flags &= 0xFFu;
	OBJECT(object)->step++;
}

/* Once camera_stopped is set, makes nearby_player the shared object, writes 1 to a byte of that object
   and advances the object's step. */
void advance_when_camera_stopped(uint32_t object)
{
	uint32_t shared_object_ptr = 0;

	if (camera_stopped != 0u)
	{
		shared_object_ptr = shared_object;
		nearby_player = shared_object_ptr;
		OBJECT(shared_object_ptr)->link = (OBJECT(shared_object_ptr)->link & 0xFFFF00FFu) | 0x100u;
		OBJECT(object)->step++;
	}
}

/* When bit 2 of the animation flags of the shared object's second part is set, clears that bit on the
   object's parts 1 to 4, sets the draw order of its eight parts to 32 and advances the step; always
   leaves nearby_player as the shared object. */
void lower_parts_draw_order_on_shared_animation(uint32_t object)
{
	uint32_t shared_object_ptr = 0;

	shared_object_ptr = shared_object;
	if ((OBJECT(shared_object_ptr + 0x80u)->animation_flags & 4u) != 0u)
	{
		OBJECT(object + 0x80u)->animation_flags &= ~4u;
		OBJECT(object + 0x100u)->animation_flags &= ~4u;
		OBJECT(object + 0x180u)->animation_flags &= ~4u;
		OBJECT(object + 0x200u)->animation_flags &= ~4u;
		OBJECT(object)->draw_order = 0x20u;
		OBJECT(object + 0x80u)->draw_order = 0x20u;
		OBJECT(object + 0x100u)->draw_order = 0x20u;
		OBJECT(object + 0x180u)->draw_order = 0x20u;
		OBJECT(object + 0x200u)->draw_order = 0x20u;
		OBJECT(object + 0x280u)->draw_order = 0x20u;
		OBJECT(object + 0x300u)->draw_order = 0x20u;
		OBJECT(object + 0x380u)->draw_order = 0x20u;
		OBJECT(object)->step++;
	}
	nearby_player = shared_object_ptr;
}

/* When bit 2 of the animation flags of the object's second part is set, sets wait to 66, clears that bit
   on its parts 1 to 4 and advances the step. */
void start_wait_on_part_animation_flag(uint32_t object)
{
	if ((OBJECT(object + 0x80u)->animation_flags & 4u) != 0u)
	{
		OBJECT(object)->wait = 0x42u;
		OBJECT(object + 0x80u)->animation_flags &= ~4u;
		OBJECT(object + 0x100u)->animation_flags &= ~4u;
		OBJECT(object + 0x180u)->animation_flags &= ~4u;
		OBJECT(object + 0x200u)->animation_flags &= ~4u;
		OBJECT(object)->step++;
	}
}

/* Counts down wait and, when it expires, starts animation 1 and advances the step. */
void start_animation_one_after_wait(uint32_t object)
{
	uint8_t wait = 0;

	wait = OBJECT(object)->wait;
	OBJECT(object)->wait = wait - 1u;
	if (wait == 1u)
	{
		OBJECT(object)->animation = 1u;
		OBJECT(object)->animation_flags = 0u;
		OBJECT(object)->step++;
	}
}

/* Checks the wave flag on the object, clears it on all sub-entities, increments the spawn counter, and
   spawns the next wave of enemies. */
void spawn_wave_from_object(uint32_t object, uint32_t *p_sub_state, uint32_t *p_spawn_data, uint32_t *p_speed_x, uint32_t *p_speed_y, uint32_t *p_speed_z, uint32_t *p_table_address)
{
	uint32_t entity = 0, ignored = 0, ignored_2 = 0, table_address = 0;

	if ((OBJECT(object + 0x80u)->animation_flags & 4u) == 0u)
		return;
	OBJECT(object + 0x80u)->animation_flags &= ~4u;
	OBJECT(object + 0x100u)->animation_flags &= ~4u;
	OBJECT(object + 0x180u)->animation_flags &= ~4u;
	OBJECT(object + 0x200u)->animation_flags &= ~4u;
	OBJECT(object)->step++;
	entity = object;
	table_address = child_script_029c7c_ADDRESS;
	spawn_wave_from_entity(entity, p_sub_state, p_spawn_data, p_speed_x, p_speed_y, p_speed_z, &ignored, &ignored_2, p_table_address, &table_address);
}

/* When bit 2 of the animation flags of the object's second part is set, makes nearby_player the shared
   object, writes 1 to a byte of it, clears that bit on the object's parts 1 to 4, sets the draw order of
   its eight parts to 8 and advances the step. */
void raise_parts_draw_order_on_part_animation(uint32_t object)
{
	uint32_t shared_object_ptr = 0;

	if ((OBJECT(object + 0x80u)->animation_flags & 4u) != 0u)
	{
		shared_object_ptr = shared_object;
		nearby_player = shared_object_ptr;
		OBJECT(shared_object_ptr)->link = (OBJECT(shared_object_ptr)->link & 0xFFFF00FFu) | 0x100u;
		OBJECT(object + 0x80u)->animation_flags &= ~4u;
		OBJECT(object + 0x100u)->animation_flags &= ~4u;
		OBJECT(object + 0x180u)->animation_flags &= ~4u;
		OBJECT(object + 0x200u)->animation_flags &= ~4u;
		OBJECT(object)->draw_order = 8u;
		OBJECT(object + 0x80u)->draw_order = 8u;
		OBJECT(object + 0x100u)->draw_order = 8u;
		OBJECT(object + 0x180u)->draw_order = 8u;
		OBJECT(object + 0x200u)->draw_order = 8u;
		OBJECT(object + 0x280u)->draw_order = 8u;
		OBJECT(object + 0x300u)->draw_order = 8u;
		OBJECT(object + 0x380u)->draw_order = 8u;
		OBJECT(object)->step++;
	}
}

/* When bit 2 of the shared object's animation flags is set, clears bit 128 of the flags of the object
   and the next seven, sets wait to 48 and advances the step. */
void clear_direction_high_bit(uint32_t object)
{
	uint32_t shared_object_ptr = 0;

	shared_object_ptr = shared_object;
	if ((OBJECT(shared_object_ptr)->animation_flags & 4u) != 0u)
	{
		OBJECT(object)->flags &= 0x7Fu;
		OBJECT(object + 0x80u)->flags &= 0x7Fu;
		OBJECT(object + 0x100u)->flags &= 0x7Fu;
		OBJECT(object + 0x180u)->flags &= 0x7Fu;
		OBJECT(object + 0x200u)->flags &= 0x7Fu;
		OBJECT(object + 0x280u)->flags &= 0x7Fu;
		OBJECT(object + 0x300u)->flags &= 0x7Fu;
		OBJECT(object + 0x380u)->flags &= 0x7Fu;
		OBJECT(object)->wait = 0x30u;
		OBJECT(object)->step++;
	}
	nearby_player = shared_object_ptr;
}

/* Counts down wait and, when it expires, sets bit 128 of the flags of the object and the next seven,
   starts animation 3, raises y by 96, changes its contact mask, gives it a y_speed of -256 and advances
   the step. */
void start_fall_after_wait(uint32_t object)
{
	uint8_t wait = 0;

	wait = OBJECT(object)->wait;
	OBJECT(object)->wait = wait - 1u;
	if (wait == 1u)
	{
		OBJECT(object)->flags |= 0x80u;
		OBJECT(object + 0x80u)->flags |= 0x80u;
		OBJECT(object + 0x100u)->flags |= 0x80u;
		OBJECT(object + 0x180u)->flags |= 0x80u;
		OBJECT(object + 0x200u)->flags |= 0x80u;
		OBJECT(object + 0x280u)->flags |= 0x80u;
		OBJECT(object + 0x300u)->flags |= 0x80u;
		OBJECT(object + 0x380u)->flags |= 0x80u;
		OBJECT(object)->animation = 3u;
		OBJECT(object)->animation_flags = 0u;
		OBJECT(object)->y += 0x60u;
		OBJECT(object)->contact_mask &= 0xEFu;
		OBJECT(object)->contact_mask |= 0x20u;
		OBJECT(object)->y_speed = -0x100;
		OBJECT(object)->step++;
	}
}

/* Updates the object's map direction and checks its collision; on a hit it zeroes y_speed, clears
   boss_active, sets combat bit 64, loads a map block from a fixed source, gives the object a random
   speed and puts it in action 1 at step 0. */
void land_object_and_load_map_block(uint32_t object, uint32_t *p_x_position, uint32_t *p_y_position, uint32_t *p_map_row_count, uint32_t *p_tile_number, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_map_flags, uint32_t *p_target_slot)
{
	uint32_t ground_found = 0, ignored_2 = 0;
	uint32_t block_scroll_offset = 0, ignored = 0, source_pointer = 0, y_position = 0;

	*p_x_position |= probe_x_8_15 & 0xFF00u;
	*p_y_position = (*p_y_position & ~0xFFFFu) | (probe_y_0_15 & 0xFFFFu);
	set_rider_part_priorities_from_map(*p_x_position, *p_y_position, *p_tile_number, object, p_collision_tile, p_y_distance, p_map_flags, &ignored);
	*p_x_position = (*p_x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	*p_map_flags = (*p_map_flags & ~0xFFFFu) | (uint16_t)*p_x_position;
	fetch_x_offset_0_7 = *p_map_flags;
	y_position = (uint16_t)probe_y_0_15;
	check_sprite_collision(*p_tile_number, object, 0u, p_collision_tile, p_y_distance, p_map_flags, &y_position, p_target_slot, &ground_found, &ignored_2);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (ground_found)
	{
		OBJECT(object)->y_speed = 0;
		boss_active = 0u;
		OBJECT(object)->combat |= 0x40u;
		source_pointer = boss_landing_map_block_header_ADDRESS;
		*p_map_flags = 0x68u;
		block_scroll_offset = 0x20u;
		load_map_block_attributes_only(source_pointer, p_x_position, p_y_position, p_map_row_count, p_tile_number, p_y_distance, p_map_flags, &block_scroll_offset, p_target_slot);
		set_countdown_by_difficulty(block_scroll_offset, object);
		OBJECT(object)->action = 1u;
		OBJECT(object)->step = 0u;
	}
}

/* Counts down the boss's facing timer and calls boss_face_player when it expires, or faces the player's
   position otherwise. */
void boss_handle_facing_timer(uint32_t boss, uint32_t *p_angle, uint32_t *p_facing_offset)
{
	uint32_t ignored_2 = 0, within_screen_distance = 0;
	uint32_t boss_object = 0, ignored = 0, object = 0;
	uint8_t action_time_byte = 0;

	if (OBJECT(boss)->action_time_byte == 0u)
		boss_face_player(boss, p_angle, p_facing_offset);
	else
	{
		action_time_byte = OBJECT(boss)->action_time_byte;
		OBJECT(boss)->action_time_byte = action_time_byte - 1u;
		if (action_time_byte == 1u)
			boss_face_player(boss, p_angle, p_facing_offset);
		else if ((uint8_t)(OBJECT(boss)->link >> 16u) != 2u)
		{
			boss_object = boss;
			get_nearest_player_object(boss_object, &ignored, &object, &ignored_2);
			if (OBJECT(object)->flags == 0u)
				cycle_facing_animation(boss);
			else
				face_toward_target_position(boss, boss_object, object, p_angle, p_facing_offset);
		}
		else
		{
			within_screen_distance = check_screen_proximity_four(boss);
			if (within_screen_distance)
			{
				OBJECT(boss)->action = 1u;
				OBJECT(boss)->step = 0u;
			}
			else
			{
				boss_object = boss;
				get_nearest_player_object(boss_object, &ignored, &object, &ignored_2);
				if (OBJECT(object)->flags == 0u)
					cycle_facing_animation(boss);
				else
					face_toward_target_position(boss, boss_object, object, p_angle, p_facing_offset);
			}
		}
	}
}

/* Computes the facing angle from the object's screen position toward a target, writes the facing byte on
   all sub-entities, and sets the facing flag on each. */
void face_toward_target_position(uint32_t object, uint32_t screen_position, uint32_t target_position, uint32_t *p_combined_angle, uint32_t *p_x_component)
{
	uint8_t aim_angle = 0;
	uint32_t ignored = 0;

	compute_sprite_facing_from_offset(object, screen_position, target_position, p_combined_angle, p_x_component, &ignored);
	aim_angle = OBJECT(object)->aim_angle;
	OBJECT(object)->angle = aim_angle;
	OBJECT(object + 0x80u)->angle = aim_angle;
	OBJECT(object + 0x100u)->angle = aim_angle;
	OBJECT(object + 0x180u)->angle = aim_angle;
	OBJECT(object + 0x200u)->angle = aim_angle;
	OBJECT(object + 0x280u)->angle = aim_angle;
	OBJECT(object + 0x300u)->angle = aim_angle;
	OBJECT(object + 0x380u)->angle = aim_angle;
	OBJECT(object)->animation_flags |= 1u;
	OBJECT(object + 0x80u)->animation_flags |= 1u;
	OBJECT(object + 0x100u)->animation_flags |= 1u;
	OBJECT(object + 0x180u)->animation_flags |= 1u;
	OBJECT(object + 0x200u)->animation_flags |= 1u;
	OBJECT(object + 0x280u)->animation_flags |= 1u;
	OBJECT(object + 0x300u)->animation_flags |= 1u;
	OBJECT(object + 0x380u)->animation_flags |= 1u;
}

/* Looks up the boss's sprite table and decides how to face the player, advancing the aim state, setting
   the facing animation, or starting a charge, then writes back the angle and offset. */
void boss_face_player(uint32_t boss, uint32_t *p_angle, uint32_t *p_facing_offset)
{
	uint32_t ignored_2 = 0;
	uint32_t boss_object = 0, ignored = 0, object = 0;

	boss_object = boss;
	get_nearest_player_object(boss_object, &ignored, &object, &ignored_2);
	if (OBJECT(object)->flags == 0u || (OBJECT(object)->combat & 0x40u) == 0u)
	{
		OBJECT(boss)->sub_step--;
		cycle_facing_animation(boss);
		return;
	}
	if ((OBJECT(boss)->contact_mask & 0x20u) == 0u)
	{
		if ((OBJECT(object)->contact_mask & 0x20u) == 0u)
		{
			if ((OBJECT(object)->move_flags & 1u) != 0u)
			{
				OBJECT(boss)->table = boss_face_player_part_record_ADDRESS;
				OBJECT(boss)->animation = 4u;
				OBJECT(boss)->animation_flags = 0u;
				OBJECT(boss)->action = 3u;
				OBJECT(boss)->step = 1u;
				OBJECT(boss)->script_flags = 0u;
				face_toward_sprite_table(boss, p_angle, p_facing_offset);
				return;
			}
		}
	}
	else if ((OBJECT(object)->contact_mask & 0x20u) != 0u)
	{
		if ((OBJECT(object)->move_flags & 1u) != 0u)
		{
			OBJECT(boss)->table = boss_face_player_part_record_ADDRESS;
			OBJECT(boss)->animation = 4u;
			OBJECT(boss)->animation_flags = 0u;
			OBJECT(boss)->action = 3u;
			OBJECT(boss)->step = 1u;
			OBJECT(boss)->script_flags = 0u;
			face_toward_sprite_table(boss, p_angle, p_facing_offset);
		}
		else
		{
			face_toward_target_position(boss, boss_object, object, p_angle, p_facing_offset);
			OBJECT(boss)->step++;
			OBJECT(boss)->script_flags |= 0x10u;
		}
		return;
	}
	face_toward_target_position(boss, boss_object, object, p_angle, p_facing_offset);
	OBJECT(boss)->step++;
	OBJECT(boss)->script_flags |= 0x10u;
}

/* Reads and clears the object's script flags: flag 2 puts it back in action 1 at step 0; flag 1 clears
   bit 2 of the animation flags of three of its parts and script flag 16 and advances the step. */
void advance_step_on_script_flag(uint32_t object)
{
	uint8_t script_flags_bit2_read = 0, script_flags_bit1_read = 0;

	script_flags_bit2_read = OBJECT(object)->script_flags;
	OBJECT(object)->script_flags = script_flags_bit2_read & ~2u;
	if ((script_flags_bit2_read & 2u) != 0u)
	{
		OBJECT(object)->action = 1u;
		OBJECT(object)->step = 0u;
		return;
	}
	script_flags_bit1_read = OBJECT(object)->script_flags;
	OBJECT(object)->script_flags = script_flags_bit1_read & ~1u;
	if ((script_flags_bit1_read & 1u) != 0u)
	{
		OBJECT(object)->animation_flags &= ~4u;
		OBJECT(object + 0x200u)->animation_flags &= ~4u;
		OBJECT(object + 0x380u)->animation_flags &= ~4u;
		OBJECT(object)->script_flags &= 0xEFu;
		OBJECT(object)->step++;
	}
}

/* When bit 2 of the animation flags is set, decrements substep if it is not zero and advances the step. */
void step_and_count_down_on_animation_flag(uint32_t object)
{
	if ((OBJECT(object)->animation_flags & 4u) == 0u)
		return;
	if (OBJECT(object)->sub_step != 0u)
		OBJECT(object)->sub_step--;
	OBJECT(object)->step++;
}

/* Cycles the object's mode from 1 to 4; when substep is zero it sets action_time_byte from the
   difficulty rank table and returns to action 1 at step 0, otherwise it sets step 1 and the table's
   second entry for action_time_byte. */
void cycle_facing_animation(uint32_t object)
{
	OBJECT(object)->mode++;
	if (OBJECT(object)->mode >= 5u)
		OBJECT(object)->mode = 1u;
	if (OBJECT(object)->sub_step == 0u)
	{
		OBJECT(object)->action_time_byte = TABLE8(outlaw_motion_records_22, (uint32_t)(int16_t)((uint32_t)(int8_t)difficulty_rank << 1));
		OBJECT(object)->action = 1u;
		OBJECT(object)->step = 0u;
		return;
	}
	OBJECT(object)->step = 1u;
	OBJECT(object)->action_time_byte = TABLE8(outlaw_motion_records_22, 0x1u + (uint32_t)(int16_t)((uint32_t)(int8_t)difficulty_rank << 1));
}

/* Updates the boss's map direction, then dispatches on the state byte to check screen position, update
   facing and action, or reset the boss to idle. */
void handle_boss_screen_state(uint32_t boss, uint32_t *p_screen_x, uint32_t *p_screen_y, uint32_t *p_speed_flag, uint32_t *p_angle, uint32_t *p_y_distance, uint32_t *p_target_slot)
{
	uint16_t step_shifted = 0, y_position = 0;

	*p_screen_x |= probe_x_8_15 & 0xFF00u;
	y_position = probe_y_0_15 & 0xFFFFu;
	set_rider_part_priorities_from_map(*p_screen_x, y_position, *p_screen_y, boss, p_speed_flag, p_angle, p_y_distance, p_target_slot);
	step_shifted = (uint16_t)((uint32_t)(int8_t)OBJECT(boss)->step << 2);
	switch (step_shifted)
	{
	case 0:
		boss_check_screen_position(step_shifted, boss, p_screen_x, p_screen_y, p_speed_flag, p_angle, p_y_distance);
		return;
	case 4:
	case 20:
		update_boss_facing_and_action(boss, p_angle, p_y_distance);
		return;
	case 8:
	case 24:
		handle_facing_interrupt(boss);
		return;
	case 12:
		tick_facing_frame(boss);
		return;
	case 16:
		advance_step_set_action_time(boss);
		return;
	case 28:
		set_step_eight_on_animation_event(boss);
		return;
	case 32:
		reset_player_to_idle(boss);
		return;
	}
}

/* Reads the boss's screen position and resets it to idle when it goes off screen, otherwise sets its
   state and either decides the boss's next action or advances its state. */
void boss_check_screen_position(uint32_t speed_z, uint32_t boss, uint32_t *p_screen_x, uint32_t *p_screen_y, uint32_t *p_speed_flag, uint32_t *p_angle, uint32_t *p_facing_offset)
{
	uint32_t object = 0;
	uint16_t raw_screen_x = 0;

	*p_screen_x = (*p_screen_x & ~0xFFFFu) | OBJECT(boss)->x;
	raw_screen_x = *p_screen_x;
	*p_screen_x = (*p_screen_x & ~0xFFFFu) | (uint16_t)(raw_screen_x - PAST_LEFT(0x10));
	if (raw_screen_x < PAST_LEFT(0x10))
	{
		probe_x_8_15 = *p_screen_x;
		reset_player_to_idle(boss);
	}
	else
	{
		*p_screen_x = (*p_screen_x & ~0xFFFFu) | (uint16_t)(*p_screen_x - 0x20u);
		if ((uint16_t)*p_screen_x >= SCREEN_SPAN(-0x10, -0x10))
		{
			probe_x_8_15 = *p_screen_x;
			reset_player_to_idle(boss);
			return;
		}
		OBJECT(boss)->table = boss_face_player_part_record_ADDRESS;
		OBJECT(boss)->animation = 4u;
		OBJECT(boss)->animation_flags = 0u;
		update_nearest_player(boss, p_screen_x, p_screen_y, p_speed_flag, p_angle, p_facing_offset, &speed_z, &object);
		if (OBJECT(object)->mode == 0u)
			boss_decide_action(boss, p_angle, p_facing_offset);
		else
		{
			OBJECT(boss)->step++;
			OBJECT(boss)->script_flags = 0u;
		}
	}
}

/* Updates the boss's facing and action: if in special state and near a screen position, resets to idle;
   otherwise ticks a timer and either faces toward the sprite table or decides the next action. */
void update_boss_facing_and_action(uint32_t boss, uint32_t *p_angle, uint32_t *p_facing_offset)
{
	uint32_t within_screen_distance = 0;
	uint8_t action_time_byte = 0;

	if ((uint8_t)(OBJECT(boss)->link >> 16u) == 2u)
	{
		within_screen_distance = check_screen_proximity_four(boss);
		if (within_screen_distance)
		{
			reset_player_to_idle(boss);
			return;
		}
	}
	if (OBJECT(boss)->action_time_byte != 0u)
	{
		action_time_byte = OBJECT(boss)->action_time_byte;
		OBJECT(boss)->action_time_byte = action_time_byte - 1u;
		if (action_time_byte != 1u)
		{
			boss_decide_action(boss, p_angle, p_facing_offset);
			return;
		}
	}
	face_toward_sprite_table(boss, p_angle, p_facing_offset);
}

/* Computes the angle to the player and decides whether the boss charges, jumps away, or faces the
   player, setting the boss's action byte and timers accordingly. */
void boss_decide_action(uint32_t boss, uint32_t *p_angle, uint32_t *p_facing_offset)
{
	uint32_t ignored_2 = 0;
	uint8_t direction = 0, sub_step = 0;
	uint32_t angle_scratch = 0, boss_object = 0, ignored = 0, sprite_frame_ptr = 0;

	boss_object = boss;
	get_nearest_player_object(boss_object, &ignored, &sprite_frame_ptr, &ignored_2);
	compute_sprite_facing_from_offset(boss, boss_object, sprite_frame_ptr, p_angle, p_facing_offset, &angle_scratch);
	angle_scratch = (angle_scratch & ~0xFFu) | OBJECT(boss)->aim_angle;
	angle_scratch = (angle_scratch & ~0xFFu) | (uint8_t)(angle_scratch - 0x30u);
	if ((uint8_t)angle_scratch < 0x20u)
	{
		direction = 0x40u;
		set_all_facing_directions(direction, boss);
		return;
	}
	angle_scratch = (angle_scratch & ~0xFFu) | (uint8_t)(angle_scratch + 0x80u);
	if ((uint8_t)angle_scratch < 0x20u)
	{
		direction = 0xC0u;
		set_all_facing_directions(direction, boss);
		return;
	}
	if ((uint8_t)(OBJECT(boss)->link >> 16u) == 2u)
	{
		angle_scratch = generate_random_seed(angle_scratch);
		if ((angle_scratch & 0x20u) == 0u)
		{
			if ((OBJECT(boss)->contact_mask & 0x20u) != 0u)
			{
				OBJECT(boss)->mirrored = 0u;
				OBJECT(boss)->action = 9u;
				clear_player_state_and_velocities(boss);
				return;
			}
			OBJECT(boss)->action = 5u;
			clear_player_state_and_velocities(boss);
			return;
		}
	}
	OBJECT(boss)->table = charge_start_part_record_ADDRESS;
	sub_step = ((difficulty_rank & 0xFu) >> 2) + 6u;
	OBJECT(boss)->sub_step = sub_step;
	OBJECT(boss)->action = 2u;
	OBJECT(boss)->step = 1u;
	OBJECT(boss)->script_flags = 0u;
	OBJECT(boss)->animation = 3u;
	OBJECT(boss)->animation_flags = 0u;
	probe_y_0_15 = sub_step;
	boss_face_player(boss, p_angle, p_facing_offset);
}

/* Sets the facing direction on all eight facing slots of the object and enables the facing flag on each
   one. */
void set_all_facing_directions(uint8_t direction, uint32_t object)
{
	OBJECT(object)->aim_angle = direction;
	OBJECT(object)->angle = direction;
	OBJECT(object + 0x80u)->angle = direction;
	OBJECT(object + 0x100u)->angle = direction;
	OBJECT(object + 0x180u)->angle = direction;
	OBJECT(object + 0x200u)->angle = direction;
	OBJECT(object + 0x280u)->angle = direction;
	OBJECT(object + 0x300u)->angle = direction;
	OBJECT(object + 0x380u)->angle = direction;
	OBJECT(object)->animation_flags |= 1u;
	OBJECT(object + 0x80u)->animation_flags |= 1u;
	OBJECT(object + 0x100u)->animation_flags |= 1u;
	OBJECT(object + 0x180u)->animation_flags |= 1u;
	OBJECT(object + 0x200u)->animation_flags |= 1u;
	OBJECT(object + 0x280u)->animation_flags |= 1u;
	OBJECT(object + 0x300u)->animation_flags |= 1u;
	OBJECT(object + 0x380u)->animation_flags |= 1u;
}

/* Looks up the object's sprite table, computes the facing angle toward it, sets all facing directions to
   left or right based on the facing byte, and increments the state counter. */
void face_toward_sprite_table(uint32_t object, uint32_t *p_combined_angle, uint32_t *p_x_component)
{
	uint32_t ignored_2 = 0;
	uint8_t direction = 0;
	uint32_t enemy = 0, enemy_sprite_index = 0, ignored = 0;

	enemy = object;
	get_nearest_player_object(enemy, &ignored, &enemy_sprite_index, &ignored_2);
	compute_sprite_facing_from_offset(object, enemy, enemy_sprite_index, p_combined_angle, p_x_component, &ignored);
	direction = 0x40u;
	if (OBJECT(object)->aim_angle >= 0x80u)
		direction = 0xC0u;
	set_all_facing_directions(direction, object);
	OBJECT(object)->step++;
	OBJECT(object)->script_flags |= 0x10u;
}

/* Unused: Sets all facing directions based on the facing byte, tries to find a nearby sprite slot, and
   either sets facing, resets to idle, or clears the state counter. */
void boss_face_side_and_check_nearby_sprite_slot(uint32_t object)
{
	uint32_t carry = 0;
	uint8_t direction = 0;

	direction = 0x40u;
	if (OBJECT(object)->aim_angle >= 0x80u)
		direction = 0xC0u;
	set_all_facing_directions(direction, object);
	carry = find_nearby_sprite_slot(object);
	if (carry == 0u)
	{
		set_object_facing(object);
		return;
	}
	if ((uint8_t)(OBJECT(object)->link >> 24u) == 0u)
	{
		reset_player_to_idle(object);
		return;
	}
	OBJECT(object)->step = 0u;
}

/* Checks the facing interrupt flags; the first flag jumps the animation state to eight, the second
   clears the facing flag and advances the animation. */
void handle_facing_interrupt(uint32_t object)
{
	uint8_t saved_facing_flags = 0, saved_animation_flags = 0;

	saved_facing_flags = OBJECT(object)->script_flags;
	OBJECT(object)->script_flags = saved_facing_flags & ~2u;
	if ((saved_facing_flags & 2u) != 0u)
	{
		OBJECT(object)->step = 8u;
		return;
	}
	saved_animation_flags = OBJECT(object)->script_flags;
	OBJECT(object)->script_flags = saved_animation_flags & ~1u;
	if ((saved_animation_flags & 1u) != 0u)
	{
		OBJECT(object)->animation_flags &= ~4u;
		OBJECT(object)->script_flags &= 0xEFu;
		OBJECT(object)->step++;
	}
}

/* Advances the animation frame counter when the facing flag is set. */
void tick_facing_frame(uint32_t object)
{
	if ((OBJECT(object)->animation_flags & 4u) != 0u)
		OBJECT(object)->step++;
}

/* Advances the step and sets action_time_byte from the difficulty rank table. */
void advance_step_set_action_time(uint32_t object)
{
	OBJECT(object)->step++;
	OBJECT(object)->action_time_byte = TABLE8(outlaw_motion_records_22, 0x1u + (uint32_t)(int16_t)((uint32_t)(int8_t)difficulty_rank << 1));
}

/* Updates the player each frame, checking scroll position to spawn groups, dispatching state handlers,
   and advancing animation and screen position. */
void CONSOLE_ORIGINAL(update_player_state)(uint32_t *p_scroll_position, uint32_t *p_player_flags, uint32_t *p_count, uint32_t *p_sprite_attributes, uint32_t *p_extra_data, uint32_t *p_sprite_flags, uint32_t *p_count_3, uint32_t *p_player, uint32_t *p_source_data, uint32_t *p_source_data_2, uint32_t *p_sound_data, uint32_t *p_carry)
{
	uint8_t sound_byte = 0;
	uint16_t y_offset = 0;
	uint32_t action_table = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, source_object = 0, source_object_2 = 0, wave_group_result = 0;
	uint8_t health = 0, state = 0, hit_timer = 0;
	uint16_t player_flags_mask = 0, spawn_flags = 0;

	if (stage_number == 5u || (section_flags & 0x80u) == 0u)
	{
		*p_scroll_position = (*p_scroll_position & ~0xFFFFu) | OBJECT(*p_player)->y;
		probe_x_8_15 = *p_scroll_position;
		if ((uint16_t)*p_scroll_position >= 0x120u)
		{
			spawn_or_clear_player_group(*p_player, p_scroll_position, p_player_flags, p_count, p_sprite_attributes, p_sprite_flags, p_count_3, p_source_data, p_source_data_2, p_sound_data, p_carry);
			return;
		}
		if ((section_flags & 0x80u) == 0u && (OBJECT(*p_player)->status & 0x8000u) == 0u && OBJECT(*p_player)->state != 5u && (uint8_t)(OBJECT(*p_player + 0x80u)->x_acceleration >> 8u) == 0u)
		{
			*p_scroll_position = OBJECT(*p_player)->x_fixed - FIXED_X(PAST_LEFT(0xD));
			probe_x_8_15 = *p_scroll_position;
			if (*p_scroll_position >= FIXED_X(SCREEN_SPAN(0xD, 8)))
			{
				spawn_or_clear_player_group(*p_player, p_scroll_position, p_player_flags, p_count, p_sprite_attributes, p_sprite_flags, p_count_3, p_source_data, p_source_data_2, p_sound_data, p_carry);
				return;
			}
		}
	}
	if (horse_dismount_request != 0u)
	{
		player_start_dismount_line_up(p_scroll_position, p_player_flags, p_count, p_sprite_attributes, p_extra_data, p_sprite_flags, p_count_3, p_player, p_source_data, p_source_data_2, p_sound_data, p_carry);
		return;
	}
	if (OBJECT(*p_player)->angle_offset != 0u)
	{
		source_object = OBJECT(*p_player + 0x80u)->source;
		if (OBJECT(source_object)->state >= 4u)
		{
			OBJECT(*p_player + 0x80u)->source &= 0xFFFF0000u;
			OBJECT(*p_player + 0x80u)->source &= 0xFFFFu;
			OBJECT(*p_player)->ride_state = 0u;
			OBJECT(*p_player)->angle_offset = 0u;
			OBJECT(*p_player)->sub_step = 0u;
			OBJECT(*p_player)->animation = 0u;
			OBJECT(*p_player)->status &= 0xECFFu;
			if (vblank_cleared_hold == 0u && OBJECT(*p_player)->colour_override != 0u && (OBJECT(*p_player)->combat & 0x80u) != 0u)
			{
				OBJECT(*p_player)->combat = 0xC0u;
				OBJECT(*p_player)->counter = 0u;
				clear_object_velocities(*p_player);
				OBJECT(*p_player)->status |= 0x8000u;
				if (OBJECT(*p_player)->frame_time != 0xFFu)
					OBJECT(*p_player)->frame_time = 0u;
				health = (uint8_t)(OBJECT(*p_player)->health >> 8u);
				*p_carry = health < 0xFFu;
				if (health != 0xFFu)
				{
					*p_carry = 0u;
					OBJECT(*p_player)->health &= 0xFFu;
				}
				return;
			}
			*p_scroll_position = (*p_scroll_position & ~0xFFFFu) | OBJECT(*p_player)->status;
			probe_x_8_15 = *p_scroll_position;
			*p_player_flags = (*p_player_flags & ~0xFFFFu) | (uint16_t)*p_scroll_position;
			player_flags_mask = *p_player_flags & 0xE804u;
			*p_player_flags = (*p_player_flags & ~0xFFFFu) | player_flags_mask;
			probe_y_0_15 = *p_player_flags;
			if (player_flags_mask == 0u)
			{
				if ((*p_scroll_position & 1u) == 0u)
				{
					spawn_flags = *p_scroll_position & 0x402u;
					*p_scroll_position = (*p_scroll_position & ~0xFFFFu) | spawn_flags;
					probe_x_8_15 = *p_scroll_position;
					if (spawn_flags != 0u)
						player_group_spawner(*p_player, p_scroll_position, p_player_flags, p_count, p_sprite_attributes, p_sprite_flags, p_count_3, p_source_data, p_source_data_2, p_sound_data, p_carry);
				}
				else
				{
					spawn_player_group_with_direction(*p_player, p_sprite_attributes, p_sprite_flags, p_sound_data);
					*p_scroll_position = 0x7D007Au;
					probe_x_8_15 = 0x7D007Au;
					rider_group_spawn_with_direction(*p_player, p_scroll_position, p_player_flags, p_count, p_sprite_attributes, p_sprite_flags, p_count_3, p_source_data, p_source_data_2, p_sound_data, p_carry);
					OBJECT(*p_player)->y -= 8u;
					OBJECT(*p_player + 0x80u)->tile_position += 8u;
					OBJECT(*p_player)->ride_state = OBJECT(*p_player)->start_ride_state;
				}
				OBJECT(*p_player)->mode = 0u;
			}
		}
	}
	if (OBJECT(*p_player)->scale == 0u && (OBJECT(*p_player)->combat & 1u) == 0u)
	{
		update_player_scroll_layer(p_scroll_position, p_player_flags, p_count, p_sprite_attributes, p_extra_data, p_sprite_flags, p_count_3, p_player, p_source_data, p_source_data_2, p_sound_data, p_carry);
		OBJECT(*p_player)->terrain_flags &= 0xDFFFu;
		state = OBJECT(*p_player)->state;
		*p_carry = state < 4u;
		if (state == 4u)
		{
			return;
		}
		player_spawn_on_clear(*p_player, p_scroll_position, p_player_flags, p_count, p_sprite_attributes, p_count_3, p_source_data_2, p_sound_data);
		check_player_spawn_ready(*p_player, p_scroll_position, p_player_flags, p_count, p_sprite_attributes, p_count_3, p_source_data_2, p_sound_data);
		if (OBJECT(*p_player)->state == 5u)
		{
			update_player_group_variant_with_linked(p_scroll_position, p_player_flags, p_count, p_sprite_attributes, p_extra_data, p_sprite_flags, p_count_3, p_player, p_source_data, p_source_data_2, p_sound_data, p_carry);
			return;
		}
		read_scripted_controls(*p_player);
		run_horse_rider_state_step(p_scroll_position, p_player_flags, p_count, p_sprite_attributes, p_extra_data, p_count_3, p_player, p_source_data_2, p_sound_data);
		dispatch_object_action_from_script_flag(p_scroll_position, p_player_flags, p_count, p_sprite_attributes, p_extra_data, p_count_3, p_player, p_source_data_2, p_sound_data);
		run_horse_rider_spawn_step(*p_scroll_position, *p_source_data_2, p_player_flags, p_count, p_sprite_attributes, p_extra_data, p_count_3, p_player, p_sound_data);
		player_dispatch_state_handler(*p_player, &wave_group_result, p_player_flags, p_count, p_sprite_attributes, p_extra_data, p_count_3, p_source_data_2, p_sound_data);
		player_spawn_wave_group(wave_group_result, *p_player_flags, *p_player, p_count, p_sprite_attributes, p_extra_data, p_sprite_flags, p_source_data, p_source_data_2, p_sound_data);
		update_object_screen_x_clamped(*p_player, p_scroll_position, p_player_flags, p_count, p_sprite_attributes, p_extra_data, p_sprite_flags, p_count_3, p_source_data_2, p_carry);
		return;
	}
	OBJECT(*p_player)->combat &= ~1u;
	*p_scroll_position = (*p_scroll_position & ~0xFFu) | OBJECT(*p_player)->hit;
	*p_scroll_position = *p_scroll_position & ~0xF0u;
	hit_timer = *p_scroll_position;
	*p_scroll_position = (*p_scroll_position & ~0xFFu) | (uint8_t)(hit_timer - 0xBu);
	if (hit_timer >= 0xBu)
	{
		decrement_player_timer_and_tick(*p_player, p_scroll_position, p_player_flags, p_count, p_sprite_attributes, p_extra_data, p_source_data, p_source_data_2, p_sound_data);
		update_player_scroll_layer(p_scroll_position, p_player_flags, p_count, p_sprite_attributes, p_extra_data, p_sprite_flags, p_count_3, p_player, p_source_data, p_source_data_2, p_sound_data, p_carry);
		OBJECT(*p_player)->terrain_flags &= 0xDFFFu;
		state = OBJECT(*p_player)->state;
		*p_carry = state < 4u;
		if (state != 4u)
		{
			player_spawn_on_clear(*p_player, p_scroll_position, p_player_flags, p_count, p_sprite_attributes, p_count_3, p_source_data_2, p_sound_data);
			check_player_spawn_ready(*p_player, p_scroll_position, p_player_flags, p_count, p_sprite_attributes, p_count_3, p_source_data_2, p_sound_data);
			if (OBJECT(*p_player)->state == 5u)
			{
				update_player_group_variant_with_linked(p_scroll_position, p_player_flags, p_count, p_sprite_attributes, p_extra_data, p_sprite_flags, p_count_3, p_player, p_source_data, p_source_data_2, p_sound_data, p_carry);
				return;
			}
			read_scripted_controls(*p_player);
			run_horse_rider_state_step(p_scroll_position, p_player_flags, p_count, p_sprite_attributes, p_extra_data, p_count_3, p_player, p_source_data_2, p_sound_data);
			dispatch_object_action_from_script_flag(p_scroll_position, p_player_flags, p_count, p_sprite_attributes, p_extra_data, p_count_3, p_player, p_source_data_2, p_sound_data);
			run_horse_rider_spawn_step(*p_scroll_position, *p_source_data_2, p_player_flags, p_count, p_sprite_attributes, p_extra_data, p_count_3, p_player, p_sound_data);
			player_dispatch_state_handler(*p_player, &wave_group_result, p_player_flags, p_count, p_sprite_attributes, p_extra_data, p_count_3, p_source_data_2, p_sound_data);
			player_spawn_wave_group(wave_group_result, *p_player_flags, *p_player, p_count, p_sprite_attributes, p_extra_data, p_sprite_flags, p_source_data, p_source_data_2, p_sound_data);
			update_object_screen_x_clamped(*p_player, p_scroll_position, p_player_flags, p_count, p_sprite_attributes, p_extra_data, p_sprite_flags, p_count_3, p_source_data_2, p_carry);
			return;
		}
		return;
	}
	*p_scroll_position = (*p_scroll_position & ~0xFFu) | OBJECT(*p_player)->hit;
	*p_scroll_position = *p_scroll_position & ~0xF0u;
	if ((uint8_t)*p_scroll_position == 0xAu)
	{
		*p_carry = 0u;
		OBJECT(*p_player)->hit = 0u;
		return;
	}
	if (OBJECT(*p_player)->ride_state == 4u)
	{
		OBJECT(*p_player)->draw_order = (uint8_t)(OBJECT(*p_player + 0x80u)->box_width >> 8u);
		OBJECT(*p_player + 0x80u)->contact_mask &= ~8u;
		OBJECT(*p_player + 0x100u)->contact_mask &= ~8u;
		OBJECT(*p_player + 0x180u)->contact_mask &= ~8u;
		OBJECT(*p_player + 0x200u)->contact_mask &= ~8u;
		OBJECT(*p_player + 0x280u)->contact_mask &= ~8u;
	}
	OBJECT(*p_player)->ride_state = 0u;
	PLAYER_SPAWN_RECORD(OBJECT(*p_player + 0x80u)->record_pointer)->status = OBJECT(*p_player)->status;
	if ((OBJECT(*p_player)->move_flags & 8u) != 0u)
	{
		action_table = code_table_05077c_ADDRESS;
		OBJECT(*p_player)->status |= 0x8000u;
		OBJECT(*p_player)->combat = 0u;
		OBJECT(*p_player)->colour_override = 0u;
		OBJECT(*p_player)->state++;
		*p_scroll_position = (*p_scroll_position & ~0xFFu) | OBJECT(*p_player)->hit;
		probe_y_0_15 = (probe_y_0_15 & ~0xFFu) | (uint8_t)*p_scroll_position;
		run_object_action_dispatch(action_table, p_scroll_position, p_player_flags, p_count, p_sprite_attributes, p_extra_data, p_sprite_flags, p_count_3, p_player, p_source_data, p_source_data_2, p_sound_data, p_carry);
		return;
	}
	advance_sprite_scroll(*p_player);
	*p_scroll_position = (*p_scroll_position & ~0xFFu) | OBJECT(*p_player)->angle_offset;
	if ((*p_scroll_position & 0x7Fu) != 0u)
	{
		source_object_2 = OBJECT(*p_player + 0x80u)->source;
		OBJECT(source_object_2)->state = 3u;
		*p_scroll_position = (*p_scroll_position & ~0xFFu) | 0x40u;
		*p_player_flags = (*p_player_flags & ~0xFFFFu) | OBJECT(*p_player)->x;
		y_offset = (uint16_t)(OBJECT(*p_player)->y + 0x10u);
		second_probe_x_0_15 = y_offset;
		OBJECT(source_object_2)->x = *p_player_flags;
		OBJECT(source_object_2)->y = y_offset;
		OBJECT(source_object_2)->angle = *p_scroll_position;
		OBJECT(source_object_2)->y_acceleration = -0x40;
		OBJECT(source_object_2)->x_acceleration = 0;
		OBJECT(source_object_2)->x_speed = 0;
		OBJECT(source_object_2)->y_speed = 0;
		OBJECT(*p_player)->angle_offset = 0u;
	}
	if (OBJECT(*p_player)->scale == 0u)
	{
		OBJECT(*p_player)->flags |= 2u;
		action_table = code_table_05073c_ADDRESS;
		OBJECT(*p_player)->status |= 0x8000u;
		OBJECT(*p_player)->combat = 0u;
		OBJECT(*p_player)->colour_override = 0u;
		OBJECT(*p_player)->state++;
		*p_scroll_position = (*p_scroll_position & ~0xFFu) | OBJECT(*p_player)->hit;
		probe_y_0_15 = (probe_y_0_15 & ~0xFFu) | (uint8_t)*p_scroll_position;
		run_object_action_dispatch(action_table, p_scroll_position, p_player_flags, p_count, p_sprite_attributes, p_extra_data, p_sprite_flags, p_count_3, p_player, p_source_data, p_source_data_2, p_sound_data, p_carry);
		return;
	}
	if (OBJECT(*p_player)->scale == 1u)
	{
		sound_byte = 7u;
		queue_or_play_sound(sound_byte, *p_sound_data);
		OBJECT(*p_player)->state++;
		spawn_player_entry_group(*p_player, p_scroll_position, p_player_flags, p_count, p_sprite_attributes, p_extra_data, p_sprite_flags, &ignored_3, &ignored_4, p_sound_data);
		update_player_group_linked_objects(p_scroll_position, p_player_flags, p_count, p_sprite_attributes, p_extra_data, p_sprite_flags, p_count_3, p_player, p_source_data, p_source_data_2, p_sound_data, p_carry);
		return;
	}
	OBJECT(*p_player)->x_speed = 0x600;
	OBJECT(*p_player)->x_acceleration = 0;
	OBJECT(*p_player)->y_acceleration = 0;
	OBJECT(*p_player)->y_speed = 0;
	*p_scroll_position = 0xAu;
	player_spawn_first_group(*p_player, p_scroll_position, p_player_flags, &ignored, p_sprite_attributes, p_sprite_flags, &ignored_2, &ignored_3, &ignored_4, &ignored_5);
	*p_scroll_position = 9u;
	player_spawn_followup_group(*p_player, p_scroll_position, p_player_flags, p_count, p_sprite_attributes, p_sprite_flags, p_count_3, &ignored_3, p_source_data_2, p_sound_data, p_carry);
	reset_object_combat_state(*p_player);
	OBJECT(*p_player)->counter = 0x38u;
	OBJECT(*p_player)->state += 2u;
	OBJECT(*p_player)->colour_override = 0u;
	OBJECT(*p_player)->status |= 0x8000u;
	OBJECT(*p_player)->combat = 0u;
	OBJECT(*p_player)->scale = 0u;
	OBJECT(*p_player)->health &= 0xFF00u;
	OBJECT(*p_player)->draw_order = 0x40u;
	update_player_group_variant_with_linked(p_scroll_position, p_player_flags, p_count, p_sprite_attributes, p_extra_data, p_sprite_flags, p_count_3, p_player, p_source_data, p_source_data_2, p_sound_data, p_carry);
}

/* When the object's state is below 4, plays sound 7, spawns the player's group, sets state 4 with
   counter 18 and a 60 frame delay, zeroes its speeds and checks the group slot; in a state above 4, or
   in state 4 once its counter has moved off 18, it clears the group state instead. */
void spawn_or_clear_player_group(uint32_t player, uint32_t *p_count_2, uint32_t *p_sprite_index, uint32_t *p_count, uint32_t *p_count_3, uint32_t *p_active_flag, uint32_t *p_source_data, uint32_t *p_object_slot, uint32_t *p_source_data_2, uint32_t *p_carry_result, uint32_t *p_carry)
{
	uint8_t sound_byte = 0;
	uint32_t count = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0;
	uint8_t counter = 0;

	if (OBJECT(player)->state < 4u)
	{
		sound_byte = 7u;
		*p_carry_result = queue_or_play_sound(sound_byte, *p_carry_result);
		count = 0x153u;
		probe_x_8_15 = 0x153u;
		spawn_rider_group_plain(player, &count, p_sprite_index, &ignored, p_count_3, p_active_flag, &ignored_2, &ignored_3, &ignored_4, p_carry_result);
		rider_group_spawn_facing_right(player, &ignored_5, p_count, p_count_3, p_active_flag, p_source_data, p_object_slot, p_source_data_2, p_carry_result, p_carry);
		OBJECT(player)->state = 4u;
		OBJECT(player)->counter = 0x12u;
		OBJECT(player)->delay_byte = 0x3Cu;
		OBJECT(player)->x_acceleration = 0;
		OBJECT(player)->x_speed = 0;
		OBJECT(player)->y_acceleration = 0;
		OBJECT(player)->y_speed = 0;
		check_group_slot_state(player, p_count_2, p_carry);
	}
	else if (OBJECT(player)->state != 4u)
		clear_group_state(player, p_count_2, p_source_data, p_carry_result, p_carry);
	else
	{
		counter = OBJECT(player)->counter;
		*p_carry = counter < 0x12u;
		if (counter != 0x12u)
			clear_group_state(player, p_count_2, p_source_data, p_carry_result, p_carry);
	}
}

/* Applies the object's speed to its screen X, clamping at boundaries and setting flags, then updates the
   mounted sprite batch. */
void update_object_screen_x_clamped(uint32_t object, uint32_t *p_sprite_flags, uint32_t *p_screen_x, uint32_t *p_sprite_data, uint32_t *p_speed_offset, uint32_t *p_new_screen_x, uint32_t *p_sprite_y_low, uint32_t *p_sprite_y_high, uint32_t *p_linked_object, uint32_t *p_carry)
{
	uint16_t status = 0;
	uint32_t current_position = 0, ignored = 0;
	uint32_t y_fixed = 0;

	OBJECT(object)->terrain_flags &= 0x3FFFu;
	OBJECT(object)->target = OBJECT(object)->x_fixed;
	OBJECT(object + 0x80u)->x_fixed = OBJECT(object)->y_fixed;
	add_linked_object_offset(object, &ignored, p_linked_object);
	get_object_speed_offset(object, &ignored, p_screen_x, &current_position);
	if (((OBJECT(object)->move_flags & 0x40u) != 0u && (OBJECT(object)->x_speed < 0 || (uint16_t)OBJECT(object)->x_speed == 0u)) || OBJECT(object)->state < 2u || OBJECT(object)->ride_state == 4u)
	{
		OBJECT(object)->x_fixed = *p_screen_x;
		OBJECT(object + 0x80u)->saved_x_fixed = OBJECT(object)->x_fixed;
		OBJECT(object + 0x80u)->saved_y_fixed = OBJECT(object)->y_fixed;
		update_mounted_sprite_batch(object, p_sprite_flags, p_screen_x, p_sprite_data, p_new_screen_x, p_sprite_y_low, p_sprite_y_high, p_carry);
		return;
	}
	status = OBJECT(object)->status;
	if ((int32_t)*p_screen_x <= FIXED_X(PAST_RIGHT(-0x20)))
	{
		if ((section_flags & 0x80u) != 0u)
		{
			y_fixed = OBJECT(object)->y_fixed + ((uint32_t)OBJECT(object)->y_speed << 8);
			OBJECT(object)->y_fraction = y_fixed;
			OBJECT(object)->y = y_fixed >> 16;
			OBJECT(object)->terrain_flags |= 0x8000u;
			OBJECT(object)->x_fixed = *p_screen_x;
			OBJECT(object + 0x80u)->saved_x_fixed = OBJECT(object)->x_fixed;
			OBJECT(object + 0x80u)->saved_y_fixed = OBJECT(object)->y_fixed;
			update_mounted_sprite_batch(object, p_sprite_flags, p_screen_x, p_sprite_data, p_new_screen_x, p_sprite_y_low, p_sprite_y_high, p_carry);
			return;
		}
		if ((player_carrier_object == 0u || OBJECT(object)->x_speed < 0) && (int32_t)*p_screen_x < FIXED_X(PAST_LEFT(-0x20)))
		{
			if ((status & 0x402u) == 0u)
			{
				move_object_y_within_limit(object, p_speed_offset, p_new_screen_x, p_carry);
				if (*p_carry == 0u)
				{
					*p_screen_x = current_position;
					OBJECT(object)->x_fixed = *p_screen_x;
					OBJECT(object + 0x80u)->saved_x_fixed = OBJECT(object)->x_fixed;
					OBJECT(object + 0x80u)->saved_y_fixed = OBJECT(object)->y_fixed;
					update_mounted_sprite_batch(object, p_sprite_flags, p_screen_x, p_sprite_data, p_new_screen_x, p_sprite_y_low, p_sprite_y_high, p_carry);
					return;
				}
			}
			else
				move_object_y_within_limit(object, p_speed_offset, p_new_screen_x, p_carry);
			if (OBJECT(object)->x_speed >= 0)
			{
				OBJECT(object)->terrain_flags |= 0x8000u;
				OBJECT(object)->x_fixed = *p_screen_x;
				OBJECT(object + 0x80u)->saved_x_fixed = OBJECT(object)->x_fixed;
				OBJECT(object + 0x80u)->saved_y_fixed = OBJECT(object)->y_fixed;
				update_mounted_sprite_batch(object, p_sprite_flags, p_screen_x, p_sprite_data, p_new_screen_x, p_sprite_y_low, p_sprite_y_high, p_carry);
				return;
			}
			if (current_position < FIXED_X(PAST_LEFT(-0x20)))
			{
				*p_screen_x = current_position;
				OBJECT(object)->terrain_flags |= 0x8000u;
				OBJECT(object)->x_fixed = *p_screen_x;
				OBJECT(object + 0x80u)->saved_x_fixed = OBJECT(object)->x_fixed;
				OBJECT(object + 0x80u)->saved_y_fixed = OBJECT(object)->y_fixed;
				update_mounted_sprite_batch(object, p_sprite_flags, p_screen_x, p_sprite_data, p_new_screen_x, p_sprite_y_low, p_sprite_y_high, p_carry);
				return;
			}
			*p_screen_x = FIXED_X(PAST_LEFT(-0x20));
			OBJECT(object)->terrain_flags |= 0x8000u;
			OBJECT(object)->x_fixed = *p_screen_x;
			OBJECT(object + 0x80u)->saved_x_fixed = OBJECT(object)->x_fixed;
			OBJECT(object + 0x80u)->saved_y_fixed = OBJECT(object)->y_fixed;
			update_mounted_sprite_batch(object, p_sprite_flags, p_screen_x, p_sprite_data, p_new_screen_x, p_sprite_y_low, p_sprite_y_high, p_carry);
			return;
		}
		if ((status & 0x402u) == 0u)
		{
			move_object_y_within_limit(object, p_speed_offset, p_new_screen_x, p_carry);
			if (*p_carry == 0u)
				*p_screen_x = current_position;
		}
		else
			move_object_y_within_limit(object, p_speed_offset, p_new_screen_x, p_carry);
	}
	else
	{
		if ((status & 0x402u) != 0u)
		{
			move_object_y_within_limit(object, p_speed_offset, p_new_screen_x, p_carry);
			if (OBJECT(object)->x_speed >= 0)
				*p_screen_x = FIXED_X(PAST_RIGHT(-0x20));
			OBJECT(object)->terrain_flags |= 0x4000u;
			OBJECT(object)->x_fixed = *p_screen_x;
			OBJECT(object + 0x80u)->saved_x_fixed = OBJECT(object)->x_fixed;
			OBJECT(object + 0x80u)->saved_y_fixed = OBJECT(object)->y_fixed;
			update_mounted_sprite_batch(object, p_sprite_flags, p_screen_x, p_sprite_data, p_new_screen_x, p_sprite_y_low, p_sprite_y_high, p_carry);
			return;
		}
		move_object_y_within_limit(object, p_speed_offset, p_new_screen_x, p_carry);
		if (*p_carry)
		{
			if (OBJECT(object)->x_speed >= 0)
				*p_screen_x = FIXED_X(PAST_RIGHT(-0x20));
			OBJECT(object)->terrain_flags |= 0x4000u;
		}
		else
			*p_screen_x = current_position;
	}
	OBJECT(object)->x_fixed = *p_screen_x;
	OBJECT(object + 0x80u)->saved_x_fixed = OBJECT(object)->x_fixed;
	OBJECT(object + 0x80u)->saved_y_fixed = OBJECT(object)->y_fixed;
	update_mounted_sprite_batch(object, p_sprite_flags, p_screen_x, p_sprite_data, p_new_screen_x, p_sprite_y_low, p_sprite_y_high, p_carry);
}

/* Moves the object's y_fixed by y_speed; while layer A's scroll flag 8 is set and the object moves
   forward it stops at a fixed limit (a different one when move flag 2 is set), zeroing y_speed and
   returning carry clear. */
void move_object_y_within_limit(uint32_t object, uint32_t *p_x_offset, uint32_t *p_new_screen_x, uint32_t *p_carry)
{
	*p_x_offset = (uint32_t)OBJECT(object)->y_speed << 8;
	*p_new_screen_x = OBJECT(object)->y_fixed + *p_x_offset;
	if ((layer_a_scroll_flags & 8u) == 0u || OBJECT(object)->y_speed < 0 || (uint16_t)OBJECT(object)->y_speed == 0u || (OBJECT(object)->status & 0x800u) != 0u)
	{
		OBJECT(object)->y_fixed = *p_new_screen_x;
		*p_carry = 1u;
	}
	else if ((OBJECT(object)->move_flags & 2u) != 0u)
	{
		if (*p_new_screen_x >= 0xD90000u)
		{
			OBJECT(object)->y_speed = 0;
			*p_carry = 0u;
		}
		else
		{
			OBJECT(object)->y_fixed = *p_new_screen_x;
			*p_carry = 1u;
		}
	}
	else if (*p_new_screen_x >= 0xC90000u)
	{
		OBJECT(object)->y_speed = 0;
		*p_carry = 0u;
	}
	else
	{
		OBJECT(object)->y_fixed = *p_new_screen_x;
		*p_carry = 1u;
	}
}

/* Turns the object's x_speed into a fixed point offset, zero when terrain flag 16 (moving right) or 32
   (moving left) blocks that direction, and returns the current x_fixed and the new one with the offset
   added. */
void get_object_speed_offset(uint32_t object, uint32_t *p_speed_offset, uint32_t *p_new_position, uint32_t *p_current_position)
{
	uint8_t blocked_direction_bit = 0, terrain_flags_byte = 0;

	*p_speed_offset = 0u;
	terrain_flags_byte = (uint8_t)OBJECT(object)->terrain_flags;
	blocked_direction_bit = 0x10u;
	if (OBJECT(object)->x_speed < 0)
		blocked_direction_bit = 0x20u;
	if ((terrain_flags_byte & blocked_direction_bit) == 0u)
		*p_speed_offset = (uint32_t)OBJECT(object)->x_speed << 8;
	*p_new_position = OBJECT(object)->x_fixed;
	*p_current_position = *p_new_position;
	*p_new_position += *p_speed_offset;
}

/* Adds the linked object's speed offset to the object's position when the link flag is set. */
void add_linked_object_offset(uint32_t object, uint32_t *p_speed_offset, uint32_t *p_linked_object)
{
	uint32_t new_x_position = 0;

	if ((OBJECT(object)->move_flags & 0x40u) == 0u)
		return;
	*p_linked_object = OBJECT(object + 0x80u)->target;
	*p_speed_offset = (uint32_t)OBJECT(*p_linked_object)->x_speed << 8;
	new_x_position = OBJECT(object)->x_fixed + *p_speed_offset;
	OBJECT(object)->x_fraction = new_x_position;
	OBJECT(object)->x = new_x_position >> 16;
}

/* Applies a sprite offset from a table to the linked object's position, optionally flipping the offset
   direction. */
uint32_t apply_mounted_sprite_offset(uint32_t screen_x, uint32_t object, uint32_t linked_object)
{
	uint16_t sprite_x_offset = 0, sprite_y_offset = 0;
	uint32_t offset_table_pointer = 0;

	if (OBJECT(linked_object)->action_time_byte == 0u)
		return screen_x;
	screen_x = (screen_x & ~0xFFFFu) | OBJECT(object + 0x80u)->frame_number;
	screen_x = (screen_x & ~0xFFFFu) | (uint16_t)(screen_x - 5u);
	if ((uint16_t)screen_x < 6u)
		offset_table_pointer = mounted_sprite_offset_pairs_ADDRESS;
	else
	{
		screen_x = (screen_x & ~0xFFFFu) | (uint16_t)(screen_x - 0xC5u);
		if ((uint16_t)screen_x < 0xBu)
			offset_table_pointer = mounted_sprite_shared_offset_pairs_ADDRESS;
		else
		{
			screen_x = (screen_x & ~0xFFFFu) | (uint16_t)(screen_x - 0x54u);
			if ((uint16_t)screen_x >= 8u)
			{
				screen_x = (screen_x & ~0xFFFFu) | (uint16_t)(screen_x - 0xEu);
				if ((uint16_t)screen_x < 0xBu)
					offset_table_pointer = mounted_sprite_shared_offset_pairs_ADDRESS;
				else
				{
					screen_x = (screen_x & ~0xFFFFu) | (uint16_t)(screen_x - 0x32u);
					if ((uint16_t)screen_x >= 2u)
						return screen_x;
					screen_x = 0u;
					offset_table_pointer = mounted_sprite_shared_offset_pairs_ADDRESS;
				}
			}
			else
				offset_table_pointer = mounted_sprite_tail_offset_pairs_ADDRESS;
		}
	}
	screen_x = (screen_x & ~0xFFFFu) | (uint16_t)(screen_x << 2);
	offset_table_pointer += (int16_t)screen_x;
	sprite_x_offset = DATA16(offset_table_pointer);
	probe_x_8_15 = sprite_x_offset;
	offset_table_pointer += 2u;
	script_arguments = offset_table_pointer + 2u;
	sprite_y_offset = DATA16(offset_table_pointer);
	probe_tile_kind_0_15 = sprite_y_offset;
	if ((OBJECT(object)->health & 0x10u) != 0u)
	{
		sprite_x_offset = (uint16_t)(0u - sprite_x_offset);
		probe_x_8_15 = sprite_x_offset;
	}
	screen_x = (screen_x & ~0xFFFFu) | OBJECT(linked_object)->sprite_x;
	screen_x = (screen_x & ~0xFFFFu) | (uint16_t)(screen_x + sprite_x_offset);
	OBJECT(linked_object)->sprite_x = screen_x;
	screen_x = (screen_x & ~0xFFFFu) | OBJECT(linked_object)->sprite_y;
	screen_x = (screen_x & ~0xFFFFu) | (uint16_t)(screen_x + sprite_y_offset);
	OBJECT(linked_object)->sprite_y = screen_x;
	return screen_x;
}

/* Sets the player's scroll speed and facing direction from the flags, spawns its group, plays a sound,
   then finishes through the common finaliser. */
void player_spawn_group_with_action(uint32_t *p_sprite_word, uint32_t *p_direction_flags, uint32_t *p_sprite_index, uint32_t *p_sprite_flags, uint32_t *p_unused_data, uint32_t *p_sprite_attributes, uint32_t *p_sound_number, uint32_t *p_player, uint32_t *p_unused_address, uint32_t *p_unused_pointer, uint32_t *p_sound_data, uint32_t *p_carry)
{
	uint8_t direction_flags = (uint8_t)*p_direction_flags;
	uint8_t facing_direction = 0, sound_byte = 0;
	uint16_t x_speed = 0;
	uint32_t count = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, updated_direction_flags = 0;

	x_speed = 0x500u;
	facing_direction = 0x10u;
	second_probe_x_0_15 = 0x10u;
	if ((direction_flags & 0x80u) != 0u)
	{
		x_speed = (uint16_t)(0u - x_speed);
		facing_direction = 0u;
		second_probe_x_0_15 = 0u;
	}
	OBJECT(*p_player)->x_speed = x_speed;
	OBJECT(*p_player)->health = (OBJECT(*p_player)->health & 0xFF00u) | (facing_direction & 0xFFu);
	OBJECT(*p_player)->counter = 8u;
	count = 0x41u;
	probe_x_8_15 = 0x41u;
	spawn_rider_group_plain(*p_player, &count, &updated_direction_flags, &ignored, p_sprite_flags, p_sprite_attributes, &ignored_2, &ignored_3, &ignored_4, p_sound_data);
	rider_group_spawn_facing_right(*p_player, p_sprite_word, p_sprite_index, p_sprite_flags, p_sprite_attributes, &ignored_2, &ignored_3, &ignored_4, p_sound_data, p_carry);
	OBJECT(*p_player)->x_acceleration = 0;
	OBJECT(*p_player)->y_speed = 0x600;
	OBJECT(*p_player)->y_acceleration = -0x80;
	OBJECT(*p_player)->status &= ~0x30u;
	sound_byte = 7u;
	*p_sound_data = queue_or_play_sound(sound_byte, *p_sound_data);
	*p_direction_flags = updated_direction_flags;
	update_player_group_linked_objects(p_sprite_word, p_direction_flags, p_sprite_index, p_sprite_flags, p_unused_data, p_sprite_attributes, p_sound_number, p_player, p_unused_address, p_unused_pointer, p_sound_data, p_carry);
}

/* Sets the countdown of the object's second part to plus or minus 256 and the facing byte of its health
   from the direction flag, picks counter 0 or 5 from a terrain flag, spawns the first group and its
   right-facing group, queues sound 7 and finishes through the common finaliser. */
void player_spawn_first_group_with_action(uint32_t *p_sprite_word, uint32_t *p_direction_flags, uint32_t *p_sprite_index, uint32_t *p_sprite_flags, uint32_t *p_unused_data, uint32_t *p_sprite_attributes, uint32_t *p_sound_number, uint32_t *p_player, uint32_t *p_unused_address, uint32_t *p_unused_pointer, uint32_t *p_sound_data, uint32_t *p_carry)
{
	uint8_t facing_direction = 0, sound_byte = 0;
	uint16_t countdown = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, sprite_index = 0;

	countdown = 0x100u;
	facing_direction = 0x10u;
	second_probe_x_0_15 = 0x10u;
	if ((*p_direction_flags & 0x80u) != 0u)
	{
		countdown = (uint16_t)(0u - countdown);
		facing_direction = 0u;
		second_probe_x_0_15 = 0u;
	}
	OBJECT(*p_player + 0x80u)->countdown = countdown;
	OBJECT(*p_player)->health = (OBJECT(*p_player)->health & 0xFF00u) | (facing_direction & 0xFFu);
	if ((OBJECT(*p_player)->terrain_flags & 0x400u) == 0u)
	{
		OBJECT(*p_player)->counter = 0u;
		sprite_index = 6u;
	}
	else
	{
		OBJECT(*p_player)->counter = 5u;
		sprite_index = 7u;
	}
	player_spawn_first_group(*p_player, &sprite_index, p_direction_flags, &ignored, p_sprite_flags, p_sprite_attributes, &ignored_2, &ignored_3, &ignored_4, p_sound_data);
	rider_group_spawn_facing_right(*p_player, p_sprite_word, p_sprite_index, p_sprite_flags, p_sprite_attributes, &ignored_2, &ignored_3, &ignored_4, p_sound_data, p_carry);
	sound_byte = 7u;
	*p_sound_data = queue_or_play_sound(sound_byte, *p_sound_data);
	player_clear_velocities_finish(p_sprite_word, p_direction_flags, p_sprite_index, p_sprite_flags, p_unused_data, p_sprite_attributes, p_sound_number, p_player, p_unused_address, p_unused_pointer, p_sound_data, p_carry);
}

/* Spawns the player's group on horseback or on foot depending on a flag, then finishes through the
   common finaliser. */
void player_spawn_mounted_or_foot_group(uint32_t *p_sprite_word, uint32_t *p_direction_flags, uint32_t *p_sprite_index, uint32_t *p_sprite_flags, uint32_t *p_unused_data, uint32_t *p_sprite_attributes, uint32_t *p_sound_number, uint32_t *p_player, uint32_t *p_unused_address, uint32_t *p_unused_pointer, uint32_t *p_sound_data, uint32_t *p_carry)
{
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0;

	OBJECT(*p_player)->counter = 0x11u;
	clear_object_velocities(*p_player);
	if ((OBJECT(*p_player)->terrain_flags & 0x40u) != 0u)
	{
		player_spawn_group_with_horse(*p_player, p_sprite_word, p_direction_flags, p_sprite_index, p_sprite_flags, p_sprite_attributes, &ignored, &ignored_2, &ignored_3, p_sound_data);
		player_clear_velocities_finish(p_sprite_word, p_direction_flags, p_sprite_index, p_sprite_flags, p_unused_data, p_sprite_attributes, p_sound_number, p_player, p_unused_address, p_unused_pointer, p_sound_data, p_carry);
		return;
	}
	player_group_spawner(*p_player, p_sprite_word, p_direction_flags, p_sprite_index, p_sprite_flags, p_sprite_attributes, &ignored, &ignored_2, &ignored_3, p_sound_data, p_carry);
	OBJECT(*p_player)->status &= 0xB3FDu;
	OBJECT(*p_player)->y_acceleration = 0x40;
	reset_object_combat_state(*p_player);
	player_clear_velocities_finish(p_sprite_word, p_direction_flags, p_sprite_index, p_sprite_flags, p_unused_data, p_sprite_attributes, p_sound_number, p_player, p_unused_address, p_unused_pointer, p_sound_data, p_carry);
}

/* Spawns the player's follow-up group, either through the action-spawn path or by spawning a plain group
   and a follow-up group with a sound, then finishes through the common finaliser. */
void player_spawn_secondary_group(uint32_t *p_sprite_word, uint32_t *p_direction_flags, uint32_t *p_sprite_index, uint32_t *p_sprite_flags, uint32_t *p_unused_data, uint32_t *p_sprite_attributes, uint32_t *p_sound_number, uint32_t *p_player, uint32_t *p_unused_address, uint32_t *p_unused_pointer, uint32_t *p_sound_data, uint32_t *p_carry)
{
	uint8_t sound_byte = 0;
	uint32_t count = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0;

	if ((OBJECT(*p_player)->status & 0x402u) != 0u)
	{
		*p_direction_flags = probe_y_0_15 & 0xFFu;
		player_spawn_group_with_action(p_sprite_word, p_direction_flags, p_sprite_index, p_sprite_flags, p_unused_data, p_sprite_attributes, p_sound_number, p_player, p_unused_address, p_unused_pointer, p_sound_data, p_carry);
		return;
	}
	OBJECT(*p_player)->countdown = 0x168u;
	OBJECT(*p_player)->contact_mask |= 8u;
	OBJECT(*p_player)->draw_order = 2u;
	OBJECT(*p_player)->counter = 7u;
	advance_sprite_scroll(*p_player);
	OBJECT(*p_player)->y -= 0x1Cu;
	OBJECT(*p_player + 0x80u)->tile_position += 0x1Cu;
	count = 0x13u;
	probe_x_8_15 = 0x13u;
	spawn_rider_group_plain(*p_player, &count, p_direction_flags, &ignored, p_sprite_flags, p_sprite_attributes, &ignored_2, &ignored_3, &ignored_4, &ignored_5);
	*p_sprite_word = 0x23u;
	player_spawn_followup_group(*p_player, p_sprite_word, p_direction_flags, p_sprite_index, p_sprite_flags, p_sprite_attributes, &ignored_2, &ignored_3, &ignored_4, p_sound_data, p_carry);
	sound_byte = 7u;
	*p_sound_data = queue_or_play_sound(sound_byte, *p_sound_data);
	player_clear_velocities_finish(p_sprite_word, p_direction_flags, p_sprite_index, p_sprite_flags, p_unused_data, p_sprite_attributes, p_sound_number, p_player, p_unused_address, p_unused_pointer, p_sound_data, p_carry);
}

/* Clears bits 16 and 32 of the player's status and zeroes its speeds and accelerations, then updates the
   player group's linked objects. */
void player_clear_velocities_finish(uint32_t *p_sprite_word, uint32_t *p_direction_flags, uint32_t *p_sprite_index, uint32_t *p_sprite_flags, uint32_t *p_unused_data, uint32_t *p_sprite_attributes, uint32_t *p_sound_number, uint32_t *p_player, uint32_t *p_unused_address, uint32_t *p_unused_pointer, uint32_t *p_sound_data, uint32_t *p_carry)
{
	OBJECT(*p_player)->status &= ~0x30u;
	OBJECT(*p_player)->x_acceleration = 0;
	OBJECT(*p_player)->x_speed = 0;
	OBJECT(*p_player)->y_acceleration = 0;
	OBJECT(*p_player)->y_speed = 0;
	update_player_group_linked_objects(p_sprite_word, p_direction_flags, p_sprite_index, p_sprite_flags, p_unused_data, p_sprite_attributes, p_sound_number, p_player, p_unused_address, p_unused_pointer, p_sound_data, p_carry);
}

/* Checks the player state and sprite flags, and spawns a player group or triggers the attack transition
   when the conditions are met. */
void player_check_attack_transition(uint32_t *p_sprite_word, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_count_3, uint32_t *p_active_flag, uint32_t *p_player, uint32_t *p_source_data, uint32_t *p_source_data_2, uint32_t *p_object_slot)
{
	uint32_t ignored_3 = 0;
	uint32_t ignored = 0, ignored_2 = 0;
	uint16_t spawn_phase_flags = 0, attack_phase_flags = 0;

	if (stage_number == 7u)
	{
		if (OBJECT(*p_player)->state == 3u && OBJECT(*p_player)->directions == 0u && OBJECT(*p_player)->ride_state != 4u)
		{
			*p_sprite_word = (*p_sprite_word & ~0xFFFFu) | OBJECT(*p_player)->status;
			spawn_phase_flags = *p_sprite_word & 0x8606u;
			*p_sprite_word = (*p_sprite_word & ~0xFFFFu) | spawn_phase_flags;
			probe_x_8_15 = *p_sprite_word;
			if (spawn_phase_flags == 0u)
			{
				OBJECT(*p_player + 0x80u)->target = *p_source_data_2;
				OBJECT(*p_source_data_2)->combat &= 0xCFu;
				OBJECT(*p_player)->status &= 0xA67Au;
				OBJECT(*p_player)->contact_mask &= 0xCFu;
				OBJECT(*p_player)->contact_mask |= 0x10u;
				OBJECT(*p_player)->draw_order = 0x20u;
				OBJECT(*p_source_data_2)->state = 2u;
				OBJECT(*p_player)->counter = 0u;
				advance_sprite_scroll(*p_player);
				OBJECT(*p_player + 0x80u)->box_width = (OBJECT(*p_player + 0x80u)->box_width & 0xFFu) | ((OBJECT(*p_player)->draw_order & 0xFFu) << 8u);
				apply_scroll_speed_offset(*p_player);
				spawn_player_group_with_phase_data(*p_player, p_sprite_word, p_sprite_flags, p_sprite_attributes, p_count_3, &ignored, &ignored_2, p_source_data, p_source_data_2, p_object_slot, &ignored_3);
				OBJECT(*p_player)->ride_state = 4u;
				OBJECT(*p_player)->sub_step = 0xCu;
				OBJECT(*p_player + 0x80u)->sub_step = 0u;
				OBJECT(*p_player + 0x80u)->step = (uint8_t)(OBJECT(*p_player + 0x80u)->animations >> 24u);
				clear_object_velocities(*p_player);
			}
		}
	}
	else if (vblank_cleared_hold == 0u && OBJECT(*p_player)->state == 3u)
	{
		*p_sprite_word = (*p_sprite_word & ~0xFFFFu) | OBJECT(*p_player)->status;
		attack_phase_flags = *p_sprite_word & 0x402u;
		*p_sprite_word = (*p_sprite_word & ~0xFFFFu) | attack_phase_flags;
		probe_x_8_15 = *p_sprite_word;
		if (attack_phase_flags == 0u && (OBJECT(*p_player)->combat & 0x80u) != 0u)
		{
			PLAYER_SPAWN_RECORD(OBJECT(*p_player + 0x80u)->record_pointer)->status = OBJECT(*p_player)->status;
			OBJECT(*p_player)->status |= 0x8000u;
			OBJECT(*p_player)->combat = 0u;
			OBJECT(*p_player)->colour_override = 0u;
			OBJECT(*p_player)->state++;
			OBJECT(*p_player + 0x80u)->y_fixed = (OBJECT(*p_player + 0x80u)->y_fixed & 0xFFFFFFu) | 0x1000000u;
			player_enter_attack_state(p_sprite_word, p_sprite_flags, p_sprite_attributes, p_count_3, p_active_flag, &ignored, &ignored_2, p_player, p_source_data, p_source_data_2, p_object_slot, &ignored_3);
		}
	}
}

/* Clears the player explosion, spawns its attack group, copies player data to a sub-object at offset
   0x100, spawns that group, plays a sound, and continues the player sequence. */
void player_enter_attack_state(uint32_t *p_sprite_index, uint32_t *p_animation_link, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_count_3, uint32_t *p_active_flag, uint32_t *p_sound_number, uint32_t *p_player, uint32_t *p_source_data, uint32_t *p_source_data_2, uint32_t *p_object_slot, uint32_t *p_carry)
{
	uint8_t sound_byte = 0;
	uint32_t a0 = 0, count = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, object = 0, spawn_slot_index = 0;
	uint32_t stack = 0;

	clear_player_shot_type_a(*p_player);
	OBJECT(*p_player)->flags |= 2u;
	OBJECT(*p_player)->extra_blocks = 1u;
	OBJECT(*p_player)->counter = 0xCu;
	OBJECT(*p_player + 0x180u)->frame_number = OBJECT(*p_player + 0x80u)->frame_number;
	if ((OBJECT(*p_player)->status & 0x402u) != 0u)
	{
		OBJECT(*p_player)->x_acceleration = 0;
		OBJECT(*p_player)->x_speed = 0;
		OBJECT(*p_player)->y_speed = 0;
		OBJECT(*p_player)->y_acceleration = -0x40;
		count = 0x126u;
		probe_x_8_15 = 0x126u;
		spawn_rider_group_plain(*p_player, &count, p_animation_link, &ignored, p_sprite_attributes, p_active_flag, &ignored_2, &ignored_3, &ignored_4, p_object_slot);
		rider_group_spawn_facing_right(*p_player, &spawn_slot_index, &ignored, p_sprite_attributes, p_active_flag, &ignored_2, &ignored_3, &ignored_4, p_object_slot, p_carry);
	}
	else
		player_spawn_group_facing_right(*p_player, &spawn_slot_index, p_animation_link, &ignored, p_sprite_attributes, p_active_flag, &ignored_2, &ignored_3, &ignored_4, &ignored_5);
	object = *p_player + 0x100u;
	OBJECT(object)->extra_blocks = 3u;
	OBJECT(object)->status = OBJECT(*p_player)->status;
	OBJECT(object)->counter = 0xEu;
	OBJECT(object)->flags = OBJECT(*p_player)->flags;
	OBJECT(object)->contact_mask = OBJECT(*p_player)->contact_mask;
	OBJECT(object)->draw_order = OBJECT(*p_player)->draw_order;
	OBJECT(object)->sprite_zoom_y = OBJECT(*p_player)->sprite_zoom_y;
	OBJECT(object)->sprite_zoom_x = OBJECT(*p_player)->sprite_zoom_x;
	OBJECT(object)->colour_priority = OBJECT(*p_player)->colour_priority;
	OBJECT(object)->animations = OBJECT(*p_player)->animations;
	OBJECT(object + 0x80u)->group_table = OBJECT(*p_player + 0x80u)->group_table;
	OBJECT(object)->frame = OBJECT(*p_player)->frame;
	OBJECT(object)->kind = OBJECT(*p_player)->kind;
	apply_position_offset_table(spawn_slot_index, *p_animation_link, *p_player, object);
	OBJECT(object + 0x80u)->rest_y = OBJECT(*p_player + 0x80u)->rest_y - 0x10u;
	OBJECT(object)->x_speed = 0x180;
	OBJECT(object)->x_acceleration = 0;
	OBJECT(object)->y_speed = 0x300;
	OBJECT(object)->y_acceleration = -0x40;
	stack = *p_player;
	a0 = object;
	*p_sprite_index = 0x3Cu;
	player_spawn_first_group(a0, p_sprite_index, p_animation_link, &ignored, p_sprite_attributes, p_active_flag, &ignored_2, &ignored_3, &ignored_4, p_object_slot);
	rider_group_spawn_facing_right(a0, p_sprite_index, p_sprite_flags, p_sprite_attributes, p_active_flag, &ignored_2, &ignored_3, &ignored_4, p_object_slot, p_carry);
	*p_player = stack;
	sound_byte = 7u;
	*p_object_slot = queue_or_play_sound(sound_byte, *p_object_slot);
	update_player_group_linked_objects(p_sprite_index, p_animation_link, p_sprite_flags, p_sprite_attributes, p_count_3, p_active_flag, p_sound_number, p_player, p_source_data, p_source_data_2, p_object_slot, p_carry);
}

/* Sets the player's facing flags, velocity, and timers, then spawns its entry group of sprites with a
   projectile using player_spawn_group_with_projectile. */
void spawn_player_entry_group(uint32_t player, uint32_t *p_sprite_index, uint32_t *p_y_position, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_threshold, uint32_t *p_screen_y, uint32_t *p_source_data, uint32_t *p_source_data_2, uint32_t *p_object_slot)
{
	uint16_t x_speed = 0;
	uint32_t ignored = 0;

	OBJECT(player)->flags |= 0x30u;
	OBJECT(player)->status |= 0x8000u;
	OBJECT(player)->combat = 0u;
	OBJECT(player)->colour_override = 0u;
	OBJECT(player)->contact_mask |= 8u;
	OBJECT(player + 0x80u)->contact_mask |= 8u;
	OBJECT(player + 0x100u)->contact_mask |= 8u;
	OBJECT(player + 0x180u)->contact_mask |= 8u;
	OBJECT(player + 0x200u)->contact_mask |= 8u;
	OBJECT(player + 0x280u)->contact_mask |= 8u;
	OBJECT(player)->draw_order = 0x40u;
	OBJECT(player + 0x80u)->draw_order = 0x40u;
	OBJECT(player + 0x100u)->draw_order = 0x40u;
	OBJECT(player + 0x180u)->draw_order = 0x40u;
	OBJECT(player + 0x200u)->draw_order = 0x40u;
	OBJECT(player + 0x280u)->draw_order = 0x40u;
	x_speed = 0x200u;
	*p_y_position = (*p_y_position & ~0xFFFFu) | 0xFFF0u;
	if ((OBJECT(player)->health & 0x10u) != 0u)
	{
		x_speed = (uint16_t)(0u - x_speed);
		*p_y_position = (*p_y_position & ~0xFFFFu) | (uint16_t)(0u - *p_y_position);
	}
	OBJECT(player)->x_speed = x_speed;
	OBJECT(player)->x_acceleration = *p_y_position;
	OBJECT(player)->counter = 0x10u;
	*p_sprite_index = 0x5Fu;
	player_spawn_group_with_projectile(player, p_sprite_index, p_y_position, p_sprite_flags, p_sprite_attributes, p_threshold, p_screen_y, &ignored, p_source_data, p_source_data_2, p_object_slot);
}

/* Reads the scale index from the object and looks up the mount scale value, returning the table address. */
uint32_t get_mount_scale_from_object(uint32_t object)
{
	uint16_t countdown = 0;
	uint32_t ignored = 0, scale_table_address = 0;

	countdown = OBJECT(object)->countdown;
	init_mount_scale(countdown, object, &ignored, &scale_table_address);
	return scale_table_address;
}

/* Sets the object's mount scale to the default value of 64 and computes the corresponding scale factor
   and table address. */
void set_default_mount_scale(uint32_t object, uint32_t *p_scale_factor, uint32_t *p_table_address)
{
	uint16_t scale_index = 0;

	scale_index = 0x40u;
	init_mount_scale(scale_index, object, p_scale_factor, p_table_address);
}

/* Looks up a scale value from the table, stores it on the object, and computes the inverse scale factor
   for rendering. */
void init_mount_scale(uint16_t scale_index, uint32_t object, uint32_t *p_scale_factor, uint32_t *p_table_address)
{
	uint16_t raw_scale = 0;

	*p_table_address = scale_table_ADDRESS;
	raw_scale = TABLE16(scale_table, (uint32_t)(int16_t)(scale_index << 1));
	OBJECT(object + 0x80u)->sprite_zoom_x = raw_scale;
	OBJECT(object + 0x80u)->sprite_zoom_y = raw_scale;
	*p_scale_factor = 0x800u;
	*p_scale_factor = raw_scale == 0u ? *p_scale_factor : m68k_divs(*p_scale_factor, raw_scale);
	if (raw_scale == 0u)
		halt_forever();
	OBJECT(object + 0x80u)->sprite_offset_y = *p_scale_factor;
	probe_x_8_15 = *p_scale_factor;
	probe_y_0_15 = raw_scale & 0xFFu;
}

/* Sets the player to state 5, spawns its attack group with flip or offset depending on the sprite flags,
   and continues the player sequence. */
void player_start_dismount_line_up(uint32_t *p_sprite_index, uint32_t *p_animation_link, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_count_3, uint32_t *p_active_flag, uint32_t *p_sound_number, uint32_t *p_player, uint32_t *p_source_data, uint32_t *p_source_data_2, uint32_t *p_object_slot, uint32_t *p_linked_found)
{
	uint32_t ignored = 0, ignored_2 = 0, spawn_offset_data = 0;

	OBJECT(*p_player)->combat = 0u;
	OBJECT(*p_player)->colour_override = 0u;
	OBJECT(*p_player)->state = 5u;
	OBJECT(*p_player)->counter = 0xDu;
	if ((OBJECT(*p_player)->status & 0x402u) != 0u)
	{
		spawn_offset_data = 0x12D00CBu;
		if ((uint16_t)OBJECT(*p_player)->y_speed == 0u)
			spawn_offset_data += 0x10001u;
		probe_x_8_15 = spawn_offset_data;
		spawn_player_group_with_flip(*p_player, &spawn_offset_data, &ignored, p_sprite_attributes, p_object_slot);
		*p_sprite_index = 0x1120101u;
		probe_x_8_15 = 0x1120101u;
		rider_group_spawn_with_direction(*p_player, p_sprite_index, p_animation_link, p_sprite_flags, p_sprite_attributes, p_active_flag, p_sound_number, &ignored_2, p_source_data_2, p_object_slot, p_linked_found);
	}
	else
		spawn_player_group_with_offset(*p_player, p_sprite_index, p_animation_link, p_sprite_flags, p_sprite_attributes, p_sound_number, p_source_data_2, p_object_slot);
	update_player_group_variant_with_linked(p_sprite_index, p_animation_link, p_sprite_flags, p_sprite_attributes, p_count_3, p_active_flag, p_sound_number, p_player, p_source_data, p_source_data_2, p_object_slot, p_linked_found);
}

/* Reads a position from the source object, looks up an offset table chosen by the target's index, and
   adds the offset to the target's position fields. */
void apply_position_offset_table(uint32_t x_position, uint32_t y_position, uint32_t source_object, uint32_t target_object)
{
	uint16_t player_type_index = 0;
	uint32_t offset_table_pointer = 0;

	x_position = (x_position & ~0xFFFFu) | OBJECT(source_object)->x;
	y_position = (y_position & ~0xFFFFu) | OBJECT(source_object)->y;
	offset_table_pointer = player_group_offset_pairs_ADDRESS;
	player_type_index = (uint16_t)(OBJECT(target_object + 0x80u)->frame_number - 0xCAu);
	if (player_type_index < 0xBu)
	{
		player_type_index = (uint16_t)(player_type_index << 2);
		offset_table_pointer += (int16_t)player_type_index;
		x_position = (x_position & ~0xFFFFu) | (uint16_t)(x_position + DATA16(offset_table_pointer));
		y_position = (y_position & ~0xFFFFu) | (uint16_t)(y_position + DATA16(offset_table_pointer + 2u));
		OBJECT(target_object)->x = x_position;
		OBJECT(target_object)->y = y_position;
		OBJECT(target_object)->target = x_position;
		OBJECT(target_object + 0x80u)->x_fixed = y_position;
	}
	else
	{
		offset_table_pointer = player_group_tail_offset_pairs_ADDRESS;
		player_type_index -= 0x54u;
		if (player_type_index < 8u)
		{
			player_type_index = (uint16_t)(player_type_index << 2);
			offset_table_pointer += (int16_t)player_type_index;
			x_position = (x_position & ~0xFFFFu) | (uint16_t)(x_position + DATA16(offset_table_pointer));
			y_position = (y_position & ~0xFFFFu) | (uint16_t)(y_position + DATA16(offset_table_pointer + 2u));
			OBJECT(target_object)->x = x_position;
			OBJECT(target_object)->y = y_position;
			OBJECT(target_object)->target = x_position;
			OBJECT(target_object + 0x80u)->x_fixed = y_position;
			second_probe_x_0_15 = player_type_index & 0xFFu;
			return;
		}
		offset_table_pointer = player_group_offset_pairs_ADDRESS;
		player_type_index -= 0xEu;
		if (player_type_index < 0xBu)
		{
			player_type_index = (uint16_t)(player_type_index << 2);
			offset_table_pointer += (int16_t)player_type_index;
			x_position = (x_position & ~0xFFFFu) | (uint16_t)(x_position + DATA16(offset_table_pointer));
			y_position = (y_position & ~0xFFFFu) | (uint16_t)(y_position + DATA16(offset_table_pointer + 2u));
			OBJECT(target_object)->x = x_position;
			OBJECT(target_object)->y = y_position;
			OBJECT(target_object)->target = x_position;
			OBJECT(target_object + 0x80u)->x_fixed = y_position;
			second_probe_x_0_15 = player_type_index & 0xFFu;
			return;
		}
		player_type_index -= 0x32u;
		if (player_type_index < 2u)
		{
			player_type_index = 0u;
			player_type_index = (uint16_t)(player_type_index << 2);
			offset_table_pointer += (int16_t)player_type_index;
			x_position = (x_position & ~0xFFFFu) | (uint16_t)(x_position + DATA16(offset_table_pointer));
			y_position = (y_position & ~0xFFFFu) | (uint16_t)(y_position + DATA16(offset_table_pointer + 2u));
			OBJECT(target_object)->x = x_position;
			OBJECT(target_object)->y = y_position;
			OBJECT(target_object)->target = x_position;
			OBJECT(target_object + 0x80u)->x_fixed = y_position;
			second_probe_x_0_15 = player_type_index & 0xFFu;
			return;
		}
	}
	second_probe_x_0_15 = player_type_index & 0xFFu;
}

/* Updates the horse rider's mount when it is facing forward, dispatching its substate, refreshing the
   mounted sprite batch, and applying speed offsets with direction flags. */
void update_horse_rider_mount(uint32_t *p_sprite_flags, uint32_t *p_mount_y_position, uint32_t *p_sprite_priority, uint32_t *p_sprite_colour, uint32_t *p_base_x, uint32_t *p_base_y, uint32_t *p_final_y, uint32_t *p_horse_rider, uint32_t *p_source_data, uint32_t *p_linked_object, uint32_t *p_table_address, uint32_t *p_carry)
{
	uint32_t current_position = 0, ignored = 0, ignored_2 = 0, spawn_wave_group_result = 0;
	uint32_t y_fraction = 0;

	*p_carry = 0u;
	if ((int8_t)(uint8_t)(OBJECT(*p_horse_rider + 0x80u)->animations >> 16u) >= 0)
	{
		update_player_scroll_layer(p_sprite_flags, p_mount_y_position, p_sprite_priority, p_sprite_colour, p_base_x, p_base_y, p_final_y, p_horse_rider, &ignored, p_linked_object, p_table_address, p_carry);
		OBJECT(*p_horse_rider)->status |= 0x8000u;
		dispatch_horse_rider_substate(*p_sprite_flags, *p_horse_rider, p_mount_y_position, p_sprite_priority, p_sprite_colour, p_base_x, p_final_y, p_linked_object, p_table_address);
		player_dispatch_state_handler(*p_horse_rider, &spawn_wave_group_result, p_mount_y_position, p_sprite_priority, p_sprite_colour, p_base_x, p_final_y, p_linked_object, p_table_address);
		dispatch_rider_state_from_script(*p_final_y, *p_linked_object, &spawn_wave_group_result, p_mount_y_position, p_sprite_priority, p_sprite_colour, p_base_x, p_horse_rider, p_table_address);
		player_spawn_wave_group(spawn_wave_group_result, *p_mount_y_position, *p_horse_rider, p_sprite_priority, p_sprite_colour, p_base_x, p_base_y, p_source_data, p_linked_object, p_table_address);
		OBJECT(*p_horse_rider)->terrain_flags &= 0x3FFFu;
		OBJECT(*p_horse_rider)->target = OBJECT(*p_horse_rider)->x_fixed;
		OBJECT(*p_horse_rider + 0x80u)->x_fixed = OBJECT(*p_horse_rider)->y_fixed;
		add_linked_object_offset(*p_horse_rider, &ignored_2, p_linked_object);
		get_object_speed_offset(*p_horse_rider, &ignored_2, p_mount_y_position, &current_position);
		if ((int32_t)*p_mount_y_position <= FIXED_X(PAST_RIGHT(-0x20)))
		{
			if ((int32_t)*p_mount_y_position < FIXED_X(PAST_LEFT(-0x20)))
			{
				if (OBJECT(*p_horse_rider)->x_speed < 0)
					*p_mount_y_position = current_position;
				OBJECT(*p_horse_rider)->terrain_flags |= 0x8000u;
			}
		}
		else
		{
			if (OBJECT(*p_horse_rider)->x_speed >= 0)
				*p_mount_y_position = current_position;
			OBJECT(*p_horse_rider)->terrain_flags |= 0x4000u;
		}
		OBJECT(*p_horse_rider)->x_fixed = *p_mount_y_position;
		y_fraction = OBJECT(*p_horse_rider)->y_fixed + ((uint32_t)OBJECT(*p_horse_rider)->y_speed << 8);
		OBJECT(*p_horse_rider)->y_fraction = y_fraction;
		OBJECT(*p_horse_rider)->y = y_fraction >> 16;
		OBJECT(*p_horse_rider + 0x80u)->saved_x_fixed = OBJECT(*p_horse_rider)->x_fixed;
		OBJECT(*p_horse_rider + 0x80u)->saved_y_fixed = OBJECT(*p_horse_rider)->y_fixed;
		update_mounted_sprite_batch(*p_horse_rider, p_sprite_flags, p_mount_y_position, p_sprite_priority, p_base_x, p_base_y, p_final_y, p_carry);
	}
}

/* Checks the player entry screen trigger during the player phase and spawns the entry group when the
   threshold is met, then processes the player group's action and any active linked objects. */
void update_player_group_with_screen_trigger(uint32_t *p_sprite_index, uint32_t *p_mount_y_position, uint32_t *p_sprite_priority, uint32_t *p_sprite_colour, uint32_t *p_base_x, uint32_t *p_base_y, uint32_t *p_final_y, uint32_t *p_player_group, uint32_t *p_source_data, uint32_t *p_linked_object, uint32_t *p_table_address, uint32_t *p_carry)
{
	if (stage_number == 4u && OBJECT(*p_player_group)->counter != 1u)
	{
		*p_final_y = (*p_final_y & ~0xFFFFu) | OBJECT(*p_player_group)->y;
		*p_final_y = (*p_final_y & ~0xFFFFu) | (uint16_t)(*p_final_y - 0x21u);
		if ((int16_t)*p_final_y <= 8 && OBJECT(*p_player_group)->counter != 0x10u)
		{
			*p_sprite_index = (*p_sprite_index & ~0xFFFFu) | OBJECT(*p_player_group + 0x80u)->frame_number;
			*p_sprite_index = (*p_sprite_index & ~0xFFFFu) | (uint16_t)(*p_sprite_index - 0x2Bu);
			probe_x_8_15 = *p_sprite_index;
			if ((uint16_t)*p_sprite_index >= 3u)
				spawn_player_entry_group(*p_player_group, p_sprite_index, p_mount_y_position, p_sprite_priority, p_sprite_colour, p_base_x, p_base_y, p_source_data, p_linked_object, p_table_address);
		}
	}
	process_player_group_linked_objects(p_sprite_index, p_mount_y_position, p_sprite_priority, p_sprite_colour, p_base_x, p_base_y, p_final_y, p_player_group, p_source_data, p_linked_object, p_table_address, p_carry);
	*p_sprite_index = (*p_sprite_index & ~0xFFu) | OBJECT(*p_player_group)->extra_blocks;
	*p_carry = (uint8_t)*p_sprite_index < 5u;
	if ((uint8_t)*p_sprite_index < 5u)
	{
		*p_sprite_index = (uint8_t)(*p_sprite_index + 1u) * 0x80u;
		probe_x_8_15 = *p_sprite_index;
		*p_player_group += (int16_t)*p_sprite_index;
		*p_carry = 0u;
		if (mem_read8(*p_player_group + 2u) != 0u)
			process_player_group_linked_objects(p_sprite_index, p_mount_y_position, p_sprite_priority, p_sprite_colour, p_base_x, p_base_y, p_final_y, p_player_group, p_source_data, p_linked_object, p_table_address, p_carry);
	}
}

/* Updates the mount and rendering of the player group's object, then of the object that follows its
   extra blocks when extra_blocks is below 5 and that object is in use. */
void update_player_group_linked_objects(uint32_t *p_sprite_index, uint32_t *p_mount_y_position, uint32_t *p_sprite_priority, uint32_t *p_sprite_colour, uint32_t *p_base_x, uint32_t *p_base_y, uint32_t *p_final_y, uint32_t *p_player_group, uint32_t *p_source_data, uint32_t *p_linked_object, uint32_t *p_table_address, uint32_t *p_carry)
{
	update_player_group_mount_and_render(*p_player_group, p_sprite_index, p_mount_y_position, p_sprite_priority, p_sprite_colour, p_base_x, p_base_y, p_final_y, p_source_data, p_linked_object, p_table_address, p_carry);
	*p_sprite_index = (*p_sprite_index & ~0xFFu) | OBJECT(*p_player_group)->extra_blocks;
	*p_carry = (uint8_t)*p_sprite_index < 5u;
	if ((uint8_t)*p_sprite_index < 5u)
	{
		*p_sprite_index = (uint8_t)(*p_sprite_index + 1u) * 0x80u;
		probe_x_8_15 = *p_sprite_index;
		*p_player_group += (int16_t)*p_sprite_index;
		*p_carry = 0u;
		if (mem_read8(*p_player_group + 2u) != 0u)
			update_player_group_mount_and_render(*p_player_group, p_sprite_index, p_mount_y_position, p_sprite_priority, p_sprite_colour, p_base_x, p_base_y, p_final_y, p_source_data, p_linked_object, p_table_address, p_carry);
	}
}

/* Runs the player group's state handler and dispatches its current action, then processes the linked
   object if it is active. */
void process_player_group_linked_objects(uint32_t *p_sprite_index, uint32_t *p_mount_y_position, uint32_t *p_sprite_priority, uint32_t *p_sprite_colour, uint32_t *p_base_x, uint32_t *p_base_y, uint32_t *p_final_y, uint32_t *p_player_group, uint32_t *p_source_data, uint32_t *p_linked_object, uint32_t *p_table_address, uint32_t *p_carry)
{
	update_player_scroll_layer(p_sprite_index, p_mount_y_position, p_sprite_priority, p_sprite_colour, p_base_x, p_base_y, p_final_y, p_player_group, p_source_data, p_linked_object, p_table_address, p_carry);
	dispatch_player_group_action(p_sprite_index, p_mount_y_position, p_sprite_priority, p_sprite_colour, p_base_x, p_base_y, p_final_y, p_player_group, p_source_data, p_linked_object, p_table_address);
	*p_carry = 0u;
	if (OBJECT(*p_player_group)->flags != 0u)
		update_player_group_mount_and_render(*p_player_group, p_sprite_index, p_mount_y_position, p_sprite_priority, p_sprite_colour, p_base_x, p_base_y, p_final_y, p_source_data, p_linked_object, p_table_address, p_carry);
}

/* Updates the player group's mount scale, position, and rendering, spawning or clearing the player group
   when the position exceeds the threshold or refreshing the mounted sprites otherwise. */
void update_player_group_mount_and_render(uint32_t player_group, uint32_t *p_sprite_index, uint32_t *p_mount_y_position, uint32_t *p_sprite_priority, uint32_t *p_sprite_colour, uint32_t *p_base_x, uint32_t *p_base_y, uint32_t *p_final_y, uint32_t *p_source_data, uint32_t *p_linked_object, uint32_t *p_table_address, uint32_t *p_carry)
{
	uint32_t ignored = 0;

	player_spawn_wave_group(*p_sprite_index, *p_mount_y_position, player_group, p_sprite_priority, p_sprite_colour, p_base_x, p_base_y, p_source_data, p_linked_object, p_table_address);
	if (OBJECT(player_group)->counter == 9u)
		set_default_mount_scale(player_group, &ignored, p_table_address);
	else if (OBJECT(player_group)->counter == 0xAu)
		*p_table_address = get_mount_scale_from_object(player_group);
	update_mount_position(player_group, p_sprite_index, p_mount_y_position, p_final_y);
	add_linked_object_offset(player_group, p_sprite_index, p_linked_object);
	*p_sprite_index = (*p_sprite_index & ~0xFFFFu) | OBJECT(player_group)->y;
	if ((uint16_t)*p_sprite_index >= 0x120u)
	{
		probe_x_8_15 = *p_sprite_index;
		spawn_or_clear_player_group(player_group, p_sprite_index, p_mount_y_position, p_sprite_priority, p_sprite_colour, p_base_y, p_final_y, p_source_data, p_linked_object, p_table_address, p_carry);
	}
	else
		refresh_mounted_sprite_render(player_group, p_sprite_index, p_mount_y_position, p_sprite_priority, p_base_x, p_base_y, p_final_y, p_carry);
}

/* Ticks the mounted render of the player group's object, then of the object that follows its extra
   blocks when extra_blocks is below 5 and that object is in use. */
void update_player_group_variant_with_linked(uint32_t *p_sprite_index, uint32_t *p_mount_y_position, uint32_t *p_sprite_priority, uint32_t *p_sprite_colour, uint32_t *p_base_x, uint32_t *p_base_y, uint32_t *p_final_y, uint32_t *p_player_group, uint32_t *p_source_data, uint32_t *p_linked_object, uint32_t *p_table_address, uint32_t *p_linked_found)
{
	tick_mounted_player_render(p_sprite_index, p_mount_y_position, p_sprite_priority, p_sprite_colour, p_base_x, p_base_y, p_final_y, p_player_group, p_source_data, p_linked_object, p_table_address, p_linked_found);
	*p_sprite_index = (*p_sprite_index & ~0xFFu) | OBJECT(*p_player_group)->extra_blocks;
	*p_linked_found = (uint8_t)*p_sprite_index < 5u;
	if ((uint8_t)*p_sprite_index < 5u)
	{
		*p_sprite_index = (uint8_t)(*p_sprite_index + 1u) * 0x80u;
		probe_x_8_15 = *p_sprite_index;
		*p_player_group += (int16_t)*p_sprite_index;
		*p_linked_found = 0u;
		if (mem_read8(*p_player_group + 2u) != 0u)
			tick_mounted_player_render(p_sprite_index, p_mount_y_position, p_sprite_priority, p_sprite_colour, p_base_x, p_base_y, p_final_y, p_player_group, p_source_data, p_linked_object, p_table_address, p_linked_found);
	}
}

/* Ticks the mounted player's render each frame, updating its mount position and refreshing its sprite,
   or decrementing its timer and ticking its action when the frame flag is set. */
void tick_mounted_player_render(uint32_t *p_sprite_flags, uint32_t *p_y_position, uint32_t *p_sprite_word, uint32_t *p_unused_data, uint32_t *p_unused_data_2, uint32_t *p_source_data, uint32_t *p_y_offset, uint32_t *p_player, uint32_t *p_unused_data_3, uint32_t *p_unused_data_4, uint32_t *p_source_data_2, uint32_t *p_carry)
{
	uint16_t y_offset = (uint16_t)*p_y_offset;
	uint32_t hit_mask = 0, mount_y_offset = 0;
	uint8_t action_timer = 0;

	dispatch_player_rider_state(y_offset, *p_unused_data_4, p_sprite_flags, p_y_position, p_sprite_word, p_unused_data, p_unused_data_2, p_player, p_source_data_2);
	player_spawn_wave_group(*p_sprite_flags, *p_y_position, *p_player, p_sprite_word, p_unused_data, p_unused_data_2, p_source_data, p_unused_data_3, p_unused_data_4, p_source_data_2);
	update_mount_position(*p_player, &hit_mask, p_y_position, &mount_y_offset);
	if ((OBJECT(*p_player)->combat & 1u) != 0u)
	{
		OBJECT(*p_player)->combat &= ~1u;
		hit_mask |= OBJECT(*p_player)->hit;
		hit_mask = hit_mask & ~0xF0u;
		action_timer = hit_mask;
		hit_mask = (hit_mask & ~0xFFu) | (uint8_t)(action_timer - 0xBu);
		if (action_timer >= 0xBu)
		{
			decrement_player_timer_and_tick(*p_player, &hit_mask, p_y_position, p_sprite_word, p_unused_data, p_unused_data_2, p_unused_data_3, p_unused_data_4, p_source_data_2);
			*p_y_offset = mount_y_offset;
			refresh_mounted_sprite_render(*p_player, p_sprite_flags, p_y_position, p_sprite_word, p_unused_data_2, p_source_data, p_y_offset, p_carry);
			return;
		}
	}
	*p_y_offset = mount_y_offset;
	refresh_mounted_sprite_render(*p_player, p_sprite_flags, p_y_position, p_sprite_word, p_unused_data_2, p_source_data, p_y_offset, p_carry);
}

/* Copies the object's render position fields and updates a batch of mounted sprites, writing back the
   low bytes of colour and the low words of position. */
void refresh_mounted_sprite_render(uint32_t object, uint32_t *p_sprite_flags, uint32_t *p_sprite_priority, uint32_t *p_sprite_colour, uint32_t *p_base_x, uint32_t *p_base_y, uint32_t *p_final_y, uint32_t *p_carry)
{
	OBJECT(object + 0x80u)->saved_x_fixed = OBJECT(object)->x_fixed;
	OBJECT(object + 0x80u)->saved_y_fixed = OBJECT(object)->y_fixed;
	update_mounted_sprite_batch(object, p_sprite_flags, p_sprite_priority, p_sprite_colour, p_base_x, p_base_y, p_final_y, p_carry);
}

/* Updates a batch of mounted sprites by applying sprite offsets, setting priority and colour bits, and
   adjusting position fields for the mount's rendering. */
void update_mounted_sprite_batch(uint32_t object, uint32_t *p_sprite_flags, uint32_t *p_sprite_priority, uint32_t *p_sprite_colour, uint32_t *p_base_x, uint32_t *p_base_y, uint32_t *p_final_y, uint32_t *p_carry)
{
	uint8_t sprite_colour = (uint8_t)*p_sprite_colour;
	uint16_t count = 0;
	uint32_t ignored = 0, object_2 = 0, source_object = 0, x = 0;
	uint8_t wait = 0;
	uint16_t remaining = 0;

	update_projectile_batch_from_object(object, &ignored, p_base_x, p_base_y, p_final_y);
	object_2 = object;
	count = OBJECT(object)->extra_blocks;
	do
	{
		if (OBJECT(object_2)->part_animation == 0u && OBJECT(object_2)->flags != 0u)
		{
			if ((OBJECT(object_2)->contact_mask & 8u) == 0u)
				OBJECT(object_2)->draw_order = OBJECT(object)->draw_order;
			OBJECT(object_2)->sprite_flags &= 0xCFu;
			*p_sprite_priority = (*p_sprite_priority & ~0xFFu) | OBJECT(object_2)->saved_colour;
			sprite_colour = (uint8_t)((uint8_t)OBJECT(object)->health ^ *p_sprite_priority);
			OBJECT(object_2)->sprite_flags |= sprite_colour;
			*p_sprite_priority = apply_mounted_sprite_offset(*p_sprite_priority, object, object_2);
		}
		wait = OBJECT(object_2)->wait;
		*p_sprite_priority = (*p_sprite_priority & ~0xFFu) | wait;
		if (wait == 0u)
			*p_sprite_priority = (*p_sprite_priority & ~0xFFu) | OBJECT(object)->colour_priority;
		*p_sprite_priority = (*p_sprite_priority & ~0xFFu) | (uint8_t)(*p_sprite_priority << 5);
		*p_sprite_flags = OBJECT(object_2)->colour;
		*p_sprite_flags = *p_sprite_flags & 0x1Fu;
		*p_sprite_flags = (uint8_t)(*p_sprite_flags | *p_sprite_priority);
		OBJECT(object_2)->colour = *p_sprite_flags;
		remaining = count - 1u;
		count = remaining;
		object_2 += 0x80u;
	} while (remaining != 0xFFFFu);
	*p_carry = 0u;
	if (OBJECT(object)->angle_offset != 0u && (int8_t)OBJECT(object)->angle_offset >= 0)
	{
		source_object = OBJECT(object + 0x80u)->source;
		x = OBJECT(object)->x;
		OBJECT(source_object)->x = x;
		*p_sprite_flags = OBJECT(object)->y;
		*p_sprite_flags = (uint16_t)(*p_sprite_flags - 0x20u);
		probe_x_8_15 = *p_sprite_flags;
		*p_carry = 0u;
		OBJECT(source_object)->y = *p_sprite_flags;
	}
	probe_y_0_15 = *p_sprite_priority & 0xFFu;
	second_probe_x_0_15 = count & 0xFFu;
	*p_sprite_colour = (*p_sprite_colour & 0xFFFFFF00u) | sprite_colour;
}

/* Adds the mount's speed offsets to the object's position and updates the vertical speed. */
void update_mount_position(uint32_t object, uint32_t *p_new_x, uint32_t *p_new_y, uint32_t *p_vertical_speed)
{
	uint32_t current_position = 0;
	uint32_t combined_y_position = 0;

	OBJECT(object)->x_speed += OBJECT(object)->x_acceleration;
	get_object_speed_offset(object, p_new_x, p_new_y, &current_position);
	probe_y_0_15 = *p_new_y & 0xFFu;
	second_probe_x_0_15 = current_position & 0xFFu;
	*p_new_y = (*p_new_y & ~0xFFu) | probe_y_0_15;
	OBJECT(object)->x_fixed = *p_new_y;
	OBJECT(object)->y_speed += OBJECT(object)->y_acceleration;
	*p_vertical_speed = (uint32_t)OBJECT(object)->y_speed << 8;
	combined_y_position = OBJECT(object)->y_fixed + *p_vertical_speed;
	OBJECT(object)->y_fraction = combined_y_position;
	OBJECT(object)->y = combined_y_position >> 16;
}

/* Finds the extremes of x_fixed and y_fixed among the four players' objects that are active and not in
   state 4 and turns them, with layer A's speeds and scroll flags, into the clamped push_speed_x and
   push_speed_y that push the scroll; the scan is skipped while camera_stopped is set. */
void calculate_camera_scroll_bounds(uint32_t *p_min_x, uint32_t *p_max_x, uint32_t *p_min_y, uint32_t *p_max_y, uint32_t *p_scroll_limit, uint32_t *p_count)
{
	bool valid = false;
	uint32_t negative = 0;
	uint32_t boundary = 0, negated_scroll_offset = 0, object = 0, speed_limit_flag = 0, x_fixed = 0, y_fixed = 0;
	uint16_t remaining_slots = 0, inner_remaining_slots = 0;

	push_speed_x = 0;
	push_speed_y = 0;
	speed_limit_flag = 0u;
	if (camera_stopped != 0u)
		valid = true;
	else
	{
		*p_count = 3u;
		object = SPRITE_RAM + 0x1C80u;
		for (;;)
		{
			if (OBJECT(object)->flags == 0u || OBJECT(object)->state == 4u)
			{
				remaining_slots = *p_count - 1u;
				*p_count = remaining_slots;
				object += 0x300u;
				if (remaining_slots == 0xFFFFu)
					break;
				continue;
			}
			*p_min_x = OBJECT(object)->x_fixed;
			*p_max_x = *p_min_x;
			*p_min_y = OBJECT(object)->y_fixed;
			probe_tile_number_8_15 = *p_min_y;
			*p_max_y = *p_min_y;
			speed_limit_flag = clamp_speed_to_one(speed_limit_flag, object);
			if (*p_count != 0u)
			{
				*p_count = (uint16_t)(*p_count - 1u);
				object += 0x300u;
				do
				{
					if (OBJECT(object)->flags != 0u && OBJECT(object)->state != 4u)
					{
						x_fixed = OBJECT(object)->x_fixed;
						if (*p_min_x < x_fixed)
							*p_min_x = x_fixed;
						if (x_fixed < *p_max_x)
							*p_max_x = x_fixed;
						speed_limit_flag = clamp_speed_to_one(speed_limit_flag, object);
						y_fixed = OBJECT(object)->y_fixed;
						if (*p_min_y < y_fixed)
						{
							*p_min_y = y_fixed;
							probe_tile_number_8_15 = *p_min_y;
						}
						if (y_fixed < *p_max_y)
							*p_max_y = y_fixed;
					}
					inner_remaining_slots = *p_count - 1u;
					*p_count = inner_remaining_slots;
					object += 0x300u;
				} while (inner_remaining_slots != 0xFFFFu);
			}
			if (layer_a_speed_x < 0)
			{
				negated_scroll_offset = 0u - (*p_min_x - 0x1700000u);
				*p_min_x = 0u - (*p_max_x - 0xFC0000u);
				*p_max_x = negated_scroll_offset;
				probe_y_0_15 = *p_max_x;
			}
			else
			{
				*p_max_x -= 0x900000u;
				probe_y_0_15 = *p_max_x;
				*p_min_x -= 0x1040000u;
			}
			*p_scroll_limit = *p_max_x;
			ground_distance_0_7 = *p_scroll_limit;
			boundary = PUSH_SPEED_X_CEILING;
			second_probe_x_0_15 = PUSH_SPEED_X_CEILING;
			clamp_mount_position(boundary, p_min_x, p_max_x, &negative);
			if (negative == 0u)
			{
				*p_max_x = (*p_max_x & ~0xFFu) | (probe_y_0_15 & 0xFFu);
				push_speed_x = *p_max_x;
			}
			valid = (uint8_t)speed_limit_flag != 0u;
			if (valid)
				break;
			*p_min_x = *p_min_y;
			*p_max_x = *p_max_y;
			if (layer_a_speed_y < 0)
			{
				*p_min_x = 0u - (*p_min_x - 0x980000u);
				*p_max_x = 0u - (*p_max_x - 0x580000u);
				probe_y_0_15 = *p_max_x;
			}
			else if ((uint32_t)layer_a_speed_x != 0u)
			{
				*p_max_x -= 0x980000u;
				probe_y_0_15 = *p_max_x;
				*p_min_x = *p_max_x;
			}
			else if (stage_number == 5u)
			{
				*p_max_x -= 0x580000u;
				probe_y_0_15 = *p_max_x;
				*p_min_x = *p_max_x;
			}
			else
			{
				*p_max_x -= 0x380000u;
				probe_y_0_15 = *p_max_x;
				*p_min_x = *p_max_x;
			}
			boundary = 0x20000u;
			second_probe_x_0_15 = 0x20000u;
			clamp_mount_position(boundary, p_min_x, p_max_x, &negative);
			valid = negative;
			if (valid)
				break;
			*p_max_x = (*p_max_x & ~0xFFu) | (probe_y_0_15 & 0xFFu);
			push_speed_y = *p_max_x;
			valid = true;
			break;
		}
	}
	if (valid)
	{
		if ((layer_a_scroll_flags & 8u) != 0u)
		{
			*p_scroll_limit = *p_scroll_limit >> 8;
			ground_distance_0_7 = *p_scroll_limit;
			*p_min_x = (*p_min_x & ~0xFFFFu) | (uint16_t)push_speed_x;
			*p_max_x = (*p_max_x & ~0xFFFFu) | (uint16_t)push_speed_y;
			probe_y_0_15 = *p_max_x;
			if ((uint16_t)*p_max_x < (uint16_t)*p_min_x)
			{
				*p_max_x = (*p_max_x & ~0xFFFFu) | (uint16_t)*p_min_x;
				probe_y_0_15 = *p_max_x;
			}
			if ((uint16_t)*p_scroll_limit <= (uint16_t)*p_max_x)
			{
				*p_max_x = (*p_max_x & ~0xFFFFu) | (uint16_t)*p_scroll_limit;
				probe_y_0_15 = *p_max_x;
			}
			push_speed_x = *p_max_x;
			if ((uint32_t)layer_a_speed_y != 0u && (layer_a_scroll_flags & 0x80u) == 0u)
			{
				if (stage_number == 5u)
				{
					if ((int32_t)*p_max_y > 0x580000)
						push_speed_y = *p_max_x;
				}
				else if ((int32_t)*p_max_y > 0x380000)
					push_speed_y = *p_max_x;
			}
		}
	}
}

/* Unused: Sets a global variable to the value when the value exceeds the threshold. */
void raise_push_speed_x_above_threshold(uint16_t threshold, uint16_t value)
{
	if (value <= threshold)
		return;
	push_speed_x = value;
}

/* Sets the low byte of the flag to 1 when the object's status has bit 1024 set, or when layer A's scroll
   flag 128 is set, the object's contact mask lacks bit 32 and its status passes the checks; otherwise
   returns the flag unchanged. */
uint32_t clamp_speed_to_one(uint32_t speed, uint32_t object)
{
	uint16_t object_status = 0;

	object_status = OBJECT(object)->status;
	if ((object_status & 0x400u) != 0u)
		speed = (speed & ~0xFFu) | 1u;
	else if ((layer_a_scroll_flags & 0x80u) != 0u && (OBJECT(object)->contact_mask & 0x20u) == 0u)
	{
		object_status &= 0x802u;
		if (object_status == 2u || (OBJECT(object)->status & 0x4000u) != 0u || (object_status & 0x800u) == 0u)
		{
			speed = (speed & ~0xFFu) | 1u;
			return speed;
		}
	}
	return speed;
}

/* Clamps the object's position to the boundary and resets the fractional speed remainders. */
void clamp_mount_position(uint32_t boundary, uint32_t *p_new_x, uint32_t *p_new_y, uint32_t *p_negative)
{
	*p_negative = *p_new_x >> 31;
	if ((int32_t)*p_new_x >= 0)
	{
		*p_new_y = (*p_new_y & ~0xFFu) | (probe_y_0_15 & 0xFFu);
		*p_negative = *p_new_y >> 31;
		if ((int32_t)*p_new_y >= 0)
		{
			boundary |= second_probe_x_0_15 & 0xFFu;
			*p_new_x = limit_signed_value_to_maximum(*p_new_x, boundary);
			boundary = (boundary & ~0xFFu) | (second_probe_x_0_15 & 0xFFu);
			*p_new_y = clamp_position_byte(*p_new_y, boundary);
			*p_new_y = (*p_new_y & ~0xFFu) | (probe_y_0_15 & 0xFFu);
			if (*p_new_x < *p_new_y)
				*p_new_y = *p_new_x;
			*p_new_y = *p_new_y >> 8;
			probe_y_0_15 = *p_new_y;
			*p_negative = 0u;
			second_probe_x_0_15 = 0u;
		}
	}
}

/* Returns the smaller of the two signed values: the value, limited to at most the given limit. */
uint32_t limit_signed_value_to_maximum(uint32_t value, uint32_t minimum)
{
	if ((int32_t)value <= (int32_t)minimum)
		return value;
	value = minimum;
	return value;
}

/* Clamps the low byte of the coordinate to the minimum, updating the global byte when clamped. */
uint32_t clamp_position_byte(uint32_t coordinate, uint32_t minimum)
{
	coordinate = (coordinate & ~0xFFu) | (probe_y_0_15 & 0xFFu);
	if ((int32_t)coordinate <= (int32_t)minimum)
		return coordinate;
	coordinate = minimum;
	probe_y_0_15 = coordinate;
	return coordinate;
}

/* Probes the map tiles under, in front of and behind the object with scroll line fetches, sets bit 16 of
   its terrain_flags when it is blocked forward and bit 32 when blocked behind, sets its colour_priority
   and draw order from the tile it stands on, and resets or spawns the player group when it passes the
   group reset point. */
void update_player_scroll_layer(uint32_t *p_scroll_flags, uint32_t *p_action_flags, uint32_t *p_map_base, uint32_t *p_tile_index, uint32_t *p_tile_offset, uint32_t *p_scroll_offset, uint32_t *p_tile_position, uint32_t *p_player, uint32_t *p_source_data, uint32_t *p_tile_data_table, uint32_t *p_tile_pattern_table, uint32_t *p_carry)
{
	bool apply_scroll_state = false, direction_locked = false, elements_present = false, fetch_hit_boundary = false, group_reset_point_passed = false, line_fetch_succeeded = false, skip_scroll_update = false, stage_advance_pending = false, tile_position_underflow = false;
	uint32_t stack = 0, saved_map_base = 0;
	uint8_t tile_lower_nibble = 0, tile_lower_mask = 0;
	uint16_t scroll_layer_mask = 0, adjusted_tile_row = 0, speed_status_mask = 0, transition_tile_flag = 0, forward_status_mask = 0, reverse_transition_flag = 0, backward_status_mask = 0;

	OBJECT(*p_player)->speed = 0u;
	OBJECT(*p_player + 0x80u)->y_acceleration &= 0xFFu;
	OBJECT(*p_player + 0x80u)->box_offset_y = OBJECT(*p_player)->terrain_flags;
	OBJECT(*p_player + 0x80u)->link &= 0x7FFFFFFFu;
	OBJECT(*p_player)->terrain_flags &= 0xC000u;
	process_horse_rider_action(p_scroll_flags, p_action_flags, p_map_base, p_tile_index, p_tile_offset, p_player, p_source_data, p_tile_data_table, p_tile_pattern_table);
	if (OBJECT(*p_player)->ride_state != 4u)
	{
		if ((OBJECT(*p_player)->move_flags & 8u) != 0u)
		{
			*p_scroll_offset = 0u;
			fetch_x_offset_16_31 = 0u;
			*p_tile_position = (*p_tile_position & ~0xFFFFu) | OBJECT(*p_player + 0x80u)->tile_position;
			fetch_x_offset_0_7 = 0u;
			check_screen_boundary(*p_player, p_map_base, p_tile_offset, p_scroll_offset, p_tile_position, p_carry);
			OBJECT(*p_player)->terrain_flags |= *p_map_base;
			apply_scroll_state = true;
		}
		else if ((OBJECT(*p_player)->terrain_flags & 0x1000u) == 0u && (uint8_t)(OBJECT(*p_player + 0x80u)->y_acceleration >> 8u) == 0u)
		{
			*p_scroll_flags &= ~0xFFu;
			*p_scroll_offset = 0u;
			fetch_x_offset_16_31 = 0u;
			if ((OBJECT(*p_player)->move_flags & 0x40u) == 0u)
			{
				*p_tile_position = (*p_tile_position & ~0xFFFFu) | OBJECT(*p_player + 0x80u)->tile_position;
				fetch_scroll_line_full_scroll_layer(*p_player, p_scroll_flags, p_map_base, p_tile_index, p_tile_offset, p_scroll_offset, p_tile_position, p_tile_data_table, p_tile_pattern_table, p_carry);
				fetch_hit_boundary = *p_carry;
				if (!fetch_hit_boundary)
				{
					OBJECT(*p_player)->speed = *p_tile_position;
					*p_tile_position = (*p_tile_position & ~0xFFFFu) | (uint16_t)OBJECT(*p_player + 0x80u)->box_offset_y;
					*p_tile_position = *p_tile_position & ~0xF7FFu;
					*p_map_base = (*p_map_base & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
					*p_map_base = *p_map_base & ~0x800u;
					*p_map_base = *p_map_base | (uint16_t)*p_tile_position;
					probe_tile_number_8_15 = *p_map_base;
					*p_tile_position = (*p_tile_position & ~0xFFFFu) | OBJECT(*p_player)->status;
					*p_scroll_flags = (*p_scroll_flags & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
					scroll_layer_mask = *p_scroll_flags & 0x4C02u;
					*p_scroll_flags = (*p_scroll_flags & ~0xFFFFu) | scroll_layer_mask;
					probe_x_8_15 = *p_scroll_flags;
					if (scroll_layer_mask != 0u)
						elements_present = true;
					else
					{
						*p_tile_position = (*p_tile_position & ~0xFFFFu) | (uint16_t)OBJECT(*p_player + 0x80u)->box_offset_y;
						*p_tile_position = *p_tile_position & ~0xFFF8u;
						*p_tile_position = (*p_tile_position & ~0xFFFFu) | (uint16_t)(*p_tile_position - 1u);
						tile_position_underflow = (uint16_t)*p_tile_position < 2u;
						if (!tile_position_underflow)
							elements_present = true;
					}
					if (!tile_position_underflow)
					{
						if (elements_present)
						{
							OBJECT(*p_player)->speed = 0u;
							OBJECT(*p_player)->terrain_flags |= *p_map_base;
							line_fetch_succeeded = true;
						}
					}
				}
			}
			if (fetch_hit_boundary || !tile_position_underflow)
			{
				if (fetch_hit_boundary || !line_fetch_succeeded)
				{
					if (!fetch_hit_boundary)
					{
						*p_tile_position = (*p_tile_position & ~0xFFFFu) | 0xFFACu;
						fetch_scroll_line_full_scroll_layer(*p_player, p_scroll_flags, p_map_base, p_tile_index, p_tile_offset, p_scroll_offset, p_tile_position, p_tile_data_table, p_tile_pattern_table, p_carry);
						*p_tile_position &= ~0xFFFFu;
					}
					*p_map_base = (*p_map_base & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
					OBJECT(*p_player)->terrain_flags |= *p_map_base;
					*p_map_base = *p_map_base & ~0xF8u;
					if ((uint8_t)*p_map_base != 5u)
					{
						if ((uint8_t)*p_map_base != 3u)
						{
							*p_scroll_flags = (*p_scroll_flags & ~0xFFFFu) | OBJECT(*p_player)->status;
							*p_scroll_flags = *p_scroll_flags & ~0xB7FDu;
							probe_x_8_15 = *p_scroll_flags;
							if ((uint16_t)*p_scroll_flags == 2u)
							{
								skip_scroll_update = stage_number == 1u || (OBJECT(*p_player + 0x80u)->terrain_flags & 0x800u) != 0u || (probe_tile_number_8_15 & 0x800u) == 0u;
								if (!skip_scroll_update)
								{
									direction_locked = (probe_tile_number_8_15 & 0x400u) != 0u;
									if (!direction_locked)
									{
										OBJECT(*p_player)->speed = *p_tile_position;
										direction_locked = (layer_b_scroll_flags & 0x10u) != 0u;
										if (!direction_locked)
										{
											*p_scroll_offset = 0u;
											fetch_x_offset_16_31 = 0u;
											*p_tile_position = (*p_tile_position & ~0xFFFFu) | OBJECT(*p_player + 0x80u)->tile_position;
											*p_tile_position = (*p_tile_position & ~0xFFFFu) | (uint16_t)(*p_tile_position - 8u);
											fetch_scroll_line_full_scroll_layer(*p_player, p_scroll_flags, p_map_base, p_tile_index, p_tile_offset, p_scroll_offset, p_tile_position, p_tile_data_table, p_tile_pattern_table, p_carry);
											direction_locked = *p_carry == 0u;
											if (!direction_locked)
												tile_position_underflow = true;
										}
									}
								}
							}
							if (!skip_scroll_update)
							{
								if (!direction_locked)
								{
									if (!direction_locked)
									{
										if (!direction_locked)
										{
											if (!tile_position_underflow)
											{
												if (stage_number != 0u)
													stage_advance_pending = true;
												else
												{
													*p_scroll_offset = (*p_scroll_offset & ~0xFFFFu) | layer_a_progress;
													*p_scroll_offset = (*p_scroll_offset & ~0xFFFFu) | (uint16_t)(*p_scroll_offset - 0x5F8u);
													skip_scroll_update = (uint16_t)*p_scroll_offset < 0xB9u;
													if (!skip_scroll_update)
														stage_advance_pending = true;
												}
												if (!skip_scroll_update)
												{
													if (stage_advance_pending)
													{
														skip_scroll_update = OBJECT(*p_player)->animation == 0u;
														if (!skip_scroll_update)
														{
															OBJECT(*p_player)->countdown_byte = 6u;
															direction_locked = (probe_tile_number_8_15 & 0x400u) != 0u;
															if (!direction_locked)
															{
																OBJECT(*p_player)->countdown_byte = 0u;
																skip_scroll_update = true;
															}
														}
													}
												}
											}
										}
									}
								}
							}
						}
						if (!skip_scroll_update)
						{
							if (!direction_locked)
							{
								if (!direction_locked)
								{
									if (!direction_locked)
									{
										if (!tile_position_underflow)
										{
											if (!skip_scroll_update)
											{
												if (!skip_scroll_update)
												{
													if (!direction_locked)
													{
														if (!skip_scroll_update)
														{
															line_fetch_succeeded = (uint8_t)OBJECT(*p_player + 0x80u)->box_width != 0u;
															if (!line_fetch_succeeded)
															{
																*p_scroll_offset = 0u;
																fetch_x_offset_16_31 = 0u;
																*p_tile_position = (*p_tile_position & ~0xFFFFu) | OBJECT(*p_player + 0x80u)->tile_position;
																*p_tile_position = (*p_tile_position & ~0xFFFFu) | (uint16_t)(*p_tile_position + 8u);
																fetch_scroll_line_full_scroll_layer(*p_player, p_scroll_flags, p_map_base, p_tile_index, p_tile_offset, p_scroll_offset, p_tile_position, p_tile_data_table, p_tile_pattern_table, p_carry);
																line_fetch_succeeded = *p_carry == 0u;
																if (!line_fetch_succeeded)
																{
																	*p_map_base = *p_map_base & ~0xF8u;
																	line_fetch_succeeded = (uint8_t)*p_map_base == 3u;
																	if (!line_fetch_succeeded)
																	{
																		OBJECT(*p_player)->y += 8u;
																		skip_scroll_update = true;
																	}
																}
															}
														}
													}
												}
											}
										}
									}
								}
							}
						}
					}
				}
			}
			if (!tile_position_underflow && !skip_scroll_update && !direction_locked && (OBJECT(*p_player)->state == 5u || stage_number != 4u))
				group_reset_point_passed = true;
			else
			{
				if (!tile_position_underflow)
				{
					if (!skip_scroll_update)
					{
						if (!direction_locked)
						{
							if (!direction_locked)
							{
								if (!direction_locked)
								{
									if (!tile_position_underflow)
									{
										if (!skip_scroll_update)
										{
											if (!skip_scroll_update)
											{
												if (!direction_locked)
												{
													if (!skip_scroll_update)
													{
														if (!skip_scroll_update)
														{
															*p_tile_position = (*p_tile_position & ~0xFFFFu) | OBJECT(*p_player)->y;
															*p_tile_position = (*p_tile_position & ~0xFFFFu) | (uint16_t)(*p_tile_position + OBJECT(*p_player + 0x80u)->tile_position);
															adjusted_tile_row = *p_tile_position;
															*p_tile_position = (*p_tile_position & ~0xFFFFu) | (uint16_t)(adjusted_tile_row - 8u);
															group_reset_point_passed = (int16_t)adjusted_tile_row > 8;
														}
													}
												}
											}
										}
									}
								}
							}
						}
					}
				}
				if (tile_position_underflow || skip_scroll_update || direction_locked || !group_reset_point_passed)
				{
					if (tile_position_underflow || skip_scroll_update || !direction_locked)
					{
						if (tile_position_underflow || skip_scroll_update || !direction_locked)
						{
							if (tile_position_underflow || skip_scroll_update || !direction_locked)
							{
								if (tile_position_underflow || skip_scroll_update || !direction_locked)
								{
									if (!tile_position_underflow)
									{
										if (skip_scroll_update || !tile_position_underflow)
										{
											if (!skip_scroll_update)
											{
												if (!skip_scroll_update)
												{
													if (!skip_scroll_update)
													{
														if (!skip_scroll_update)
														{
															if (!skip_scroll_update)
															{
																OBJECT(*p_player)->flags |= 0x30u;
																*p_tile_position = (*p_tile_position & ~0xFFFFu) | (uint16_t)(0u - *p_tile_position);
																OBJECT(*p_player)->directions = 0u;
																OBJECT(*p_player)->scale = 1u;
																if (OBJECT(*p_player)->animation != 0u)
																	OBJECT(*p_player)->scale = 2u;
															}
														}
													}
												}
											}
											OBJECT(*p_player)->speed = *p_tile_position;
										}
									}
									OBJECT(*p_player)->terrain_flags |= 0x40u;
									*p_scroll_flags = (*p_scroll_flags & ~0xFFFFu) | OBJECT(*p_player)->status;
									speed_status_mask = *p_scroll_flags & 0x4C72u;
									*p_scroll_flags = (*p_scroll_flags & ~0xFFFFu) | speed_status_mask;
									probe_x_8_15 = *p_scroll_flags;
									if (speed_status_mask == 0u)
										*p_tile_position = apply_speed_to_object_y(*p_tile_position, *p_player);
								}
							}
						}
					}
					apply_scroll_state = OBJECT(*p_player)->directions == 0u;
				}
			}
			if (group_reset_point_passed)
			{
				player_reset_and_spawn_group(*p_player, p_scroll_flags, p_action_flags, p_tile_index, p_scroll_offset, p_tile_position, p_source_data, p_tile_data_table, p_tile_pattern_table, p_carry);
				apply_scroll_state = OBJECT(*p_player)->directions == 0u;
			}
		}
		if (apply_scroll_state)
		{
			*p_map_base = (*p_map_base & ~0xFFFFu) | OBJECT(*p_player)->terrain_flags;
			probe_tile_number_8_15 = *p_map_base;
			*p_scroll_flags = 1u;
			probe_x_8_15 = 1u;
			if ((*p_map_base & 0x100u) != 0u)
				*p_scroll_flags = (uint8_t)(*p_scroll_flags + 1u);
			OBJECT(*p_player)->colour_priority = *p_scroll_flags;
			if ((OBJECT(*p_player)->terrain_flags & 0x40u) != 0u)
			{
				OBJECT(*p_player)->contact_mask &= 0xCFu;
				*p_scroll_flags = 0x20u;
				*p_scroll_offset = (*p_scroll_offset & ~0xFFu) | 0x10u;
				if ((*p_map_base & 0x800u) != 0u)
				{
					*p_scroll_flags = 8u;
					*p_scroll_offset = (*p_scroll_offset & ~0xFFu) | 0x20u;
				}
				if ((OBJECT(*p_player)->contact_mask & 8u) == 0u && OBJECT(*p_player)->ride_state != 4u)
				{
					OBJECT(*p_player)->draw_order = *p_scroll_flags;
					OBJECT(*p_player + 0x80u)->contact_mask &= ~8u;
					OBJECT(*p_player + 0x100u)->contact_mask &= ~8u;
					OBJECT(*p_player + 0x180u)->contact_mask &= ~8u;
					OBJECT(*p_player + 0x200u)->contact_mask &= ~8u;
					OBJECT(*p_player + 0x280u)->contact_mask &= ~8u;
				}
				OBJECT(*p_player)->contact_mask |= *p_scroll_offset;
			}
		}
	}
	*p_scroll_offset = (*p_scroll_offset & ~0xFFFFu) | OBJECT(*p_player + 0x80u)->scroll_offset;
	fetch_x_offset_0_7 = *p_scroll_offset;
	fetch_scroll_line_with_sprite_check(*p_player, p_map_base, p_tile_index, p_tile_offset, p_scroll_offset, p_tile_position, p_tile_data_table, p_tile_pattern_table, p_carry);
	if (*p_carry)
	{
		tile_lower_nibble = *p_map_base & 0xFu;
		*p_map_base = (*p_map_base & ~0xFFu) | tile_lower_nibble;
		if (tile_lower_nibble != 0u || (stage_number != 4u && (probe_tile_number_8_15 & 0x800u) != 0u))
		{
			player_update_stage_transition(*p_player, p_scroll_flags, p_action_flags, p_map_base, p_tile_index, p_tile_offset, p_source_data, p_tile_data_table, p_tile_pattern_table, p_carry);
			if (*p_carry)
				OBJECT(*p_player)->terrain_flags |= 0x10u;
			else if ((uint8_t)*p_map_base == 3u)
			{
				*p_scroll_flags = (*p_scroll_flags & ~0xFFFFu) | OBJECT(*p_player)->status;
				*p_scroll_flags = *p_scroll_flags & ~0xB7FDu;
				probe_x_8_15 = *p_scroll_flags;
				if ((uint16_t)*p_scroll_flags != 2u || (OBJECT(*p_player + 0x80u)->terrain_flags & 0x800u) != 0u)
					OBJECT(*p_player)->terrain_flags |= 0x10u;
				else
				{
					transition_tile_flag = probe_tile_number_8_15 & 0x800u;
					*p_map_base = (*p_map_base & ~0xFFFFu) | transition_tile_flag;
					probe_tile_number_8_15 = *p_map_base;
					if (transition_tile_flag == 0u)
						OBJECT(*p_player)->terrain_flags |= 0x10u;
				}
			}
		}
		else
		{
			*p_scroll_flags = (*p_scroll_flags & ~0xFFFFu) | OBJECT(*p_player)->status;
			forward_status_mask = *p_scroll_flags & 0x402u;
			*p_scroll_flags = (*p_scroll_flags & ~0xFFFFu) | forward_status_mask;
			probe_x_8_15 = *p_scroll_flags;
			if (forward_status_mask == 0u || (OBJECT(*p_player)->terrain_flags & 0x40u) != 0u)
			{
				player_update_stage_transition(*p_player, p_scroll_flags, p_action_flags, p_map_base, p_tile_index, p_tile_offset, p_source_data, p_tile_data_table, p_tile_pattern_table, p_carry);
				if (*p_carry)
					OBJECT(*p_player)->terrain_flags |= 0x10u;
				else if ((uint8_t)*p_map_base == 3u)
				{
					*p_scroll_flags = (*p_scroll_flags & ~0xFFFFu) | OBJECT(*p_player)->status;
					*p_scroll_flags = *p_scroll_flags & ~0xB7FDu;
					probe_x_8_15 = *p_scroll_flags;
					if ((uint16_t)*p_scroll_flags != 2u || (OBJECT(*p_player + 0x80u)->terrain_flags & 0x800u) != 0u)
						OBJECT(*p_player)->terrain_flags |= 0x10u;
					else
					{
						transition_tile_flag = probe_tile_number_8_15 & 0x800u;
						*p_map_base = (*p_map_base & ~0xFFFFu) | transition_tile_flag;
						probe_tile_number_8_15 = *p_map_base;
						if (transition_tile_flag == 0u)
							OBJECT(*p_player)->terrain_flags |= 0x10u;
					}
				}
			}
			else
			{
				*p_map_base = (*p_map_base & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
				saved_map_base = *p_map_base;
				stack = *p_tile_position;
				*p_scroll_offset = (*p_scroll_offset & ~0xFFFFu) | OBJECT(*p_player + 0x80u)->scroll_offset;
				*p_scroll_offset = (*p_scroll_offset & ~0xFFFFu) | (uint16_t)(*p_scroll_offset - 8u);
				fetch_x_offset_0_7 = *p_scroll_offset;
				*p_tile_position = OBJECT(*p_player + 0x80u)->tile_position;
				*p_scroll_flags &= ~0xFFFFu;
				probe_x_8_15 = *p_scroll_flags;
				fetch_scroll_line_scroll_layer(*p_scroll_flags, *p_player, p_map_base, p_tile_index, p_tile_offset, p_scroll_offset, p_tile_position, p_tile_data_table, p_tile_pattern_table, p_carry);
				*p_map_base = saved_map_base;
				probe_tile_number_8_15 = *p_map_base;
				*p_tile_position = stack;
				if (*p_carry || (uint16_t)OBJECT(*p_player)->x_speed == 0u || OBJECT(*p_player)->x_speed < 0)
				{
					player_update_stage_transition(*p_player, p_scroll_flags, p_action_flags, p_map_base, p_tile_index, p_tile_offset, p_source_data, p_tile_data_table, p_tile_pattern_table, p_carry);
					if (*p_carry)
						OBJECT(*p_player)->terrain_flags |= 0x10u;
					else if ((uint8_t)*p_map_base == 3u)
					{
						*p_scroll_flags = (*p_scroll_flags & ~0xFFFFu) | OBJECT(*p_player)->status;
						*p_scroll_flags = *p_scroll_flags & ~0xB7FDu;
						probe_x_8_15 = *p_scroll_flags;
						if ((uint16_t)*p_scroll_flags != 2u || (OBJECT(*p_player + 0x80u)->terrain_flags & 0x800u) != 0u)
							OBJECT(*p_player)->terrain_flags |= 0x10u;
						else
						{
							transition_tile_flag = probe_tile_number_8_15 & 0x800u;
							*p_map_base = (*p_map_base & ~0xFFFFu) | transition_tile_flag;
							probe_tile_number_8_15 = *p_map_base;
							if (transition_tile_flag == 0u)
								OBJECT(*p_player)->terrain_flags |= 0x10u;
						}
					}
				}
				else
					OBJECT(*p_player)->terrain_flags |= 0x10u;
			}
		}
	}
	*p_scroll_offset = (*p_scroll_offset & ~0xFFFFu) | OBJECT(*p_player + 0x80u)->scroll_offset;
	*p_scroll_offset = (*p_scroll_offset & ~0xFFFFu) | (uint16_t)(0u - *p_scroll_offset);
	fetch_x_offset_0_7 = *p_scroll_offset;
	fetch_scroll_line_with_sprite_check(*p_player, p_map_base, p_tile_index, p_tile_offset, p_scroll_offset, p_tile_position, p_tile_data_table, p_tile_pattern_table, p_carry);
	if (*p_carry == 0u)
	{
		return;
	}
	tile_lower_mask = *p_map_base & 0xFu;
	*p_map_base = (*p_map_base & ~0xFFu) | tile_lower_mask;
	if (tile_lower_mask != 0u || (stage_number != 4u && (probe_tile_number_8_15 & 0x800u) != 0u))
	{
		player_handle_riding_transition(*p_player, p_scroll_flags, p_action_flags, p_map_base, p_tile_index, p_tile_offset, p_scroll_offset, p_tile_position, p_source_data, p_tile_data_table, p_tile_pattern_table, p_carry);
		if (*p_carry)
		{
			*p_carry = 0u;
			OBJECT(*p_player)->terrain_flags |= 0x20u;
			return;
		}
		*p_carry = (uint8_t)*p_map_base < 3u;
		if ((uint8_t)*p_map_base != 3u)
		{
			return;
		}
		*p_scroll_flags = (*p_scroll_flags & ~0xFFFFu) | OBJECT(*p_player)->status;
		*p_scroll_flags = *p_scroll_flags & ~0xB7FDu;
		probe_x_8_15 = *p_scroll_flags;
		if ((uint16_t)*p_scroll_flags == 2u && (OBJECT(*p_player + 0x80u)->terrain_flags & 0x800u) == 0u)
		{
			reverse_transition_flag = probe_tile_number_8_15 & 0x800u;
			*p_carry = 0u;
			*p_map_base = (*p_map_base & ~0xFFFFu) | reverse_transition_flag;
			probe_tile_number_8_15 = *p_map_base;
			if (reverse_transition_flag != 0u)
			{
				return;
			}
		}
	}
	else
	{
		*p_scroll_flags = (*p_scroll_flags & ~0xFFFFu) | OBJECT(*p_player)->status;
		backward_status_mask = *p_scroll_flags & 0x402u;
		*p_scroll_flags = (*p_scroll_flags & ~0xFFFFu) | backward_status_mask;
		probe_x_8_15 = *p_scroll_flags;
		if (backward_status_mask == 0u || (OBJECT(*p_player)->terrain_flags & 0x40u) != 0u)
		{
			player_handle_riding_transition(*p_player, p_scroll_flags, p_action_flags, p_map_base, p_tile_index, p_tile_offset, p_scroll_offset, p_tile_position, p_source_data, p_tile_data_table, p_tile_pattern_table, p_carry);
			if (*p_carry)
			{
				*p_carry = 0u;
				OBJECT(*p_player)->terrain_flags |= 0x20u;
				return;
			}
			*p_carry = (uint8_t)*p_map_base < 3u;
			if ((uint8_t)*p_map_base != 3u)
			{
				return;
			}
			*p_scroll_flags = (*p_scroll_flags & ~0xFFFFu) | OBJECT(*p_player)->status;
			*p_scroll_flags = *p_scroll_flags & ~0xB7FDu;
			probe_x_8_15 = *p_scroll_flags;
			if ((uint16_t)*p_scroll_flags != 2u || (OBJECT(*p_player + 0x80u)->terrain_flags & 0x800u) != 0u)
			{
				*p_carry = 0u;
				OBJECT(*p_player)->terrain_flags |= 0x20u;
				return;
			}
			reverse_transition_flag = probe_tile_number_8_15 & 0x800u;
			*p_carry = 0u;
			*p_map_base = (*p_map_base & ~0xFFFFu) | reverse_transition_flag;
			probe_tile_number_8_15 = *p_map_base;
			if (reverse_transition_flag != 0u)
			{
				return;
			}
			*p_carry = 0u;
			OBJECT(*p_player)->terrain_flags |= 0x20u;
			return;
		}
		*p_map_base = (*p_map_base & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
		saved_map_base = *p_map_base;
		stack = *p_tile_position;
		*p_scroll_offset = (*p_scroll_offset & ~0xFFFFu) | OBJECT(*p_player + 0x80u)->scroll_offset;
		*p_scroll_offset = (*p_scroll_offset & ~0xFFFFu) | (uint16_t)(*p_scroll_offset + 8u);
		fetch_x_offset_0_7 = *p_scroll_offset;
		*p_tile_position = OBJECT(*p_player + 0x80u)->tile_position;
		*p_scroll_flags &= ~0xFFFFu;
		probe_x_8_15 = *p_scroll_flags;
		fetch_scroll_line_scroll_layer(*p_scroll_flags, *p_player, p_map_base, p_tile_index, p_tile_offset, p_scroll_offset, p_tile_position, p_tile_data_table, p_tile_pattern_table, p_carry);
		*p_map_base = saved_map_base;
		probe_tile_number_8_15 = *p_map_base;
		*p_tile_position = stack;
		if (*p_carry || OBJECT(*p_player)->x_speed >= 0)
		{
			player_handle_riding_transition(*p_player, p_scroll_flags, p_action_flags, p_map_base, p_tile_index, p_tile_offset, p_scroll_offset, p_tile_position, p_source_data, p_tile_data_table, p_tile_pattern_table, p_carry);
			if (*p_carry)
			{
				*p_carry = 0u;
				OBJECT(*p_player)->terrain_flags |= 0x20u;
				return;
			}
			*p_carry = (uint8_t)*p_map_base < 3u;
			if ((uint8_t)*p_map_base != 3u)
			{
				return;
			}
			*p_scroll_flags = (*p_scroll_flags & ~0xFFFFu) | OBJECT(*p_player)->status;
			*p_scroll_flags = *p_scroll_flags & ~0xB7FDu;
			probe_x_8_15 = *p_scroll_flags;
			if ((uint16_t)*p_scroll_flags != 2u || (OBJECT(*p_player + 0x80u)->terrain_flags & 0x800u) != 0u)
			{
				*p_carry = 0u;
				OBJECT(*p_player)->terrain_flags |= 0x20u;
				return;
			}
			reverse_transition_flag = probe_tile_number_8_15 & 0x800u;
			*p_carry = 0u;
			*p_map_base = (*p_map_base & ~0xFFFFu) | reverse_transition_flag;
			probe_tile_number_8_15 = *p_map_base;
			if (reverse_transition_flag != 0u)
			{
				return;
			}
			*p_carry = 0u;
			OBJECT(*p_player)->terrain_flags |= 0x20u;
			return;
		}
	}
	*p_carry = 0u;
	OBJECT(*p_player)->terrain_flags |= 0x20u;
}

/* Fetches the background scroll tile line for the player, optionally searching for the closest active
   sprite first and adjusting the flags when one is found. */
void fetch_scroll_line_with_sprite_check(uint32_t player, uint32_t *p_flags, uint32_t *p_tile_index, uint32_t *p_tile_offset, uint32_t *p_scroll_offset, uint32_t *p_tile_position, uint32_t *p_tile_data_table, uint32_t *p_tile_pattern_table, uint32_t *p_carry)
{
	uint8_t scroll_flags = 0;
	uint32_t stack = 0, saved_scroll_offset = 0;

	*p_tile_position = (*p_tile_position & ~0xFFFFu) | OBJECT(player + 0x80u)->tile_position;
	if ((OBJECT(player)->move_flags & 0x20u) != 0u)
		*p_tile_position = (*p_tile_position & ~0xFFFFu) | (uint16_t)(*p_tile_position + 0x2Cu);
	if (player_carrier_object == 0u)
	{
		scroll_flags = 0u;
		probe_x_8_15 = 0u;
		fetch_scroll_line_scroll_layer(scroll_flags, player, p_flags, p_tile_index, p_tile_offset, p_scroll_offset, p_tile_position, p_tile_data_table, p_tile_pattern_table, p_carry);
		return;
	}
	*p_scroll_offset = (((*p_scroll_offset & ~0xFFu) | (fetch_x_offset_0_7 & 0xFFu)) & 0xFFFFu) | (fetch_x_offset_16_31 & ~0xFFFFu);
	saved_scroll_offset = *p_scroll_offset;
	stack = *p_tile_position;
	*p_tile_position = (uint16_t)(*p_tile_position + 1u);
	*p_scroll_offset = (*p_scroll_offset & ~0xFFu) | (fetch_x_offset_0_7 & 0xFFu);
	find_object_box_at_point_reverse(*p_scroll_offset, *p_tile_position, player, p_flags, p_tile_offset, p_tile_data_table, p_carry);
	*p_scroll_offset = saved_scroll_offset;
	fetch_x_offset_0_7 = *p_scroll_offset;
	fetch_x_offset_16_31 = *p_scroll_offset;
	*p_tile_position = stack;
	if (*p_carry == 0u || (uint8_t)*p_flags != 3u)
	{
		scroll_flags = 0u;
		probe_x_8_15 = 0u;
		fetch_scroll_line_scroll_layer(scroll_flags, player, p_flags, p_tile_index, p_tile_offset, p_scroll_offset, p_tile_position, p_tile_data_table, p_tile_pattern_table, p_carry);
		return;
	}
	*p_flags = (*p_flags & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
	*p_flags = *p_flags | 0x800u;
	probe_tile_number_8_15 = *p_flags;
	*p_tile_position &= ~0xFFFFu;
	*p_carry = 1u;
}

/* Updates the player's stage state, either forcing a transition or fetching the scroll tile line and
   spawning or initializing the next player stage. */
void player_update_stage_transition(uint32_t player, uint32_t *p_result_flags, uint32_t *p_sprite_index, uint32_t *p_state_flags, uint32_t *p_tile_index, uint32_t *p_tile_offset, uint32_t *p_source_data, uint32_t *p_tile_pattern_table, uint32_t *p_tile_data_table, uint32_t *p_carry)
{
	uint32_t ignored = 0, ignored_2 = 0, player_scroll_offset = 0;

	if ((uint8_t)*p_state_flags != 6u)
		*p_carry = 0u;
	else if ((OBJECT(player)->move_flags & 4u) != 0u || (OBJECT(player)->status & 0x4000u) != 0u || (OBJECT(player)->health & 0x10u) != 0u || OBJECT(player)->state == 4u)
	{
		*p_state_flags = (*p_state_flags & ~0xFFFFu) | 3u;
		probe_tile_number_8_15 = *p_state_flags;
		*p_carry = 0u;
	}
	else
	{
		*p_result_flags = (*p_result_flags & ~0xFFu) | (uint8_t)(OBJECT(player + 0x80u)->link >> 24u);
		*p_result_flags = *p_result_flags & ~0xFCu;
		if ((uint8_t)*p_result_flags == 0u || ((uint8_t)*p_result_flags == 1u && OBJECT(player)->y_speed < 0))
		{
			player_scroll_offset = OBJECT(player + 0x80u)->scroll_offset;
			fetch_x_offset_0_7 = player_scroll_offset;
			fetch_scroll_line_offset_position(player, p_state_flags, p_tile_index, p_tile_offset, &player_scroll_offset, &ignored, p_tile_pattern_table, p_tile_data_table, p_carry);
			if (*p_carry == 0u)
			{
				*p_state_flags = (*p_state_flags & ~0xFFFFu) | 3u;
				probe_tile_number_8_15 = *p_state_flags;
				*p_carry = 0u;
			}
			else
			{
				OBJECT(player + 0x80u)->link |= 0x80000000u;
				if ((OBJECT(player)->terrain_flags & 0x40u) != 0u)
				{
					player_check_riding_spawn(player, p_result_flags, p_sprite_index, p_state_flags, p_tile_index, &ignored_2, &ignored, p_source_data, p_tile_pattern_table, p_tile_data_table, p_carry);
					return;
				}
				OBJECT(player)->health &= 0xFF00u;
				player_try_init_stage_two(player, p_result_flags, p_sprite_index, p_state_flags, p_tile_index, &ignored_2, &ignored, p_source_data, p_tile_pattern_table, p_tile_data_table);
				*p_carry = 1u;
			}
		}
		else
		{
			*p_state_flags = (*p_state_flags & ~0xFFFFu) | 3u;
			probe_tile_number_8_15 = *p_state_flags;
			*p_carry = 0u;
		}
	}
}

/* When the player's riding flag is set, clears its movement state and spawns it with facing using
   rider_spawn_with_facing, then stores the result. */
void player_check_riding_spawn(uint32_t player, uint32_t *p_spawn_flags, uint32_t *p_sprite_index, uint32_t *p_result_flags, uint32_t *p_sprite_attributes, uint32_t *p_member_counter, uint32_t *p_active_flag, uint32_t *p_source_data, uint32_t *p_source_data_2, uint32_t *p_object_slot, uint32_t *p_carry)
{
	if ((OBJECT(player)->move_flags & 0x20u) != 0u)
	{
		OBJECT(player)->status &= ~0xA0u;
		OBJECT(player)->y_speed = 0;
		rider_spawn_with_facing(player, p_spawn_flags, p_sprite_index, p_result_flags, p_sprite_attributes, p_member_counter, p_active_flag, p_source_data, p_source_data_2, p_object_slot);
	}
	*p_result_flags = (*p_result_flags & ~0xFFFFu) | 3u;
	probe_tile_number_8_15 = *p_result_flags;
	*p_carry = 0u;
}

/* Checks the player's riding state, fetches the scroll line to decide if the player can dismount, and
   either spawns the player with facing or initializes the second stage. */
void player_handle_riding_transition(uint32_t player, uint32_t *p_facing_flags, uint32_t *p_spawn_flags, uint32_t *p_state_flags, uint32_t *p_tile_index, uint32_t *p_tile_offset, uint32_t *p_scroll_offset, uint32_t *p_tile_position, uint32_t *p_source_data, uint32_t *p_tile_data_table, uint32_t *p_tile_pattern_table, uint32_t *p_carry)
{
	if ((uint8_t)*p_state_flags != 6u)
		*p_carry = 0u;
	else if ((OBJECT(player)->move_flags & 4u) != 0u || (OBJECT(player)->status & 0x4000u) != 0u || (OBJECT(player)->health & 0x10u) == 0u || OBJECT(player)->state == 4u)
	{
		*p_state_flags = (*p_state_flags & ~0xFFFFu) | 3u;
		probe_tile_number_8_15 = *p_state_flags;
		*p_carry = 0u;
	}
	else
	{
		*p_facing_flags = (*p_facing_flags & ~0xFFu) | (uint8_t)(OBJECT(player + 0x80u)->link >> 24u);
		*p_facing_flags = *p_facing_flags & ~0xFCu;
		if ((uint8_t)*p_facing_flags == 0u || ((uint8_t)*p_facing_flags == 1u && OBJECT(player)->y_speed < 0))
		{
			*p_scroll_offset = (*p_scroll_offset & ~0xFFFFu) | OBJECT(player + 0x80u)->scroll_offset;
			*p_scroll_offset = (*p_scroll_offset & ~0xFFFFu) | (uint16_t)(0u - *p_scroll_offset);
			fetch_x_offset_0_7 = *p_scroll_offset;
			fetch_scroll_line_offset_position(player, p_state_flags, p_tile_index, p_tile_offset, p_scroll_offset, p_tile_position, p_tile_data_table, p_tile_pattern_table, p_carry);
			if (*p_carry == 0u)
			{
				*p_state_flags = (*p_state_flags & ~0xFFFFu) | 3u;
				probe_tile_number_8_15 = *p_state_flags;
				*p_carry = 0u;
			}
			else
			{
				OBJECT(player + 0x80u)->link |= 0x80000000u;
				if ((OBJECT(player)->terrain_flags & 0x40u) != 0u)
				{
					player_check_riding_spawn(player, p_facing_flags, p_spawn_flags, p_state_flags, p_tile_index, p_scroll_offset, p_tile_position, p_source_data, p_tile_data_table, p_tile_pattern_table, p_carry);
					return;
				}
				OBJECT(player)->health = (OBJECT(player)->health & 0xFF00u) | 0x10u;
				player_try_init_stage_two(player, p_facing_flags, p_spawn_flags, p_state_flags, p_tile_index, p_scroll_offset, p_tile_position, p_source_data, p_tile_data_table, p_tile_pattern_table);
				*p_carry = 1u;
			}
		}
		else
		{
			*p_state_flags = (*p_state_flags & ~0xFFFFu) | 3u;
			probe_tile_number_8_15 = *p_state_flags;
			*p_carry = 0u;
		}
	}
}

/* Fetches the background scroll tile line for the player using a position offset from the player's
   stored coordinate, and sets the carry flag based on the resulting tile flags. */
void fetch_scroll_line_offset_position(uint32_t player, uint32_t *p_flags, uint32_t *p_tile_index, uint32_t *p_tile_offset, uint32_t *p_scroll_offset, uint32_t *p_tile_position, uint32_t *p_tile_data_table, uint32_t *p_tile_pattern_table, uint32_t *p_carry)
{
	uint8_t scroll_flags = 0;
	uint32_t tile_position = 0;

	tile_position = (uint16_t)(OBJECT(player + 0x80u)->tile_position + 0x30u);
	scroll_flags = 0u;
	probe_x_8_15 = 0u;
	fetch_scroll_line_scroll_layer(scroll_flags, player, p_flags, p_tile_index, p_tile_offset, p_scroll_offset, &tile_position, p_tile_data_table, p_tile_pattern_table, p_carry);
	if (*p_carry)
	{
		if ((uint8_t)*p_flags != 6u)
			*p_carry = 0u;
		else
			*p_carry = 1u;
	}
	*p_tile_position = (*p_tile_position & 0xFFFF0000u) | (tile_position & 0xFFFFu);
}

/* Processes the horse rider's action by finding the closest sprite and dispatching to the appropriate
   handler such as mount, dismount, charge, or spawn. */
void process_horse_rider_action(uint32_t *p_sprite_data, uint32_t *p_sprite_count, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_closest_distance, uint32_t *p_horse_rider, uint32_t *p_source_data, uint32_t *p_closest_sprite, uint32_t *p_source_data_2)
{
	uint32_t sprite_found = 0;
	uint16_t status_mask = 0, target_x = 0, tile_position = 0;
	uint16_t status_check = 0;

	status_check = OBJECT(*p_horse_rider)->status & 0x6802u;
	status_mask = status_check;
	if (status_check == 0u || (status_mask & 0x2000u) != 0u || OBJECT(*p_horse_rider)->y_speed < 0)
	{
		target_x = 0u;
		fetch_x_offset_16_31 = 0u;
		if ((OBJECT(*p_horse_rider)->move_flags & 8u) != 0u)
		{
			target_x = 0x1Cu;
			fetch_x_offset_16_31 = 0x1Cu;
		}
		tile_position = OBJECT(*p_horse_rider + 0x80u)->tile_position;
		if (OBJECT(*p_horse_rider)->entry_timer != 0u)
		{
			player_update_combat_state(*p_horse_rider, p_sprite_data, p_sprite_count, p_sprite_flags, p_sprite_attributes, p_source_data, p_closest_sprite, p_source_data_2);
			return;
		}
		find_object_box_at_point_reverse(target_x, tile_position, *p_horse_rider, p_sprite_flags, p_closest_distance, p_closest_sprite, &sprite_found);
		if (sprite_found)
		{
			*p_sprite_flags = LINKED(*p_sprite_flags, *p_sprite_flags & 0xFu);
			*p_sprite_flags = LINKED(*p_sprite_flags, (uint16_t)(*p_sprite_flags << 2));
			switch ((uint16_t)*p_sprite_flags)
			{
			case 60:
				probe_tile_number_8_15 = *p_sprite_flags;
				player_check_attack_transition(p_sprite_data, p_sprite_count, p_sprite_flags, p_sprite_attributes, p_closest_distance, p_horse_rider, p_source_data, p_closest_sprite, p_source_data_2);
				return;
			case 12:
				probe_tile_number_8_15 = *p_sprite_flags;
				horse_rider_try_mount(*p_closest_distance, *p_horse_rider, *p_closest_sprite);
				return;
			case 24:
				probe_tile_number_8_15 = *p_sprite_flags;
				*p_source_data_2 = horse_rider_charge_check(*p_horse_rider, *p_closest_sprite, *p_source_data_2);
				return;
			case 0:
			case 4:
			case 8:
			case 16:
			case 20:
			case 28:
				probe_tile_number_8_15 = *p_sprite_flags;
				skip_horse_rider_action();
				return;
			case 32:
				*p_closest_distance = (*p_closest_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
				probe_tile_number_8_15 = *p_sprite_flags;
				mount_object(*p_closest_distance, *p_horse_rider, *p_closest_sprite);
				return;
			case 36:
				probe_tile_number_8_15 = *p_sprite_flags;
				spawn_player_group_on_signal(*p_horse_rider, p_sprite_data, p_sprite_count, p_sprite_flags, p_sprite_attributes, p_source_data, p_closest_sprite, p_source_data_2);
				return;
			case 40:
				*p_closest_distance = (*p_closest_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
				probe_tile_number_8_15 = *p_sprite_flags;
				horse_rider_approach_target(*p_closest_distance, *p_horse_rider, *p_closest_sprite);
				return;
			case 44:
				*p_closest_distance = (*p_closest_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
				probe_tile_number_8_15 = *p_sprite_flags;
				horse_rider_dismount(*p_closest_distance, *p_horse_rider, *p_closest_sprite);
				return;
			case 48:
				probe_tile_number_8_15 = *p_sprite_flags;
				horse_rider_check_mount(*p_closest_distance, *p_horse_rider, *p_closest_sprite);
				return;
			case 52:
				probe_tile_number_8_15 = *p_sprite_flags;
				player_update_riding_state(*p_horse_rider, p_sprite_data, p_sprite_count, p_sprite_flags, p_sprite_attributes, p_source_data, p_closest_sprite, p_source_data_2);
				return;
			case 56:
				probe_tile_number_8_15 = *p_sprite_flags;
				horse_rider_face_left(*p_horse_rider);
				return;
			}
		}
	}
	OBJECT(*p_horse_rider)->move_flags &= 0xBFu;
}

/* In stage 5 with the 0x80 section flag set, calls horse_rider_approach_target using the ground distance
   as the approach value; otherwise does nothing. */
void horse_rider_try_mount(uint16_t sprite_flags, uint32_t horse_rider, uint32_t target)
{
	if (stage_number != 5u || (section_flags & 0x80u) == 0u)
	{
		skip_horse_rider_action();
		return;
	}
	sprite_flags = (sprite_flags & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
	horse_rider_approach_target(sprite_flags, horse_rider, target);
}

/* Starts the horse rider's charge when its state is below 4, status bit 15 is clear, combat bit 7 is set
   and it faces the player: it knocks the player into state 0xFF unless the player's kind is 0xC0 or
   0xC1, resets its own combat state, queues the charge sound and sets bit 6 of its terrain_flags;
   otherwise it clears bit 6 of move_flags. */
uint32_t horse_rider_charge_check(uint32_t horse_rider, uint32_t player, uint32_t sound_data)
{
	uint32_t zero = 0;
	uint8_t sound_byte = 0;

	if (OBJECT(horse_rider)->state >= 4u || (OBJECT(horse_rider)->status & 0x8000u) != 0u || (OBJECT(horse_rider)->combat & 0x80u) == 0u)
	{
		OBJECT(horse_rider)->move_flags &= 0xBFu;
		return sound_data;
	}
	zero = check_horse_rider_facing(horse_rider, player);
	if (zero == 0u || (OBJECT(horse_rider + 0x80u)->box_offset_y & 0x40u) == 0u)
	{
		OBJECT(horse_rider)->move_flags &= 0xBFu;
		return sound_data;
	}
	if (OBJECT(player)->kind != 0xC1u && OBJECT(player)->kind != 0xC0u)
	{
		OBJECT(player)->combat &= 0xEFu;
		OBJECT(player)->state = 0xFFu;
	}
	reset_object_combat(horse_rider);
	OBJECT(horse_rider)->animation = 0u;
	sound_byte = 0x1Eu;
	sound_data = queue_or_play_sound(sound_byte, sound_data);
	OBJECT(horse_rider)->terrain_flags |= 0x40u;
	skip_horse_rider_action();
	return sound_data;
}

/* An empty function that does nothing. */
void skip_horse_rider_action(void)
{
}

/* Returns nonzero when the horse rider faces the player: outside stage 5 it only tests that the rider's
   health facing bit is clear, in stage 5 that bit and the rider's x against the player's x decide. */
uint32_t check_horse_rider_facing(uint32_t horse_rider, uint32_t player)
{
	uint32_t zero = 0;
	uint16_t x = 0;

	if (stage_number != 5u)
	{
		zero = (OBJECT(horse_rider)->health & 0x10u) == 0u;
		return zero;
	}
	if ((OBJECT(horse_rider)->health & 0x10u) != 0u)
	{
		x = OBJECT(horse_rider)->x;
		if (OBJECT(player)->x <= x)
		{
			zero = 1u;
			probe_x_8_15 = x;
			return zero;
		}
		zero = 0u;
		probe_x_8_15 = x;
		return zero;
	}
	x = OBJECT(horse_rider)->x;
	if (OBJECT(player)->x <= x)
	{
		zero = 0u;
		probe_x_8_15 = x;
		return zero;
	}
	zero = 1u;
	probe_x_8_15 = x;
	return zero;
}

/* Reads the player's frame counter and either initializes the second wave or sets the horse animation
   sequence based on the frame index. */
void player_handle_riding_frame(uint32_t player, uint32_t *p_frame_index, uint32_t *p_animation_index, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_count, uint32_t *p_active_flag, uint32_t *p_source_data, uint32_t *p_source_data_2, uint32_t *p_object_slot)
{
	uint32_t table = 0;

	*p_frame_index = (*p_frame_index & ~0xFFFFu) | OBJECT(player + 0x80u)->frame_number;
	*p_frame_index = (*p_frame_index & ~0xFFFFu) | (uint16_t)(*p_frame_index - 0x3Bu);
	if ((uint8_t)*p_frame_index >= 4u)
		init_player_second_wave(player, p_frame_index, p_animation_index, p_sprite_flags, p_sprite_attributes, p_count, p_active_flag, p_source_data, p_source_data_2, p_object_slot);
	else
	{
		*p_animation_index = (*p_animation_index & ~0xFFFFu) | OBJECT(player)->y;
		*p_animation_index = *p_animation_index & ~0xF8u;
		*p_animation_index = (*p_animation_index & ~0xFFu) | (uint8_t)(*p_animation_index - 8u);
		*p_animation_index = (*p_animation_index & ~0xFFu) | (uint8_t)(0u - *p_animation_index);
		OBJECT(player)->health = (OBJECT(player)->health & 0xFFu) | ((*p_animation_index & 0xFFu) << 8u);
		table = steve_scripts_29_ADDRESS;
		probe_y_0_15 = (probe_y_0_15 & ~0xFFu) | (*p_animation_index & 0xFFu);
		set_horse_anim_sequence(*p_frame_index, player, table);
	}
}

/* Initializes the player's second wave by calling player_init_stage_two with the player and its spawn
   parameters. */
void init_player_second_wave(uint32_t player, uint32_t *p_sprite_index, uint32_t *p_animation_link, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_count, uint32_t *p_active_flag, uint32_t *p_source_data, uint32_t *p_source_data_2, uint32_t *p_object_slot)
{
	player_init_stage_two(player, p_sprite_index, p_animation_link, p_sprite_flags, p_sprite_attributes, p_count, p_active_flag, p_source_data, p_source_data_2, p_object_slot);
}

/* Reads the player's frame counter in reverse and either initializes the second wave or sets the horse
   animation sequence based on the frame index. */
void player_handle_riding_frame_reverse(uint32_t player, uint32_t *p_frame_index, uint32_t *p_animation_index, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_count, uint32_t *p_active_flag, uint32_t *p_source_data, uint32_t *p_source_data_2, uint32_t *p_object_slot)
{
	uint32_t table = 0;

	*p_frame_index = (*p_frame_index & ~0xFFFFu) | OBJECT(player + 0x80u)->frame_number;
	*p_frame_index = (*p_frame_index & ~0xFFFFu) | (uint16_t)(*p_frame_index - 0x3Eu);
	*p_frame_index = (*p_frame_index & ~0xFFFFu) | (uint16_t)(0u - *p_frame_index);
	if ((uint16_t)*p_frame_index >= 4u)
		init_player_second_wave(player, p_frame_index, p_animation_index, p_sprite_flags, p_sprite_attributes, p_count, p_active_flag, p_source_data, p_source_data_2, p_object_slot);
	else
	{
		*p_animation_index = (*p_animation_index & ~0xFFFFu) | OBJECT(player)->y;
		*p_animation_index = *p_animation_index & ~0xF8u;
		*p_animation_index = (*p_animation_index & ~0xFFu) | (uint8_t)(*p_animation_index + 1u);
		OBJECT(player)->health = (OBJECT(player)->health & 0xFFu) | ((*p_animation_index & 0xFFu) << 8u);
		table = steve_scripts_30_ADDRESS;
		probe_y_0_15 = (probe_y_0_15 & ~0xFFu) | (*p_animation_index & 0xFFu);
		set_horse_anim_sequence(*p_frame_index, player, table);
	}
}

/* Points the object's table at the entry of the given table chosen by direction and resets its hit box
   to width 6 and height 0x15 with no offsets. */
void set_horse_anim_sequence(uint16_t direction, uint32_t object, uint32_t table)
{
	direction = ((direction + 1u) & 3u) << 2;
	OBJECT(object)->table = table + direction;
	OBJECT(object)->box_width = 6u;
	OBJECT(object)->box_height = 0x15u;
	OBJECT(object)->box_offset_x = 0;
	OBJECT(object)->box_offset_y = 0;
	probe_x_8_15 = direction;
}

/* Returns 1 when bit 7 of the byte at offset 0xC0 is clear (the object faces right), otherwise 0. */
uint32_t check_horse_facing_right(uint32_t object)
{
	uint32_t carry = 0;

	carry = 0u;
	if ((OBJECT(object + 0x80u)->link & 0x80000000u) == 0u)
		carry = 1u;
	return carry;
}

/* Clears the object's animation position and speed fields at offsets 0x78 through 0x7E, and resets the
   animation sequence fields at offsets 0x64 through 0x6A. */
void clear_horse_anim_fields(uint32_t object)
{
	OBJECT(object)->x_acceleration = 0;
	OBJECT(object)->x_speed = 0;
	OBJECT(object)->y_acceleration = 0;
	OBJECT(object)->y_speed = 0;
	OBJECT(object)->box_width = 6u;
	OBJECT(object)->box_height = 0x15u;
	OBJECT(object)->box_offset_x = 0;
	OBJECT(object)->box_offset_y = 0;
}

/* Sets the object's hit box to width 6 and height 0x15 with zero offsets. */
void set_rider_default_hit_box(uint32_t object)
{
	OBJECT(object)->box_width = 6u;
	OBJECT(object)->box_height = 0x15u;
	OBJECT(object)->box_offset_x = 0;
	OBJECT(object)->box_offset_y = 0;
}

/* Handles the player horse rider's action state, spawning groups facing left or right, ticking the
   dismount timer, resetting facing and velocities, and transitioning to the next phase. */
void player_horse_rider_action(uint32_t player, uint32_t *p_direction, uint32_t *p_flags, uint32_t *p_sprite_attributes, uint32_t *p_sprite_flags, uint32_t *p_timer, uint32_t *p_sprite_count, uint32_t *p_active_flag, uint32_t *p_source_data, uint32_t *p_source_data_2, uint32_t *p_object_slot, uint32_t *p_carry)
{
	uint32_t count = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0, sprite_index = 0;
	uint8_t animation_phase = 0, dismount_phase = 0;
	uint16_t status_mask = 0, movement_flags = 0, facing_check = 0, movement_check = 0, transition_check = 0;

	if (OBJECT(player)->ride_state == 4u)
	{
		*p_direction = (*p_direction & ~0xFFu) | 0x80u;
		clamp_horse_anim_frame(*p_direction, player);
		OBJECT(player)->mode = 5u;
		OBJECT(player)->countdown_byte = 0u;
		*p_carry = apply_scroll_speed_offset(player);
		return;
	}
	*p_direction = (*p_direction & ~0xFFFFu) | OBJECT(player)->status;
	*p_flags = (*p_flags & ~0xFFFFu) | (uint16_t)*p_direction;
	probe_y_0_15 = *p_flags;
	status_mask = *p_direction & 0xE804u;
	*p_carry = 0u;
	*p_direction = (*p_direction & ~0xFFFFu) | status_mask;
	probe_x_8_15 = *p_direction;
	if (status_mask == 0u)
	{
		if ((*p_flags & 0x10u) != 0u)
		{
			if ((*p_flags & 0x200u) == 0u)
			{
				animation_phase = OBJECT(player)->mode;
				*p_carry = animation_phase < 5u;
				if (animation_phase != 5u)
				{
					horse_rider_tick_if_dismounted(player, p_direction, &ignored_6, &ignored, p_sprite_flags, p_timer, p_sprite_count, &ignored_2, &ignored_3, &ignored_4, p_object_slot, p_carry);
					OBJECT(player)->ride_state = OBJECT(player)->start_ride_state;
					*p_direction = (*p_direction & ~0xFFFFu) | 0x14Fu;
					probe_x_8_15 = *p_direction;
					spawn_rider_group_plain(player, p_direction, &ignored_6, &ignored, p_sprite_flags, p_sprite_count, &ignored_2, &ignored_3, &ignored_4, p_object_slot);
					*p_direction = (*p_direction & ~0xFFFFu) | 0x150u;
					probe_x_8_15 = *p_direction;
					rider_group_spawn_facing_left(player, p_direction, p_flags, p_sprite_attributes, p_sprite_flags, p_sprite_count, p_active_flag, p_source_data, p_source_data_2, p_object_slot);
					reset_player_rider_sprite(player);
					OBJECT(player)->x_acceleration = 0;
					OBJECT(player)->x_speed = 0;
					*p_carry = 0u;
					OBJECT(player)->y_acceleration = 0;
					OBJECT(player)->y_speed = 0;
				}
			}
		}
		else
		{
			if ((*p_flags & 0x20u) != 0u)
			{
				update_horse_rider_facing(player, p_direction, p_flags, p_sprite_attributes, p_sprite_flags, p_sprite_count, p_active_flag, p_source_data, p_source_data_2, p_object_slot, p_carry);
				return;
			}
			dismount_phase = OBJECT(player)->mode;
			*p_carry = dismount_phase < 5u;
			if (dismount_phase != 5u)
			{
				if ((*p_flags & 8u) != 0u)
				{
					*p_direction = (*p_direction & ~0xFFFFu) | (uint16_t)*p_flags;
					movement_flags = *p_direction & 0x402u;
					*p_direction = (*p_direction & ~0xFFFFu) | movement_flags;
					probe_x_8_15 = *p_direction;
					if (movement_flags != 0u)
					{
						OBJECT(player)->status &= ~0x180u;
						facing_check = *p_flags & 0x200u;
						*p_carry = 0u;
						*p_flags = (*p_flags & ~0xFFFFu) | facing_check;
						probe_y_0_15 = *p_flags;
						if (facing_check == 0u)
						{
							OBJECT(player + 0x80u)->animations = (OBJECT(player + 0x80u)->animations & 0xFFFFFFu) | 0x80000000u;
							spawn_player_group_with_wraparound(player, p_sprite_flags, p_sprite_count, p_object_slot);
							*p_direction = 0x11A0107u;
							probe_x_8_15 = 0x11A0107u;
							rider_group_spawn_with_direction(player, p_direction, p_flags, p_sprite_attributes, p_sprite_flags, p_sprite_count, p_active_flag, p_source_data, p_source_data_2, p_object_slot, p_carry);
							OBJECT(player)->angle = 0x80u;
							OBJECT(player)->direction = 4u;
							*p_carry = reset_object_facing(player);
							return;
						}
					}
					else if ((*p_flags & 0x200u) != 0u)
					{
						OBJECT(player)->x_acceleration = 0;
						OBJECT(player)->x_speed = 0;
						*p_carry = 0u;
						OBJECT(player)->y_acceleration = 0;
						OBJECT(player)->y_speed = 0;
					}
					else
					{
						spawn_player_group_wrap_direction(player, p_direction, p_sprite_flags, p_sprite_count, p_object_slot);
						*p_direction = (*p_direction & ~0xFFFFu) | 0xECu;
						probe_x_8_15 = *p_direction;
						rider_group_spawn_facing_left(player, p_direction, p_flags, p_sprite_attributes, p_sprite_flags, p_sprite_count, p_active_flag, p_source_data, p_source_data_2, p_object_slot);
						OBJECT(player)->angle = 0x80u;
						OBJECT(player)->direction = 4u;
						OBJECT(player + 0x80u)->animations = (OBJECT(player + 0x80u)->animations & 0xFFFFFFu) | 0x80000000u;
						OBJECT(player)->status &= ~0x180u;
						OBJECT(player)->status |= 1u;
						reset_object_facing(player);
						OBJECT(player)->x_acceleration = 0;
						OBJECT(player)->x_speed = 0;
						*p_carry = 0u;
						OBJECT(player)->y_acceleration = 0;
						OBJECT(player)->y_speed = 0;
					}
				}
				else
				{
					if (OBJECT(player)->angle_offset != 0u)
					{
						if ((*p_flags & 0x200u) != 0u)
						{
							*p_carry = reset_player_rider_sprite(player);
							return;
						}
						if ((*p_flags & 0x402u) != 0u)
						{
							count = 0x14u;
							probe_x_8_15 = 0x14u;
							spawn_rider_group_plain(player, &count, p_flags, &ignored, p_sprite_flags, p_sprite_count, &ignored_2, &ignored_3, &ignored_4, &ignored_5);
							OBJECT(player)->angle = 0x80u;
							OBJECT(player + 0x80u)->animations = (OBJECT(player + 0x80u)->animations & 0xFFFFFFu) | 0x80000000u;
							OBJECT(player)->direction = 4u;
							OBJECT(player)->box_width = 6u;
							OBJECT(player)->box_height = 0x15u;
							OBJECT(player)->box_offset_x = 0;
							OBJECT(player)->box_offset_y = 0;
							*p_direction = 0x2Eu;
							player_spawn_followup_group(player, p_direction, p_flags, p_sprite_attributes, p_sprite_flags, p_sprite_count, p_active_flag, p_source_data, p_source_data_2, p_object_slot, p_carry);
						}
						else
						{
							clear_object_velocities(player);
							sprite_index = 0x30u;
							player_spawn_first_group(player, &sprite_index, p_flags, &ignored, p_sprite_flags, p_sprite_count, &ignored_2, &ignored_3, &ignored_4, p_object_slot);
							rider_group_spawn_facing_right(player, p_direction, p_sprite_attributes, p_sprite_flags, p_sprite_count, p_active_flag, p_source_data, p_source_data_2, p_object_slot, p_carry);
							OBJECT(player)->status |= 1u;
							OBJECT(player)->y -= 8u;
							OBJECT(player + 0x80u)->tile_position += 8u;
							OBJECT(player)->box_width = 6u;
							OBJECT(player)->box_height = 0x10u;
							OBJECT(player)->box_offset_x = 0;
							OBJECT(player)->box_offset_y = 0;
							*p_direction = (*p_direction & ~0xFFu) | (uint8_t)OBJECT(player)->health;
							*p_direction = (*p_direction & ~0xFFu) | (uint8_t)(*p_direction + 8u);
							*p_direction = (*p_direction & ~0xFFu) | (uint8_t)(*p_direction << 3);
							OBJECT(player)->angle = *p_direction;
							OBJECT(player + 0x80u)->animations = (OBJECT(player + 0x80u)->animations & 0xFFFFFFu) | ((*p_direction & 0xFFu) << 24u);
							*p_direction = (*p_direction & ~0xFFu) | ((uint8_t)*p_direction >> 5);
							OBJECT(player)->direction = *p_direction;
						}
						OBJECT(player)->mode = 5u;
					}
					else if ((*p_flags & 0x200u) != 0u)
					{
						movement_check = *p_flags & 0x402u;
						*p_flags = (*p_flags & ~0xFFFFu) | movement_check;
						probe_y_0_15 = *p_flags;
						if (movement_check != 0u)
						{
							OBJECT(player)->angle = 0x80u;
							OBJECT(player)->direction = 4u;
						}
						else
						{
							*p_direction = (*p_direction & ~0xFFu) | (uint8_t)OBJECT(player)->health;
							*p_direction = (*p_direction & ~0xFFu) | (uint8_t)(*p_direction + 8u);
							*p_direction = (*p_direction & ~0xFFu) | (uint8_t)(*p_direction << 3);
							OBJECT(player)->angle = *p_direction;
							*p_direction = (*p_direction & ~0xFFu) | ((uint8_t)*p_direction >> 5);
							OBJECT(player)->direction = *p_direction;
						}
					}
					else if (OBJECT(player)->ride_state != 0u)
					{
						transition_check = *p_flags & 0x402u;
						*p_flags = (*p_flags & ~0xFFFFu) | transition_check;
						probe_y_0_15 = *p_flags;
						if (transition_check == 0u)
						{
							player_spawn_phase_transition(player, p_direction, p_flags, p_sprite_attributes, p_sprite_flags, p_timer, p_sprite_count, p_active_flag, p_source_data, p_source_data_2, p_object_slot, p_carry);
							return;
						}
						if ((OBJECT(player)->status & 0x1000u) == 0u)
						{
							count = 0x14u;
							probe_x_8_15 = 0x14u;
							spawn_rider_group_plain(player, &count, &ignored_6, &ignored, p_sprite_flags, p_sprite_count, &ignored_2, &ignored_3, &ignored_4, p_object_slot);
							*p_direction = 0x76004Fu;
							probe_x_8_15 = 0x76004Fu;
							rider_group_spawn_with_direction(player, p_direction, p_flags, p_sprite_attributes, p_sprite_flags, p_sprite_count, p_active_flag, p_source_data, p_source_data_2, p_object_slot, p_carry);
							OBJECT(player)->box_width = 6u;
							OBJECT(player)->box_height = 0x15u;
							OBJECT(player)->box_offset_x = 0;
							OBJECT(player)->box_offset_y = 0;
							reset_player_rider_sprite(player);
							horse_rider_tick_if_dismounted(player, p_direction, p_flags, p_sprite_attributes, p_sprite_flags, p_timer, p_sprite_count, p_active_flag, p_source_data, p_source_data_2, p_object_slot, p_carry);
							return;
						}
						OBJECT(player)->angle = 0x80u;
						OBJECT(player)->direction = 4u;
					}
					else
					{
						if ((*p_flags & 0x402u) == 0u)
						{
							player_spawn_phase_transition(player, p_direction, p_flags, p_sprite_attributes, p_sprite_flags, p_timer, p_sprite_count, p_active_flag, p_source_data, p_source_data_2, p_object_slot, p_carry);
							return;
						}
						count = 0x14u;
						probe_x_8_15 = 0x14u;
						spawn_rider_group_plain(player, &count, p_flags, &ignored, p_sprite_flags, p_sprite_count, &ignored_2, &ignored_3, &ignored_4, &ignored_5);
						load_player_sprites_set_state(player, p_direction, p_flags, p_sprite_attributes, p_sprite_flags, p_timer, p_sprite_count, p_active_flag, p_source_data, p_source_data_2, p_object_slot);
						set_rider_default_hit_box(player);
					}
					OBJECT(player)->status &= ~0x180u;
					*p_carry = 0u;
					OBJECT(player)->countdown_byte = 0u;
				}
			}
		}
	}
}

/* Spawns the player's second-phase members, sets the player's sprite and animation state, adjusts its
   position, and ticks the horse rider. */
void player_spawn_phase_transition(uint32_t player, uint32_t *p_sprite_index, uint32_t *p_animation_link, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_sprite_count, uint32_t *p_count, uint32_t *p_active_flag, uint32_t *p_source_data, uint32_t *p_source_data_2, uint32_t *p_object_slot, uint32_t *p_carry)
{
	OBJECT(player)->ride_state = OBJECT(player)->start_ride_state;
	spawn_player_group_with_direction(player, p_sprite_attributes, p_count, p_object_slot);
	OBJECT(player)->box_width = 6u;
	OBJECT(player)->box_height = 0xBu;
	OBJECT(player)->box_offset_x = 0;
	OBJECT(player)->box_offset_y = 0;
	if ((OBJECT(player)->move_flags & 1u) == 0u)
	{
		OBJECT(player)->status |= 1u;
		OBJECT(player)->x_acceleration = 0;
		OBJECT(player)->x_speed = 0;
		OBJECT(player)->y_acceleration = 0;
		OBJECT(player)->y_speed = 0;
		OBJECT(player)->y -= 0x10u;
		OBJECT(player + 0x80u)->tile_position += 0x10u;
	}
	if ((stage_number != 5u || (camera_stopped & 1u) != 0u) && (OBJECT(player)->terrain_flags & 0x800u) == 0u)
	{
		*p_sprite_index = 0x1850182u;
		probe_x_8_15 = 0x1850182u;
		rider_group_spawn_with_direction(player, p_sprite_index, p_animation_link, p_sprite_flags, p_sprite_attributes, p_count, p_active_flag, p_source_data, p_source_data_2, p_object_slot, p_carry);
		*p_sprite_index = (*p_sprite_index & ~0xFFu) | (uint8_t)OBJECT(player)->health;
		*p_sprite_index = *p_sprite_index & ~0xEFu;
		*p_sprite_index = (*p_sprite_index & ~0xFFu) | (uint8_t)(*p_sprite_index + 8u);
		*p_sprite_index = (*p_sprite_index & ~0xFFu) | (uint8_t)(*p_sprite_index << 3);
	}
	else
	{
		*p_sprite_index = 0x7D007Au;
		probe_x_8_15 = 0x7D007Au;
		rider_group_spawn_with_direction(player, p_sprite_index, p_animation_link, p_sprite_flags, p_sprite_attributes, p_count, p_active_flag, p_source_data, p_source_data_2, p_object_slot, p_carry);
		*p_sprite_index = (*p_sprite_index & ~0xFFu) | 0x80u;
	}
	OBJECT(player)->angle = *p_sprite_index;
	OBJECT(player + 0x80u)->animations = (OBJECT(player + 0x80u)->animations & 0xFFFFFFu) | ((*p_sprite_index & 0xFFu) << 24u);
	*p_sprite_index = (*p_sprite_index & ~0xFFu) | ((uint8_t)*p_sprite_index >> 5);
	OBJECT(player)->direction = *p_sprite_index;
	horse_rider_tick_if_dismounted(player, p_sprite_index, p_animation_link, p_sprite_flags, p_sprite_attributes, p_sprite_count, p_count, p_active_flag, p_source_data, p_source_data_2, p_object_slot, p_carry);
	OBJECT(player)->mode = 5u;
	OBJECT(player)->status &= ~0x180u;
	*p_carry = 0u;
	OBJECT(player)->countdown_byte = 0u;
}

/* Resets the object's animation frame, facing direction, and clears certain state flags, returning zero. */
uint32_t reset_player_rider_sprite(uint32_t object)
{
	OBJECT(object)->angle = 0x80u;
	OBJECT(object + 0x80u)->animations = (OBJECT(object + 0x80u)->animations & 0xFFFFFFu) | 0x80000000u;
	OBJECT(object)->direction = 4u;
	OBJECT(object)->mode = 5u;
	OBJECT(object)->status &= ~0x180u;
	OBJECT(object)->countdown_byte = 0u;
	return 0u;
}

/* Sets the object's mode to 5 and clears its countdown byte, returning zero. */
uint32_t reset_object_facing(uint32_t object)
{
	OBJECT(object)->mode = 5u;
	OBJECT(object)->countdown_byte = 0u;
	return 0u;
}

/* Keeps the horse rider's riding frame going; when the rider is flagged facing right it clears status
   bits, sets the mount animation and resets and spawns a group, otherwise it launches the rider upward
   with a negative y_speed and sets mode 5 with direction 4. */
void update_horse_rider_facing(uint32_t player, uint32_t *p_frame_index, uint32_t *p_animation_index, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_active_flag, uint32_t *p_count, uint32_t *p_source_data, uint32_t *p_source_data_2, uint32_t *p_object_slot, uint32_t *p_carry)
{
	if (OBJECT(player)->direction != 4u)
		player_handle_riding_frame_reverse(player, p_frame_index, p_animation_index, p_sprite_flags, p_sprite_attributes, p_active_flag, p_count, p_source_data, p_source_data_2, p_object_slot);
	*p_carry = check_horse_facing_right(player);
	if (*p_carry)
	{
		OBJECT(player)->status &= ~0xA0u;
		horse_rider_set_mount_anim(player);
		player_reset_and_spawn_group(player, p_frame_index, p_animation_index, p_sprite_attributes, p_active_flag, p_count, p_source_data, p_source_data_2, p_object_slot, p_carry);
		return;
	}
	OBJECT(player)->y_speed = -0x180;
	OBJECT(player)->status |= 0x80u;
	OBJECT(player)->angle = 0x80u;
	OBJECT(player + 0x80u)->animations = (OBJECT(player + 0x80u)->animations & 0xFFFFFFu) | 0x80000000u;
	OBJECT(player)->direction = 4u;
	*p_carry = 0u;
	OBJECT(player)->mode = 5u;
}

/* Updates the player rider's combat state each frame, handling spawning of groups, projectiles,
   dismounts, and scrolling based on the player's action flags and position. */
void player_rider_combat_update(uint32_t player, uint32_t *p_state_word, uint32_t *p_action_word, uint32_t *p_direction, uint32_t *p_sprite_flags, uint32_t *p_sprite_count, uint32_t *p_sprite_attributes, uint32_t *p_sprite_data, uint32_t *p_count, uint32_t *p_source_data, uint32_t *p_source_data_2, uint32_t *p_carry)
{
	uint8_t expected_direction = 0;
	uint16_t masked_motion_flags = 0, facing_bit = 0, facing_or_phase_bits = 0;

	if (OBJECT(player)->ride_state == 4u)
	{
		*p_state_word = (*p_state_word & ~0xFFu) | 0x40u;
		clamp_horse_anim_frame(*p_state_word, player);
		OBJECT(player)->mode = 3u;
		OBJECT(player)->countdown_byte = 0u;
		*p_carry = apply_scroll_speed_offset(player);
		return;
	}
	*p_state_word = (*p_state_word & ~0xFFFFu) | OBJECT(player)->status;
	*p_action_word = (*p_action_word & ~0xFFFFu) | (uint16_t)*p_state_word;
	probe_y_0_15 = *p_action_word;
	masked_motion_flags = *p_state_word & 0xE804u;
	*p_carry = 0u;
	*p_state_word = (*p_state_word & ~0xFFFFu) | masked_motion_flags;
	probe_x_8_15 = *p_state_word;
	if (masked_motion_flags != 0u)
	{
		return;
	}
	if ((*p_action_word & 0x20u) != 0u)
	{
		OBJECT(player)->move_flags &= 0x7Fu;
		*p_carry = 0u;
		OBJECT(player)->y_speed = 0;
		if ((OBJECT(player)->terrain_flags & 0x40u) == 0u || (OBJECT(player)->health & 0x10u) == 0u)
		{
			return;
		}
		OBJECT(player)->status &= ~0x20u;
		*p_action_word = (*p_action_word & ~0xFFu) | (probe_y_0_15 & 0xFFu);
		player_load_sprites_or_spawn(player, p_state_word, p_action_word, p_direction, p_sprite_flags, p_sprite_count, p_sprite_attributes, p_sprite_data, p_count, p_source_data, p_source_data_2);
		spawn_player_group_6e_phase(player, p_state_word, p_action_word, p_direction, p_sprite_flags, p_sprite_count, p_sprite_attributes, p_sprite_data, p_count, p_source_data, p_source_data_2);
		OBJECT(player)->box_width = 6u;
		OBJECT(player)->box_height = 0x15u;
		OBJECT(player)->box_offset_x = 0;
		OBJECT(player)->box_offset_y = 0;
		OBJECT(player)->countdown_byte = 4u;
		OBJECT(player)->status |= 0x80u;
		*p_state_word = (*p_state_word & ~0xFFFFu) | 0x180u;
		probe_x_8_15 = *p_state_word;
		player_projectile_and_vertical_step(*p_state_word, player, p_action_word, p_direction, p_sprite_flags, p_sprite_data, p_source_data_2, p_carry);
		OBJECT(player)->health &= 0xFF00u;
		advance_sprite_scroll(player);
		OBJECT(player)->status &= ~0x101u;
		*p_carry = set_object_direction_two(player);
		return;
	}
	if ((*p_action_word & 8u) != 0u)
	{
		*p_state_word = (*p_state_word & ~0xFFFFu) | (uint16_t)*p_action_word;
		if ((*p_state_word & 0x402u) == 0u)
		{
			if (OBJECT(player)->mode != 3u && (*p_action_word & 0x200u) == 0u)
			{
				OBJECT(player + 0x80u)->animations = (OBJECT(player + 0x80u)->animations & 0xFFFFFFu) | 0x40000000u;
				spawn_player_group_from_direction(player, p_sprite_flags, p_sprite_attributes, p_source_data_2);
				*p_state_word = 0x1120101u;
				probe_x_8_15 = 0x1120101u;
				rider_group_spawn_with_direction(player, p_state_word, p_action_word, p_direction, p_sprite_flags, p_sprite_attributes, p_sprite_data, p_count, p_source_data, p_source_data_2, p_carry);
				OBJECT(player)->mode = 3u;
				OBJECT(player)->status &= ~0x101u;
				OBJECT(player)->countdown_byte = 4u;
			}
			OBJECT(player)->angle = 0x40u;
			OBJECT(player)->direction = 2u;
			OBJECT(player)->status &= ~0x100u;
			OBJECT(player)->status |= 0x80u;
			*p_state_word = (*p_state_word & ~0xFFFFu) | 0x180u;
			probe_x_8_15 = *p_state_word;
			player_projectile_and_vertical_step(*p_state_word, player, p_action_word, p_direction, p_sprite_flags, p_sprite_data, p_source_data_2, p_carry);
			return;
		}
		OBJECT(player)->status &= ~0x100u;
		if (OBJECT(player)->mode != 3u)
		{
			facing_bit = *p_action_word & 0x200u;
			*p_action_word = (*p_action_word & ~0xFFFFu) | facing_bit;
			probe_y_0_15 = *p_action_word;
			if (facing_bit == 0u)
			{
				OBJECT(player + 0x80u)->animations = (OBJECT(player + 0x80u)->animations & 0xFFFFFFu) | 0x40000000u;
				spawn_player_group_with_wraparound(player, p_sprite_flags, p_sprite_attributes, p_source_data_2);
				*p_state_word = 0x1120101u;
				probe_x_8_15 = 0x1120101u;
				rider_group_spawn_with_direction(player, p_state_word, p_action_word, p_direction, p_sprite_flags, p_sprite_attributes, p_sprite_data, p_count, p_source_data, p_source_data_2, p_carry);
				OBJECT(player)->mode = 3u;
			}
		}
		OBJECT(player)->angle = 0x40u;
		OBJECT(player)->direction = 2u;
		OBJECT(player)->countdown_byte = 0u;
		*p_carry = horse_rider_raise_x_speed(player);
		return;
	}
	*p_state_word = (*p_state_word & ~0xFFFFu) | (uint16_t)*p_action_word;
	facing_or_phase_bits = *p_state_word & 0x402u;
	*p_carry = 0u;
	*p_state_word = (*p_state_word & ~0xFFFFu) | facing_or_phase_bits;
	probe_x_8_15 = *p_state_word;
	if (facing_or_phase_bits != 0u)
	{
		if (OBJECT(player)->mode == 3u)
		{
			horse_rider_raise_x_speed(player);
			OBJECT(player)->health &= 0xFF00u;
			advance_sprite_scroll(player);
			OBJECT(player)->status &= ~0x101u;
			*p_carry = set_object_direction_two(player);
			return;
		}
		if ((*p_action_word & 0x200u) != 0u)
		{
			horse_rider_raise_x_speed(player);
			OBJECT(player)->status &= ~0x100u;
			OBJECT(player)->angle = 0x40u;
			*p_carry = 0u;
			OBJECT(player)->direction = 2u;
			return;
		}
		*p_state_word = 0x14u;
		probe_x_8_15 = 0x14u;
		spawn_rider_group_plain(player, p_state_word, p_action_word, p_direction, p_sprite_flags, p_sprite_attributes, p_sprite_data, p_count, p_source_data, p_source_data_2);
		spawn_player_group_6e_direction(player, p_state_word, p_action_word, p_direction, p_sprite_flags, p_sprite_count, p_sprite_attributes, p_sprite_data, p_count, p_source_data, p_source_data_2);
		OBJECT(player)->box_width = 6u;
		OBJECT(player)->box_height = 0x15u;
		OBJECT(player)->box_offset_x = 0;
		OBJECT(player)->box_offset_y = 0;
		horse_rider_raise_x_speed(player);
		OBJECT(player)->health &= 0xFF00u;
		advance_sprite_scroll(player);
		OBJECT(player)->status &= ~0x101u;
		*p_carry = set_object_direction_two(player);
		return;
	}
	if ((*p_action_word & 0x10u) != 0u)
	{
		if ((*p_action_word & 0x200u) != 0u)
		{
			return;
		}
		draw_scroll_or_find_sprite(player, p_direction, p_sprite_flags, p_sprite_count, p_sprite_attributes, p_sprite_data, p_source_data, p_source_data_2, p_carry);
		if (*p_carry == 0u)
		{
			OBJECT(player)->status &= ~0x10u;
			player_reset_and_spawn_group(player, p_state_word, p_action_word, p_sprite_flags, p_sprite_attributes, p_sprite_data, p_count, p_source_data, p_source_data_2, p_carry);
			return;
		}
		if ((OBJECT(player)->move_flags & 0x80u) != 0u)
		{
			horse_rider_restore_ride_state_and_update(player, p_state_word, p_action_word, p_direction, p_sprite_flags, p_sprite_count, p_sprite_attributes, p_sprite_data, p_count, p_source_data, p_source_data_2, p_carry);
			return;
		}
		reset_object_combat_state(player);
		player_spawn_frame_range_groups(player, p_state_word, p_action_word, p_direction, p_sprite_flags, p_sprite_attributes, p_sprite_data, p_count, p_source_data, p_source_data_2);
		OBJECT(player)->x_speed = 0x100;
		OBJECT(player)->box_width = 6u;
		OBJECT(player)->box_height = 0x15u;
		OBJECT(player)->box_offset_x = 0;
		OBJECT(player)->box_offset_y = 0;
		OBJECT(player)->status |= 0x80u;
		OBJECT(player)->health &= 0xFF00u;
		advance_sprite_scroll(player);
		OBJECT(player)->status &= ~0x101u;
		*p_carry = set_object_direction_two(player);
		return;
	}
	if ((*p_action_word & 0x40u) != 0u)
	{
		*p_state_word = 0x40u;
		probe_x_8_15 = 0x40u;
		player_enter_state_two(*p_state_word, player, p_action_word, p_direction, p_sprite_flags, p_sprite_attributes, p_sprite_data, p_count, p_source_data, p_source_data_2, p_carry);
		return;
	}
	if (OBJECT(player)->mode == 3u)
	{
		OBJECT(player)->status |= 0x80u;
		*p_state_word = (*p_state_word & ~0xFFFFu) | 0x180u;
		probe_x_8_15 = *p_state_word;
		player_projectile_and_vertical_step(*p_state_word, player, p_action_word, p_direction, p_sprite_flags, p_sprite_data, p_source_data_2, p_carry);
		OBJECT(player)->health &= 0xFF00u;
		advance_sprite_scroll(player);
		OBJECT(player)->status &= ~0x101u;
		*p_carry = set_object_direction_two(player);
		return;
	}
	if ((*p_action_word & 0x200u) != 0u)
	{
		second_probe_x_0_15 = 0u;
		expected_direction = 0u;
		*p_direction = check_facing_and_stop_x_speed(expected_direction, *p_direction, player);
		OBJECT(player)->status &= ~0x100u;
		OBJECT(player)->angle = 0x40u;
		*p_carry = 0u;
		OBJECT(player)->direction = 2u;
		return;
	}
	*p_action_word = (*p_action_word & ~0xFFu) | (probe_y_0_15 & 0xFFu);
	player_load_sprites_or_spawn(player, p_state_word, p_action_word, p_direction, p_sprite_flags, p_sprite_count, p_sprite_attributes, p_sprite_data, p_count, p_source_data, p_source_data_2);
	spawn_player_group_6e_phase(player, p_state_word, p_action_word, p_direction, p_sprite_flags, p_sprite_count, p_sprite_attributes, p_sprite_data, p_count, p_source_data, p_source_data_2);
	OBJECT(player)->box_width = 6u;
	OBJECT(player)->box_height = 0x15u;
	OBJECT(player)->box_offset_x = 0;
	OBJECT(player)->box_offset_y = 0;
	OBJECT(player)->countdown_byte = 4u;
	OBJECT(player)->status |= 0x80u;
	*p_state_word = (*p_state_word & ~0xFFFFu) | 0x180u;
	probe_x_8_15 = *p_state_word;
	player_projectile_and_vertical_step(*p_state_word, player, p_action_word, p_direction, p_sprite_flags, p_sprite_data, p_source_data_2, p_carry);
	OBJECT(player)->health &= 0xFF00u;
	advance_sprite_scroll(player);
	OBJECT(player)->status &= ~0x101u;
	*p_carry = set_object_direction_two(player);
}

/* Sets the object's facing direction and animation frame to a second variant, returning zero. */
uint32_t set_object_direction_two(uint32_t object)
{
	OBJECT(object + 0x80u)->animations = (OBJECT(object + 0x80u)->animations & 0xFFFFFFu) | 0x40000000u;
	OBJECT(object)->mode = 3u;
	OBJECT(object)->angle = 0x40u;
	OBJECT(object)->direction = 2u;
	return 0u;
}

/* Takes the horse rider's x_speed and stores it back through raise_object_x_speed_capped, which adds
   0x60 and caps it at 0x200. */
uint32_t horse_rider_raise_x_speed(uint32_t horse_rider)
{
	uint16_t x_speed = 0;

	x_speed = (uint16_t)OBJECT(horse_rider)->x_speed;
	probe_x_8_15 = x_speed;
	return raise_object_x_speed_capped(x_speed, horse_rider);
}

/* Unless the object's counter is 0x1F, adds 0x60 to the given speed, caps it at 0x200 and stores it as
   the object's x_speed. */
uint32_t raise_object_x_speed_capped(uint16_t x_position, uint32_t object)
{
	uint32_t carry = 0;
	uint8_t counter = 0;

	counter = OBJECT(object)->counter;
	carry = counter < 0x1Fu;
	if (counter == 0x1Fu)
		return carry;
	x_position = (uint16_t)(((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u)) + 0x60u);
	probe_x_8_15 = x_position;
	if ((int16_t)x_position > 0x200)
	{
		x_position = 0x200u;
		probe_x_8_15 = 0x200u;
	}
	carry = 0u;
	OBJECT(object)->x_speed = x_position;
	return carry;
}

/* Transitions the player to state 2, spawning its follow-up group and resetting its scroll and position
   if not already in that state. */
void player_enter_state_two(uint8_t action_id, uint32_t player, uint32_t *p_sprite_index, uint32_t *p_followup_flags, uint32_t *p_sprite_attributes, uint32_t *p_count_3, uint32_t *p_active_flag, uint32_t *p_source_data, uint32_t *p_object_slot, uint32_t *p_source_data_2, uint32_t *p_carry)
{
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, sprite_index = 0;
	uint32_t stack = 0, saved_probe_x_8 = 0;

	saved_probe_x_8 = probe_x_8_15;
	if ((OBJECT(player)->status & 0x200u) != 0u)
	{
		OBJECT(player)->x_acceleration = 0;
		OBJECT(player)->x_speed = 0;
		*p_carry = 0u;
		OBJECT(player)->y_acceleration = 0;
		OBJECT(player)->y_speed = 0;
		probe_x_8_15 = saved_probe_x_8;
		return;
	}
	if (OBJECT(player)->mode != 3u)
	{
		stack = action_id;
		sprite_index = 9u;
		player_spawn_first_group(player, &sprite_index, p_sprite_index, &ignored, p_sprite_attributes, p_count_3, &ignored_2, &ignored_3, &ignored_4, &ignored_5);
		sprite_index = 0xAu;
		player_spawn_followup_group(player, &sprite_index, p_sprite_index, p_followup_flags, p_sprite_attributes, p_count_3, p_active_flag, p_source_data, &ignored_4, p_source_data_2, p_carry);
		OBJECT(player)->box_width = 6u;
		OBJECT(player)->box_height = 0x15u;
		OBJECT(player)->box_offset_x = 0;
		OBJECT(player)->box_offset_y = 0;
		*p_object_slot = OBJECT(player + 0x80u)->target;
		OBJECT(player)->x_speed = 0u - OBJECT(*p_object_slot)->x_speed + 0x80u;
		advance_sprite_scroll(player);
		action_id = stack;
	}
	OBJECT(player)->status |= 0x80u;
	OBJECT(player)->status &= ~0x101u;
	OBJECT(player)->angle = action_id;
	OBJECT(player + 0x80u)->animations = (OBJECT(player + 0x80u)->animations & 0xFFFFFFu) | ((action_id & 0xFFu) << 24u);
	OBJECT(player)->direction = 2u;
	OBJECT(player)->mode = 3u;
	*p_carry = 0u;
	OBJECT(player)->health &= 0xFF00u;
	probe_x_8_15 = saved_probe_x_8;
}

/* Runs the player's state machine each frame, spawning groups, flipping direction, handling dismount,
   and firing projectiles based on the player's current state and action flags. */
void player_update_state_machine(uint32_t player, uint32_t *p_direction, uint32_t *p_action_flags, uint32_t *p_sprite_index, uint32_t *p_sprite_flags, uint32_t *p_sprite_count, uint32_t *p_sprite_attributes, uint32_t *p_sprite_data, uint32_t *p_object_slot, uint32_t *p_source_data, uint32_t *p_source_data_2, uint32_t *p_carry)
{
	uint8_t expected_direction = 0;
	uint16_t status_bits = 0, action_flag = 0, direction_check = 0;

	if (OBJECT(player)->ride_state == 4u)
	{
		*p_direction = (*p_direction & ~0xFFu) | 0xC0u;
		clamp_horse_anim_frame(*p_direction, player);
		OBJECT(player)->mode = 7u;
		OBJECT(player)->countdown_byte = 0u;
		*p_carry = apply_scroll_speed_offset(player);
		return;
	}
	*p_direction = (*p_direction & ~0xFFFFu) | OBJECT(player)->status;
	*p_action_flags = (*p_action_flags & ~0xFFFFu) | (uint16_t)*p_direction;
	probe_y_0_15 = *p_action_flags;
	status_bits = *p_direction & 0xE804u;
	*p_carry = 0u;
	*p_direction = (*p_direction & ~0xFFFFu) | status_bits;
	probe_x_8_15 = *p_direction;
	if (status_bits != 0u)
	{
		return;
	}
	if ((*p_action_flags & 0x20u) != 0u)
	{
		OBJECT(player)->move_flags &= 0x7Fu;
		*p_carry = 0u;
		OBJECT(player)->y_speed = 0;
		if ((OBJECT(player)->terrain_flags & 0x40u) == 0u || (OBJECT(player)->health & 0x10u) != 0u)
		{
			return;
		}
		OBJECT(player)->status &= ~0x20u;
		*p_action_flags = (*p_action_flags & ~0xFFu) | (probe_y_0_15 & 0xFFu);
		player_load_sprites_or_spawn(player, p_direction, p_action_flags, p_sprite_index, p_sprite_flags, p_sprite_count, p_sprite_attributes, p_sprite_data, p_object_slot, p_source_data, p_source_data_2);
		spawn_player_group_6e_phase(player, p_direction, p_action_flags, p_sprite_index, p_sprite_flags, p_sprite_count, p_sprite_attributes, p_sprite_data, p_object_slot, p_source_data, p_source_data_2);
		OBJECT(player)->box_width = 6u;
		OBJECT(player)->box_height = 0x15u;
		OBJECT(player)->box_offset_x = 0;
		OBJECT(player)->box_offset_y = 0;
		OBJECT(player)->countdown_byte = 4u;
		OBJECT(player)->status |= 0x80u;
		*p_direction = (*p_direction & ~0xFFFFu) | 0xFE80u;
		probe_x_8_15 = *p_direction;
		player_projectile_and_vertical_step(*p_direction, player, p_action_flags, p_sprite_index, p_sprite_flags, p_sprite_data, p_source_data_2, p_carry);
		OBJECT(player)->health = (OBJECT(player)->health & 0xFF00u) | 0x10u;
		advance_sprite_scroll(player);
		OBJECT(player)->status &= ~0x101u;
		*p_carry = set_object_direction_three(player);
		return;
	}
	if ((*p_action_flags & 8u) != 0u)
	{
		*p_direction = (*p_direction & ~0xFFFFu) | (uint16_t)*p_action_flags;
		if ((*p_direction & 0x402u) == 0u)
		{
			if (OBJECT(player)->mode != 7u && (*p_action_flags & 0x200u) == 0u)
			{
				OBJECT(player + 0x80u)->animations = (OBJECT(player + 0x80u)->animations & 0xFFFFFFu) | 0xC0000000u;
				spawn_player_group_from_direction(player, p_sprite_flags, p_sprite_attributes, p_source_data_2);
				*p_direction = 0xF300E6u;
				probe_x_8_15 = 0xF300E6u;
				rider_group_spawn_with_direction(player, p_direction, p_action_flags, p_sprite_index, p_sprite_flags, p_sprite_attributes, p_sprite_data, p_object_slot, p_source_data, p_source_data_2, p_carry);
				OBJECT(player)->mode = 7u;
				OBJECT(player)->status &= ~0x101u;
				OBJECT(player)->countdown_byte = 4u;
			}
			OBJECT(player)->angle = 0xC0u;
			OBJECT(player)->direction = 6u;
			OBJECT(player)->status &= ~0x100u;
			OBJECT(player)->status |= 0x80u;
			*p_direction = (*p_direction & ~0xFFFFu) | 0xFE80u;
			probe_x_8_15 = *p_direction;
			player_projectile_and_vertical_step(*p_direction, player, p_action_flags, p_sprite_index, p_sprite_flags, p_sprite_data, p_source_data_2, p_carry);
			return;
		}
		OBJECT(player)->status &= ~0x100u;
		if (OBJECT(player)->mode != 7u)
		{
			action_flag = *p_action_flags & 0x200u;
			*p_action_flags = (*p_action_flags & ~0xFFFFu) | action_flag;
			probe_y_0_15 = *p_action_flags;
			if (action_flag == 0u)
			{
				OBJECT(player + 0x80u)->animations = (OBJECT(player + 0x80u)->animations & 0xFFFFFFu) | 0xC0000000u;
				spawn_player_group_with_wraparound(player, p_sprite_flags, p_sprite_attributes, p_source_data_2);
				*p_direction = 0xF300E6u;
				probe_x_8_15 = 0xF300E6u;
				rider_group_spawn_with_direction(player, p_direction, p_action_flags, p_sprite_index, p_sprite_flags, p_sprite_attributes, p_sprite_data, p_object_slot, p_source_data, p_source_data_2, p_carry);
				OBJECT(player)->mode = 7u;
			}
		}
		OBJECT(player)->angle = 0xC0u;
		OBJECT(player)->direction = 6u;
		OBJECT(player)->countdown_byte = 0u;
		*p_carry = flip_object_x_velocity(player);
		return;
	}
	*p_direction = (*p_direction & ~0xFFFFu) | (uint16_t)*p_action_flags;
	direction_check = *p_direction & 0x402u;
	*p_carry = 0u;
	*p_direction = (*p_direction & ~0xFFFFu) | direction_check;
	probe_x_8_15 = *p_direction;
	if (direction_check != 0u)
	{
		if (OBJECT(player)->mode == 7u)
		{
			flip_object_x_velocity(player);
			OBJECT(player)->health = (OBJECT(player)->health & 0xFF00u) | 0x10u;
			advance_sprite_scroll(player);
			OBJECT(player)->status &= ~0x101u;
			*p_carry = set_object_direction_three(player);
			return;
		}
		if ((*p_action_flags & 0x200u) != 0u)
		{
			flip_object_x_velocity(player);
			OBJECT(player)->status &= ~0x100u;
			OBJECT(player)->angle = 0xC0u;
			*p_carry = 0u;
			OBJECT(player)->direction = 6u;
			return;
		}
		*p_direction = 0x14u;
		probe_x_8_15 = 0x14u;
		spawn_rider_group_plain(player, p_direction, p_action_flags, p_sprite_index, p_sprite_flags, p_sprite_attributes, p_sprite_data, p_object_slot, p_source_data, p_source_data_2);
		spawn_player_group_6e_direction(player, p_direction, p_action_flags, p_sprite_index, p_sprite_flags, p_sprite_count, p_sprite_attributes, p_sprite_data, p_object_slot, p_source_data, p_source_data_2);
		OBJECT(player)->box_width = 6u;
		OBJECT(player)->box_height = 0x15u;
		OBJECT(player)->box_offset_x = 0;
		OBJECT(player)->box_offset_y = 0;
		flip_object_x_velocity(player);
		OBJECT(player)->health = (OBJECT(player)->health & 0xFF00u) | 0x10u;
		advance_sprite_scroll(player);
		OBJECT(player)->status &= ~0x101u;
		*p_carry = set_object_direction_three(player);
		return;
	}
	if ((*p_action_flags & 0x10u) != 0u)
	{
		if ((*p_action_flags & 0x200u) != 0u)
		{
			return;
		}
		draw_scroll_or_find_sprite(player, p_sprite_index, p_sprite_flags, p_sprite_count, p_sprite_attributes, p_sprite_data, p_source_data, p_source_data_2, p_carry);
		if (*p_carry == 0u)
		{
			OBJECT(player)->status &= ~0x10u;
			player_reset_and_spawn_group(player, p_direction, p_action_flags, p_sprite_flags, p_sprite_attributes, p_sprite_data, p_object_slot, p_source_data, p_source_data_2, p_carry);
			return;
		}
		if ((OBJECT(player)->move_flags & 0x80u) != 0u)
		{
			horse_rider_restore_ride_state_and_update(player, p_direction, p_action_flags, p_sprite_index, p_sprite_flags, p_sprite_count, p_sprite_attributes, p_sprite_data, p_object_slot, p_source_data, p_source_data_2, p_carry);
			return;
		}
		reset_object_combat_state(player);
		player_spawn_frame_range_groups(player, p_direction, p_action_flags, p_sprite_index, p_sprite_flags, p_sprite_attributes, p_sprite_data, p_object_slot, p_source_data, p_source_data_2);
		OBJECT(player)->x_speed = -0x100;
		OBJECT(player)->box_width = 6u;
		OBJECT(player)->box_height = 0x15u;
		OBJECT(player)->box_offset_x = 0;
		OBJECT(player)->box_offset_y = 0;
		OBJECT(player)->status |= 0x80u;
		OBJECT(player)->health = (OBJECT(player)->health & 0xFF00u) | 0x10u;
		advance_sprite_scroll(player);
		OBJECT(player)->status &= ~0x101u;
		*p_carry = set_object_direction_three(player);
		return;
	}
	if ((*p_action_flags & 0x40u) != 0u)
	{
		*p_direction = (*p_direction & ~0xFFu) | 0xC0u;
		player_enter_state_six(*p_direction, player, p_action_flags, p_sprite_index, p_sprite_flags, p_sprite_attributes, p_sprite_data, p_object_slot, p_source_data, p_source_data_2, p_carry);
		return;
	}
	if (OBJECT(player)->mode == 7u)
	{
		OBJECT(player)->status |= 0x80u;
		*p_direction = (*p_direction & ~0xFFFFu) | 0xFE80u;
		probe_x_8_15 = *p_direction;
		player_projectile_and_vertical_step(*p_direction, player, p_action_flags, p_sprite_index, p_sprite_flags, p_sprite_data, p_source_data_2, p_carry);
		OBJECT(player)->health = (OBJECT(player)->health & 0xFF00u) | 0x10u;
		advance_sprite_scroll(player);
		OBJECT(player)->status &= ~0x101u;
		*p_carry = set_object_direction_three(player);
		return;
	}
	if ((*p_action_flags & 0x200u) != 0u)
	{
		second_probe_x_0_15 = 0x10u;
		expected_direction = 0x10u;
		*p_sprite_index = check_facing_and_stop_x_speed(expected_direction, *p_sprite_index, player);
		OBJECT(player)->status &= ~0x100u;
		OBJECT(player)->angle = 0x40u;
		*p_carry = 0u;
		OBJECT(player)->direction = 2u;
		return;
	}
	*p_action_flags = (*p_action_flags & ~0xFFu) | (probe_y_0_15 & 0xFFu);
	player_load_sprites_or_spawn(player, p_direction, p_action_flags, p_sprite_index, p_sprite_flags, p_sprite_count, p_sprite_attributes, p_sprite_data, p_object_slot, p_source_data, p_source_data_2);
	spawn_player_group_6e_phase(player, p_direction, p_action_flags, p_sprite_index, p_sprite_flags, p_sprite_count, p_sprite_attributes, p_sprite_data, p_object_slot, p_source_data, p_source_data_2);
	OBJECT(player)->box_width = 6u;
	OBJECT(player)->box_height = 0x15u;
	OBJECT(player)->box_offset_x = 0;
	OBJECT(player)->box_offset_y = 0;
	OBJECT(player)->countdown_byte = 4u;
	OBJECT(player)->status |= 0x80u;
	*p_direction = (*p_direction & ~0xFFFFu) | 0xFE80u;
	probe_x_8_15 = *p_direction;
	player_projectile_and_vertical_step(*p_direction, player, p_action_flags, p_sprite_index, p_sprite_flags, p_sprite_data, p_source_data_2, p_carry);
	OBJECT(player)->health = (OBJECT(player)->health & 0xFF00u) | 0x10u;
	advance_sprite_scroll(player);
	OBJECT(player)->status &= ~0x101u;
	*p_carry = set_object_direction_three(player);
}

/* Sets the object's facing direction and animation frame to a third variant, returning zero. */
uint32_t set_object_direction_three(uint32_t object)
{
	OBJECT(object + 0x80u)->animations = (OBJECT(object + 0x80u)->animations & 0xFFFFFFu) | 0xC0000000u;
	OBJECT(object)->mode = 7u;
	OBJECT(object)->angle = 0xC0u;
	OBJECT(object)->direction = 6u;
	return 0u;
}

/* Negates the object's x velocity at offset 0x78 and repositions it using the new velocity. */
uint32_t flip_object_x_velocity(uint32_t object)
{
	uint32_t carry = 0;
	uint16_t negated_x_speed = 0;
	uint16_t x_speed = 0;

	negated_x_speed = (uint16_t)(0u - OBJECT(object)->x_speed);
	probe_x_8_15 = negated_x_speed;
	raise_object_x_speed_capped(negated_x_speed, object);
	x_speed = OBJECT(object)->x_speed;
	carry = x_speed > 0u;
	OBJECT(object)->x_speed = 0u - x_speed;
	return carry;
}

/* Transitions the player to state 6, spawning its follow-up group and resetting its scroll and position
   if not already in that state. */
void player_enter_state_six(uint8_t action_id, uint32_t player, uint32_t *p_sprite_index, uint32_t *p_followup_flags, uint32_t *p_sprite_attributes, uint32_t *p_count_3, uint32_t *p_active_flag, uint32_t *p_source_data, uint32_t *p_object_slot, uint32_t *p_source_data_2, uint32_t *p_carry)
{
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, sprite_index = 0;
	uint32_t stack = 0, saved_probe_x_8 = 0;

	saved_probe_x_8 = probe_x_8_15;
	if ((OBJECT(player)->status & 0x200u) != 0u)
	{
		OBJECT(player)->x_acceleration = 0;
		OBJECT(player)->x_speed = 0;
		*p_carry = 0u;
		OBJECT(player)->y_acceleration = 0;
		OBJECT(player)->y_speed = 0;
		probe_x_8_15 = saved_probe_x_8;
		return;
	}
	if (OBJECT(player)->mode != 7u)
	{
		stack = action_id;
		sprite_index = 9u;
		player_spawn_first_group(player, &sprite_index, p_sprite_index, &ignored, p_sprite_attributes, p_count_3, &ignored_2, &ignored_3, &ignored_4, &ignored_5);
		sprite_index = 0xAu;
		player_spawn_followup_group(player, &sprite_index, p_sprite_index, p_followup_flags, p_sprite_attributes, p_count_3, p_active_flag, p_source_data, &ignored_4, p_source_data_2, p_carry);
		OBJECT(player)->box_width = 6u;
		OBJECT(player)->box_height = 0x15u;
		OBJECT(player)->box_offset_x = 0;
		OBJECT(player)->box_offset_y = 0;
		*p_object_slot = OBJECT(player + 0x80u)->target;
		OBJECT(player)->x_speed = OBJECT(*p_object_slot)->x_speed + 0x80u;
		advance_sprite_scroll(player);
		action_id = stack;
	}
	OBJECT(player)->status |= 0x80u;
	OBJECT(player)->status &= ~0x101u;
	OBJECT(player)->angle = action_id;
	OBJECT(player + 0x80u)->animations = (OBJECT(player + 0x80u)->animations & 0xFFFFFFu) | ((action_id & 0xFFu) << 24u);
	OBJECT(player)->direction = 6u;
	OBJECT(player)->mode = 7u;
	*p_carry = 0u;
	OBJECT(player)->health = (OBJECT(player)->health & 0xFF00u) | 0x10u;
	probe_x_8_15 = saved_probe_x_8;
}

/* Takes the player's frame_number relative to its 6-frame range (the first frame if outside it), spawns
   a plain player group with that frame, then a group facing right. */
void spawn_player_group_from_frame_number(uint32_t player, uint32_t *p_sprite_data, uint32_t *p_count_out, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_count_3, uint32_t *p_active_flag, uint32_t *p_source_data, uint32_t *p_object_slot, uint32_t *p_source_data_2)
{
	uint32_t ignored_5 = 0;
	uint32_t group_frame = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;

	group_frame = (uint16_t)(OBJECT(player + 0x80u)->frame_number - 0x22u);
	if (group_frame >= 6u)
		group_frame = 0u;
	group_frame = (uint16_t)(group_frame + 0x22u);
	probe_x_8_15 = group_frame;
	spawn_rider_group_plain(player, &group_frame, p_count_out, &ignored, p_sprite_attributes, p_count_3, &ignored_2, &ignored_3, &ignored_4, p_source_data_2);
	rider_group_spawn_facing_right(player, p_sprite_data, p_sprite_flags, p_sprite_attributes, p_count_3, p_active_flag, p_source_data, p_object_slot, p_source_data_2, &ignored_5);
}

/* Takes the player's frame_number relative to its 6-frame range (the first frame if outside it), spawns
   the first group, then a group for that frame, then a group facing right. */
void player_spawn_frame_range_groups(uint32_t player, uint32_t *p_action_id, uint32_t *p_sprite_index, uint32_t *p_followup_flags, uint32_t *p_sprite_attributes, uint32_t *p_count_3, uint32_t *p_active_flag, uint32_t *p_source_data, uint32_t *p_object_slot, uint32_t *p_source_data_2)
{
	uint32_t ignored_5 = 0;
	uint32_t group_frame = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, sprite_index = 0;
	uint32_t stack = 0;

	*p_action_id = (*p_action_id & ~0xFFFFu) | OBJECT(player + 0x80u)->frame_number;
	*p_action_id = (*p_action_id & ~0xFFFFu) | (uint16_t)(*p_action_id - 0x22u);
	if ((uint16_t)*p_action_id >= 6u)
		*p_action_id = 0u;
	stack = *p_action_id;
	sprite_index = 1u;
	player_spawn_first_group(player, &sprite_index, p_sprite_index, &ignored, p_sprite_attributes, p_count_3, &ignored_2, &ignored_3, &ignored_4, p_source_data_2);
	group_frame = (stack & ~0xFFFFu) | (uint16_t)(stack + 0x22u);
	probe_x_8_15 = group_frame;
	*p_sprite_index = 6u;
	probe_y_0_15 = 6u;
	spawn_rider_first_members(player, &group_frame, &ignored, p_sprite_attributes, p_count_3, &ignored_2, &ignored_3, &ignored_4, p_source_data_2);
	rider_group_spawn_facing_right(player, p_action_id, p_followup_flags, p_sprite_attributes, p_count_3, p_active_flag, p_source_data, p_object_slot, p_source_data_2, &ignored_5);
}

/* Updates the mounted player each frame, handling dismount, group spawning, sprite loading, facing, and
   vertical movement based on its action flags. */
void player_horse_rider_update(uint32_t player, uint32_t *p_direction_flags, uint32_t *p_action_flags, uint32_t *p_facing_state, uint32_t *p_sprite_attributes, uint32_t *p_sprite_data, uint32_t *p_count_3, uint32_t *p_active_flag, uint32_t *p_source_data, uint32_t *p_source_data_2, uint32_t *p_object_slot, uint32_t *p_carry)
{
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0;
	uint8_t mode_before_dismount = 0;
	uint16_t status_block_mask = 0, dismount_bit_mask = 0, spawn_group_mask = 0;

	if (OBJECT(player)->ride_state == 4u)
	{
		*p_direction_flags = (*p_direction_flags & ~0xFFu) | 0xE0u;
		clamp_horse_anim_frame(*p_direction_flags, player);
		OBJECT(player)->mode = 8u;
		OBJECT(player)->countdown_byte = 0u;
		*p_carry = apply_scroll_speed_offset(player);
		return;
	}
	*p_direction_flags = (*p_direction_flags & ~0xFFFFu) | OBJECT(player)->status;
	*p_action_flags = (*p_action_flags & ~0xFFFFu) | (uint16_t)*p_direction_flags;
	probe_y_0_15 = *p_action_flags;
	status_block_mask = *p_direction_flags & 0xE804u;
	*p_carry = 0u;
	*p_direction_flags = (*p_direction_flags & ~0xFFFFu) | status_block_mask;
	probe_x_8_15 = *p_direction_flags;
	if (status_block_mask == 0u)
	{
		if ((*p_action_flags & 0x20u) != 0u)
		{
			if ((OBJECT(player)->terrain_flags & 0x40u) == 0u || (OBJECT(player)->health & 0x10u) != 0u)
			{
				player_turn_and_charge(player, p_direction_flags, p_action_flags, p_facing_state, p_sprite_attributes, p_count_3, p_active_flag, p_source_data, p_source_data_2, p_object_slot, p_carry);
				return;
			}
			OBJECT(player)->status &= ~0x20u;
			*p_direction_flags = 0u;
			player_spawn_first_group(player, p_direction_flags, p_action_flags, p_facing_state, p_sprite_attributes, p_count_3, p_active_flag, &ignored, &ignored_2, p_object_slot);
			if (OBJECT(player)->ride_state != 0u)
			{
				*p_action_flags = (*p_action_flags & ~0xFFu) | (probe_y_0_15 & 0xFFu);
				player_load_sprites_or_spawn(player, p_direction_flags, p_action_flags, p_facing_state, p_sprite_attributes, p_sprite_data, p_count_3, p_active_flag, p_source_data, p_source_data_2, p_object_slot);
				spawn_player_group_6a_phase(player, p_direction_flags, p_action_flags, p_facing_state, p_sprite_attributes, p_sprite_data, p_count_3, p_active_flag, p_source_data, p_source_data_2, p_object_slot);
				OBJECT(player)->box_width = 6u;
				OBJECT(player)->box_height = 0x15u;
				OBJECT(player)->box_offset_x = 0;
				OBJECT(player)->box_offset_y = 0;
				OBJECT(player)->countdown_byte = 4u;
				OBJECT(player)->status |= 0x80u;
			}
			else
			{
				load_player_sprites_set_state(player, p_direction_flags, p_action_flags, p_facing_state, p_sprite_attributes, p_sprite_data, p_count_3, p_active_flag, p_source_data, p_source_data_2, p_object_slot);
				*p_facing_state = turn_object_to_face_right_check(*p_facing_state, player);
			}
			*p_direction_flags = (*p_direction_flags & ~0xFFFFu) | 0xFE80u;
			probe_x_8_15 = *p_direction_flags;
			player_projectile_and_vertical_step(*p_direction_flags, player, p_action_flags, p_facing_state, p_sprite_attributes, p_active_flag, p_object_slot, p_carry);
			*p_carry = turn_object_to_face_right(player);
			return;
		}
		if ((*p_action_flags & 0x10u) != 0u)
		{
			if ((*p_action_flags & 0x200u) == 0u)
			{
				mode_before_dismount = OBJECT(player)->mode;
				*p_carry = mode_before_dismount < 8u;
				if (mode_before_dismount != 8u)
				{
					horse_rider_tick_if_dismounted(player, p_direction_flags, &ignored_3, &ignored_4, p_sprite_attributes, p_sprite_data, p_count_3, &ignored_5, &ignored, &ignored_2, p_object_slot, p_carry);
					OBJECT(player)->ride_state = OBJECT(player)->start_ride_state;
					*p_direction_flags = (*p_direction_flags & ~0xFFFFu) | 0x143u;
					probe_x_8_15 = *p_direction_flags;
					spawn_rider_group_plain(player, p_direction_flags, &ignored_3, &ignored_4, p_sprite_attributes, p_count_3, &ignored_5, &ignored, &ignored_2, p_object_slot);
					*p_direction_flags = (*p_direction_flags & ~0xFFFFu) | 0x144u;
					probe_x_8_15 = *p_direction_flags;
					rider_group_spawn_facing_left(player, p_direction_flags, p_action_flags, p_facing_state, p_sprite_attributes, p_count_3, p_active_flag, p_source_data, p_source_data_2, p_object_slot);
					OBJECT(player)->status &= ~0x80u;
					turn_object_to_face_right(player);
					OBJECT(player)->x_acceleration = 0;
					OBJECT(player)->x_speed = 0;
					*p_carry = 0u;
					OBJECT(player)->y_acceleration = 0;
					OBJECT(player)->y_speed = 0;
				}
			}
		}
		else if ((*p_action_flags & 8u) != 0u)
		{
			*p_direction_flags = (*p_direction_flags & ~0xFFFFu) | (uint16_t)*p_action_flags;
			if ((*p_direction_flags & 0x402u) != 0u)
			{
				OBJECT(player)->status &= ~0x100u;
				if (OBJECT(player)->mode != 8u)
				{
					dismount_bit_mask = *p_action_flags & 0x200u;
					*p_action_flags = (*p_action_flags & ~0xFFFFu) | dismount_bit_mask;
					probe_y_0_15 = *p_action_flags;
					if (dismount_bit_mask == 0u)
					{
						OBJECT(player + 0x80u)->animations = (OBJECT(player + 0x80u)->animations & 0xFFFFFFu) | 0xE0000000u;
						spawn_player_group_with_wraparound(player, p_sprite_attributes, p_count_3, p_object_slot);
						*p_direction_flags = 0xF700E9u;
						probe_x_8_15 = 0xF700E9u;
						rider_group_spawn_with_direction(player, p_direction_flags, p_action_flags, p_facing_state, p_sprite_attributes, p_count_3, p_active_flag, p_source_data, p_source_data_2, p_object_slot, p_carry);
						OBJECT(player)->mode = 8u;
					}
				}
				OBJECT(player)->angle = 0xE0u;
				OBJECT(player)->direction = 7u;
				OBJECT(player)->countdown_byte = 0u;
				*p_carry = flip_object_x_velocity(player);
			}
			else
			{
				if (OBJECT(player)->mode != 8u && (*p_action_flags & 0x200u) == 0u)
				{
					OBJECT(player + 0x80u)->animations = (OBJECT(player + 0x80u)->animations & 0xFFFFFFu) | 0xE0000000u;
					spawn_player_group_from_direction(player, p_sprite_attributes, p_count_3, p_object_slot);
					*p_direction_flags = 0xF700E9u;
					probe_x_8_15 = 0xF700E9u;
					rider_group_spawn_with_direction(player, p_direction_flags, p_action_flags, p_facing_state, p_sprite_attributes, p_count_3, p_active_flag, p_source_data, p_source_data_2, p_object_slot, p_carry);
					OBJECT(player)->mode = 8u;
					OBJECT(player)->status &= ~0x101u;
					OBJECT(player)->countdown_byte = 4u;
				}
				OBJECT(player)->angle = 0xE0u;
				OBJECT(player)->direction = 7u;
				OBJECT(player)->status &= ~0x100u;
				OBJECT(player)->status |= 0x80u;
				*p_direction_flags = (*p_direction_flags & ~0xFFFFu) | 0xFE80u;
				probe_x_8_15 = *p_direction_flags;
				player_projectile_and_vertical_step(*p_direction_flags, player, p_action_flags, p_facing_state, p_sprite_attributes, p_active_flag, p_object_slot, p_carry);
			}
		}
		else
		{
			*p_direction_flags = (*p_direction_flags & ~0xFFFFu) | (uint16_t)*p_action_flags;
			spawn_group_mask = *p_direction_flags & 0x402u;
			*p_direction_flags = (*p_direction_flags & ~0xFFFFu) | spawn_group_mask;
			probe_x_8_15 = *p_direction_flags;
			if (spawn_group_mask != 0u)
			{
				if (OBJECT(player)->ride_state == 0u)
				{
					load_player_sprites_set_state(player, p_direction_flags, p_action_flags, p_facing_state, p_sprite_attributes, p_sprite_data, p_count_3, p_active_flag, p_source_data, p_source_data_2, p_object_slot);
					*p_facing_state = turn_object_to_face_right_check(*p_facing_state, player);
					flip_object_x_velocity(player);
					*p_carry = turn_object_to_face_right(player);
					return;
				}
				if (OBJECT(player)->mode == 8u)
				{
					flip_object_x_velocity(player);
					*p_carry = turn_object_to_face_right(player);
					return;
				}
				if ((*p_action_flags & 0x200u) == 0u)
				{
					*p_direction_flags = 0x14u;
					probe_x_8_15 = 0x14u;
					spawn_rider_group_plain(player, p_direction_flags, p_action_flags, p_facing_state, p_sprite_attributes, p_count_3, p_active_flag, p_source_data, p_source_data_2, p_object_slot);
					spawn_player_group_6a_direction(player, p_direction_flags, p_action_flags, p_facing_state, p_sprite_attributes, p_sprite_data, p_count_3, p_active_flag, p_source_data, p_source_data_2, p_object_slot);
					OBJECT(player)->box_width = 6u;
					OBJECT(player)->box_height = 0x15u;
					OBJECT(player)->box_offset_x = 0;
					OBJECT(player)->box_offset_y = 0;
					flip_object_x_velocity(player);
					*p_carry = turn_object_to_face_right(player);
					return;
				}
				flip_object_x_velocity(player);
				OBJECT(player)->status &= ~0x100u;
			}
			else
			{
				if ((*p_action_flags & 0x40u) != 0u)
				{
					OBJECT(player)->health = (OBJECT(player)->health & 0xFF00u) | 0x10u;
					*p_direction_flags = (*p_direction_flags & ~0xFFu) | 0xE0u;
					player_enter_state_six(*p_direction_flags, player, p_action_flags, p_facing_state, p_sprite_attributes, p_count_3, p_active_flag, p_source_data, p_source_data_2, p_object_slot, p_carry);
					return;
				}
				if ((*p_action_flags & 0x1000u) != 0u)
				{
					*p_action_flags = (*p_action_flags & ~0xFFu) | (probe_y_0_15 & 0xFFu);
					player_load_sprites_or_spawn(player, p_direction_flags, p_action_flags, p_facing_state, p_sprite_attributes, p_sprite_data, p_count_3, p_active_flag, p_source_data, p_source_data_2, p_object_slot);
					spawn_player_group_6a_phase(player, p_direction_flags, p_action_flags, p_facing_state, p_sprite_attributes, p_sprite_data, p_count_3, p_active_flag, p_source_data, p_source_data_2, p_object_slot);
					OBJECT(player)->box_width = 6u;
					OBJECT(player)->box_height = 0x15u;
					OBJECT(player)->box_offset_x = 0;
					OBJECT(player)->box_offset_y = 0;
					OBJECT(player)->countdown_byte = 4u;
					OBJECT(player)->status |= 0x80u;
					*p_direction_flags = (*p_direction_flags & ~0xFFFFu) | 0xFE80u;
					probe_x_8_15 = *p_direction_flags;
					player_projectile_and_vertical_step(*p_direction_flags, player, p_action_flags, p_facing_state, p_sprite_attributes, p_active_flag, p_object_slot, p_carry);
					*p_carry = turn_object_to_face_right(player);
					return;
				}
				if (OBJECT(player)->mode == 8u)
				{
					OBJECT(player)->status |= 0x80u;
					*p_direction_flags = (*p_direction_flags & ~0xFFFFu) | 0xFE80u;
					probe_x_8_15 = *p_direction_flags;
					player_projectile_and_vertical_step(*p_direction_flags, player, p_action_flags, p_facing_state, p_sprite_attributes, p_active_flag, p_object_slot, p_carry);
					*p_carry = turn_object_to_face_right(player);
					return;
				}
				if ((*p_action_flags & 0x200u) == 0u)
				{
					if (OBJECT(player)->ride_state != 0u)
					{
						*p_action_flags = (*p_action_flags & ~0xFFu) | (probe_y_0_15 & 0xFFu);
						player_load_sprites_or_spawn(player, p_direction_flags, p_action_flags, p_facing_state, p_sprite_attributes, p_sprite_data, p_count_3, p_active_flag, p_source_data, p_source_data_2, p_object_slot);
						spawn_player_group_6a_phase(player, p_direction_flags, p_action_flags, p_facing_state, p_sprite_attributes, p_sprite_data, p_count_3, p_active_flag, p_source_data, p_source_data_2, p_object_slot);
						OBJECT(player)->box_width = 6u;
						OBJECT(player)->box_height = 0x15u;
						OBJECT(player)->box_offset_x = 0;
						OBJECT(player)->box_offset_y = 0;
						OBJECT(player)->countdown_byte = 4u;
						OBJECT(player)->status |= 0x80u;
					}
					else
					{
						load_player_sprites_set_state(player, p_direction_flags, p_action_flags, p_facing_state, p_sprite_attributes, p_sprite_data, p_count_3, p_active_flag, p_source_data, p_source_data_2, p_object_slot);
						*p_facing_state = turn_object_to_face_right_check(*p_facing_state, player);
					}
					*p_direction_flags = (*p_direction_flags & ~0xFFFFu) | 0xFE80u;
					probe_x_8_15 = *p_direction_flags;
					player_projectile_and_vertical_step(*p_direction_flags, player, p_action_flags, p_facing_state, p_sprite_attributes, p_active_flag, p_object_slot, p_carry);
					*p_carry = turn_object_to_face_right(player);
					return;
				}
				*p_facing_state = turn_object_to_face_right_check(*p_facing_state, player);
				OBJECT(player)->status &= ~0x100u;
			}
			OBJECT(player)->angle = 0xE0u;
			*p_carry = 0u;
			OBJECT(player)->direction = 7u;
		}
	}
}

/* Advances the object's sprite scroll, clears its animation flags, sets its animation frame, and turns
   it to face right. */
uint32_t turn_object_to_face_right(uint32_t object)
{
	advance_sprite_scroll(object);
	OBJECT(object)->status &= ~0x101u;
	OBJECT(object)->health = (OBJECT(object)->health & 0xFF00u) | 0x10u;
	return set_object_facing_right(object);
}

/* Sets the object to face right with its standing animation frame and sprite type. */
uint32_t set_object_facing_right(uint32_t object)
{
	OBJECT(object + 0x80u)->animations = (OBJECT(object + 0x80u)->animations & 0xFFFFFFu) | 0xE0000000u;
	OBJECT(object)->mode = 8u;
	OBJECT(object)->angle = 0xE0u;
	OBJECT(object)->direction = 7u;
	return 0u;
}

/* Checks whether the object's facing matches the rightward direction and resets its timer if it does
   not. */
uint32_t turn_object_to_face_right_check(uint32_t direction, uint32_t object)
{
	uint8_t expected_direction = 0;

	second_probe_x_0_15 = 0x10u;
	expected_direction = 0x10u;
	direction = check_facing_and_stop_x_speed(expected_direction, direction, object);
	return direction;
}

/* Runs the player's battle state machine, transitioning between dismount, fight, and retreat phases by
   spawning groups, loading sprites, and updating positions. */
void player_battle_phase_handler(uint32_t player, uint32_t *p_action_word, uint32_t *p_flags_word, uint32_t *p_direction, uint32_t *p_sprite_attributes, uint32_t *p_timer, uint32_t *p_active_flag, uint32_t *p_source_data, uint32_t *p_sprite_table, uint32_t *p_source_data_2, uint32_t *p_object_slot, uint32_t *p_carry)
{
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0;
	uint8_t mode_before_dismount = 0;
	uint16_t movement_mask = 0, retreat_flag = 0, attack_flag = 0;

	if (OBJECT(player)->ride_state == 4u)
	{
		*p_action_word = (*p_action_word & ~0xFFu) | 0x20u;
		clamp_horse_anim_frame(*p_action_word, player);
		OBJECT(player)->mode = 2u;
		OBJECT(player)->countdown_byte = 0u;
		*p_carry = apply_scroll_speed_offset(player);
		return;
	}
	*p_action_word = (*p_action_word & ~0xFFFFu) | OBJECT(player)->status;
	*p_flags_word = (*p_flags_word & ~0xFFFFu) | (uint16_t)*p_action_word;
	probe_y_0_15 = *p_flags_word;
	movement_mask = *p_action_word & 0xE804u;
	*p_carry = 0u;
	*p_action_word = (*p_action_word & ~0xFFFFu) | movement_mask;
	probe_x_8_15 = *p_action_word;
	if (movement_mask == 0u)
	{
		if ((*p_flags_word & 0x20u) != 0u)
		{
			if ((OBJECT(player)->terrain_flags & 0x40u) == 0u || (OBJECT(player)->health & 0x10u) == 0u)
			{
				player_turn_and_charge(player, p_action_word, p_flags_word, p_direction, p_sprite_attributes, p_active_flag, p_source_data, p_sprite_table, p_source_data_2, p_object_slot, p_carry);
				return;
			}
			OBJECT(player)->status &= ~0x20u;
			*p_action_word = 0u;
			player_spawn_first_group(player, p_action_word, p_flags_word, p_direction, p_sprite_attributes, p_active_flag, p_source_data, &ignored, &ignored_2, p_object_slot);
			if (OBJECT(player)->ride_state != 0u)
			{
				*p_flags_word = (*p_flags_word & ~0xFFu) | (probe_y_0_15 & 0xFFu);
				player_load_sprites_or_spawn(player, p_action_word, p_flags_word, p_direction, p_sprite_attributes, p_timer, p_active_flag, p_source_data, p_sprite_table, p_source_data_2, p_object_slot);
				spawn_player_group_6a_phase(player, p_action_word, p_flags_word, p_direction, p_sprite_attributes, p_timer, p_active_flag, p_source_data, p_sprite_table, p_source_data_2, p_object_slot);
				OBJECT(player)->box_width = 6u;
				OBJECT(player)->box_height = 0x15u;
				OBJECT(player)->box_offset_x = 0;
				OBJECT(player)->box_offset_y = 0;
				OBJECT(player)->countdown_byte = 4u;
				OBJECT(player)->status |= 0x80u;
			}
			else
			{
				load_player_sprites_set_state(player, p_action_word, p_flags_word, p_direction, p_sprite_attributes, p_timer, p_active_flag, p_source_data, p_sprite_table, p_source_data_2, p_object_slot);
				*p_direction = turn_object_to_face_left_check(*p_direction, player);
			}
			*p_action_word = (*p_action_word & ~0xFFFFu) | 0x180u;
			probe_x_8_15 = *p_action_word;
			player_projectile_and_vertical_step(*p_action_word, player, p_flags_word, p_direction, p_sprite_attributes, p_source_data, p_object_slot, p_carry);
			*p_carry = turn_object_to_face_left(player);
			return;
		}
		if ((*p_flags_word & 0x10u) != 0u)
		{
			if ((*p_flags_word & 0x200u) == 0u)
			{
				mode_before_dismount = OBJECT(player)->mode;
				*p_carry = mode_before_dismount < 2u;
				if (mode_before_dismount != 2u)
				{
					horse_rider_tick_if_dismounted(player, p_action_word, &ignored_3, &ignored_4, p_sprite_attributes, p_timer, p_active_flag, &ignored_5, &ignored, &ignored_2, p_object_slot, p_carry);
					OBJECT(player)->ride_state = OBJECT(player)->start_ride_state;
					*p_action_word = (*p_action_word & ~0xFFFFu) | 0x143u;
					probe_x_8_15 = *p_action_word;
					spawn_rider_group_plain(player, p_action_word, &ignored_3, &ignored_4, p_sprite_attributes, p_active_flag, &ignored_5, &ignored, &ignored_2, p_object_slot);
					*p_action_word = (*p_action_word & ~0xFFFFu) | 0x144u;
					probe_x_8_15 = *p_action_word;
					rider_group_spawn_facing_left(player, p_action_word, p_flags_word, p_direction, p_sprite_attributes, p_active_flag, p_source_data, p_sprite_table, p_source_data_2, p_object_slot);
					OBJECT(player)->status &= ~0x80u;
					turn_object_to_face_left(player);
					OBJECT(player)->x_acceleration = 0;
					OBJECT(player)->x_speed = 0;
					*p_carry = 0u;
					OBJECT(player)->y_acceleration = 0;
					OBJECT(player)->y_speed = 0;
				}
			}
		}
		else if ((*p_flags_word & 8u) != 0u)
		{
			*p_action_word = (*p_action_word & ~0xFFFFu) | (uint16_t)*p_flags_word;
			if ((*p_action_word & 0x402u) != 0u)
			{
				OBJECT(player)->status &= ~0x100u;
				if (OBJECT(player)->mode != 2u)
				{
					retreat_flag = *p_flags_word & 0x200u;
					*p_flags_word = (*p_flags_word & ~0xFFFFu) | retreat_flag;
					probe_y_0_15 = *p_flags_word;
					if (retreat_flag == 0u)
					{
						OBJECT(player + 0x80u)->animations = (OBJECT(player + 0x80u)->animations & 0xFFFFFFu) | 0x20000000u;
						spawn_player_group_with_wraparound(player, p_sprite_attributes, p_active_flag, p_object_slot);
						*p_action_word = 0x10E00FEu;
						probe_x_8_15 = 0x10E00FEu;
						rider_group_spawn_with_direction(player, p_action_word, p_flags_word, p_direction, p_sprite_attributes, p_active_flag, p_source_data, p_sprite_table, p_source_data_2, p_object_slot, p_carry);
						OBJECT(player)->mode = 2u;
					}
				}
				OBJECT(player)->angle = 0x20u;
				OBJECT(player)->direction = 1u;
				OBJECT(player)->countdown_byte = 0u;
				*p_carry = horse_rider_raise_x_speed(player);
			}
			else
			{
				if (OBJECT(player)->mode != 2u && (*p_flags_word & 0x200u) == 0u)
				{
					OBJECT(player + 0x80u)->animations = (OBJECT(player + 0x80u)->animations & 0xFFFFFFu) | 0x20000000u;
					spawn_player_group_from_direction(player, p_sprite_attributes, p_active_flag, p_object_slot);
					*p_action_word = 0x10E00FEu;
					probe_x_8_15 = 0x10E00FEu;
					rider_group_spawn_with_direction(player, p_action_word, p_flags_word, p_direction, p_sprite_attributes, p_active_flag, p_source_data, p_sprite_table, p_source_data_2, p_object_slot, p_carry);
					OBJECT(player)->mode = 2u;
					OBJECT(player)->status &= ~0x101u;
					OBJECT(player)->countdown_byte = 4u;
				}
				OBJECT(player)->angle = 0x20u;
				OBJECT(player)->direction = 1u;
				OBJECT(player)->status &= ~0x100u;
				OBJECT(player)->status |= 0x80u;
				*p_action_word = (*p_action_word & ~0xFFFFu) | 0x180u;
				probe_x_8_15 = *p_action_word;
				player_projectile_and_vertical_step(*p_action_word, player, p_flags_word, p_direction, p_sprite_attributes, p_source_data, p_object_slot, p_carry);
			}
		}
		else
		{
			*p_action_word = (*p_action_word & ~0xFFFFu) | (uint16_t)*p_flags_word;
			attack_flag = *p_action_word & 0x402u;
			*p_action_word = (*p_action_word & ~0xFFFFu) | attack_flag;
			probe_x_8_15 = *p_action_word;
			if (attack_flag != 0u)
			{
				if (OBJECT(player)->ride_state == 0u)
				{
					load_player_sprites_set_state(player, p_action_word, p_flags_word, p_direction, p_sprite_attributes, p_timer, p_active_flag, p_source_data, p_sprite_table, p_source_data_2, p_object_slot);
					*p_direction = turn_object_to_face_left_check(*p_direction, player);
					horse_rider_raise_x_speed(player);
					*p_carry = turn_object_to_face_left(player);
					return;
				}
				if (OBJECT(player)->mode == 2u)
				{
					horse_rider_raise_x_speed(player);
					*p_carry = turn_object_to_face_left(player);
					return;
				}
				if ((*p_flags_word & 0x200u) == 0u)
				{
					*p_action_word = 0x14u;
					probe_x_8_15 = 0x14u;
					spawn_rider_group_plain(player, p_action_word, p_flags_word, p_direction, p_sprite_attributes, p_active_flag, p_source_data, p_sprite_table, p_source_data_2, p_object_slot);
					spawn_player_group_6a_direction(player, p_action_word, p_flags_word, p_direction, p_sprite_attributes, p_timer, p_active_flag, p_source_data, p_sprite_table, p_source_data_2, p_object_slot);
					OBJECT(player)->box_width = 6u;
					OBJECT(player)->box_height = 0x15u;
					OBJECT(player)->box_offset_x = 0;
					OBJECT(player)->box_offset_y = 0;
					horse_rider_raise_x_speed(player);
					*p_carry = turn_object_to_face_left(player);
					return;
				}
				horse_rider_raise_x_speed(player);
				OBJECT(player)->status &= ~0x100u;
			}
			else
			{
				if ((*p_flags_word & 0x40u) != 0u)
				{
					OBJECT(player)->health &= 0xFF00u;
					*p_action_word = 0x20u;
					probe_x_8_15 = 0x20u;
					player_enter_state_two(*p_action_word, player, p_flags_word, p_direction, p_sprite_attributes, p_active_flag, p_source_data, p_sprite_table, p_source_data_2, p_object_slot, p_carry);
					return;
				}
				if ((*p_flags_word & 0x1000u) != 0u)
				{
					*p_flags_word = (*p_flags_word & ~0xFFu) | (probe_y_0_15 & 0xFFu);
					player_load_sprites_or_spawn(player, p_action_word, p_flags_word, p_direction, p_sprite_attributes, p_timer, p_active_flag, p_source_data, p_sprite_table, p_source_data_2, p_object_slot);
					spawn_player_group_6a_phase(player, p_action_word, p_flags_word, p_direction, p_sprite_attributes, p_timer, p_active_flag, p_source_data, p_sprite_table, p_source_data_2, p_object_slot);
					OBJECT(player)->box_width = 6u;
					OBJECT(player)->box_height = 0x15u;
					OBJECT(player)->box_offset_x = 0;
					OBJECT(player)->box_offset_y = 0;
					OBJECT(player)->countdown_byte = 4u;
					OBJECT(player)->status |= 0x80u;
					*p_action_word = (*p_action_word & ~0xFFFFu) | 0x180u;
					probe_x_8_15 = *p_action_word;
					player_projectile_and_vertical_step(*p_action_word, player, p_flags_word, p_direction, p_sprite_attributes, p_source_data, p_object_slot, p_carry);
					*p_carry = turn_object_to_face_left(player);
					return;
				}
				if (OBJECT(player)->mode == 2u)
				{
					OBJECT(player)->status |= 0x80u;
					*p_action_word = (*p_action_word & ~0xFFFFu) | 0x180u;
					probe_x_8_15 = *p_action_word;
					player_projectile_and_vertical_step(*p_action_word, player, p_flags_word, p_direction, p_sprite_attributes, p_source_data, p_object_slot, p_carry);
					*p_carry = turn_object_to_face_left(player);
					return;
				}
				if ((*p_flags_word & 0x200u) == 0u)
				{
					if (OBJECT(player)->ride_state != 0u)
					{
						*p_flags_word = (*p_flags_word & ~0xFFu) | (probe_y_0_15 & 0xFFu);
						player_load_sprites_or_spawn(player, p_action_word, p_flags_word, p_direction, p_sprite_attributes, p_timer, p_active_flag, p_source_data, p_sprite_table, p_source_data_2, p_object_slot);
						spawn_player_group_6a_phase(player, p_action_word, p_flags_word, p_direction, p_sprite_attributes, p_timer, p_active_flag, p_source_data, p_sprite_table, p_source_data_2, p_object_slot);
						OBJECT(player)->box_width = 6u;
						OBJECT(player)->box_height = 0x15u;
						OBJECT(player)->box_offset_x = 0;
						OBJECT(player)->box_offset_y = 0;
						OBJECT(player)->countdown_byte = 4u;
						OBJECT(player)->status |= 0x80u;
					}
					else
					{
						load_player_sprites_set_state(player, p_action_word, p_flags_word, p_direction, p_sprite_attributes, p_timer, p_active_flag, p_source_data, p_sprite_table, p_source_data_2, p_object_slot);
						*p_direction = turn_object_to_face_left_check(*p_direction, player);
					}
					*p_action_word = (*p_action_word & ~0xFFFFu) | 0x180u;
					probe_x_8_15 = *p_action_word;
					player_projectile_and_vertical_step(*p_action_word, player, p_flags_word, p_direction, p_sprite_attributes, p_source_data, p_object_slot, p_carry);
					*p_carry = turn_object_to_face_left(player);
					return;
				}
				*p_direction = turn_object_to_face_left_check(*p_direction, player);
				OBJECT(player)->status &= ~0x100u;
			}
			OBJECT(player)->angle = 0x20u;
			*p_carry = 0u;
			OBJECT(player)->direction = 1u;
		}
	}
}

/* Advances the object's sprite scroll, clears its animation flags, sets its animation frame, and turns
   it to face left. */
uint32_t turn_object_to_face_left(uint32_t object)
{
	advance_sprite_scroll(object);
	OBJECT(object)->status &= ~0x101u;
	OBJECT(object)->health &= 0xFF00u;
	return set_object_facing_left(object);
}

/* Sets the object to face left with its standing animation frame and sprite type. */
uint32_t set_object_facing_left(uint32_t object)
{
	OBJECT(object + 0x80u)->animations = (OBJECT(object + 0x80u)->animations & 0xFFFFFFu) | 0x20000000u;
	OBJECT(object)->mode = 2u;
	OBJECT(object)->angle = 0x20u;
	OBJECT(object)->direction = 1u;
	return 0u;
}

/* Checks whether the object's facing matches the leftward direction and resets its timer if it does not. */
uint32_t turn_object_to_face_left_check(uint32_t direction, uint32_t object)
{
	uint8_t expected_direction = 0;

	second_probe_x_0_15 = 0u;
	expected_direction = 0u;
	direction = check_facing_and_stop_x_speed(expected_direction, direction, object);
	return direction;
}

/* Handles the player's battle state each frame, dispatching on state flags to run dismount, mount,
   attack, and movement phases while spawning enemy groups and loading sprites. */
void player_battle_state_handler(uint32_t player, uint32_t *p_action_data, uint32_t *p_state_flags, uint32_t *p_direction, uint32_t *p_sprite_flags, uint32_t *p_projectile_data, uint32_t *p_sprite_attributes, uint32_t *p_sprite_count, uint32_t *p_active_flag, uint32_t *p_source_data, uint32_t *p_source_data_2, uint32_t *p_reached_edge)
{
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0;
	uint8_t phase_counter = 0;
	uint16_t movement_mask = 0, facing_flag = 0, attack_flag = 0;

	if (OBJECT(player)->ride_state == 4u)
	{
		*p_action_data = (*p_action_data & ~0xFFu) | 0xA0u;
		clamp_horse_anim_frame(*p_action_data, player);
		OBJECT(player)->mode = 6u;
		OBJECT(player)->countdown_byte = 0u;
		*p_reached_edge = apply_scroll_speed_offset(player);
		return;
	}
	*p_action_data = (*p_action_data & ~0xFFFFu) | OBJECT(player)->status;
	*p_state_flags = (*p_state_flags & ~0xFFFFu) | (uint16_t)*p_action_data;
	probe_y_0_15 = *p_state_flags;
	movement_mask = *p_action_data & 0xE804u;
	*p_reached_edge = 0u;
	*p_action_data = (*p_action_data & ~0xFFFFu) | movement_mask;
	probe_x_8_15 = *p_action_data;
	if (movement_mask != 0u)
	{
		return;
	}
	if ((*p_state_flags & 0x20u) != 0u)
	{
		if ((OBJECT(player)->terrain_flags & 0x40u) == 0u || (OBJECT(player)->health & 0x10u) != 0u)
		{
			update_horse_rider_facing(player, p_action_data, p_state_flags, p_direction, p_sprite_flags, p_sprite_attributes, p_sprite_count, p_active_flag, p_source_data, p_source_data_2, p_reached_edge);
			return;
		}
		OBJECT(player)->status &= ~0x20u;
		*p_action_data = 0u;
		player_spawn_first_group(player, p_action_data, p_state_flags, p_direction, p_sprite_flags, p_sprite_attributes, p_sprite_count, &ignored, &ignored_2, p_source_data_2);
		if (OBJECT(player)->ride_state != 0u)
		{
			*p_state_flags = (*p_state_flags & ~0xFFu) | (probe_y_0_15 & 0xFFu);
			player_load_sprites_or_spawn(player, p_action_data, p_state_flags, p_direction, p_sprite_flags, p_projectile_data, p_sprite_attributes, p_sprite_count, p_active_flag, p_source_data, p_source_data_2);
			spawn_player_group_72_phase(player, p_action_data, p_state_flags, p_direction, p_sprite_flags, p_projectile_data, p_sprite_attributes, p_sprite_count, p_active_flag, p_source_data, p_source_data_2);
			OBJECT(player)->box_width = 6u;
			OBJECT(player)->box_height = 0x15u;
			OBJECT(player)->box_offset_x = 0;
			OBJECT(player)->box_offset_y = 0;
			OBJECT(player)->countdown_byte = 4u;
			OBJECT(player)->status |= 0x80u;
		}
		else
		{
			load_player_sprites_set_state(player, p_action_data, p_state_flags, p_direction, p_sprite_flags, p_projectile_data, p_sprite_attributes, p_sprite_count, p_active_flag, p_source_data, p_source_data_2);
			*p_direction = set_direction_up_with_check(*p_direction, player);
		}
		*p_action_data = (*p_action_data & ~0xFFFFu) | 0xFE80u;
		probe_x_8_15 = *p_action_data;
		player_projectile_and_vertical_step(*p_action_data, player, p_state_flags, p_direction, p_sprite_flags, p_sprite_count, p_source_data_2, p_reached_edge);
		*p_reached_edge = turn_object_to_face_left_wide(player);
		return;
	}
	if ((*p_state_flags & 0x10u) != 0u)
	{
		if ((*p_state_flags & 0x200u) != 0u)
		{
			return;
		}
		phase_counter = OBJECT(player)->mode;
		*p_reached_edge = phase_counter < 6u;
		if (phase_counter == 6u)
		{
			return;
		}
		horse_rider_tick_if_dismounted(player, p_action_data, &ignored_3, &ignored_4, p_sprite_flags, p_projectile_data, p_sprite_attributes, &ignored_5, &ignored, &ignored_2, p_source_data_2, p_reached_edge);
		OBJECT(player)->ride_state = OBJECT(player)->start_ride_state;
		*p_action_data = (*p_action_data & ~0xFFFFu) | 0x14Bu;
		probe_x_8_15 = *p_action_data;
		spawn_rider_group_plain(player, p_action_data, &ignored_3, &ignored_4, p_sprite_flags, p_sprite_attributes, &ignored_5, &ignored, &ignored_2, p_source_data_2);
		*p_action_data = (*p_action_data & ~0xFFFFu) | 0x14Cu;
		probe_x_8_15 = *p_action_data;
		rider_group_spawn_facing_left(player, p_action_data, p_state_flags, p_direction, p_sprite_flags, p_sprite_attributes, p_sprite_count, p_active_flag, p_source_data, p_source_data_2);
		OBJECT(player)->status &= ~0x80u;
		turn_object_to_face_left_wide(player);
		OBJECT(player)->x_acceleration = 0;
		OBJECT(player)->x_speed = 0;
		*p_reached_edge = 0u;
		OBJECT(player)->y_acceleration = 0;
		OBJECT(player)->y_speed = 0;
		return;
	}
	if ((*p_state_flags & 8u) != 0u)
	{
		*p_action_data = (*p_action_data & ~0xFFFFu) | (uint16_t)*p_state_flags;
		if ((*p_action_data & 0x402u) != 0u)
		{
			OBJECT(player)->status &= ~0x100u;
			if (OBJECT(player)->mode != 6u)
			{
				facing_flag = *p_state_flags & 0x200u;
				*p_state_flags = (*p_state_flags & ~0xFFFFu) | facing_flag;
				probe_y_0_15 = *p_state_flags;
				if (facing_flag == 0u)
				{
					OBJECT(player + 0x80u)->animations = (OBJECT(player + 0x80u)->animations & 0xFFFFFFu) | 0xA0000000u;
					spawn_player_group_with_wraparound(player, p_sprite_flags, p_sprite_attributes, p_source_data_2);
					*p_action_data = 0xEF00E3u;
					probe_x_8_15 = 0xEF00E3u;
					rider_group_spawn_with_direction(player, p_action_data, p_state_flags, p_direction, p_sprite_flags, p_sprite_attributes, p_sprite_count, p_active_flag, p_source_data, p_source_data_2, p_reached_edge);
					OBJECT(player)->mode = 6u;
				}
			}
			OBJECT(player)->angle = 0xA0u;
			OBJECT(player)->direction = 5u;
			OBJECT(player)->countdown_byte = 0u;
			*p_reached_edge = flip_object_x_velocity(player);
			return;
		}
		if (OBJECT(player)->mode != 6u && (*p_state_flags & 0x200u) == 0u)
		{
			OBJECT(player + 0x80u)->animations = (OBJECT(player + 0x80u)->animations & 0xFFFFFFu) | 0xA0000000u;
			if ((OBJECT(player)->move_flags & 1u) != 0u)
			{
				spawn_player_group_wrap_direction(player, &ignored_6, p_sprite_flags, p_sprite_attributes, p_source_data_2);
				OBJECT(player)->status &= ~0x100u;
				*p_action_data = 0x17F017Fu;
			}
			else
			{
				spawn_player_group_from_direction(player, p_sprite_flags, p_sprite_attributes, p_source_data_2);
				OBJECT(player)->status &= ~0x101u;
				*p_action_data = 0xEF00E3u;
			}
			probe_x_8_15 = *p_action_data;
			rider_group_spawn_with_direction(player, p_action_data, p_state_flags, p_direction, p_sprite_flags, p_sprite_attributes, p_sprite_count, p_active_flag, p_source_data, p_source_data_2, p_reached_edge);
			OBJECT(player)->mode = 6u;
			OBJECT(player)->countdown_byte = 4u;
		}
		OBJECT(player)->angle = 0xA0u;
		OBJECT(player)->direction = 5u;
		OBJECT(player)->status &= ~0x100u;
		OBJECT(player)->status |= 0x80u;
		*p_action_data = (*p_action_data & ~0xFFFFu) | 0xFE80u;
		probe_x_8_15 = *p_action_data;
		player_projectile_and_vertical_step(*p_action_data, player, p_state_flags, p_direction, p_sprite_flags, p_sprite_count, p_source_data_2, p_reached_edge);
		return;
	}
	*p_action_data = (*p_action_data & ~0xFFFFu) | (uint16_t)*p_state_flags;
	attack_flag = *p_action_data & 0x402u;
	*p_action_data = (*p_action_data & ~0xFFFFu) | attack_flag;
	probe_x_8_15 = *p_action_data;
	if (attack_flag != 0u)
	{
		if (OBJECT(player)->ride_state != 0u)
		{
			if (OBJECT(player)->mode == 6u)
			{
				flip_object_x_velocity(player);
				*p_reached_edge = turn_object_to_face_left_wide(player);
				return;
			}
			if ((*p_state_flags & 0x200u) != 0u)
			{
				flip_object_x_velocity(player);
				OBJECT(player)->status &= ~0x100u;
				OBJECT(player)->angle = 0xA0u;
				*p_reached_edge = 0u;
				OBJECT(player)->direction = 5u;
				return;
			}
			*p_action_data = 0x14u;
			probe_x_8_15 = 0x14u;
			spawn_rider_group_plain(player, p_action_data, p_state_flags, p_direction, p_sprite_flags, p_sprite_attributes, p_sprite_count, p_active_flag, p_source_data, p_source_data_2);
			spawn_player_phase_group(player, p_action_data, p_state_flags, p_direction, p_sprite_flags, p_projectile_data, p_sprite_attributes, p_sprite_count, p_active_flag, p_source_data, p_source_data_2);
			OBJECT(player)->box_width = 6u;
			OBJECT(player)->box_height = 0x15u;
			OBJECT(player)->box_offset_x = 0;
			OBJECT(player)->box_offset_y = 0;
			flip_object_x_velocity(player);
			*p_reached_edge = turn_object_to_face_left_wide(player);
			return;
		}
		load_player_sprites_set_state(player, p_action_data, p_state_flags, p_direction, p_sprite_flags, p_projectile_data, p_sprite_attributes, p_sprite_count, p_active_flag, p_source_data, p_source_data_2);
		*p_direction = set_direction_down_with_check(*p_direction, player);
		flip_object_x_velocity(player);
		*p_reached_edge = turn_object_to_face_left_wide(player);
		return;
	}
	if ((*p_state_flags & 0x40u) != 0u)
	{
		OBJECT(player)->health = (OBJECT(player)->health & 0xFF00u) | 0x10u;
		*p_action_data = (*p_action_data & ~0xFFu) | 0xA0u;
		player_enter_state_six(*p_action_data, player, p_state_flags, p_direction, p_sprite_flags, p_sprite_attributes, p_sprite_count, p_active_flag, p_source_data, p_source_data_2, p_reached_edge);
		return;
	}
	if ((*p_state_flags & 1u) != 0u)
	{
		if ((*p_state_flags & 0x200u) != 0u)
		{
			if ((stage_number != 5u || (camera_stopped & 1u) != 0u) && (OBJECT(player)->terrain_flags & 0x800u) == 0u)
			{
				OBJECT(player)->angle = 0xC0u;
				*p_reached_edge = 0u;
				OBJECT(player)->direction = 6u;
				return;
			}
			OBJECT(player)->angle = 0xA0u;
			*p_reached_edge = 0u;
			OBJECT(player)->direction = 5u;
			return;
		}
		if (OBJECT(player)->angle_offset == 0u)
		{
			OBJECT(player)->x_speed = 0;
			spawn_player_group_with_direction(player, p_sprite_flags, p_sprite_attributes, p_source_data_2);
			OBJECT(player)->box_width = 6u;
			OBJECT(player)->box_height = 0xBu;
			OBJECT(player)->box_offset_x = 0;
			OBJECT(player)->box_offset_y = 0;
			if ((stage_number != 5u || (camera_stopped & 1u) != 0u) && (OBJECT(player)->terrain_flags & 0x800u) == 0u)
			{
				*p_action_data = 0x1850182u;
				probe_x_8_15 = 0x1850182u;
				rider_group_spawn_with_direction(player, p_action_data, p_state_flags, p_direction, p_sprite_flags, p_sprite_attributes, p_sprite_count, p_active_flag, p_source_data, p_source_data_2, p_reached_edge);
				OBJECT(player + 0x80u)->animations = (OBJECT(player + 0x80u)->animations & 0xFFFFFFu) | 0xC0000000u;
				OBJECT(player)->angle = 0xC0u;
				OBJECT(player)->direction = 6u;
			}
			else
			{
				*p_action_data = 0x1780175u;
				probe_x_8_15 = 0x1780175u;
				rider_group_spawn_with_direction(player, p_action_data, p_state_flags, p_direction, p_sprite_flags, p_sprite_attributes, p_sprite_count, p_active_flag, p_source_data, p_source_data_2, p_reached_edge);
				OBJECT(player + 0x80u)->animations = (OBJECT(player + 0x80u)->animations & 0xFFFFFFu) | 0xA0000000u;
				OBJECT(player)->angle = 0xA0u;
				OBJECT(player)->direction = 5u;
			}
			OBJECT(player)->mode = 6u;
			*p_reached_edge = 0u;
			OBJECT(player)->health = (OBJECT(player)->health & 0xFF00u) | 0x10u;
			return;
		}
		OBJECT(player)->health = (OBJECT(player)->health & 0xFF00u) | 0x10u;
		if ((stage_number != 5u || (camera_stopped & 1u) != 0u) && (OBJECT(player)->terrain_flags & 0x800u) == 0u)
		{
			OBJECT(player)->angle = 0xC0u;
			*p_reached_edge = 0u;
			OBJECT(player)->direction = 6u;
		}
		else
		{
			OBJECT(player)->angle = 0xA0u;
			*p_reached_edge = 0u;
			OBJECT(player)->direction = 5u;
		}
		return;
	}
	if ((*p_state_flags & 0x1000u) != 0u)
	{
		*p_state_flags = (*p_state_flags & ~0xFFu) | (probe_y_0_15 & 0xFFu);
		player_load_sprites_or_spawn(player, p_action_data, p_state_flags, p_direction, p_sprite_flags, p_projectile_data, p_sprite_attributes, p_sprite_count, p_active_flag, p_source_data, p_source_data_2);
		spawn_player_group_72_phase(player, p_action_data, p_state_flags, p_direction, p_sprite_flags, p_projectile_data, p_sprite_attributes, p_sprite_count, p_active_flag, p_source_data, p_source_data_2);
		OBJECT(player)->box_width = 6u;
		OBJECT(player)->box_height = 0x15u;
		OBJECT(player)->box_offset_x = 0;
		OBJECT(player)->box_offset_y = 0;
		OBJECT(player)->countdown_byte = 4u;
		OBJECT(player)->status |= 0x80u;
		*p_action_data = (*p_action_data & ~0xFFFFu) | 0xFE80u;
		probe_x_8_15 = *p_action_data;
		player_projectile_and_vertical_step(*p_action_data, player, p_state_flags, p_direction, p_sprite_flags, p_sprite_count, p_source_data_2, p_reached_edge);
		*p_reached_edge = turn_object_to_face_left_wide(player);
		return;
	}
	if (OBJECT(player)->mode == 6u)
	{
		OBJECT(player)->status |= 0x80u;
		*p_action_data = (*p_action_data & ~0xFFFFu) | 0xFE80u;
		probe_x_8_15 = *p_action_data;
		player_projectile_and_vertical_step(*p_action_data, player, p_state_flags, p_direction, p_sprite_flags, p_sprite_count, p_source_data_2, p_reached_edge);
		*p_reached_edge = turn_object_to_face_left_wide(player);
		return;
	}
	if ((*p_state_flags & 0x200u) != 0u)
	{
		*p_direction = set_direction_down_with_check(*p_direction, player);
		OBJECT(player)->status &= ~0x100u;
		OBJECT(player)->angle = 0xA0u;
		*p_reached_edge = 0u;
		OBJECT(player)->direction = 5u;
		return;
	}
	if (OBJECT(player)->ride_state != 0u)
	{
		*p_state_flags = (*p_state_flags & ~0xFFu) | (probe_y_0_15 & 0xFFu);
		player_load_sprites_or_spawn(player, p_action_data, p_state_flags, p_direction, p_sprite_flags, p_projectile_data, p_sprite_attributes, p_sprite_count, p_active_flag, p_source_data, p_source_data_2);
		spawn_player_group_72_phase(player, p_action_data, p_state_flags, p_direction, p_sprite_flags, p_projectile_data, p_sprite_attributes, p_sprite_count, p_active_flag, p_source_data, p_source_data_2);
		OBJECT(player)->box_width = 6u;
		OBJECT(player)->box_height = 0x15u;
		OBJECT(player)->box_offset_x = 0;
		OBJECT(player)->box_offset_y = 0;
		OBJECT(player)->countdown_byte = 4u;
		OBJECT(player)->status |= 0x80u;
	}
	else
	{
		load_player_sprites_set_state(player, p_action_data, p_state_flags, p_direction, p_sprite_flags, p_projectile_data, p_sprite_attributes, p_sprite_count, p_active_flag, p_source_data, p_source_data_2);
		*p_direction = set_direction_up_with_check(*p_direction, player);
	}
	*p_action_data = (*p_action_data & ~0xFFFFu) | 0xFE80u;
	probe_x_8_15 = *p_action_data;
	player_projectile_and_vertical_step(*p_action_data, player, p_state_flags, p_direction, p_sprite_flags, p_sprite_count, p_source_data_2, p_reached_edge);
	*p_reached_edge = turn_object_to_face_left_wide(player);
}

/* Advances the object's sprite scroll, clears its animation flags, and turns it to face left with a wide
   sprite variant. */
uint32_t turn_object_to_face_left_wide(uint32_t object)
{
	advance_sprite_scroll(object);
	OBJECT(object)->status &= ~0x101u;
	return set_object_facing_left_wide(object);
}

/* Sets the object to face left with a wide sprite variant and an extra field value. */
uint32_t set_object_facing_left_wide(uint32_t object)
{
	OBJECT(object + 0x80u)->animations = (OBJECT(object + 0x80u)->animations & 0xFFFFFFu) | 0xA0000000u;
	OBJECT(object)->angle = 0xA0u;
	OBJECT(object)->direction = 5u;
	OBJECT(object)->mode = 6u;
	OBJECT(object)->health = (OBJECT(object)->health & 0xFF00u) | 0x10u;
	return 0u;
}

/* Sets the direction to down and checks it against the object's facing, resetting the timer on a
   mismatch. */
uint32_t set_direction_down_with_check(uint32_t direction, uint32_t object)
{
	uint8_t expected_direction = 0;

	second_probe_x_0_15 = 0x10u;
	expected_direction = 0x10u;
	direction = check_facing_and_stop_x_speed(expected_direction, direction, object);
	return direction;
}

/* Runs the player phase state machine, dispatching on the action flags to spawn enemy groups, load
   sprites, update the horse rider, or transition between attack phases. */
void player_phase_state_handler(uint32_t player, uint32_t *p_flags, uint32_t *p_direction, uint32_t *p_state, uint32_t *p_colour, uint32_t *p_sprite_count, uint32_t *p_sprite_data, uint32_t *p_sound_data, uint32_t *p_sprite_table, uint32_t *p_source_data, uint32_t *p_source_data_2, uint32_t *p_rider_mounted)
{
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0;
	uint8_t attack_phase = 0;
	uint16_t status_flags = 0, facing_flags = 0, movement_flags = 0;

	if (OBJECT(player)->ride_state == 4u)
	{
		*p_flags = (*p_flags & ~0xFFu) | 0x60u;
		clamp_horse_anim_frame(*p_flags, player);
		OBJECT(player)->mode = 4u;
		OBJECT(player)->countdown_byte = 0u;
		*p_rider_mounted = apply_scroll_speed_offset(player);
		return;
	}
	*p_flags = (*p_flags & ~0xFFFFu) | OBJECT(player)->status;
	*p_direction = (*p_direction & ~0xFFFFu) | (uint16_t)*p_flags;
	probe_y_0_15 = *p_direction;
	status_flags = *p_flags & 0xE804u;
	*p_rider_mounted = 0u;
	*p_flags = (*p_flags & ~0xFFFFu) | status_flags;
	probe_x_8_15 = *p_flags;
	if (status_flags != 0u)
	{
		return;
	}
	if ((*p_direction & 0x20u) != 0u)
	{
		if ((OBJECT(player)->terrain_flags & 0x40u) == 0u || (OBJECT(player)->health & 0x10u) == 0u)
		{
			update_horse_rider_facing(player, p_flags, p_direction, p_state, p_colour, p_sprite_data, p_sound_data, p_sprite_table, p_source_data, p_source_data_2, p_rider_mounted);
			return;
		}
		OBJECT(player)->status &= ~0x20u;
		*p_flags = 0u;
		player_spawn_first_group(player, p_flags, p_direction, p_state, p_colour, p_sprite_data, p_sound_data, &ignored, &ignored_2, p_source_data_2);
		if (OBJECT(player)->ride_state != 0u)
		{
			*p_direction = (*p_direction & ~0xFFu) | (probe_y_0_15 & 0xFFu);
			player_load_sprites_or_spawn(player, p_flags, p_direction, p_state, p_colour, p_sprite_count, p_sprite_data, p_sound_data, p_sprite_table, p_source_data, p_source_data_2);
			spawn_player_group_72_phase(player, p_flags, p_direction, p_state, p_colour, p_sprite_count, p_sprite_data, p_sound_data, p_sprite_table, p_source_data, p_source_data_2);
			OBJECT(player)->box_width = 6u;
			OBJECT(player)->box_height = 0x15u;
			OBJECT(player)->box_offset_x = 0;
			OBJECT(player)->box_offset_y = 0;
			OBJECT(player)->countdown_byte = 4u;
			OBJECT(player)->status |= 0x80u;
		}
		else
		{
			load_player_sprites_set_state(player, p_flags, p_direction, p_state, p_colour, p_sprite_count, p_sprite_data, p_sound_data, p_sprite_table, p_source_data, p_source_data_2);
			*p_state = set_direction_up_with_check(*p_state, player);
		}
		*p_flags = (*p_flags & ~0xFFFFu) | 0x180u;
		probe_x_8_15 = *p_flags;
		player_projectile_and_vertical_step(*p_flags, player, p_direction, p_state, p_colour, p_sound_data, p_source_data_2, p_rider_mounted);
		*p_rider_mounted = reset_scroll_and_face_right(player);
		return;
	}
	if ((*p_direction & 0x10u) != 0u)
	{
		if ((*p_direction & 0x200u) != 0u)
		{
			return;
		}
		attack_phase = OBJECT(player)->mode;
		*p_rider_mounted = attack_phase < 4u;
		if (attack_phase == 4u)
		{
			return;
		}
		horse_rider_tick_if_dismounted(player, p_flags, &ignored_3, &ignored_4, p_colour, p_sprite_count, p_sprite_data, &ignored_5, &ignored, &ignored_2, p_source_data_2, p_rider_mounted);
		OBJECT(player)->ride_state = OBJECT(player)->start_ride_state;
		*p_flags = (*p_flags & ~0xFFFFu) | 0x14Bu;
		probe_x_8_15 = *p_flags;
		spawn_rider_group_plain(player, p_flags, &ignored_3, &ignored_4, p_colour, p_sprite_data, &ignored_5, &ignored, &ignored_2, p_source_data_2);
		*p_flags = (*p_flags & ~0xFFFFu) | 0x14Cu;
		probe_x_8_15 = *p_flags;
		rider_group_spawn_facing_left(player, p_flags, p_direction, p_state, p_colour, p_sprite_data, p_sound_data, p_sprite_table, p_source_data, p_source_data_2);
		OBJECT(player)->status &= ~0x80u;
		reset_scroll_and_face_right(player);
		OBJECT(player)->x_acceleration = 0;
		OBJECT(player)->x_speed = 0;
		*p_rider_mounted = 0u;
		OBJECT(player)->y_acceleration = 0;
		OBJECT(player)->y_speed = 0;
		return;
	}
	if ((*p_direction & 8u) != 0u)
	{
		*p_flags = (*p_flags & ~0xFFFFu) | (uint16_t)*p_direction;
		if ((*p_flags & 0x402u) != 0u)
		{
			OBJECT(player)->status &= ~0x100u;
			if (OBJECT(player)->mode != 4u)
			{
				facing_flags = *p_direction & 0x200u;
				*p_direction = (*p_direction & ~0xFFFFu) | facing_flags;
				probe_y_0_15 = *p_direction;
				if (facing_flags == 0u)
				{
					OBJECT(player + 0x80u)->animations = (OBJECT(player + 0x80u)->animations & 0xFFFFFFu) | 0x60000000u;
					spawn_player_group_with_wraparound(player, p_colour, p_sprite_data, p_source_data_2);
					*p_flags = 0x1160104u;
					probe_x_8_15 = 0x1160104u;
					rider_group_spawn_with_direction(player, p_flags, p_direction, p_state, p_colour, p_sprite_data, p_sound_data, p_sprite_table, p_source_data, p_source_data_2, p_rider_mounted);
					OBJECT(player)->mode = 4u;
				}
			}
			OBJECT(player)->angle = 0x60u;
			OBJECT(player)->direction = 3u;
			OBJECT(player)->countdown_byte = 0u;
			*p_rider_mounted = horse_rider_raise_x_speed(player);
			return;
		}
		if (OBJECT(player)->mode != 4u && (*p_direction & 0x200u) == 0u)
		{
			OBJECT(player + 0x80u)->animations = (OBJECT(player + 0x80u)->animations & 0xFFFFFFu) | 0x60000000u;
			if ((OBJECT(player)->move_flags & 1u) != 0u)
			{
				spawn_player_group_wrap_direction(player, &ignored_6, p_colour, p_sprite_data, p_source_data_2);
				OBJECT(player)->status &= ~0x100u;
				*p_flags = 0x17C017Cu;
			}
			else
			{
				spawn_player_group_from_direction(player, p_colour, p_sprite_data, p_source_data_2);
				OBJECT(player)->status &= ~0x101u;
				*p_flags = 0x1160104u;
			}
			probe_x_8_15 = *p_flags;
			rider_group_spawn_with_direction(player, p_flags, p_direction, p_state, p_colour, p_sprite_data, p_sound_data, p_sprite_table, p_source_data, p_source_data_2, p_rider_mounted);
			OBJECT(player)->mode = 4u;
			OBJECT(player)->countdown_byte = 4u;
		}
		OBJECT(player)->angle = 0x60u;
		OBJECT(player)->direction = 3u;
		OBJECT(player)->status &= ~0x100u;
		OBJECT(player)->status |= 0x80u;
		*p_flags = (*p_flags & ~0xFFFFu) | 0x180u;
		probe_x_8_15 = *p_flags;
		player_projectile_and_vertical_step(*p_flags, player, p_direction, p_state, p_colour, p_sound_data, p_source_data_2, p_rider_mounted);
		return;
	}
	*p_flags = (*p_flags & ~0xFFFFu) | (uint16_t)*p_direction;
	movement_flags = *p_flags & 0x402u;
	*p_flags = (*p_flags & ~0xFFFFu) | movement_flags;
	probe_x_8_15 = *p_flags;
	if (movement_flags != 0u)
	{
		if (OBJECT(player)->ride_state != 0u)
		{
			if (OBJECT(player)->mode == 4u)
			{
				horse_rider_raise_x_speed(player);
				*p_rider_mounted = reset_scroll_and_face_right(player);
				return;
			}
			if ((*p_direction & 0x200u) != 0u)
			{
				horse_rider_raise_x_speed(player);
				OBJECT(player)->status &= ~0x100u;
				OBJECT(player)->angle = 0x60u;
				*p_rider_mounted = 0u;
				OBJECT(player)->direction = 4u;
				return;
			}
			*p_flags = 0x14u;
			probe_x_8_15 = 0x14u;
			spawn_rider_group_plain(player, p_flags, p_direction, p_state, p_colour, p_sprite_data, p_sound_data, p_sprite_table, p_source_data, p_source_data_2);
			spawn_player_phase_group(player, p_flags, p_direction, p_state, p_colour, p_sprite_count, p_sprite_data, p_sound_data, p_sprite_table, p_source_data, p_source_data_2);
			OBJECT(player)->box_width = 6u;
			OBJECT(player)->box_height = 0x15u;
			OBJECT(player)->box_offset_x = 0;
			OBJECT(player)->box_offset_y = 0;
			horse_rider_raise_x_speed(player);
			*p_rider_mounted = reset_scroll_and_face_right(player);
			return;
		}
		load_player_sprites_set_state(player, p_flags, p_direction, p_state, p_colour, p_sprite_count, p_sprite_data, p_sound_data, p_sprite_table, p_source_data, p_source_data_2);
		*p_state = set_direction_up_with_check(*p_state, player);
		horse_rider_raise_x_speed(player);
		*p_rider_mounted = reset_scroll_and_face_right(player);
		return;
	}
	if ((*p_direction & 0x40u) != 0u)
	{
		OBJECT(player)->health &= 0xFF00u;
		*p_flags = 0x60u;
		probe_x_8_15 = 0x60u;
		player_enter_state_two(*p_flags, player, p_direction, p_state, p_colour, p_sprite_data, p_sound_data, p_sprite_table, p_source_data, p_source_data_2, p_rider_mounted);
		return;
	}
	if ((*p_direction & 1u) != 0u)
	{
		if ((*p_direction & 0x200u) != 0u)
		{
			if ((stage_number != 5u || (camera_stopped & 1u) != 0u) && (OBJECT(player)->terrain_flags & 0x800u) == 0u)
			{
				OBJECT(player)->angle = 0x40u;
				*p_rider_mounted = 0u;
				OBJECT(player)->direction = 2u;
				return;
			}
			OBJECT(player)->angle = 0x60u;
			*p_rider_mounted = 0u;
			OBJECT(player)->direction = 3u;
			return;
		}
		if (OBJECT(player)->angle_offset == 0u)
		{
			OBJECT(player)->x_speed = 0;
			spawn_player_group_with_direction(player, p_colour, p_sprite_data, p_source_data_2);
			OBJECT(player)->box_width = 6u;
			OBJECT(player)->box_height = 0xBu;
			OBJECT(player)->box_offset_x = 0;
			OBJECT(player)->box_offset_y = 0;
			if ((stage_number != 5u || (camera_stopped & 1u) != 0u) && (OBJECT(player)->terrain_flags & 0x800u) == 0u)
			{
				*p_flags = 0x1850182u;
				probe_x_8_15 = 0x1850182u;
				rider_group_spawn_with_direction(player, p_flags, p_direction, p_state, p_colour, p_sprite_data, p_sound_data, p_sprite_table, p_source_data, p_source_data_2, p_rider_mounted);
				OBJECT(player + 0x80u)->animations = (OBJECT(player + 0x80u)->animations & 0xFFFFFFu) | 0x40000000u;
				OBJECT(player)->angle = 0x40u;
				OBJECT(player)->direction = 2u;
			}
			else
			{
				*p_flags = 0x1780175u;
				probe_x_8_15 = 0x1780175u;
				rider_group_spawn_with_direction(player, p_flags, p_direction, p_state, p_colour, p_sprite_data, p_sound_data, p_sprite_table, p_source_data, p_source_data_2, p_rider_mounted);
				OBJECT(player + 0x80u)->animations = (OBJECT(player + 0x80u)->animations & 0xFFFFFFu) | 0x60000000u;
				OBJECT(player)->angle = 0x60u;
				OBJECT(player)->direction = 3u;
			}
			OBJECT(player)->mode = 4u;
			*p_rider_mounted = 0u;
			OBJECT(player)->health &= 0xFF00u;
			return;
		}
		OBJECT(player)->health &= 0xFF00u;
		if ((stage_number != 5u || (camera_stopped & 1u) != 0u) && (OBJECT(player)->terrain_flags & 0x800u) == 0u)
		{
			OBJECT(player)->angle = 0x40u;
			*p_rider_mounted = 0u;
			OBJECT(player)->direction = 2u;
		}
		else
		{
			OBJECT(player)->angle = 0x60u;
			*p_rider_mounted = 0u;
			OBJECT(player)->direction = 3u;
		}
		return;
	}
	if ((*p_direction & 0x1000u) != 0u)
	{
		*p_direction = (*p_direction & ~0xFFu) | (probe_y_0_15 & 0xFFu);
		player_load_sprites_or_spawn(player, p_flags, p_direction, p_state, p_colour, p_sprite_count, p_sprite_data, p_sound_data, p_sprite_table, p_source_data, p_source_data_2);
		spawn_player_group_72_phase(player, p_flags, p_direction, p_state, p_colour, p_sprite_count, p_sprite_data, p_sound_data, p_sprite_table, p_source_data, p_source_data_2);
		OBJECT(player)->box_width = 6u;
		OBJECT(player)->box_height = 0x15u;
		OBJECT(player)->box_offset_x = 0;
		OBJECT(player)->box_offset_y = 0;
		OBJECT(player)->countdown_byte = 4u;
		OBJECT(player)->status |= 0x80u;
		*p_flags = (*p_flags & ~0xFFFFu) | 0x180u;
		probe_x_8_15 = *p_flags;
		player_projectile_and_vertical_step(*p_flags, player, p_direction, p_state, p_colour, p_sound_data, p_source_data_2, p_rider_mounted);
		*p_rider_mounted = reset_scroll_and_face_right(player);
		return;
	}
	if (OBJECT(player)->mode == 4u)
	{
		OBJECT(player)->status |= 0x80u;
		*p_flags = (*p_flags & ~0xFFFFu) | 0x180u;
		probe_x_8_15 = *p_flags;
		player_projectile_and_vertical_step(*p_flags, player, p_direction, p_state, p_colour, p_sound_data, p_source_data_2, p_rider_mounted);
		*p_rider_mounted = reset_scroll_and_face_right(player);
		return;
	}
	if ((*p_direction & 0x200u) != 0u)
	{
		*p_state = set_direction_up_with_check(*p_state, player);
		OBJECT(player)->status &= ~0x100u;
		OBJECT(player)->angle = 0x60u;
		*p_rider_mounted = 0u;
		OBJECT(player)->direction = 4u;
		return;
	}
	if (OBJECT(player)->ride_state != 0u)
	{
		*p_direction = (*p_direction & ~0xFFu) | (probe_y_0_15 & 0xFFu);
		player_load_sprites_or_spawn(player, p_flags, p_direction, p_state, p_colour, p_sprite_count, p_sprite_data, p_sound_data, p_sprite_table, p_source_data, p_source_data_2);
		spawn_player_group_72_phase(player, p_flags, p_direction, p_state, p_colour, p_sprite_count, p_sprite_data, p_sound_data, p_sprite_table, p_source_data, p_source_data_2);
		OBJECT(player)->box_width = 6u;
		OBJECT(player)->box_height = 0x15u;
		OBJECT(player)->box_offset_x = 0;
		OBJECT(player)->box_offset_y = 0;
		OBJECT(player)->countdown_byte = 4u;
		OBJECT(player)->status |= 0x80u;
	}
	else
	{
		load_player_sprites_set_state(player, p_flags, p_direction, p_state, p_colour, p_sprite_count, p_sprite_data, p_sound_data, p_sprite_table, p_source_data, p_source_data_2);
		*p_state = set_direction_up_with_check(*p_state, player);
	}
	*p_flags = (*p_flags & ~0xFFFFu) | 0x180u;
	probe_x_8_15 = *p_flags;
	player_projectile_and_vertical_step(*p_flags, player, p_direction, p_state, p_colour, p_sound_data, p_source_data_2, p_rider_mounted);
	*p_rider_mounted = reset_scroll_and_face_right(player);
}

/* Advances the sprite scroll, clears the object's animation flags, and sets it to face right with a wide
   sprite. */
uint32_t reset_scroll_and_face_right(uint32_t object)
{
	advance_sprite_scroll(object);
	OBJECT(object)->status &= ~0x101u;
	return set_object_facing_right_wide(object);
}

/* Sets the object to face right with a wide sprite variant and clears the extra field. */
uint32_t set_object_facing_right_wide(uint32_t object)
{
	OBJECT(object + 0x80u)->animations = (OBJECT(object + 0x80u)->animations & 0xFFFFFFu) | 0x60000000u;
	OBJECT(object)->angle = 0x60u;
	OBJECT(object)->direction = 3u;
	OBJECT(object)->mode = 4u;
	OBJECT(object)->health &= 0xFF00u;
	return 0u;
}

/* Sets the direction to up and checks it against the object's facing, resetting the timer on a mismatch. */
uint32_t set_direction_up_with_check(uint32_t direction, uint32_t object)
{
	uint8_t expected_direction = 0;

	second_probe_x_0_15 = 0u;
	expected_direction = 0u;
	direction = check_facing_and_stop_x_speed(expected_direction, direction, object);
	return direction;
}

/* Picks a sprite animation offset and row height from the sprite's flags and writes them back. */
void set_sprite_size_and_offset(uint32_t *p_animation_offset, uint32_t *p_size_and_flags)
{
	uint16_t animation_offset = (uint16_t)*p_animation_offset;
	uint16_t size_and_flags = 0;
	uint32_t row_height = 0;

	if ((animation_offset & 0x2000u) != 0u)
	{
		size_and_flags = 0x20u;
		row_height = 0u;
		probe_x_8_15 = 0u;
	}
	else if ((animation_offset & 1u) != 0u)
	{
		size_and_flags = 0x20u;
		row_height = 0x32u;
		probe_x_8_15 = 0x32u;
	}
	else if ((animation_offset & 0x402u) != 0u)
	{
		size_and_flags = 0x1Au;
		row_height = 0x34u;
		probe_x_8_15 = 0x34u;
	}
	else
	{
		size_and_flags = 0x20u;
		row_height = 0x2Fu;
		probe_x_8_15 = 0x2Fu;
	}
	*p_animation_offset = row_height;
	*p_size_and_flags = (*p_size_and_flags & 0xFFFF0000u) | size_and_flags;
}

/* Steps the horse rider through its states, entering the scene, spawning its player group, or
   transitioning phases based on the state flags. */
void horse_rider_advance_state(uint32_t horse_rider, uint32_t *p_state_flags, uint32_t *p_sprite_index, uint32_t *p_sprite_count, uint32_t *p_sprite_attributes, uint32_t *p_animation_link, uint32_t *p_active_flag, uint32_t *p_object_slot, uint32_t *p_source_data, uint32_t *p_source_data_2, uint32_t *p_spawn_data, uint32_t *p_carry)
{
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0;

	*p_state_flags = (*p_state_flags & ~0xFFFFu) | OBJECT(horse_rider)->status;
	if ((*p_state_flags & 0x2000u) != 0u)
	{
		horse_rider_enter_state(horse_rider, p_state_flags, p_sprite_index, p_sprite_count, p_sprite_attributes, p_animation_link, p_active_flag, p_object_slot, p_source_data, p_source_data_2, p_spawn_data, p_carry);
		return;
	}
	*p_carry = 0u;
	if ((uint8_t)(OBJECT(horse_rider)->health >> 8u) != 0u)
	{
		probe_x_8_15 = *p_state_flags;
		return;
	}
	OBJECT(horse_rider)->status &= ~0x300u;
	OBJECT(horse_rider)->angle_offset = 0u;
	OBJECT(horse_rider)->ride_state = 0u;
	if ((*p_state_flags & 1u) != 0u)
	{
		if ((OBJECT(horse_rider)->controls & 0xFu) == 8u)
		{
			OBJECT(horse_rider)->status &= ~1u;
			advance_sprite_scroll(horse_rider);
			player_spawn_phase_transition(horse_rider, p_state_flags, p_sprite_index, p_sprite_count, p_sprite_attributes, p_animation_link, p_active_flag, p_object_slot, p_source_data, p_source_data_2, p_spawn_data, p_carry);
			return;
		}
		OBJECT(horse_rider)->status &= ~1u;
		advance_sprite_scroll(horse_rider);
		rider_spawn_with_facing(horse_rider, p_state_flags, &ignored_3, &ignored_4, p_sprite_attributes, p_active_flag, &ignored_5, &ignored, &ignored_2, p_spawn_data);
		horse_rider_load_sprites(horse_rider, p_state_flags, p_animation_link, &ignored, &ignored_2, p_spawn_data);
		select_rider_group_facing_direction(horse_rider, p_state_flags, p_sprite_index, p_sprite_count, p_sprite_attributes, p_active_flag, p_object_slot, p_source_data, p_source_data_2, p_spawn_data);
		OBJECT(horse_rider + 0x80u)->y_fraction = 0x78u;
		OBJECT(horse_rider)->sub_step = 0u;
		OBJECT(horse_rider)->ride_state = 0u;
		*p_carry = 0u;
		OBJECT(horse_rider)->mode = 0u;
		skip_horse_rider_substate();
		return;
	}
	if ((*p_state_flags & 0x402u) == 0u)
	{
		OBJECT(horse_rider)->status &= ~1u;
		advance_sprite_scroll(horse_rider);
		rider_spawn_with_facing(horse_rider, p_state_flags, &ignored_3, &ignored_4, p_sprite_attributes, p_active_flag, &ignored_5, &ignored, &ignored_2, p_spawn_data);
		horse_rider_load_sprites(horse_rider, p_state_flags, p_animation_link, &ignored, &ignored_2, p_spawn_data);
		select_rider_group_facing_direction(horse_rider, p_state_flags, p_sprite_index, p_sprite_count, p_sprite_attributes, p_active_flag, p_object_slot, p_source_data, p_source_data_2, p_spawn_data);
		OBJECT(horse_rider + 0x80u)->y_fraction = 0x78u;
		OBJECT(horse_rider)->sub_step = 0u;
		OBJECT(horse_rider)->ride_state = 0u;
		*p_carry = 0u;
		OBJECT(horse_rider)->mode = 0u;
		skip_horse_rider_substate();
		return;
	}
	player_group_spawner(horse_rider, p_state_flags, &ignored_3, &ignored_4, p_sprite_attributes, p_active_flag, &ignored_5, &ignored, &ignored_2, p_spawn_data, p_carry);
	advance_sprite_scroll(horse_rider);
	horse_rider_load_sprites(horse_rider, p_state_flags, p_animation_link, &ignored, &ignored_2, p_spawn_data);
	select_rider_group_facing_direction(horse_rider, p_state_flags, p_sprite_index, p_sprite_count, p_sprite_attributes, p_active_flag, p_object_slot, p_source_data, p_source_data_2, p_spawn_data);
	OBJECT(horse_rider + 0x80u)->y_fraction = 0x78u;
	OBJECT(horse_rider)->sub_step = 0u;
	OBJECT(horse_rider)->ride_state = 0u;
	*p_carry = 0u;
	OBJECT(horse_rider)->mode = 0u;
	skip_horse_rider_substate();
}

/* Enters the horse rider into the scene, clearing state flags, loading sprites, and spawning the player
   group. */
void horse_rider_enter_state(uint32_t horse_rider, uint32_t *p_sprite_index, uint32_t *p_sprite_flags, uint32_t *p_count, uint32_t *p_count_3, uint32_t *p_spawn_result, uint32_t *p_active_flag, uint32_t *p_object_slot, uint32_t *p_source_data, uint32_t *p_source_data_2, uint32_t *p_spawn_data, uint32_t *p_carry)
{
	uint32_t ignored = 0, ignored_2 = 0;

	OBJECT(horse_rider)->status &= ~0x301u;
	OBJECT(horse_rider)->angle_offset = 0u;
	OBJECT(horse_rider)->ride_state = 0u;
	horse_rider_load_sprites(horse_rider, p_sprite_index, p_spawn_result, &ignored, &ignored_2, p_spawn_data);
	select_rider_group_facing_direction(horse_rider, p_sprite_index, p_sprite_flags, p_count, p_count_3, p_active_flag, p_object_slot, p_source_data, p_source_data_2, p_spawn_data);
	OBJECT(horse_rider + 0x80u)->y_fraction = 0x78u;
	OBJECT(horse_rider)->sub_step = 0u;
	OBJECT(horse_rider)->ride_state = 0u;
	*p_carry = 0u;
	OBJECT(horse_rider)->mode = 0u;
	skip_horse_rider_substate();
}

/* Updates the player's phase timer, applies movement speed and direction to the sub-object, then spawns
   a player group from the table or from a fixed data table depending on the phase flag. */
void player_update_phase(uint32_t player, uint32_t *p_sprite_index, uint32_t *p_y_position, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_count_3, uint32_t *p_active_flag, uint32_t *p_source_data, uint32_t *p_source_data_2, uint32_t *p_object_slot, uint32_t *p_carry)
{
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, object = 0, table_entry_address = 0;
	uint8_t phase_state = 0;

	object = OBJECT(player + 0x80u)->target;
	phase_state = OBJECT(object)->state;
	*p_carry = phase_state < 2u;
	if (phase_state == 2u)
	{
		OBJECT(player)->status &= ~0x200u;
		*p_sprite_index = (*p_sprite_index & ~0xFFu) | OBJECT(player + 0x80u)->sub_step;
		OBJECT(player)->angle += *p_sprite_index;
		OBJECT(player + 0x80u)->animations = (OBJECT(player + 0x80u)->animations & 0xFFFFFFu) | (((uint8_t)(OBJECT(player + 0x80u)->animations >> 24u) + *p_sprite_index & 0xFFu) << 24u);
		*p_sprite_index = (*p_sprite_index & ~0xFFu) | OBJECT(player + 0x80u)->step;
		if ((uint8_t)*p_sprite_index == (uint8_t)(OBJECT(player + 0x80u)->animations >> 24u))
			OBJECT(player + 0x80u)->sub_step = 0u;
		*p_sprite_index = (*p_sprite_index & ~0xFFu) | (uint8_t)(OBJECT(player + 0x80u)->animations >> 24u);
		OBJECT(object)->angle = *p_sprite_index;
		OBJECT(object + 0x80u)->angle = *p_sprite_index;
		OBJECT(object + 0x100u)->angle = *p_sprite_index;
		OBJECT(object)->animation = 0u;
		OBJECT(object)->animation_flags = 0u;
		*p_sprite_index = (*p_sprite_index & ~0xFFu) | (uint8_t)OBJECT(player + 0x80u)->y_acceleration;
		*p_sprite_index = *p_sprite_index & ~0xFFFCu;
		*p_y_position = m68k_shift(M68K_LSL, 1u, (uint8_t)*p_sprite_index, 0u, 8);
		OBJECT(object)->delay_byte = *p_y_position;
		*p_sprite_index = (*p_sprite_index & ~0xFFu) | OBJECT(player)->controls;
		if ((*p_sprite_index & 0x10u) == 0u)
			spawn_player_group_with_phase_data(player, p_sprite_index, p_y_position, p_sprite_flags, p_sprite_attributes, p_count_3, p_active_flag, p_source_data, p_source_data_2, p_object_slot, p_carry);
		else
		{
			OBJECT(object)->state++;
			OBJECT(player)->status |= 0x200u;
			*p_sprite_index = (*p_sprite_index & ~0xFFu) | (uint8_t)(OBJECT(player + 0x80u)->animations >> 24u);
			*p_sprite_index = (*p_sprite_index & ~0xFFu) | ((uint8_t)*p_sprite_index >> 2);
			*p_sprite_index = *p_sprite_index & ~0xFFC3u;
			table_entry_address = player_first_group_angle_poses_ADDRESS + (uint16_t)*p_sprite_index;
			*p_sprite_index = (*p_sprite_index & ~0xFFFFu) | PLAYER_ANGLE_POSE(table_entry_address)->flags;
			set_sprite_flip_priority(*p_sprite_index, player);
			*p_sprite_index = (*p_sprite_index & ~0xFFFFu) | PLAYER_ANGLE_POSE(table_entry_address)->sprite;
			player_spawn_first_group(player, p_sprite_index, p_y_position, &ignored, p_sprite_attributes, p_count_3, &ignored_2, &ignored_3, &ignored_4, p_object_slot);
			rider_group_spawn_facing_right(player, p_sprite_index, p_sprite_flags, p_sprite_attributes, p_count_3, p_active_flag, p_source_data, p_source_data_2, p_object_slot, p_carry);
			OBJECT(player)->sub_step++;
			*p_carry = 0u;
			OBJECT(player)->delay_byte = 4u;
		}
	}
}

/* While the sprite's health high byte is zero and its target object is in state 2, advances the sprite's
   angle by its substep, copies the angle to the target's three objects, sets the target's delay_byte
   from y_acceleration, and counts down the sprite's own delay_byte and substep. */
void update_sprite_frame_timer(uint32_t sprite, uint32_t *p_animation_offset, uint32_t *p_carry)
{
	uint8_t animations = 0, sub_step = 0;
	uint16_t y_acceleration_mask = 0;
	uint32_t object = 0;
	uint8_t target_state = 0, delay_byte = 0, sub_step_2 = 0;

	*p_carry = 0u;
	if ((uint8_t)(OBJECT(sprite)->health >> 8u) == 0u)
	{
		OBJECT(sprite)->status &= ~0x200u;
		object = OBJECT(sprite + 0x80u)->target;
		target_state = OBJECT(object)->state;
		*p_carry = target_state < 2u;
		if (target_state == 2u)
		{
			sub_step = OBJECT(sprite + 0x80u)->sub_step;
			OBJECT(sprite)->angle += sub_step;
			OBJECT(sprite + 0x80u)->animations = (OBJECT(sprite + 0x80u)->animations & 0xFFFFFFu) | (((uint8_t)(OBJECT(sprite + 0x80u)->animations >> 24u) + sub_step & 0xFFu) << 24u);
			if (OBJECT(sprite + 0x80u)->step == (uint8_t)(OBJECT(sprite + 0x80u)->animations >> 24u))
				OBJECT(sprite + 0x80u)->sub_step = 0u;
			animations = (uint8_t)(OBJECT(sprite + 0x80u)->animations >> 24u);
			OBJECT(object)->angle = animations;
			OBJECT(object + 0x80u)->angle = animations;
			OBJECT(object + 0x100u)->angle = animations;
			OBJECT(object)->animation = 0u;
			OBJECT(object)->animation_flags = 0u;
			y_acceleration_mask = (uint8_t)OBJECT(sprite + 0x80u)->y_acceleration & 3u;
			probe_x_8_15 = y_acceleration_mask;
			*p_animation_offset = m68k_shift(M68K_LSL, 1u, y_acceleration_mask, 0u, 8);
			probe_y_0_15 = *p_animation_offset;
			OBJECT(object)->delay_byte = *p_animation_offset;
			delay_byte = OBJECT(sprite)->delay_byte;
			*p_carry = delay_byte == 0u;
			OBJECT(sprite)->delay_byte = delay_byte - 1u;
			if (delay_byte == 1u)
			{
				sub_step_2 = OBJECT(sprite)->sub_step;
				*p_carry = sub_step_2 == 0u;
				OBJECT(sprite)->sub_step = sub_step_2 - 1u;
			}
		}
	}
}

/* Resets a sprite's frame timer to forty-eight and its secondary timer to thirteen. */
void reset_sprite_frame_timers(uint32_t sprite)
{
	OBJECT(sprite)->sub_step = 0xDu;
	OBJECT(sprite)->delay_byte = 0x30u;
}

/* Counts down the sprite's delay_byte and advances its substep when the delay runs out. */
void decrement_sprite_frame_timer(uint32_t sprite)
{
	uint8_t delay_byte = 0;

	delay_byte = OBJECT(sprite)->delay_byte;
	OBJECT(sprite)->delay_byte = delay_byte - 1u;
	if (delay_byte == 1u)
		OBJECT(sprite)->sub_step++;
}

/* Sets a sprite's frame timer to sixteen and increments its secondary timer by one. */
void set_sprite_frame_timer_short(uint32_t sprite)
{
	OBJECT(sprite)->delay_byte = 0x10u;
	OBJECT(sprite)->sub_step++;
}

/* Decrements the player's spawn countdown; when it reaches zero, spawns a new player group facing right
   and advances the player's group counter. */
void player_group_spawn_next(uint32_t player, uint32_t *p_y_position, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_active_flag, uint32_t *p_source_data_2, uint32_t *p_object_slot)
{
	uint32_t ignored_7 = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0, sprite_index = 0;
	uint8_t delay_byte = 0;

	delay_byte = OBJECT(player)->delay_byte;
	OBJECT(player)->delay_byte = delay_byte - 1u;
	if (delay_byte != 1u)
		set_player_default_state();
	else
	{
		OBJECT(player)->sub_step++;
		sprite_index = 0x35u;
		if (OBJECT(player)->kind == 3u && stage_number == 4u)
			sprite_index = 0x76u;
		player_spawn_first_group(player, &sprite_index, p_y_position, &ignored, p_sprite_attributes, &ignored_2, &ignored_3, &ignored_4, &ignored_5, p_object_slot);
		rider_group_spawn_facing_right(player, &ignored_6, p_sprite_flags, p_sprite_attributes, &ignored_2, p_active_flag, &ignored_4, p_source_data_2, p_object_slot, &ignored_7);
	}
}

/* Waits while the object's health high byte is nonzero; once it is zero, sets delay_byte to 32 and
   advances substep. */
void start_object_delay(uint32_t object)
{
	if ((uint8_t)(OBJECT(object)->health >> 8u) != 0u)
	{
		set_player_default_state();
		return;
	}
	OBJECT(object)->delay_byte = 0x20u;
	OBJECT(object)->sub_step++;
}

/* Counts down the object's delay_byte each frame; when it runs out, sets rider_timer_expired and
   advances substep. */
void tick_rider_timer_countdown(uint32_t object)
{
	uint8_t delay_byte = 0;

	delay_byte = OBJECT(object)->delay_byte;
	OBJECT(object)->delay_byte = delay_byte - 1u;
	if (delay_byte != 1u)
	{
		set_player_default_state();
		return;
	}
	rider_timer_expired = 1u;
	OBJECT(object)->sub_step++;
	set_player_default_state();
}

/* Empty function; does nothing. */
void set_player_default_state(void)
{
}

/* Looks up the sound for the object's kind in the player_sounds table and queues it. */
void play_player_sounds_table(uint32_t object)
{
	uint8_t sound_byte = 0;

	sound_byte = TABLE16(player_sounds, (uint32_t)(int16_t)((uint32_t)(int8_t)OBJECT(object)->kind << 1));
	queue_or_play_sound(sound_byte, 0u);
}

/* When the object's script_position has bit 5 set and its status (or counter 3) allows it, picks an
   action table from its move_flags and runs run_object_action_dispatch with the object's controls. */
void dispatch_object_action_from_script_flag(uint32_t *p_buttons, uint32_t *p_fire_state, uint32_t *p_shot_data, uint32_t *p_extra, uint32_t *p_extra2, uint32_t *p_extra3, uint32_t *p_object, uint32_t *p_extra4, uint32_t *p_extra5)
{
	uint32_t ignored_3 = 0;
	uint32_t action_table = 0, ignored = 0, ignored_2 = 0;
	uint16_t status_bits = 0;

	if (OBJECT(*p_object)->counter == 3u)
	{
		*p_buttons = (*p_buttons & ~0xFFu) | OBJECT(*p_object)->script_position;
		if ((*p_buttons & 0x20u) == 0u)
		{
			return;
		}
		OBJECT(*p_object)->mode = 0u;
		OBJECT(*p_object)->status &= 0xB3FDu;
	}
	else
	{
		*p_buttons = (*p_buttons & ~0xFFFFu) | OBJECT(*p_object)->status;
		status_bits = *p_buttons & 0xCC06u;
		*p_buttons = (*p_buttons & ~0xFFFFu) | status_bits;
		if (status_bits != 0u || (section_flags & 0x80u) != 0u)
		{
			return;
		}
		*p_buttons = (*p_buttons & ~0xFFu) | OBJECT(*p_object)->script_position;
		if ((*p_buttons & 0x20u) == 0u)
		{
			return;
		}
	}
	if ((OBJECT(*p_object)->ride_state == 4u || OBJECT(*p_object)->angle_offset != 0u) && (OBJECT(*p_object)->status & 0x200u) != 0u)
	{
		return;
	}
	if ((OBJECT(*p_object)->move_flags & 0x10u) != 0u)
	{
		action_table = code_table_054ba6_ADDRESS;
		*p_buttons = (*p_buttons & ~0xFFu) | OBJECT(*p_object)->controls;
		run_object_action_dispatch(action_table, p_buttons, p_fire_state, p_shot_data, p_extra, p_extra2, &ignored, p_extra3, p_object, &ignored_2, p_extra4, p_extra5, &ignored_3);
		return;
	}
	if ((OBJECT(*p_object)->move_flags & 0x20u) == 0u)
	{
		action_table = code_table_054b66_ADDRESS;
		*p_buttons = (*p_buttons & ~0xFFu) | OBJECT(*p_object)->controls;
		run_object_action_dispatch(action_table, p_buttons, p_fire_state, p_shot_data, p_extra, p_extra2, &ignored, p_extra3, p_object, &ignored_2, p_extra4, p_extra5, &ignored_3);
		return;
	}
	action_table = code_table_054be6_ADDRESS;
	*p_buttons = (*p_buttons & ~0xFFu) | OBJECT(*p_object)->controls;
	run_object_action_dispatch(action_table, p_buttons, p_fire_state, p_shot_data, p_extra, p_extra2, &ignored, p_extra3, p_object, &ignored_2, p_extra4, p_extra5, &ignored_3);
}

/* Reads the object's action byte from the action table and dispatches to the matching handler, passing
   through the object, sprite data and carry. */
void run_object_action_dispatch(uint32_t action_table, uint32_t *p_state_word, uint32_t *p_action_word, uint32_t *p_scroll_flags, uint32_t *p_sprite_index, uint32_t *p_sprite_flags, uint32_t *p_sprite_count, uint32_t *p_sprite_attributes, uint32_t *p_object, uint32_t *p_object_slot, uint32_t *p_tile_data_table, uint32_t *p_tile_pattern_table, uint32_t *p_carry)
{
	for (;;)
	{
		*p_state_word = *p_state_word & ~0xFFF0u;
		*p_carry = (uint16_t)*p_state_word >> 14;
		*p_state_word = (*p_state_word & ~0xFFFFu) | (uint16_t)(*p_state_word << 2);
		action_table = mem_read32(action_table + (uint16_t)*p_state_word);
		switch (action_table)
		{
		case run_horse_rider_state_handler_ADDRESS:
			run_horse_rider_state_handler(p_state_word, p_action_word, p_scroll_flags, p_sprite_index, p_sprite_flags, p_sprite_count, p_sprite_attributes, p_object, p_object_slot, p_tile_data_table, p_tile_pattern_table, p_carry);
			return;
		case player_update_state_ADDRESS:
			probe_x_8_15 = *p_state_word;
			player_update_state(p_state_word, p_action_word, p_scroll_flags, p_sprite_index, p_sprite_flags, p_sprite_count, p_sprite_attributes, p_object, p_object_slot, p_tile_data_table, p_tile_pattern_table, p_carry);
			return;
		case player_spawn_group_entry_ADDRESS:
			player_spawn_group_entry(p_state_word, p_action_word, p_scroll_flags, p_sprite_index, p_sprite_flags, p_sprite_count, p_sprite_attributes, p_object, p_object_slot, p_tile_data_table, p_tile_pattern_table, p_carry);
			return;
		case update_player_state_ADDRESS:
			probe_x_8_15 = *p_state_word;
			update_player_state(p_state_word, p_action_word, p_scroll_flags, p_sprite_index, p_sprite_flags, p_sprite_count, p_sprite_attributes, p_object, p_object_slot, p_tile_data_table, p_tile_pattern_table, p_carry);
			return;
		case player_spawn_group_with_action_ADDRESS:
			*p_action_word = probe_y_0_15 & 0xFFu;
			player_spawn_group_with_action(p_state_word, p_action_word, p_scroll_flags, p_sprite_index, p_sprite_flags, p_sprite_count, p_sprite_attributes, p_object, p_object_slot, p_tile_data_table, p_tile_pattern_table, p_carry);
			return;
		case player_spawn_first_group_with_action_ADDRESS:
			*p_action_word = (*p_action_word & ~0xFFu) | (probe_y_0_15 & 0xFFu);
			player_spawn_first_group_with_action(p_state_word, p_action_word, p_scroll_flags, p_sprite_index, p_sprite_flags, p_sprite_count, p_sprite_attributes, p_object, p_object_slot, p_tile_data_table, p_tile_pattern_table, p_carry);
			return;
		case player_spawn_mounted_or_foot_group_ADDRESS:
			player_spawn_mounted_or_foot_group(p_state_word, p_action_word, p_scroll_flags, p_sprite_index, p_sprite_flags, p_sprite_count, p_sprite_attributes, p_object, p_object_slot, p_tile_data_table, p_tile_pattern_table, p_carry);
			return;
		case player_spawn_secondary_group_ADDRESS:
			player_spawn_secondary_group(p_state_word, p_action_word, p_scroll_flags, p_sprite_index, p_sprite_flags, p_sprite_count, p_sprite_attributes, p_object, p_object_slot, p_tile_data_table, p_tile_pattern_table, p_carry);
			return;
		case player_enter_attack_state_ADDRESS:
			player_enter_attack_state(p_state_word, p_action_word, p_scroll_flags, p_sprite_index, p_sprite_flags, p_sprite_count, p_sprite_attributes, p_object, p_object_slot, p_tile_data_table, p_tile_pattern_table, p_carry);
			return;
		case update_horse_rider_mount_ADDRESS:
			probe_x_8_15 = *p_state_word;
			update_horse_rider_mount(p_state_word, p_action_word, p_scroll_flags, p_sprite_index, p_sprite_flags, p_sprite_count, p_sprite_attributes, p_object, p_object_slot, p_tile_data_table, p_tile_pattern_table, p_carry);
			return;
		case update_player_group_with_screen_trigger_ADDRESS:
			probe_x_8_15 = *p_state_word;
			update_player_group_with_screen_trigger(p_state_word, p_action_word, p_scroll_flags, p_sprite_index, p_sprite_flags, p_sprite_count, p_sprite_attributes, p_object, p_object_slot, p_tile_data_table, p_tile_pattern_table, p_carry);
			return;
		case update_player_group_variant_with_linked_ADDRESS:
			update_player_group_variant_with_linked(p_state_word, p_action_word, p_scroll_flags, p_sprite_index, p_sprite_flags, p_sprite_count, p_sprite_attributes, p_object, p_object_slot, p_tile_data_table, p_tile_pattern_table, p_carry);
			return;
		case handle_horse_rider_frame_ADDRESS:
			handle_horse_rider_frame(*p_object, p_state_word, p_action_word, p_scroll_flags, p_sprite_index, p_sprite_flags, p_sprite_count, p_sprite_attributes, p_object_slot, p_tile_data_table, p_tile_pattern_table, p_carry);
			return;
		case horse_rider_update_state_ADDRESS:
			horse_rider_update_state(*p_object, p_state_word, p_action_word, p_scroll_flags, p_sprite_index, p_sprite_flags, p_sprite_count, p_sprite_attributes, p_object_slot, p_tile_data_table, p_tile_pattern_table, p_carry);
			return;
		case player_horse_rider_action_ADDRESS:
			player_horse_rider_action(*p_object, p_state_word, p_action_word, p_scroll_flags, p_sprite_index, p_sprite_flags, p_sprite_count, p_sprite_attributes, p_object_slot, p_tile_data_table, p_tile_pattern_table, p_carry);
			return;
		case player_rider_combat_update_ADDRESS:
			player_rider_combat_update(*p_object, p_state_word, p_action_word, p_scroll_flags, p_sprite_index, p_sprite_flags, p_sprite_count, p_sprite_attributes, p_object_slot, p_tile_data_table, p_tile_pattern_table, p_carry);
			return;
		case player_update_state_machine_ADDRESS:
			player_update_state_machine(*p_object, p_state_word, p_action_word, p_scroll_flags, p_sprite_index, p_sprite_flags, p_sprite_count, p_sprite_attributes, p_object_slot, p_tile_data_table, p_tile_pattern_table, p_carry);
			return;
		case player_horse_rider_update_ADDRESS:
			player_horse_rider_update(*p_object, p_state_word, p_action_word, p_scroll_flags, p_sprite_index, p_sprite_flags, p_sprite_count, p_sprite_attributes, p_object_slot, p_tile_data_table, p_tile_pattern_table, p_carry);
			return;
		case player_battle_phase_handler_ADDRESS:
			player_battle_phase_handler(*p_object, p_state_word, p_action_word, p_scroll_flags, p_sprite_index, p_sprite_flags, p_sprite_count, p_sprite_attributes, p_object_slot, p_tile_data_table, p_tile_pattern_table, p_carry);
			return;
		case player_battle_state_handler_ADDRESS:
			player_battle_state_handler(*p_object, p_state_word, p_action_word, p_scroll_flags, p_sprite_index, p_sprite_flags, p_sprite_count, p_sprite_attributes, p_object_slot, p_tile_data_table, p_tile_pattern_table, p_carry);
			return;
		case player_phase_state_handler_ADDRESS:
			player_phase_state_handler(*p_object, p_state_word, p_action_word, p_scroll_flags, p_sprite_index, p_sprite_flags, p_sprite_count, p_sprite_attributes, p_object_slot, p_tile_data_table, p_tile_pattern_table, p_carry);
			return;
		case horse_rider_clear_active_flag_ADDRESS:
			probe_x_8_15 = *p_state_word;
			horse_rider_clear_active_flag(*p_object, p_state_word, p_action_word, p_scroll_flags, p_sprite_index, p_sprite_flags, p_sprite_count, p_sprite_attributes, p_object_slot, p_tile_data_table, p_tile_pattern_table, p_carry);
			return;
		case skip_horse_rider_action_state_noop_ADDRESS:
			probe_x_8_15 = *p_state_word;
			skip_horse_rider_action_state_noop();
			return;
		case horse_rider_update_if_idle_ADDRESS:
			probe_x_8_15 = *p_state_word;
			horse_rider_update_if_idle(*p_object, p_state_word, p_action_word, p_scroll_flags, p_sprite_index, p_sprite_flags, p_sprite_count, p_sprite_attributes, p_object_slot, p_tile_data_table, p_tile_pattern_table, p_carry);
			return;
		case update_horse_rider_timers_ADDRESS:
			probe_x_8_15 = *p_state_word;
			update_horse_rider_timers(*p_object, p_state_word, p_action_word, p_scroll_flags, p_sprite_index, p_sprite_flags, p_sprite_count, p_sprite_attributes, p_object_slot, p_tile_data_table, p_tile_pattern_table, p_carry);
			return;
		case horse_rider_process_state_ADDRESS:
			probe_x_8_15 = *p_state_word;
			horse_rider_process_state(*p_object, p_state_word, p_action_word, p_scroll_flags, p_sprite_index, p_sprite_flags, p_sprite_count, p_sprite_attributes, p_object_slot, p_tile_data_table, p_tile_pattern_table, p_carry);
			return;
		case player_increment_wave_and_spawn_ADDRESS:
			probe_x_8_15 = *p_state_word;
			player_increment_wave_and_spawn(*p_object, p_state_word, p_action_word, p_scroll_flags, p_sprite_index, p_sprite_flags, p_sprite_count, p_sprite_attributes, p_object_slot, p_tile_data_table, p_tile_pattern_table, p_carry);
			return;
		case horse_rider_spawn_group_ADDRESS:
			probe_x_8_15 = *p_state_word;
			horse_rider_spawn_group(*p_object, p_state_word, p_action_word, p_scroll_flags, p_sprite_index, p_sprite_flags, p_sprite_count, p_sprite_attributes, p_object_slot, p_tile_data_table, p_tile_pattern_table, p_carry);
			return;
		case player_wait_or_spawn_next_wave_ADDRESS:
			probe_x_8_15 = *p_state_word;
			player_wait_or_spawn_next_wave(*p_object, p_state_word, p_action_word, p_scroll_flags, p_sprite_index, p_sprite_flags, p_sprite_count, p_sprite_attributes, p_object_slot, p_tile_data_table, p_tile_pattern_table, p_carry);
			return;
		case horse_rider_transition_check_ADDRESS:
			probe_x_8_15 = *p_state_word;
			horse_rider_transition_check(*p_object, p_state_word, p_action_word, p_scroll_flags, p_sprite_index, p_sprite_flags, p_sprite_count, p_sprite_attributes, p_object_slot, p_tile_data_table, p_tile_pattern_table, p_carry);
			return;
		case horse_rider_mount_rider_ADDRESS:
			probe_x_8_15 = *p_state_word;
			horse_rider_mount_rider(*p_object, p_state_word, p_action_word, p_scroll_flags, p_sprite_index, p_sprite_flags, p_sprite_count, p_sprite_attributes, p_object_slot, p_tile_data_table, p_tile_pattern_table, p_carry);
			return;
		case player_enter_state_ADDRESS:
			player_enter_state(*p_object, p_state_word, p_action_word, p_scroll_flags, p_sprite_index, p_sprite_flags, p_sprite_count, p_sprite_attributes, p_object_slot, p_tile_data_table, p_tile_pattern_table, p_carry);
			return;
		case horse_rider_advance_state_ADDRESS:
			horse_rider_advance_state(*p_object, p_state_word, p_action_word, p_scroll_flags, p_sprite_index, p_sprite_flags, p_sprite_count, p_sprite_attributes, p_object_slot, p_tile_data_table, p_tile_pattern_table, p_carry);
			return;
		case player_update_phase_ADDRESS:
			probe_x_8_15 = *p_state_word;
			player_update_phase(*p_object, p_state_word, p_action_word, p_scroll_flags, p_sprite_index, p_sprite_count, p_sprite_attributes, p_object_slot, p_tile_data_table, p_tile_pattern_table, p_carry);
			return;
		case update_sprite_frame_timer_ADDRESS:
			probe_x_8_15 = *p_state_word;
			update_sprite_frame_timer(*p_object, p_action_word, p_carry);
			return;
		case run_object_action_dispatch_ADDRESS:
			continue;
		case set_walk_state_with_action_ADDRESS:
			probe_x_8_15 = *p_state_word;
			*p_carry = set_walk_state_with_action(*p_object);
			return;
		case horse_rider_spawn_dispatch_ADDRESS:
			probe_x_8_15 = *p_state_word;
			horse_rider_spawn_dispatch(*p_object, p_state_word, p_action_word, p_scroll_flags, p_sprite_index, p_sprite_flags, p_sprite_count, p_sprite_attributes, p_object_slot, p_tile_data_table, p_tile_pattern_table, p_carry);
			return;
		case player_enter_right_no_scroll_ADDRESS:
			player_enter_right_no_scroll(*p_object, p_state_word, p_action_word, p_scroll_flags, p_sprite_index, p_sprite_count, p_sprite_attributes, p_object_slot, p_tile_data_table, p_tile_pattern_table, p_carry);
			return;
		case player_stage_enter_right_ADDRESS:
			probe_x_8_15 = *p_state_word;
			player_stage_enter_right(*p_object, p_state_word, p_action_word, p_scroll_flags, p_sprite_index, p_sprite_count, p_sprite_attributes, p_object_slot, p_tile_data_table, p_tile_pattern_table, p_carry);
			return;
		case start_object_idle_state_ADDRESS:
			probe_x_8_15 = *p_state_word;
			*p_carry = start_object_idle_state(*p_object);
			return;
		case player_reappear_setup_group_ADDRESS:
			player_reappear_setup_group(*p_object, p_state_word, p_action_word, p_scroll_flags, p_sprite_index, p_sprite_count, p_sprite_attributes, p_object_slot, p_tile_data_table, p_tile_pattern_table, p_carry);
			return;
		case player_spawn_riders_if_ready_ADDRESS:
			probe_x_8_15 = *p_state_word;
			player_spawn_riders_if_ready(*p_object, p_state_word, p_action_word, p_scroll_flags, p_sprite_index, p_sprite_count, p_sprite_attributes, p_object_slot, p_tile_data_table, p_tile_pattern_table, p_carry);
			return;
		case player_spawn_riders_with_flags_ADDRESS:
			player_spawn_riders_with_flags(*p_object, p_state_word, p_action_word, p_scroll_flags, p_sprite_index, p_sprite_count, p_sprite_attributes, p_object_slot, p_tile_data_table, p_tile_pattern_table, p_carry);
			return;
		case set_direction_two_and_spawn_ADDRESS:
			set_direction_two_and_spawn(*p_object, p_state_word, p_action_word, p_scroll_flags, p_sprite_index, p_sprite_count, p_sprite_attributes, p_object_slot, p_tile_data_table, p_tile_pattern_table, p_carry);
			return;
		case set_facing_left_and_spawn_ADDRESS:
			set_facing_left_and_spawn(*p_object, p_state_word, p_action_word, p_scroll_flags, p_sprite_index, p_sprite_count, p_sprite_attributes, p_object_slot, p_tile_data_table, p_tile_pattern_table, p_carry);
			return;
		case spawn_riders_with_direction_check_ADDRESS:
			spawn_riders_with_direction_check(*p_object, p_state_word, p_action_word, p_scroll_flags, p_sprite_index, p_sprite_count, p_sprite_attributes, p_object_slot, p_tile_data_table, p_tile_pattern_table, p_carry);
			return;
		case set_direction_three_and_spawn_ADDRESS:
			set_direction_three_and_spawn(*p_object, p_state_word, p_action_word, p_scroll_flags, p_sprite_index, p_sprite_count, p_sprite_attributes, p_object_slot, p_tile_data_table, p_tile_pattern_table, p_carry);
			return;
		case set_facing_right_and_spawn_ADDRESS:
			set_facing_right_and_spawn(*p_object, p_state_word, p_action_word, p_scroll_flags, p_sprite_index, p_sprite_count, p_sprite_attributes, p_object_slot, p_tile_data_table, p_tile_pattern_table, p_carry);
			return;
		case player_check_right_reappear_ADDRESS:
			player_check_right_reappear(*p_object, p_state_word, p_action_word, p_scroll_flags, p_sprite_index, p_sprite_count, p_sprite_attributes, p_object_slot, p_tile_data_table, p_tile_pattern_table, p_carry);
			return;
		case player_face_right_enter_ADDRESS:
			player_face_right_enter(*p_object, p_state_word, p_action_word, p_scroll_flags, p_sprite_index, p_sprite_count, p_sprite_attributes, p_object_slot, p_tile_data_table, p_tile_pattern_table, p_carry);
			return;
		case player_check_left_reappear_ADDRESS:
			player_check_left_reappear(*p_object, p_state_word, p_action_word, p_scroll_flags, p_sprite_index, p_sprite_count, p_sprite_attributes, p_object_slot, p_tile_data_table, p_tile_pattern_table, p_carry);
			return;
		case player_face_left_reappear_ADDRESS:
			player_face_left_reappear(*p_object, p_state_word, p_action_word, p_scroll_flags, p_sprite_index, p_sprite_count, p_sprite_attributes, p_object_slot, p_tile_data_table, p_tile_pattern_table, p_carry);
			return;
		case update_player_shot_sprite_and_movement_ADDRESS:
			probe_x_8_15 = *p_state_word;
			update_player_shot_sprite_and_movement(p_state_word, p_scroll_flags, p_sprite_index, p_sprite_flags, p_sprite_count, p_sprite_attributes, p_object, p_object_slot, p_tile_data_table, p_tile_pattern_table, p_carry);
			return;
		case load_stage_scroll_sprite_ADDRESS:
			probe_x_8_15 = *p_state_word;
			load_stage_scroll_sprite(*p_object, p_scroll_flags, p_sprite_index, p_sprite_flags, p_sprite_count, p_sprite_attributes, p_tile_data_table, p_tile_pattern_table, p_carry);
			return;
		case clear_player_shot_records_on_end_ADDRESS:
			probe_x_8_15 = *p_state_word;
			clear_player_shot_records_on_end(*p_object, p_state_word, p_action_word, p_carry);
			return;
		case update_scroll_object_position_ADDRESS:
			probe_x_8_15 = *p_state_word;
			update_scroll_object_position(*p_object, p_sprite_count, p_carry);
			return;
		case update_stage_scroll_sprite_ADDRESS:
			update_stage_scroll_sprite(*p_object, p_state_word, p_scroll_flags, p_sprite_index, p_sprite_flags, p_sprite_count, p_sprite_attributes, p_tile_data_table, p_tile_pattern_table, p_carry);
			return;
		case update_wave_object_state_ADDRESS:
			probe_x_8_15 = *p_state_word;
			update_wave_object_state(*p_object, p_state_word, p_scroll_flags, p_sprite_index, p_sprite_flags, p_sprite_count, p_sprite_attributes, p_tile_data_table, p_tile_pattern_table, p_carry);
			return;
		case update_player_shot_sprite_ADDRESS:
			probe_x_8_15 = *p_state_word;
			update_player_shot_sprite(*p_object, p_state_word, p_scroll_flags, p_sprite_index, p_sprite_flags, p_sprite_count, p_sprite_attributes, p_carry);
			return;
		case update_timed_player_shot_ADDRESS:
			probe_x_8_15 = *p_state_word;
			update_timed_player_shot(*p_object, p_state_word, p_sprite_flags, p_sprite_count, p_sprite_attributes, p_object_slot, p_carry);
			return;
		case update_player_shot_sprite_child_ADDRESS:
			probe_x_8_15 = *p_state_word;
			update_player_shot_sprite_child(*p_object, p_state_word, p_scroll_flags, p_sprite_index, p_sprite_flags, p_sprite_count, p_sprite_attributes, p_carry);
			return;
		case update_player_projectile_position_ADDRESS:
			probe_x_8_15 = *p_state_word;
			update_player_projectile_position(*p_object, p_state_word, p_scroll_flags, p_sprite_index, p_sprite_flags, p_sprite_count, p_sprite_attributes, p_tile_pattern_table, p_carry);
			return;
		case update_player_projectile_ADDRESS:
			probe_x_8_15 = *p_state_word;
			update_player_projectile(*p_object, p_state_word, p_scroll_flags, p_sprite_index, p_sprite_flags, p_sprite_count, p_sprite_attributes, p_tile_pattern_table, p_carry);
			return;
		case update_scaled_player_shot_ADDRESS:
			break;
		}
		break;
	}
	probe_x_8_15 = *p_state_word;
	update_scaled_player_shot(*p_object, p_state_word, p_scroll_flags, p_sprite_index, p_sprite_flags, p_sprite_count, p_sprite_attributes, p_carry);
}

/* Sets the object's state byte to 1 and its action byte to 0x19, putting the object into a walking or
   running state. */
uint32_t set_walk_state_with_action(uint32_t object)
{
	OBJECT(object)->animation = 1u;
	OBJECT(object)->counter = 0x19u;
	return 0u;
}

/* Picks the rider's spawn handler on bit 9 of terrain_flags: player_group_spawn_and_reset when it is
   set, player_spawn_riders_if_ready when it is clear. */
void horse_rider_spawn_dispatch(uint32_t horse_rider, uint32_t *p_flags, uint32_t *p_sprite_index, uint32_t *p_sprite_attributes, uint32_t *p_sprite_data, uint32_t *p_sprite_count, uint32_t *p_source_data, uint32_t *p_object_slot, uint32_t *p_spawn_offset, uint32_t *p_source_data_2, uint32_t *p_state, uint32_t *p_carry)
{
	if ((OBJECT(horse_rider)->terrain_flags & 0x200u) == 0u)
		player_spawn_riders_if_ready(horse_rider, p_flags, p_sprite_index, p_sprite_attributes, p_sprite_data, p_source_data, p_object_slot, p_spawn_offset, p_source_data_2, p_state, p_carry);
	else
		player_group_spawn_and_reset(horse_rider, p_flags, p_sprite_index, p_sprite_attributes, p_sprite_data, p_sprite_count, p_source_data, p_object_slot, p_spawn_offset, p_source_data_2, p_state, p_carry);
}

/* Unless move_flags bit 3 is set, clears the player's combat and colour override; then if status bit 9
   is clear sets counter 4, zeroes x_speed, spawns a group with scroll and resets combat state, otherwise
   sets counter 0x1B. */
void player_group_spawn_and_reset(uint32_t player, uint32_t *p_sprite_index, uint32_t *p_y_position, uint32_t *p_tile_data, uint32_t *p_tile_offset, uint32_t *p_scroll_offset, uint32_t *p_tile_position, uint32_t *p_tile_pattern, uint32_t *p_source_data, uint32_t *p_carry_data, uint32_t *p_sound_data, uint32_t *p_carry)
{
	if ((OBJECT(player)->move_flags & 8u) == 0u)
	{
		OBJECT(player)->combat = 0u;
		OBJECT(player)->colour_override = 0u;
		if ((OBJECT(player)->status & 0x200u) == 0u)
		{
			OBJECT(player)->entry_timer = 0u;
			OBJECT(player)->counter = 4u;
			OBJECT(player)->status |= 0x800u;
			OBJECT(player)->x_acceleration = 0;
			OBJECT(player)->x_speed = 0;
			player_group_spawn_and_scroll(player, p_sprite_index, p_y_position, p_tile_data, p_tile_offset, p_scroll_offset, p_tile_position, p_tile_pattern, p_source_data, p_carry_data, p_sound_data);
			*p_carry = reset_object_combat_state(player);
			return;
		}
		*p_carry = 0u;
		OBJECT(player)->counter = 0x1Bu;
	}
}

/* Clears status bits 9 and 12 and the top bit of angle_offset; when angle_offset is then zero also
   clears ride_state and the second-half source field; always zeroes substep and returns zero. */
uint32_t reset_object_combat_state(uint32_t object)
{
	uint8_t angle_offset = 0;

	OBJECT(object)->status &= 0xEDFFu;
	angle_offset = OBJECT(object)->angle_offset & 0x7Fu;
	OBJECT(object)->angle_offset = angle_offset;
	if (angle_offset == 0u)
	{
		OBJECT(object)->ride_state = 0u;
		OBJECT(object + 0x80u)->source &= 0xFFFF0000u;
		OBJECT(object + 0x80u)->source &= 0xFFFFu;
	}
	OBJECT(object)->sub_step = 0u;
	return 0u;
}

/* Clears the sprite index, sets the second probe's low byte to 1 and calls player_reappear_center_right. */
void player_enter_right_no_scroll(uint32_t player, uint32_t *p_sprite_index, uint32_t *p_animation_link, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_count_3, uint32_t *p_active_flag, uint32_t *p_source_data, uint32_t *p_source_data_2, uint32_t *p_object_slot, uint32_t *p_carry)
{
	*p_sprite_index = 0u;
	second_probe_x_0_15 = (second_probe_x_0_15 & ~0xFFu) | 1u;
	player_reappear_center_right(player, p_sprite_index, p_animation_link, p_sprite_flags, p_sprite_attributes, p_count_3, p_active_flag, p_source_data, p_source_data_2, p_object_slot, p_carry);
}

/* Sets the player's angle and direction to 4 (advancing its sprite scroll unless blocked), then enters
   from the right with player_spawn_riders_if_ready or player_enter_right, or from the left with
   player_stage_enter_left when the stage and terrain flags say so. */
void player_stage_enter_right(uint32_t player, uint32_t *p_sprite_index, uint32_t *p_animation_link, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_count_3, uint32_t *p_active_flag, uint32_t *p_source_data, uint32_t *p_source_data_2, uint32_t *p_object_slot, uint32_t *p_riders_pending)
{
	uint8_t stage_number_copy = 0;

	if ((OBJECT(player)->move_flags & 8u) != 0u)
	{
		OBJECT(player)->angle = 0x80u;
		OBJECT(player)->direction = 4u;
	}
	else if ((OBJECT(player)->status & 0x200u) == 0u)
	{
		advance_sprite_scroll(player);
		OBJECT(player)->angle = 0x80u;
		OBJECT(player)->direction = 4u;
	}
	stage_number_copy = stage_number;
	*p_riders_pending = stage_number_copy < 3u;
	if ((stage_number_copy != 3u || (OBJECT(player)->terrain_flags & 0x1000u) == 0u) && (OBJECT(player)->terrain_flags & 0x400u) == 0u)
	{
		if ((OBJECT(player)->move_flags & 8u) != 0u)
			player_spawn_riders_if_ready(player, p_sprite_index, p_animation_link, p_sprite_flags, p_sprite_attributes, p_count_3, p_active_flag, p_source_data, p_source_data_2, p_object_slot, p_riders_pending);
		else if ((OBJECT(player)->status & 0x200u) == 0u)
			player_enter_right(player, p_sprite_index, p_animation_link, p_sprite_flags, p_sprite_attributes, p_count_3, p_active_flag, p_source_data, p_source_data_2, p_object_slot, p_riders_pending);
		else
		{
			*p_riders_pending = 0u;
			OBJECT(player)->counter = 0x1Du;
		}
	}
	else
		player_stage_enter_left(player, p_sprite_index, p_animation_link, p_sprite_flags, p_sprite_attributes, p_count_3, p_active_flag, p_source_data, p_source_data_2, p_object_slot, p_riders_pending);
}

/* If move_flags bit 3 is set calls player_spawn_riders_if_ready; otherwise clears the player's combat
   and colour override and calls player_enter_left, or sets counter 0x1C when status bit 9 is set. */
void player_stage_enter_left(uint32_t player, uint32_t *p_sprite_index, uint32_t *p_animation_link, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_count_3, uint32_t *p_active_flag, uint32_t *p_source_data, uint32_t *p_source_data_2, uint32_t *p_object_slot, uint32_t *p_carry)
{
	if ((OBJECT(player)->move_flags & 8u) != 0u)
	{
		player_spawn_riders_if_ready(player, p_sprite_index, p_animation_link, p_sprite_flags, p_sprite_attributes, p_count_3, p_active_flag, p_source_data, p_source_data_2, p_object_slot, p_carry);
		return;
	}
	OBJECT(player)->combat = 0u;
	OBJECT(player)->colour_override = 0u;
	if ((OBJECT(player)->status & 0x200u) == 0u)
	{
		player_enter_left(player, p_sprite_index, p_animation_link, p_sprite_flags, p_sprite_attributes, p_count_3, p_active_flag, p_source_data, p_source_data_2, p_object_slot, p_carry);
		return;
	}
	*p_carry = 0u;
	OBJECT(player)->counter = 0x1Cu;
}

/* Sets the player's state for entering from the left, then calls player_stage_enter_action and
   reset_object_combat_state. */
void player_enter_left(uint32_t player, uint32_t *p_sprite_index, uint32_t *p_animation_link, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_count_3, uint32_t *p_active_flag, uint32_t *p_source_data, uint32_t *p_source_data_2, uint32_t *p_object_slot, uint32_t *p_carry)
{
	OBJECT(player)->counter = 8u;
	OBJECT(player)->status |= 0x4000u;
	OBJECT(player + 0x80u)->delay = 0x300u;
	OBJECT(player + 0x80u)->goal_position = OBJECT(player)->y - 0x18u;
	OBJECT(player + 0x80u)->box_width = (OBJECT(player + 0x80u)->box_width & 0xFF00u) | 0x1u;
	player_stage_enter_action(player, p_sprite_index, p_animation_link, p_sprite_flags, p_sprite_attributes, p_count_3, p_active_flag, p_source_data, p_source_data_2, p_object_slot);
	*p_carry = reset_object_combat_state(player);
}

/* Sets the object's state byte to 1 and its action byte to 0x17, putting the object into an idle or
   standing state. */
uint32_t start_object_idle_state(uint32_t object)
{
	OBJECT(object)->animation = 1u;
	OBJECT(object)->counter = 0x17u;
	return 0u;
}

/* Sets the object's colour_priority to 1 (2 if flag 0x100 is set) and its draw_order to 0x20 with
   contact_mask bit 4, or to 8 with contact_mask bit 5 if flag 0x800 is set; returns the draw order. */
uint32_t set_object_colour_priority_and_draw_order(uint16_t flags, uint32_t object)
{
	uint8_t contact_flag = 0;
	uint32_t colour_priority_value = 0, draw_order = 0;

	colour_priority_value = 1u;
	if ((flags & 0x100u) != 0u)
		colour_priority_value = (uint8_t)(colour_priority_value + 1u);
	OBJECT(object)->colour_priority = colour_priority_value;
	OBJECT(object)->contact_mask &= 0xCFu;
	draw_order = 0x20u;
	contact_flag = 0x10u;
	if ((flags & 0x800u) != 0u)
	{
		draw_order = 8u;
		contact_flag = 0x20u;
	}
	OBJECT(object)->draw_order = draw_order;
	OBJECT(object)->contact_mask |= contact_flag;
	return draw_order;
}

/* Sets the player's active flag, fetches the scroll tile line, sets direction and size, then resets the
   rider when the timer reaches one. */
void player_fetch_scroll_and_reset_rider(uint32_t player, uint32_t *p_size, uint32_t *p_spawn_flags, uint32_t *p_direction_word, uint32_t *p_sprite_attributes, uint32_t *p_tile_offset, uint32_t *p_tile_pattern_table)
{
	uint32_t tile_wrapped = 0;
	uint32_t ignored = 0, scroll_offset = 0, scroll_y_offset = 0;
	uint8_t delay_byte = 0;

	OBJECT(player)->flags |= 2u;
	scroll_offset = 0u;
	scroll_y_offset = OBJECT(player + 0x80u)->tile_position;
	fetch_scroll_line_full_scroll_layer(player, p_size, p_direction_word, p_sprite_attributes, p_tile_offset, &scroll_offset, &scroll_y_offset, &ignored, p_tile_pattern_table, &tile_wrapped);
	if (tile_wrapped)
		OBJECT(player)->y += scroll_y_offset;
	*p_direction_word = (*p_direction_word & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
	*p_size = set_object_colour_priority_and_draw_order(*p_direction_word, player);
	delay_byte = OBJECT(player)->delay_byte;
	OBJECT(player)->delay_byte = delay_byte - 1u;
	if (delay_byte == 1u)
	{
		layer_a_scroll_flags &= 0xEFu;
		clear_object_velocities(player);
		player_spawn_group_and_reset_rider(player, p_size, p_spawn_flags, p_direction_word, p_sprite_attributes, p_tile_pattern_table);
	}
}

/* Spawns the player horse rider at the start of a stage, setting up its initial sprite group, scroll
   position, direction and size. */
void spawn_player_rider_entry(uint32_t spawn_flags, uint32_t action_data, uint32_t *p_action_index, uint32_t *p_sprite_index, uint32_t *p_spawn_flags_out, uint32_t *p_sprite_attributes, uint32_t *p_count_data, uint32_t *p_player_rider, uint32_t *p_source_data)
{
	uint32_t tile_wrapped = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0, ignored_7 = 0, scroll_flags = 0, scroll_offset = 0, scroll_y_offset = 0, sprite_index = 0;

	if ((layer_b_scroll_flags & 0x20u) == 0u)
	{
		OBJECT(*p_player_rider)->status &= 0xDF78u;
		clear_object_velocities(*p_player_rider);
		player_rider_simple_spawn(*p_player_rider, p_action_index, p_sprite_index, p_spawn_flags_out, p_sprite_attributes, p_source_data);
		return;
	}
	run_horse_rider_action_step(action_data, p_action_index, p_sprite_index, p_spawn_flags_out, p_sprite_attributes, p_count_data, &spawn_flags, p_player_rider, &ignored);
	OBJECT(*p_player_rider)->health = (OBJECT(*p_player_rider)->health & 0xFF00u) | 0x10u;
	OBJECT(*p_player_rider)->direction = 6u;
	OBJECT(*p_player_rider)->angle = 0xC0u;
	OBJECT(*p_player_rider + 0x80u)->animations = (OBJECT(*p_player_rider + 0x80u)->animations & 0xFFFFFFu) | 0xC0000000u;
	advance_sprite_scroll(*p_player_rider);
	sprite_index = 0u;
	player_spawn_first_group(*p_player_rider, &sprite_index, p_sprite_index, &ignored_2, p_sprite_attributes, &ignored_3, &ignored_4, &ignored_5, &ignored_6, &ignored);
	if (OBJECT(*p_player_rider)->ride_state == 0u)
	{
		sprite_index = 0x24u;
		player_spawn_followup_group(*p_player_rider, &sprite_index, p_sprite_index, p_spawn_flags_out, p_sprite_attributes, &ignored_3, &ignored_4, &ignored_5, &ignored_6, p_source_data, &tile_wrapped);
	}
	else
	{
		OBJECT(*p_player_rider)->sub_step = 8u;
		player_spawn_and_next_wave(*p_player_rider, &ignored_7, p_sprite_index, p_spawn_flags_out, p_sprite_attributes, &ignored_3, &ignored_4, &ignored_5, &ignored_6, p_source_data, &tile_wrapped);
	}
	OBJECT(*p_player_rider)->x_speed = -0x180;
	OBJECT(*p_player_rider)->counter++;
	OBJECT(*p_player_rider)->mode = 7u;
	OBJECT(*p_player_rider)->status |= 0x8080u;
	OBJECT(*p_player_rider)->status &= 0xDEFEu;
	OBJECT(*p_player_rider)->terrain_flags &= 0x3FFFu;
	scroll_offset = 0u;
	fetch_x_offset_16_31 = 0u;
	scroll_y_offset = OBJECT(*p_player_rider + 0x80u)->tile_position;
	scroll_flags = 0u;
	fetch_scroll_line_full_scroll_layer(*p_player_rider, &scroll_flags, p_spawn_flags_out, p_sprite_attributes, p_count_data, &scroll_offset, &scroll_y_offset, &ignored_6, p_source_data, &tile_wrapped);
	if (tile_wrapped)
	{
		OBJECT(*p_player_rider)->y += scroll_y_offset;
		*p_spawn_flags_out = *p_spawn_flags_out & ~0xF0u;
		if ((uint8_t)*p_spawn_flags_out == 1u)
			OBJECT(*p_player_rider)->y_speed = (OBJECT(*p_player_rider)->y_speed & 0xFFu) | (((uint8_t)(OBJECT(*p_player_rider)->x_speed >> 8u) & 0xFFu) << 8u);
	}
	*p_spawn_flags_out = (*p_spawn_flags_out & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
	*p_action_index = set_object_colour_priority_and_draw_order(*p_spawn_flags_out, *p_player_rider);
}

/* Updates the player horse rider's scroll position each frame, re-spawning it when off screen and
   dispatching its attack handler when on screen. */
void update_player_rider_scroll(uint32_t spawn_flags, uint32_t action_data, uint32_t *p_action_index, uint32_t *p_sprite_index, uint32_t *p_spawn_flags_out, uint32_t *p_sprite_attributes, uint32_t *p_count_data, uint32_t *p_player_rider, uint32_t *p_source_data)
{
	uint32_t tile_wrapped = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, scroll_offset = 0, tile_line = 0, tile_position = 0;

	run_horse_rider_action_step(action_data, p_action_index, p_sprite_index, p_spawn_flags_out, p_sprite_attributes, p_count_data, &spawn_flags, p_player_rider, p_source_data);
	OBJECT(*p_player_rider)->y_speed = 0;
	if ((int16_t)OBJECT(*p_player_rider)->x < 0 || OBJECT(*p_player_rider)->x < 0xA0u)
	{
		rider_spawn_with_facing(*p_player_rider, p_action_index, p_sprite_index, p_spawn_flags_out, p_sprite_attributes, &ignored, &ignored_2, &ignored_3, &ignored_4, p_source_data);
		clear_object_velocities(*p_player_rider);
	}
	else
	{
		scroll_offset = 0xFFFFFFF8u;
		fetch_x_offset_16_31 = 0xFFFFFFF8u;
		tile_position = OBJECT(*p_player_rider + 0x80u)->tile_position;
		*p_action_index &= ~0xFFu;
		fetch_scroll_line_full_scroll_layer(*p_player_rider, p_action_index, p_spawn_flags_out, p_sprite_attributes, p_count_data, &scroll_offset, &tile_position, &action_data, p_source_data, &tile_wrapped);
		if (tile_wrapped == 0u)
		{
			update_player_scroll_layer(p_action_index, p_sprite_index, p_spawn_flags_out, p_sprite_attributes, p_count_data, &ignored, &ignored_2, p_player_rider, &ignored_3, &ignored_4, p_source_data, &tile_wrapped);
			update_player_rider_attack(*p_player_rider, p_action_index, p_sprite_index, p_spawn_flags_out, p_sprite_attributes, p_source_data);
			OBJECT(*p_player_rider)->counter = 0x59u;
			return;
		}
		*p_spawn_flags_out = *p_spawn_flags_out & ~0xF0u;
		if ((uint8_t)*p_spawn_flags_out == 3u)
		{
			rider_spawn_with_facing(*p_player_rider, p_action_index, p_sprite_index, p_spawn_flags_out, p_sprite_attributes, &ignored, &ignored_2, &ignored_3, &ignored_4, p_source_data);
			clear_object_velocities(*p_player_rider);
			if ((layer_b_scroll_flags & 0x20u) != 0u)
			{
				return;
			}
			OBJECT(*p_player_rider)->status &= 0xDF78u;
			clear_object_velocities(*p_player_rider);
			player_rider_simple_spawn(*p_player_rider, p_action_index, p_sprite_index, p_spawn_flags_out, p_sprite_attributes, p_source_data);
			return;
		}
		scroll_offset = 0u;
		fetch_x_offset_16_31 = 0u;
		tile_line = OBJECT(*p_player_rider + 0x80u)->tile_position;
		*p_action_index &= ~0xFFu;
		fetch_scroll_line_full_scroll_layer(*p_player_rider, p_action_index, p_spawn_flags_out, p_sprite_attributes, p_count_data, &scroll_offset, &tile_line, &action_data, p_source_data, &tile_wrapped);
		if (tile_wrapped == 0u)
		{
			update_player_scroll_layer(p_action_index, p_sprite_index, p_spawn_flags_out, p_sprite_attributes, p_count_data, &ignored, &ignored_2, p_player_rider, &ignored_3, &ignored_4, p_source_data, &tile_wrapped);
			update_player_rider_attack(*p_player_rider, p_action_index, p_sprite_index, p_spawn_flags_out, p_sprite_attributes, p_source_data);
			OBJECT(*p_player_rider)->counter = 0x59u;
			return;
		}
		OBJECT(*p_player_rider)->y += tile_line;
		if ((uint8_t)*p_spawn_flags_out == 1u)
			OBJECT(*p_player_rider)->y_speed = (OBJECT(*p_player_rider)->y_speed & 0xFFu) | (((uint8_t)(OBJECT(*p_player_rider)->x_speed >> 8u) & 0xFFu) << 8u);
		*p_spawn_flags_out = (*p_spawn_flags_out & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
		*p_action_index = set_object_colour_priority_and_draw_order(*p_spawn_flags_out, *p_player_rider);
		horse_rider_load_and_spawn(*p_player_rider, p_action_index, p_spawn_flags_out, p_sprite_attributes, p_count_data, p_source_data);
		OBJECT(*p_player_rider)->x_speed = -0x180;
		if ((uint16_t)OBJECT(*p_player_rider)->y_speed != 0u)
			OBJECT(*p_player_rider)->y_speed = OBJECT(*p_player_rider)->x_speed;
	}
	if ((layer_b_scroll_flags & 0x20u) != 0u)
	{
		return;
	}
	OBJECT(*p_player_rider)->status &= 0xDF78u;
	clear_object_velocities(*p_player_rider);
	player_rider_simple_spawn(*p_player_rider, p_action_index, p_sprite_index, p_spawn_flags_out, p_sprite_attributes, p_source_data);
}

/* Counts the object's timer byte down and, when it reaches one, clears its state flags and passes the
   object on to the sub-handler. */
void run_object_countdown_handler(uint16_t flags, uint32_t table, uint32_t *p_result_0, uint32_t *p_result_1, uint32_t *p_result_3, uint32_t *p_result_4, uint32_t *p_result_5, uint32_t *p_object, uint32_t *p_context)
{
	uint8_t delay_byte = 0;

	delay_byte = OBJECT(*p_object)->delay_byte;
	OBJECT(*p_object)->delay_byte = delay_byte - 1u;
	if (delay_byte != 1u)
		return;
	OBJECT(*p_object)->counter = 0x57u;
	OBJECT(*p_object)->mode = 0u;
	OBJECT(*p_object)->status &= 0x9279u;
	update_player_rider_scroll(flags, table, p_result_0, p_result_1, p_result_3, p_result_4, p_result_5, p_object, p_context);
}

/* Looks up a target point from a table by the player's kind, computes the delta from the player's
   position to it, then aims and spawns a group along it; kind 1 instead gets x_speed -0x100 and y_speed
   0x20 and spawns a group with its facing set. */
void player_aim_at_player_and_spawn(uint32_t player, uint32_t *p_size, uint32_t *p_spawn_flags, uint32_t *p_direction_word, uint32_t *p_x_speed, uint32_t *p_y_speed, uint32_t *p_object_slot)
{
	uint16_t delta_x = 0, delta_y = 0, kind_offset = 0;
	uint32_t player_y = 0;

	kind_offset = (OBJECT(player)->kind & 3u) << 2;
	delta_x = mounted_player_x_by_kind[kind_offset / 2u];
	delta_y = mounted_player_y_by_kind[kind_offset / 2u];
	OBJECT(player + 0x80u)->goal_position = delta_y;
	*p_x_speed = (*p_x_speed & ~0xFFFFu) | OBJECT(player)->x;
	player_y = OBJECT(player)->y;
	delta_x -= *p_x_speed;
	fetch_x_offset_0_7 = delta_x;
	delta_y -= player_y;
	if (OBJECT(player)->kind != 1u)
		player_aim_and_spawn_group(delta_x, delta_y, player, p_size, p_spawn_flags, p_direction_word, p_x_speed, &player_y, p_object_slot);
	else
	{
		OBJECT(player)->x_speed = -0x100;
		OBJECT(player)->y_speed = 0x20;
		player_spawn_group_set_facing(player, p_size, p_spawn_flags, p_direction_word, p_x_speed, p_object_slot);
		ground_distance_0_7 = player_y;
	}
	*p_y_speed = (*p_y_speed & 0xFFFF0000u) | (player_y & 0xFFFFu);
}

/* Checks the player's vertical position against a limit and when reached launches a wave of enemies from
   the player entity. */
void player_launch_group_at_position(uint32_t player, uint32_t *p_y_position, uint32_t *p_group_sprite_index, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_spawn_data, uint32_t *p_wave_data)
{
	uint32_t ignored = 0, ignored_2 = 0;

	*p_y_position = (*p_y_position & ~0xFFFFu) | OBJECT(player)->y;
	if (OBJECT(player + 0x80u)->goal_position <= (uint16_t)*p_y_position)
		player_launch_group(player, p_y_position, p_group_sprite_index, p_sprite_flags, p_sprite_attributes, p_spawn_data, &ignored, &ignored_2, p_wave_data);
}

/* Clears the player's velocities, spawns the first group and a facing-right group, then launches a wave
   of enemies from the player entity. */
void player_launch_group(uint32_t player, uint32_t *p_sprite_index, uint32_t *p_group_sprite_index, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_spawn_data, uint32_t *p_source_data, uint32_t *p_object_slot, uint32_t *p_wave_data)
{
	uint32_t ignored_8 = 0;
	uint32_t entity = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0, ignored_7 = 0;

	OBJECT(player)->health &= 0xFF00u;
	clear_object_velocities(player);
	*p_sprite_index = (*p_sprite_index & ~0xFFFFu) | 0x72u;
	player_spawn_first_group(player, p_sprite_index, p_group_sprite_index, &ignored, p_sprite_attributes, &ignored_2, &ignored_3, &ignored_4, &ignored_5, &ignored_6);
	rider_group_spawn_facing_right(player, &ignored_7, p_sprite_flags, p_sprite_attributes, &ignored_2, p_source_data, &ignored_4, &ignored_5, &ignored_6, &ignored_8);
	OBJECT(player)->counter++;
	entity = player;
	*p_wave_data = player_type_minus_114_child_script_ADDRESS;
	spawn_wave_from_entity(entity, p_sprite_index, p_sprite_flags, p_sprite_attributes, p_spawn_data, &ignored_2, p_source_data, &ignored_4, p_object_slot, p_wave_data);
}

/* When the enemy counter at offset 0x31 of the shared state is at least four, spawns a player group
   facing left and sets the state byte at offset 0x35. */
void spawn_player_group_when_enemies_ready(uint32_t player, uint32_t *p_sprite_flags, uint32_t *p_spawn_flags, uint32_t *p_spawn_data_1, uint32_t *p_spawn_data_2, uint32_t *p_source_data)
{
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0;

	if (mem_read8(featured_object + 0x31u) < 4u)
		return;
	*p_sprite_flags = (*p_sprite_flags & ~0xFFFFu) | 0x45u;
	probe_x_8_15 = *p_sprite_flags;
	spawn_rider_group_plain(player, p_sprite_flags, &ignored, &ignored_2, p_spawn_data_2, &ignored_3, &ignored_4, &ignored_5, &ignored_6, p_source_data);
	*p_sprite_flags = (*p_sprite_flags & ~0xFFFFu) | 0x172u;
	probe_x_8_15 = *p_sprite_flags;
	rider_group_spawn_facing_left(player, p_sprite_flags, p_spawn_flags, p_spawn_data_1, p_spawn_data_2, &ignored_3, &ignored_4, &ignored_5, &ignored_6, p_source_data);
	OBJECT(player)->counter = 0x1Bu;
}

/* Does nothing while any of the object's blocking status bits is set; otherwise reads the state byte
   kept in the object's next slot and dispatches to that state's handler (player and horse rider
   spawning, charging, countdowns and phase changes). */
void dispatch_rider_state_from_script(uint16_t random_seed, uint32_t script_data, uint32_t *p_animation_link, uint32_t *p_sprite_flags, uint32_t *p_sprite_index, uint32_t *p_sprite_attributes, uint32_t *p_source_data, uint32_t *p_object, uint32_t *p_object_slot)
{
	uint16_t blocking_status_bits = 0;
	uint32_t jump_target = 0;

	*p_animation_link = LINKED(*p_animation_link, OBJECT(*p_object)->status);
	*p_sprite_flags = (*p_sprite_flags & ~0xFFFFu) | (uint16_t)*p_animation_link;
	probe_y_0_15 = *p_sprite_flags;
	blocking_status_bits = *p_animation_link & 0x7E26u;
	*p_animation_link = LINKED(*p_animation_link, blocking_status_bits);
	if (blocking_status_bits != 0u)
	{
		skip_player_state_noop();
		return;
	}
	*p_animation_link = IN_PAGE(*p_animation_link, (uint8_t)(OBJECT(*p_object + 0x80u)->animations >> 16u));
	*p_animation_link = LINKED(*p_animation_link, *p_animation_link & 0x7Fu);
	*p_animation_link = LINKED(*p_animation_link, (uint16_t)(*p_animation_link << 2));
	jump_target = code_table_05846a[(uint16_t)*p_animation_link / 4u];
	switch (jump_target)
	{
	case horse_rider_aim_and_spawn_group_ADDRESS:
		horse_rider_aim_and_spawn_group(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_source_data, p_object_slot);
		return;
	case player_aim_and_spawn_rider_group_ADDRESS:
		player_aim_and_spawn_rider_group(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_source_data, p_object_slot);
		return;
	case player_group_mount_horse_ADDRESS:
		player_group_mount_horse(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_source_data, p_object_slot);
		return;
	case player_enter_stage_fight_ADDRESS:
		player_enter_stage_fight(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_object_slot);
		return;
	case player_countdown_spawn_riders_ADDRESS:
		player_countdown_spawn_riders(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_object_slot);
		return;
	case spawn_followup_group_phase_five_ADDRESS:
		spawn_followup_group_phase_five(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_object_slot);
		return;
	case advance_rider_phase_ADDRESS:
		advance_rider_phase(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_source_data, p_object_slot);
		return;
	case spawn_rider_group_phase_nine_ADDRESS:
		spawn_rider_group_phase_nine(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_object_slot);
		return;
	case player_spawn_projectile_or_horse_ADDRESS:
		player_spawn_projectile_or_horse(*p_object, p_sprite_index, p_sprite_attributes, p_object_slot);
		return;
	case player_horse_rider_timer_tick_ADDRESS:
		player_horse_rider_timer_tick(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_source_data, p_object_slot);
		return;
	case player_spawn_death_explosion_ADDRESS:
		player_spawn_death_explosion(*p_object, p_sprite_index, p_sprite_attributes, p_object_slot);
		return;
	case player_horse_rider_enter_check_ADDRESS:
		player_horse_rider_enter_check(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_source_data, p_object_slot);
		return;
	case player_horse_rider_reinforce_ADDRESS:
		player_horse_rider_reinforce(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_source_data, p_object_slot);
		return;
	case spawn_rider_player_ADDRESS:
		spawn_rider_player(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_source_data, p_object_slot);
		return;
	case player_spawn_wave_by_timer_ADDRESS:
		player_spawn_wave_by_timer(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_object_slot);
		return;
	case check_rider_dismount_or_advance_ADDRESS:
		check_rider_dismount_or_advance(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_object_slot);
		return;
	case dismount_rider_if_requested_ADDRESS:
		dismount_rider_if_requested(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_object_slot);
		return;
	case spawn_player_group_facing_right_ADDRESS:
		spawn_player_group_facing_right(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_object_slot);
		return;
	case update_horse_rider_group_ADDRESS:
		update_horse_rider_group(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_source_data, p_object_slot);
		return;
	case player_update_and_spawn_next_ADDRESS:
		player_update_and_spawn_next(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_object_slot);
		return;
	case player_respawn_from_parent_ADDRESS:
		player_respawn_from_parent(p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_object, p_object_slot);
		return;
	case check_rider_vertical_entry_ADDRESS:
		check_rider_vertical_entry(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_object_slot);
		return;
	case check_rider_horizontal_entry_ADDRESS:
		check_rider_horizontal_entry(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_object_slot);
		return;
	case decrement_group_spawn_counter_ADDRESS:
		decrement_group_spawn_counter(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_object_slot);
		return;
	case rider_state_empty_handler_ADDRESS:
		rider_state_empty_handler();
		return;
	case spawn_player_rider_if_needed_ADDRESS:
		spawn_player_rider_if_needed(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_object_slot);
		return;
	case player_rider_aim_at_scroll_position_ADDRESS:
		player_rider_aim_at_scroll_position(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_source_data, p_object_slot);
		return;
	case player_respawn_clear_flag_ADDRESS:
		player_respawn_clear_flag(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_object_slot);
		return;
	case skip_rider_state_noop_ADDRESS:
		skip_rider_state_noop();
		return;
	case player_spawn_with_rider_source_ADDRESS:
		player_spawn_with_rider_source(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_object_slot);
		return;
	case spawn_player_group_on_approach_ADDRESS:
		spawn_player_group_on_approach(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_object_slot);
		return;
	case spawn_player_group_on_countdown_ADDRESS:
		spawn_player_group_on_countdown(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_object_slot);
		return;
	case horse_rider_countdown_and_spawn_ADDRESS:
		horse_rider_countdown_and_spawn(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_source_data, p_object_slot);
		return;
	case spawn_player_rider_group_ADDRESS:
		spawn_player_rider_group(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_source_data, p_object_slot);
		return;
	case player_rider_transition_timer_ADDRESS:
		player_rider_transition_timer(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_source_data, p_object_slot);
		return;
	case decrement_object_counter_ADDRESS:
		decrement_object_counter(*p_object);
		return;
	case player_position_check_spawn_ADDRESS:
		player_position_check_spawn(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_object_slot);
		return;
	case check_group_position_threshold_ADDRESS:
		check_group_position_threshold(*p_object);
		return;
	case advance_player_rider_timer_ADDRESS:
		advance_player_rider_timer(*p_object);
		return;
	case enter_player_rider_attack_state_ADDRESS:
		enter_player_rider_attack_state(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_object_slot);
		return;
	case update_player_rider_countdown_ADDRESS:
		update_player_rider_countdown(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_object_slot);
		return;
	case horse_rider_step_ADDRESS:
		horse_rider_step(p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_source_data, p_object, p_object_slot);
		return;
	case player_countdown_spawn_reset_ADDRESS:
		player_countdown_spawn_reset(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_object_slot);
		return;
	case player_rider_prepare_group_ADDRESS:
		player_rider_prepare_group(random_seed, script_data, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_source_data, p_object, p_object_slot);
		return;
	case player_rider_update_state_ADDRESS:
		player_rider_update_state(random_seed, script_data, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_source_data, p_object, p_object_slot);
		return;
	case update_player_rider_combat_ADDRESS:
		update_player_rider_combat(p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_source_data, p_object, p_object_slot);
		return;
	case countdown_then_spawn_riders_ADDRESS:
		countdown_then_spawn_riders(p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_source_data, p_object, p_object_slot);
		return;
	case update_rider_timer_and_spawn_ADDRESS:
		update_rider_timer_and_spawn(p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_source_data, p_object, p_object_slot);
		return;
	case countdown_set_state_spawn_ADDRESS:
		countdown_set_state_spawn(random_seed, script_data, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_source_data, p_object, p_object_slot);
		return;
	case countdown_clear_flags_advance_ADDRESS:
		countdown_clear_flags_advance(p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_source_data, p_object, p_object_slot);
		return;
	case spawn_player_rider_with_random_ADDRESS:
		spawn_player_rider_with_random(random_seed, *p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_object_slot);
		return;
	case initialize_player_rider_spawn_ADDRESS:
		initialize_player_rider_spawn(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_source_data, p_object_slot);
		return;
	case player_rider_check_distance_ADDRESS:
		player_rider_check_distance(p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_source_data, p_object, p_object_slot);
		return;
	case player_launch_group_after_delay_ADDRESS:
		player_launch_group_after_delay(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_object_slot);
		return;
	case player_charge_forward_ADDRESS:
		player_charge_forward(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_source_data, p_object_slot);
		return;
	case spawn_player_group_on_vertical_match_ADDRESS:
		spawn_player_group_on_vertical_match(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_source_data, p_object_slot);
		return;
	case player_rider_tick_step_timer_ADDRESS:
		player_rider_tick_step_timer(*p_object);
		return;
	case player_scroll_charge_ADDRESS:
		player_scroll_charge(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_object_slot);
		return;
	case spawn_player_group_range_check_ADDRESS:
		spawn_player_group_range_check(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_object_slot);
		return;
	case player_slide_scroll_ADDRESS:
		player_slide_scroll(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_object_slot);
		return;
	case set_timer_on_threshold_ADDRESS:
		set_timer_on_threshold(*p_object);
		return;
	case update_player_rider_phases_ADDRESS:
		update_player_rider_phases(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_source_data, p_object_slot);
		return;
	case set_object_position_from_table_ADDRESS:
		set_object_position_from_table(*p_object);
		return;
	case set_flag_and_run_shared_handler_ADDRESS:
		set_flag_and_run_shared_handler(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_object_slot);
		return;
	case player_rider_countdown_then_spawn_ADDRESS:
		player_rider_countdown_then_spawn(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_object_slot);
		return;
	case player_rider_charge_timer_ADDRESS:
		player_rider_charge_timer(p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_source_data, p_object, p_object_slot);
		return;
	case player_spawn_group_while_moving_ADDRESS:
		player_spawn_group_while_moving(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_object_slot);
		return;
	case player_group_spawn_when_stage_ready_ADDRESS:
		player_group_spawn_when_stage_ready(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_source_data, p_object_slot);
		return;
	case player_rider_spawn_group_ADDRESS:
		player_rider_spawn_group(p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_source_data, p_object, p_object_slot);
		return;
	case player_draw_scroll_layer_ADDRESS:
		player_draw_scroll_layer(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_source_data, p_object_slot);
		return;
	case apply_group_speed_with_flag_ADDRESS:
		*p_sprite_index = apply_group_speed_with_flag(*p_sprite_index, *p_object);
		return;
	case player_rider_spawn_or_charge_ADDRESS:
		player_rider_spawn_or_charge(p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_source_data, p_object, p_object_slot);
		return;
	case player_reset_rider_on_timer_ADDRESS:
		player_reset_rider_on_timer(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_object_slot);
		return;
	case handle_upward_movement_ADDRESS:
		handle_upward_movement(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_object_slot);
		return;
	case handle_downward_movement_ADDRESS:
		handle_downward_movement(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_object_slot);
		return;
	case player_rider_spawn_with_sound_ADDRESS:
		player_rider_spawn_with_sound(p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_source_data, p_object, p_object_slot);
		return;
	case player_rider_charge_only_ADDRESS:
		player_rider_charge_only(p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_source_data, p_object, p_object_slot);
		return;
	case player_incremental_group_spawn_ADDRESS:
		player_incremental_group_spawn(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_object_slot);
		return;
	case set_object_active_flag_ADDRESS:
		set_object_active_flag(*p_object);
		return;
	case horse_rider_scroll_and_direction_ADDRESS:
		horse_rider_scroll_and_direction(*p_object, p_animation_link, p_sprite_index, p_sprite_attributes, p_source_data, p_object_slot);
		return;
	case player_fetch_scroll_and_reset_rider_ADDRESS:
		player_fetch_scroll_and_reset_rider(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_source_data, p_object_slot);
		return;
	case spawn_player_rider_entry_ADDRESS:
		spawn_player_rider_entry(random_seed, script_data, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_source_data, p_object, p_object_slot);
		return;
	case update_player_rider_scroll_ADDRESS:
		update_player_rider_scroll(random_seed, script_data, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_source_data, p_object, p_object_slot);
		return;
	case run_object_countdown_handler_ADDRESS:
		run_object_countdown_handler(random_seed, script_data, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_source_data, p_object, p_object_slot);
		return;
	case player_aim_at_player_and_spawn_ADDRESS:
		player_aim_at_player_and_spawn(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_source_data, p_object_slot);
		return;
	case player_launch_group_at_position_ADDRESS:
		player_launch_group_at_position(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_source_data, p_object_slot);
		return;
	case spawn_player_group_when_enemies_ready_ADDRESS:
		spawn_player_group_when_enemies_ready(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_object_slot);
		return;
	case horse_rider_enter_player_state_ADDRESS:
		horse_rider_enter_player_state(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_object_slot);
		return;
	case increment_object_counter_ADDRESS:
		increment_object_counter(*p_object);
		return;
	case advance_state_or_face_reference_slot_ADDRESS:
		advance_state_or_face_reference_slot(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_object_slot);
		return;
	case spawn_player_group_when_ready_ADDRESS:
		spawn_player_group_when_ready(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_object_slot);
		return;
	case handle_horse_rider_movement_ADDRESS:
		handle_horse_rider_movement(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_source_data, p_object_slot);
		return;
	case player_update_phase_timer_ADDRESS:
		player_update_phase_timer(*p_object, p_animation_link, p_object_slot);
		return;
	case skip_player_state_noop_ADDRESS:
		skip_player_state_noop();
		return;
	case delay_countdown_spawn_riders_and_advance_ADDRESS:
		delay_countdown_spawn_riders_and_advance(p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_source_data, p_object, p_object_slot);
		return;
	case accelerate_player_then_spawn_horse_rider_ADDRESS:
		accelerate_player_then_spawn_horse_rider(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_object_slot);
		return;
	case tick_player_spawn_countdown_ADDRESS:
		tick_player_spawn_countdown(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_object_slot);
		return;
	case horse_rider_spawn_facing_left_ADDRESS:
		horse_rider_spawn_facing_left(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_source_data, p_object_slot);
		return;
	case horse_rider_load_group_ADDRESS:
		horse_rider_load_group(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_source_data, p_object_slot);
		return;
	case reset_object_state_if_stopped_ADDRESS:
		reset_object_state_if_stopped(*p_object);
		return;
	case horse_rider_face_direction_ADDRESS:
		horse_rider_face_direction(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_source_data, p_object_slot);
		return;
	case spawn_horse_rider_group_ADDRESS:
		spawn_horse_rider_group(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_source_data, p_object_slot);
		return;
	case advance_player_phase_ADDRESS:
		*p_animation_link = advance_player_phase(*p_object);
		return;
	case spawn_child_wave_on_timer_ADDRESS:
		spawn_child_wave_on_timer(*p_object, p_animation_link, p_sprite_index, p_sprite_attributes, p_source_data, p_object_slot);
		return;
	case horse_rider_charge_sound_on_state_ADDRESS:
		horse_rider_charge_sound_on_state(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_source_data, p_object_slot);
		return;
	case horse_rider_charge_sound_on_timer_ADDRESS:
		horse_rider_charge_sound_on_timer(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_source_data, p_object_slot);
		return;
	case tick_horse_rider_spawn_timer_ADDRESS:
		tick_horse_rider_spawn_timer(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_source_data, p_object_slot);
		return;
	case horse_rider_countdown_spawn_ADDRESS:
		horse_rider_countdown_spawn(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_source_data, p_object_slot);
		return;
	case horse_rider_spawn_next_wave_ADDRESS:
		horse_rider_spawn_next_wave(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_source_data, p_object_slot);
		return;
	case spawn_player_on_first_activation_ADDRESS:
		spawn_player_on_first_activation(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_object_slot);
		return;
	}
}

/* Resets the horse rider's animations, sets its direction and speed bytes, and either idles it or spawns
   its player group. */
void horse_rider_enter_player_state(uint32_t horse_rider, uint32_t *p_direction_byte, uint32_t *p_speed_byte, uint32_t *p_sprite_index, uint32_t *p_sprite_attributes, uint32_t *p_object_slot)
{
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0;

	horse_rider_reset_animations(horse_rider);
	OBJECT(horse_rider)->controls = 0u;
	OBJECT(horse_rider)->script_position = 0u;
	*p_direction_byte = (*p_direction_byte & ~0xFFu) | (uint8_t)OBJECT(horse_rider)->health;
	*p_direction_byte = *p_direction_byte & ~0xEFu;
	*p_speed_byte = (*p_speed_byte & ~0xFFu) | (uint8_t)*p_direction_byte;
	*p_direction_byte = (*p_direction_byte & ~0xFFu) | (uint8_t)(*p_direction_byte << 3);
	*p_direction_byte = (*p_direction_byte & ~0xFFu) | (uint8_t)(*p_direction_byte + 0x40u);
	OBJECT(horse_rider)->angle = *p_direction_byte;
	*p_speed_byte = (*p_speed_byte & ~0xFFu) | ((uint8_t)*p_speed_byte >> 2);
	*p_speed_byte = (*p_speed_byte & ~0xFFu) | (uint8_t)(*p_speed_byte + 2u);
	OBJECT(horse_rider)->direction = *p_speed_byte;
	if ((OBJECT(horse_rider)->move_flags & 0x10u) != 0u)
	{
		start_object_idle_state(horse_rider);
		reset_object_combat_state(horse_rider);
	}
	else
	{
		advance_sprite_scroll(horse_rider);
		if (stage_number == 5u)
		{
			OBJECT(horse_rider)->sub_step = 0u;
			rider_spawn_with_facing(horse_rider, p_direction_byte, p_speed_byte, p_sprite_index, p_sprite_attributes, &ignored, &ignored_2, &ignored_3, &ignored_4, p_object_slot);
			OBJECT(horse_rider + 0x80u)->animations = (OBJECT(horse_rider + 0x80u)->animations & 0xFF00FFFFu) | (((uint8_t)(OBJECT(horse_rider + 0x80u)->animations >> 16u) + 2u & 0xFFu) << 16u);
		}
		else if (OBJECT(horse_rider)->sub_step != 0u)
		{
			*p_direction_byte = 1u;
			probe_x_8_15 = 1u;
			spawn_rider_group_plain(horse_rider, p_direction_byte, p_speed_byte, &ignored_5, p_sprite_attributes, &ignored, &ignored_2, &ignored_3, &ignored_4, p_object_slot);
			spawn_player_group_with_position(horse_rider, p_direction_byte, p_sprite_index, p_sprite_attributes, &ignored, &ignored_2, &ignored_3, &ignored_4, p_object_slot);
		}
		else
			rider_spawn_with_facing(horse_rider, p_direction_byte, p_speed_byte, p_sprite_index, p_sprite_attributes, &ignored, &ignored_2, &ignored_3, &ignored_4, p_object_slot);
		OBJECT(horse_rider)->status &= ~0x81u;
		clear_object_velocities(horse_rider);
		boss_encounter_state = 1u;
		OBJECT(horse_rider + 0x80u)->animations = (OBJECT(horse_rider + 0x80u)->animations & 0xFF00FFFFu) | (((uint8_t)(OBJECT(horse_rider + 0x80u)->animations >> 16u) + 1u & 0xFFu) << 16u);
	}
}

/* Advances the state byte kept in the object's next slot by one, unless the stage is 7 or the object's
   ride_state is set. */
void increment_object_counter(uint32_t object)
{
	if (stage_number != 7u && OBJECT(object)->ride_state == 0u)
		OBJECT(object + 0x80u)->animations = (OBJECT(object + 0x80u)->animations & 0xFF00FFFFu) | (((uint8_t)(OBJECT(object + 0x80u)->animations >> 16u) + 1u & 0xFFu) << 16u);
}

/* Runs player_stage_enter_left when the object's contact_mask has bit 0x20 set, then advances the state
   byte of its next slot; in stage 4 for kind 3 it instead faces the object toward the reference slot,
   sets its angle and jumps to state 10. */
void advance_state_or_face_reference_slot(uint32_t object, uint32_t *p_speed_word, uint32_t *p_sub_speed, uint32_t *p_direction, uint32_t *p_animation_state, uint32_t *p_source_data)
{
	uint32_t ignored_5 = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, object_2 = 0;

	if ((OBJECT(object)->contact_mask & 0x20u) != 0u)
		player_stage_enter_left(object, p_speed_word, p_sub_speed, p_direction, p_animation_state, &ignored, &ignored_2, &ignored_3, &ignored_4, p_source_data, &ignored_5);
	if (stage_number != 4u || OBJECT(object)->kind != 3u)
	{
		OBJECT(object + 0x80u)->animations = (OBJECT(object + 0x80u)->animations & 0xFF00FFFFu) | (((uint8_t)(OBJECT(object + 0x80u)->animations >> 16u) + 1u & 0xFFu) << 16u);
		return;
	}
	*p_speed_word = 0u;
	object_2 = select_reference_slot(object);
	*p_sub_speed = (*p_sub_speed & ~0xFFFFu) | OBJECT(object)->x;
	if (OBJECT(object_2)->x <= (uint16_t)*p_sub_speed)
		*p_speed_word = 0x10u;
	OBJECT(object)->health = (OBJECT(object)->health & 0xFF00u) | (*p_speed_word & 0xFFu);
	*p_speed_word = (uint8_t)(*p_speed_word << 3);
	*p_speed_word = (uint8_t)(*p_speed_word + 0x40u);
	OBJECT(object)->angle = *p_speed_word;
	OBJECT(object + 0x80u)->animations = (OBJECT(object + 0x80u)->animations & 0xFFFFFFu) | ((*p_speed_word & 0xFFu) << 24u);
	OBJECT(object + 0x80u)->animations = (OBJECT(object + 0x80u)->animations & 0xFF00FFFFu) | 0xA0000u;
}

/* Returns the slot at the start of the lookup area when that slot is active and the object is kind 0x2C;
   otherwise returns the slot at the end of the area. */
uint32_t select_reference_slot(uint32_t object)
{
	uint32_t slot_address = 0;

	slot_address = SPRITE_RAM + 0xC00u;
	if (OBJECT(SPRITE_RAM + 0xC00u)->flags == 0u || OBJECT(object)->kind != 0x2Cu)
	{
		do
		{
			slot_address += 0x80u;
		} while (slot_address < SPRITE_RAM + 0x1C80u);
	}
	return slot_address;
}

/* Spawns a player group for the object's facing direction when the spawn-ready flag is clear and the
   game state allows it. */
void spawn_player_group_when_ready(uint32_t object, uint32_t *p_vertical_result, uint32_t *p_spawn_flags, uint32_t *p_direction_word, uint32_t *p_sprite_attributes, uint32_t *p_source_data)
{
	if (OBJECT(object)->sub_step == 0u && (stage_number != 5u || OBJECT(shared_object)->step >= 2u))
		player_spawn_group_for_direction(object, p_vertical_result, p_spawn_flags, p_direction_word, p_sprite_attributes, p_source_data);
}

/* Looks up a spawn x position in the stage's table indexed by the player's kind (low two bits), spawns a
   positioned player group there, advances the state byte and spawns a follow-up group when
   check_vertical_range reports the player in range. */
void player_spawn_group_for_direction(uint32_t player, uint32_t *p_vertical_result, uint32_t *p_spawn_flags, uint32_t *p_direction_word, uint32_t *p_sprite_attributes, uint32_t *p_source_data)
{
	uint32_t near_goal = 0;
	uint32_t ignored = 0, ignored_2 = 0, spawn_x_position = 0;
	uint32_t stack = 0;

	*p_vertical_result = IN_PAGE(*p_vertical_result, stage_number);
	*p_vertical_result = LINKED(*p_vertical_result, (uint16_t)(int8_t)*p_vertical_result);
	*p_vertical_result = LINKED(*p_vertical_result, (uint16_t)(*p_vertical_result << 2));
	*p_source_data = TABLE32(horse_x_tables, (uint32_t)(int16_t)*p_vertical_result);
	*p_vertical_result = IN_PAGE(*p_vertical_result, OBJECT(player)->kind);
	*p_vertical_result = LINKED(*p_vertical_result, *p_vertical_result & 3u);
	*p_vertical_result = LINKED(*p_vertical_result, (uint16_t)(*p_vertical_result << 1));
	spawn_x_position = HORSE_X_BY_KIND(*p_source_data + (uint16_t)*p_vertical_result);
	spawn_x_position = mirror_spawn_x_in_stage_five(spawn_x_position);
	*p_vertical_result = IN_PAGE(*p_vertical_result, OBJECT(player)->counter);
	stack = *p_vertical_result;
	fetch_x_offset_0_7 = spawn_x_position;
	spawn_player_group_positioned(spawn_x_position, player, p_vertical_result, p_spawn_flags, p_direction_word, p_sprite_attributes, p_source_data);
	*p_vertical_result = stack;
	OBJECT(player)->counter = *p_vertical_result;
	OBJECT(player + 0x80u)->animations = (OBJECT(player + 0x80u)->animations & 0xFF00FFFFu) | (((uint8_t)(OBJECT(player + 0x80u)->animations >> 16u) + 1u & 0xFFu) << 16u);
	check_vertical_range(player, p_vertical_result, &near_goal);
	if (near_goal)
		horse_rider_spawn_followup_group(player, p_vertical_result, p_spawn_flags, p_direction_word, p_sprite_attributes, &ignored, &ignored_2, p_source_data);
}

/* In stage 5, when the shared object's word at offset 0x50 is below 0x100, mirrors the spawn x position
   as 0x200 minus the value; otherwise returns it unchanged. */
uint32_t mirror_spawn_x_in_stage_five(uint32_t speed)
{
	if (stage_number == 5u && OBJECT(shared_object)->x < 0x100u)
	{
		speed = (uint16_t)(speed - 0x1A0u);
		speed = (uint16_t)(0u - speed);
		speed = (uint16_t)(speed + 0x60u);
	}
	return speed;
}

/* Spawns the follow-up group when check_vertical_range reports the rider in range; otherwise, unless
   fetch_scroll_line_with_direction signals carry, runs update_player_rider_attack, sets x_speed to 0x200
   (negated when facing the other way), clears counter and status bits and sets the state byte to 8. */
void handle_horse_rider_movement(uint32_t object, uint32_t *p_speed_word, uint32_t *p_sub_speed, uint32_t *p_direction, uint32_t *p_animation_state, uint32_t *p_scroll_offset, uint32_t *p_source_data)
{
	uint32_t carry = 0;
	uint32_t ignored = 0, ignored_2 = 0;

	check_vertical_range(object, p_speed_word, &carry);
	if (carry)
	{
		horse_rider_spawn_followup_group(object, p_speed_word, p_sub_speed, p_direction, p_animation_state, &ignored, &ignored_2, p_source_data);
		return;
	}
	fetch_scroll_line_with_direction(object, p_direction, p_animation_state, p_scroll_offset, p_source_data, &carry);
	if (carry == 0u)
	{
		update_player_rider_attack(object, p_speed_word, p_sub_speed, p_direction, p_animation_state, p_source_data);
		*p_speed_word = (*p_speed_word & ~0xFFFFu) | 0x200u;
		if ((OBJECT(object)->health & 0x10u) != 0u)
			*p_speed_word = (*p_speed_word & ~0xFFFFu) | (uint16_t)(0u - *p_speed_word);
		OBJECT(object)->counter = 0u;
		OBJECT(object)->status &= 0xDE7Du;
		OBJECT(object)->x_speed = *p_speed_word;
		OBJECT(object + 0x80u)->animations = (OBJECT(object + 0x80u)->animations & 0xFF00FFFFu) | 0x80000u;
	}
}

/* Clears the horse rider's velocities, spawns its boss group with facing, and sets its vertical state. */
void horse_rider_spawn_followup_group(uint32_t horse_rider, uint32_t *p_direction_byte, uint32_t *p_speed_byte, uint32_t *p_sprite_index, uint32_t *p_sprite_attributes, uint32_t *p_source_data, uint32_t *p_object_slot, uint32_t *p_source_data_2)
{
	uint32_t ignored = 0, ignored_2 = 0;

	clear_object_velocities(horse_rider);
	OBJECT(horse_rider)->status &= ~0x80u;
	rider_spawn_with_facing(horse_rider, p_direction_byte, p_speed_byte, p_sprite_index, p_sprite_attributes, p_source_data, &ignored, &ignored_2, p_object_slot, p_source_data_2);
	*p_direction_byte = set_facing_and_state_by_x(*p_direction_byte, horse_rider);
}

/* Sets the facing bit in the object's health byte to 0x10 when its x is at least 0x120 (else 0), sets
   the state byte to 5 and returns the facing value; in stage 5 it only sets the state byte to 0xD. */
uint32_t set_facing_and_state_by_x(uint32_t value, uint32_t object)
{
	if (stage_number == 5u)
	{
		OBJECT(object + 0x80u)->animations = (OBJECT(object + 0x80u)->animations & 0xFF00FFFFu) | 0xD0000u;
		return value;
	}
	value = 0u;
	probe_x_8_15 = 0u;
	if (OBJECT(object)->x >= 0x120u)
	{
		value = 0x10u;
		probe_x_8_15 = 0x10u;
	}
	OBJECT(object)->health = (OBJECT(object)->health & 0xFF00u) | (value & 0xFFu);
	OBJECT(object + 0x80u)->animations = (OBJECT(object + 0x80u)->animations & 0xFF00FFFFu) | 0x50000u;
	return value;
}

/* Computes the object's x minus its next slot's goal_position plus 2, stores that word in the result and
   sets the carry when it is below 4, that is when the object is within a couple of units of its goal. */
void check_vertical_range(uint32_t object, uint32_t *p_result, uint32_t *p_near_goal)
{
	uint16_t result = 0;

	result = (uint16_t)(OBJECT(object)->x - OBJECT(object + 0x80u)->goal_position + 2u);
	*p_near_goal = result < 4u;
	*p_result = (*p_result & 0xFFFF0000u) | result;
}

/* When boss_phase_armed is set, runs the bounty-player check on the player; if that marks the phase
   complete it plays sound 0x84, raises boss_phase_armed by 2 and sets substep to 0xC; either way it sets
   the state byte to 6. */
void player_update_phase_timer(uint32_t player, uint32_t *p_timer_result, uint32_t *p_sound_data)
{
	uint8_t sound_byte = 0;

	if (boss_phase_armed != 0u)
	{
		*p_timer_result = select_bounty_player_for_phase(player);
		if ((uint8_t)(OBJECT(player + 0x80u)->link >> 16u) != 0u)
		{
			sound_byte = 0x84u;
			*p_sound_data = queue_or_play_sound(sound_byte, *p_sound_data);
			boss_phase_armed += 2u;
			OBJECT(player)->sub_step = 0xCu;
		}
		OBJECT(player + 0x80u)->animations = (OBJECT(player + 0x80u)->animations & 0xFF00FFFFu) | 0x60000u;
		skip_player_state_noop();
	}
}

/* Empty function body that performs no operations, likely a placeholder or stub for future use. */
void skip_player_state_noop(void)
{
}

/* Returns the number 1 to 4 of the bounty winner from bounty_winner_bit (or of the first active player
   slot when no bounty bit is set) and marks the next slot's link byte when that number equals its
   y_acceleration plus one; when nobody qualifies it sets the state byte to 6 and returns 0. */
uint32_t select_bounty_player_for_phase(uint32_t player_object)
{
	uint32_t winner_number = 0;

	winner_number = 0u;
	if ((bounty_winner_bit & 1u) != 0u)
	{
		winner_number = (uint8_t)(winner_number + 1u);
		if ((uint8_t)((uint8_t)OBJECT(player_object + 0x80u)->y_acceleration + 1u) == winner_number)
			OBJECT(player_object + 0x80u)->link = (OBJECT(player_object + 0x80u)->link & 0xFF00FFFFu) | 0x10000u;
		return winner_number;
	}
	if ((bounty_winner_bit & 2u) != 0u)
	{
		winner_number = (uint8_t)(winner_number + 1u);
		winner_number = (uint8_t)(winner_number + 1u);
		if ((uint8_t)((uint8_t)OBJECT(player_object + 0x80u)->y_acceleration + 1u) == winner_number)
			OBJECT(player_object + 0x80u)->link = (OBJECT(player_object + 0x80u)->link & 0xFF00FFFFu) | 0x10000u;
		return winner_number;
	}
	if ((bounty_winner_bit & 4u) == 0u)
	{
		if ((bounty_winner_bit & 8u) != 0u)
			winner_number = (uint8_t)(winner_number + 1u);
		else
		{
			if (OBJECT(SPRITE_RAM + 0x1C80u)->flags != 0u)
			{
				winner_number = (uint8_t)(winner_number + 1u);
				if ((uint8_t)((uint8_t)OBJECT(player_object + 0x80u)->y_acceleration + 1u) == winner_number)
					OBJECT(player_object + 0x80u)->link = (OBJECT(player_object + 0x80u)->link & 0xFF00FFFFu) | 0x10000u;
				return winner_number;
			}
			if (OBJECT(SPRITE_RAM + 0x1F80u)->flags != 0u)
			{
				winner_number = (uint8_t)(winner_number + 1u);
				winner_number = (uint8_t)(winner_number + 1u);
				if ((uint8_t)((uint8_t)OBJECT(player_object + 0x80u)->y_acceleration + 1u) == winner_number)
					OBJECT(player_object + 0x80u)->link = (OBJECT(player_object + 0x80u)->link & 0xFF00FFFFu) | 0x10000u;
				return winner_number;
			}
			if (OBJECT(SPRITE_RAM + 0x2280u)->flags == 0u)
			{
				if (OBJECT(SPRITE_RAM + 0x2580u)->flags == 0u)
				{
					OBJECT(player_object + 0x80u)->animations = (OBJECT(player_object + 0x80u)->animations & 0xFF00FFFFu) | 0x60000u;
					skip_player_state_noop();
					return winner_number;
				}
				winner_number = (uint8_t)(winner_number + 1u);
				winner_number = (uint8_t)(winner_number + 1u);
				winner_number = (uint8_t)(winner_number + 1u);
				winner_number = (uint8_t)(winner_number + 1u);
				if ((uint8_t)((uint8_t)OBJECT(player_object + 0x80u)->y_acceleration + 1u) == winner_number)
					OBJECT(player_object + 0x80u)->link = (OBJECT(player_object + 0x80u)->link & 0xFF00FFFFu) | 0x10000u;
				return winner_number;
			}
		}
	}
	winner_number = (uint8_t)(winner_number + 1u);
	winner_number = (uint8_t)(winner_number + 1u);
	winner_number = (uint8_t)(winner_number + 1u);
	if ((uint8_t)((uint8_t)OBJECT(player_object + 0x80u)->y_acceleration + 1u) == winner_number)
		OBJECT(player_object + 0x80u)->link = (OBJECT(player_object + 0x80u)->link & 0xFF00FFFFu) | 0x10000u;
	return winner_number;
}

/* Counts down the object's delay byte; when it runs out, advances the state byte, calls
   spawn_riders_and_advance and clears the object's counter and two status bits. */
void delay_countdown_spawn_riders_and_advance(uint32_t *p_unused_param, uint32_t *p_unused_param_2, uint32_t *p_unused_param_3, uint32_t *p_unused_param_4, uint32_t *p_unused_param_5, uint32_t *p_projectile, uint32_t *p_unused_param_6)
{
	uint8_t delay_byte = 0;

	delay_byte = OBJECT(*p_projectile)->delay_byte;
	OBJECT(*p_projectile)->delay_byte = delay_byte - 1u;
	if (delay_byte != 1u)
	{
		skip_player_state_noop();
		return;
	}
	OBJECT(*p_projectile + 0x80u)->animations = (OBJECT(*p_projectile + 0x80u)->animations & 0xFF00FFFFu) | (((uint8_t)(OBJECT(*p_projectile + 0x80u)->animations >> 16u) + 1u & 0xFFu) << 16u);
	spawn_riders_and_advance(p_unused_param, p_unused_param_2, p_unused_param_3, p_unused_param_4, p_unused_param_5, p_projectile, p_unused_param_6);
	OBJECT(*p_projectile)->counter = 0u;
	OBJECT(*p_projectile)->status &= 0xDFFDu;
}

/* Adds the object's y_acceleration to its y_speed; once y_speed is negative it clamps the timer and, if
   terrain_flags has bit 0x40, advances the state byte, spawns a horse rider with sound and clears the
   counter and two status bits. */
void accelerate_player_then_spawn_horse_rider(uint32_t player, uint32_t *p_scroll_speed, uint32_t *p_sprite_index, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_source_data)
{
	*p_scroll_speed = (*p_scroll_speed & ~0xFFFFu) | (uint16_t)OBJECT(player)->y_acceleration;
	OBJECT(player)->y_speed += *p_scroll_speed;
	if (OBJECT(player)->y_speed >= 0)
	{
		skip_player_state_noop();
		return;
	}
	clamp_object_timer(player);
	if ((OBJECT(player)->terrain_flags & 0x40u) == 0u)
	{
		skip_player_state_noop();
		return;
	}
	OBJECT(player + 0x80u)->animations = (OBJECT(player + 0x80u)->animations & 0xFF00FFFFu) | (((uint8_t)(OBJECT(player + 0x80u)->animations >> 16u) + 1u & 0xFFu) << 16u);
	spawn_horse_rider_with_sound(player, p_scroll_speed, p_sprite_index, p_sprite_flags, p_sprite_attributes, p_source_data);
	OBJECT(player)->counter = 0u;
	OBJECT(player)->status &= 0xDFFDu;
}

/* Counts down the player's delay byte; when it runs out, sets the state byte to 3, spawns the player
   with its facing, clears mode and two status bits, and spawns the player group for its direction. */
void tick_player_spawn_countdown(uint32_t player, uint32_t *p_vertical_result, uint32_t *p_spawn_flags, uint32_t *p_direction_word, uint32_t *p_sprite_attributes, uint32_t *p_source_data)
{
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0, ignored_7 = 0;
	uint8_t delay_byte = 0;

	delay_byte = OBJECT(player)->delay_byte;
	OBJECT(player)->delay_byte = delay_byte - 1u;
	if (delay_byte != 1u)
		return;
	OBJECT(player + 0x80u)->animations = (OBJECT(player + 0x80u)->animations & 0xFF00FFFFu) | 0x30000u;
	rider_spawn_with_facing(player, p_vertical_result, &ignored, &ignored_2, p_sprite_attributes, &ignored_3, &ignored_4, &ignored_5, &ignored_6, &ignored_7);
	OBJECT(player)->mode = 0u;
	OBJECT(player)->status &= 0x93FDu;
	player_spawn_group_for_direction(player, p_vertical_result, p_spawn_flags, p_direction_word, p_sprite_attributes, p_source_data);
}

/* Loads the horse rider's sprites, spawns a player group facing left with sprite flags 0x49 and advances
   the rider's state byte. */
void horse_rider_spawn_facing_left(uint32_t horse_rider, uint32_t *p_sprite_flags, uint32_t *p_spawn_flags, uint32_t *p_spawn_data_1, uint32_t *p_spawn_data_2, uint32_t *p_sprite_index, uint32_t *p_source_data)
{
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0;

	horse_rider_load_sprites(horse_rider, &ignored, p_sprite_index, &ignored_2, &ignored_3, p_source_data);
	*p_sprite_flags = 0x49u;
	probe_x_8_15 = 0x49u;
	rider_group_spawn_facing_left(horse_rider, p_sprite_flags, p_spawn_flags, p_spawn_data_1, p_spawn_data_2, &ignored_4, &ignored_5, &ignored_2, &ignored_3, p_source_data);
	OBJECT(horse_rider + 0x80u)->animations = (OBJECT(horse_rider + 0x80u)->animations & 0xFF00FFFFu) | (((uint8_t)(OBJECT(horse_rider + 0x80u)->animations >> 16u) + 1u & 0xFFu) << 16u);
}

/* Loads the horse rider's sprites, spawns its follow-up group through player_spawn_followup_group, and
   clears its action and state flags. */
void horse_rider_load_group(uint32_t horse_rider, uint32_t *p_sprite_index, uint32_t *p_animation_link, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_sprite_count, uint32_t *p_object_slot)
{
	uint32_t ignored_7 = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0;

	if ((uint8_t)(OBJECT(horse_rider + 0x80u)->y_fixed >> 24u) == 0u)
		return;
	horse_rider_load_sprites(horse_rider, &ignored, p_sprite_count, &ignored_2, &ignored_3, &ignored_4);
	*p_sprite_index = 0x2Du;
	player_spawn_followup_group(horse_rider, p_sprite_index, p_animation_link, p_sprite_flags, p_sprite_attributes, &ignored_5, &ignored_6, &ignored_2, &ignored_3, p_object_slot, &ignored_7);
	OBJECT(horse_rider)->ride_state = 0u;
	OBJECT(horse_rider)->sub_step = 0u;
	OBJECT(horse_rider + 0x80u)->animations = (OBJECT(horse_rider + 0x80u)->animations & 0xFF00FFFFu) | (((uint8_t)(OBJECT(horse_rider + 0x80u)->animations >> 16u) + 1u & 0xFFu) << 16u);
}

/* Sets the state byte of the object's next slot to 3 when the object's frame_time is zero. */
void reset_object_state_if_stopped(uint32_t object)
{
	if (OBJECT(object)->frame_time == 0u)
		OBJECT(object + 0x80u)->animations = (OBJECT(object + 0x80u)->animations & 0xFF00FFFFu) | 0x30000u;
}

/* Loads the horse rider's sprites, spawns the next wave if needed, then sets its facing direction and
   speed based on a position comparison. */
void horse_rider_face_direction(uint32_t horse_rider, uint32_t *p_position_x, uint32_t *p_speed_byte, uint32_t *p_sprite_index, uint32_t *p_sprite_attributes, uint32_t *p_sprite_count, uint32_t *p_object_slot)
{
	uint32_t ignored_7 = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0, shared_object_pointer = 0;

	if (OBJECT(horse_rider)->ride_state == 0u)
	{
		horse_rider_load_sprites(horse_rider, &ignored, p_sprite_count, &ignored_2, &ignored_3, &ignored_4);
		*p_position_x = 0x11u;
		player_spawn_next_wave(horse_rider, p_position_x, p_speed_byte, p_sprite_index, p_sprite_attributes, &ignored_5, &ignored_6, &ignored_2, &ignored_3, p_object_slot, &ignored_7);
	}
	shared_object_pointer = shared_object;
	*p_position_x = (*p_position_x & ~0xFFFFu) | OBJECT(horse_rider)->x;
	OBJECT(horse_rider)->health &= 0xFF00u;
	*p_speed_byte = (*p_speed_byte & ~0xFFu) | 0x40u;
	if (OBJECT(shared_object_pointer)->x <= (uint16_t)*p_position_x)
	{
		*p_speed_byte = (*p_speed_byte & ~0xFFu) | (uint8_t)(0u - *p_speed_byte);
		OBJECT(horse_rider)->health = (OBJECT(horse_rider)->health & 0xFF00u) | 0x10u;
	}
	OBJECT(horse_rider)->angle = *p_speed_byte;
	OBJECT(horse_rider + 0x80u)->animations = (OBJECT(horse_rider + 0x80u)->animations & 0xFFFFFFu) | ((*p_speed_byte & 0xFFu) << 24u);
	OBJECT(horse_rider + 0x80u)->animations = (OBJECT(horse_rider + 0x80u)->animations & 0xFF00FFFFu) | (((uint8_t)(OBJECT(horse_rider + 0x80u)->animations >> 16u) + 1u & 0xFFu) << 16u);
}

/* Spawns a horse rider's player group when the rider's state is zero, loads its sprites, and increments
   the animation counter. */
void spawn_horse_rider_group(uint32_t horse_rider, uint32_t *p_sprite_index, uint32_t *p_sprite_flags, uint32_t *p_count_a, uint32_t *p_count_b, uint32_t *p_animation_state, uint32_t *p_source_data)
{
	uint32_t ignored_6 = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0;

	if (OBJECT(horse_rider)->frame_time != 0u)
		return;
	horse_rider_load_sprites(horse_rider, &ignored, p_animation_state, &ignored_2, &ignored_3, p_source_data);
	*p_sprite_index = 0x6E0000u;
	probe_x_8_15 = 0x6E0000u;
	rider_group_spawn_with_direction(horse_rider, p_sprite_index, p_sprite_flags, p_count_a, p_count_b, &ignored_4, &ignored_5, &ignored_2, &ignored_3, p_source_data, &ignored_6);
	OBJECT(horse_rider + 0x80u)->animations = (OBJECT(horse_rider + 0x80u)->animations & 0xFF00FFFFu) | (((uint8_t)(OBJECT(horse_rider + 0x80u)->animations >> 16u) + 1u & 0xFFu) << 16u);
}

/* Runs the bounty-player check for the player, sets the player's delay byte to 0x40 when that marks the
   phase, advances the state byte and returns the player number found. */
uint32_t advance_player_phase(uint32_t player)
{
	uint32_t winner_number = 0;

	winner_number = select_bounty_player_for_phase(player);
	if ((uint8_t)(OBJECT(player + 0x80u)->link >> 16u) != 0u)
		OBJECT(player)->delay_byte = 0x40u;
	OBJECT(player + 0x80u)->animations = (OBJECT(player + 0x80u)->animations & 0xFF00FFFFu) | (((uint8_t)(OBJECT(player + 0x80u)->animations >> 16u) + 1u & 0xFFu) << 16u);
	return winner_number;
}

/* When the next slot's link byte is zero it only advances the state byte; otherwise it counts down the
   delay byte and, when it runs out, spawns a wave of children from the shared object with a child script
   and advances the state byte. */
void spawn_child_wave_on_timer(uint32_t entity, uint32_t *p_spawn_count, uint32_t *p_wave_state, uint32_t *p_speed_x, uint32_t *p_speed_y, uint32_t *p_next_script)
{
	uint32_t entity_2 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;
	uint8_t delay_byte = 0;

	if ((uint8_t)(OBJECT(entity + 0x80u)->link >> 16u) == 0u)
	{
		OBJECT(entity + 0x80u)->animations = (OBJECT(entity + 0x80u)->animations & 0xFF00FFFFu) | (((uint8_t)(OBJECT(entity + 0x80u)->animations >> 16u) + 1u & 0xFFu) << 16u);
		return;
	}
	delay_byte = OBJECT(entity)->delay_byte;
	OBJECT(entity)->delay_byte = delay_byte - 1u;
	if (delay_byte != 1u)
		return;
	entity_2 = shared_object;
	*p_next_script = child_script_05892e_ADDRESS;
	spawn_wave_from_entity(entity_2, p_spawn_count, p_wave_state, p_speed_x, p_speed_y, &ignored, &ignored_2, &ignored_3, &ignored_4, p_next_script);
	OBJECT(entity + 0x80u)->animations = (OBJECT(entity + 0x80u)->animations & 0xFF00FFFFu) | (((uint8_t)(OBJECT(entity + 0x80u)->animations >> 16u) + 1u & 0xFFu) << 16u);
}

/* Does nothing unless the featured object's byte at offset 0x31 is 4; then sets the direction byte to
   0x42 and calls horse_rider_play_sound_charge with sound 0x44. */
void horse_rider_charge_sound_on_state(uint32_t horse_rider, uint32_t *p_direction_byte, uint32_t *p_speed_byte, uint32_t *p_sprite_index, uint32_t *p_sprite_attributes, uint32_t *p_sprite_count, uint32_t *p_object_slot)
{
	uint8_t sound_number = 0;

	if (featured_object == 0u || OBJECT(featured_object)->state != 4u)
		return;
	*p_direction_byte = (*p_direction_byte & ~0xFFu) | 0x42u;
	sound_number = 0x44u;
	horse_rider_play_sound_charge(sound_number, horse_rider, p_direction_byte, p_speed_byte, p_sprite_index, p_sprite_attributes, p_sprite_count, p_object_slot);
}

/* Decrements the horse rider's timer and, when it reaches one, sets the direction byte to the charge
   value and plays the charge sound with a mirrored follow-up group. */
void horse_rider_charge_sound_on_timer(uint32_t horse_rider, uint32_t *p_direction_byte, uint32_t *p_speed_byte, uint32_t *p_sprite_index, uint32_t *p_sprite_attributes, uint32_t *p_sprite_count, uint32_t *p_object_slot)
{
	uint8_t sound_number = 0;
	uint8_t delay_byte = 0;

	delay_byte = OBJECT(horse_rider)->delay_byte;
	OBJECT(horse_rider)->delay_byte = delay_byte - 1u;
	if (delay_byte != 1u)
		return;
	*p_direction_byte = (*p_direction_byte & ~0xFFu) | 0x48u;
	sound_number = 0x46u;
	horse_rider_play_sound_charge(sound_number, horse_rider, p_direction_byte, p_speed_byte, p_sprite_index, p_sprite_attributes, p_sprite_count, p_object_slot);
}

/* Plays a sound command, loads the horse rider's sprites, and spawns a mirrored follow-up player group
   when the charge flag is set. */
void horse_rider_play_sound_charge(uint8_t sound_number, uint32_t horse_rider, uint32_t *p_direction_byte, uint32_t *p_speed_byte, uint32_t *p_sprite_index, uint32_t *p_sprite_attributes, uint32_t *p_sprite_count, uint32_t *p_object_slot)
{
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;

	OBJECT(horse_rider)->delay_byte = *p_direction_byte;
	if ((uint8_t)(OBJECT(horse_rider + 0x80u)->link >> 16u) != 0u)
	{
		queue_or_play_sound(sound_number, *p_object_slot);
		horse_rider_load_sprites(horse_rider, p_direction_byte, p_sprite_count, &ignored, &ignored_2, &ignored_3);
		*p_direction_byte = (*p_direction_byte & ~0xFFFFu) | 0x756Bu;
		player_spawn_followup_mirrored(horse_rider, p_direction_byte, p_speed_byte, p_sprite_index, p_sprite_attributes, &ignored_4, &ignored, p_object_slot);
	}
	OBJECT(horse_rider + 0x80u)->animations = (OBJECT(horse_rider + 0x80u)->animations & 0xFF00FFFFu) | (((uint8_t)(OBJECT(horse_rider + 0x80u)->animations >> 16u) + 1u & 0xFFu) << 16u);
}

/* Decrements the horse rider's spawn timer and, when it reaches one, resets it and spawns the rider's
   player group. */
void tick_horse_rider_spawn_timer(uint32_t horse_rider, uint32_t *p_sprite_index, uint32_t *p_sprite_flags, uint32_t *p_count_a, uint32_t *p_count_b, uint32_t *p_animation_state, uint32_t *p_source_data)
{
	uint32_t ignored_6 = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0;
	uint8_t delay_byte = 0;

	delay_byte = OBJECT(horse_rider)->delay_byte;
	OBJECT(horse_rider)->delay_byte = delay_byte - 1u;
	if (delay_byte != 1u)
		return;
	OBJECT(horse_rider)->delay_byte = 0x40u;
	horse_rider_load_sprites(horse_rider, &ignored, p_animation_state, &ignored_2, &ignored_3, p_source_data);
	*p_sprite_index = 0x6E0000u;
	probe_x_8_15 = 0x6E0000u;
	rider_group_spawn_with_direction(horse_rider, p_sprite_index, p_sprite_flags, p_count_a, p_count_b, &ignored_4, &ignored_5, &ignored_2, &ignored_3, p_source_data, &ignored_6);
	OBJECT(horse_rider + 0x80u)->animations = (OBJECT(horse_rider + 0x80u)->animations & 0xFF00FFFFu) | (((uint8_t)(OBJECT(horse_rider + 0x80u)->animations >> 16u) + 1u & 0xFFu) << 16u);
}

/* Decrements the horse rider's countdown timer and when it reaches one, loads sprites and spawns the
   next wave, setting a flag on the level data if present. */
void horse_rider_countdown_spawn(uint32_t horse_rider, uint32_t *p_state_byte, uint32_t *p_speed_byte, uint32_t *p_sprite_index, uint32_t *p_sprite_attributes, uint32_t *p_sprite_count, uint32_t *p_object_slot)
{
	uint32_t ignored_7 = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0;
	uint8_t delay_byte = 0;

	delay_byte = OBJECT(horse_rider)->delay_byte;
	OBJECT(horse_rider)->delay_byte = delay_byte - 1u;
	if (delay_byte != 1u)
		return;
	if (shared_object != 0u)
		OBJECT(shared_object)->link = (OBJECT(shared_object)->link & 0xFFFFFFu) | 0x1000000u;
	horse_rider_load_sprites(horse_rider, &ignored, p_sprite_count, &ignored_2, &ignored_3, &ignored_4);
	if (OBJECT(horse_rider)->kind >= 2u)
	{
		*p_state_byte = 0x13u;
		player_spawn_next_wave(horse_rider, p_state_byte, p_speed_byte, p_sprite_index, p_sprite_attributes, &ignored_5, &ignored_6, &ignored_2, &ignored_3, p_object_slot, &ignored_7);
		OBJECT(horse_rider + 0x80u)->animations = (OBJECT(horse_rider + 0x80u)->animations & 0xFF00FFFFu) | 0x160000u;
		return;
	}
	*p_state_byte = 0x12u;
	player_spawn_next_wave(horse_rider, p_state_byte, p_speed_byte, p_sprite_index, p_sprite_attributes, &ignored_5, &ignored_6, &ignored_2, &ignored_3, p_object_slot, &ignored_7);
	OBJECT(horse_rider + 0x80u)->animations = (OBJECT(horse_rider + 0x80u)->animations & 0xFF00FFFFu) | (((uint8_t)(OBJECT(horse_rider + 0x80u)->animations >> 16u) + 1u & 0xFFu) << 16u);
}

/* Does nothing while the object's frame_time is non-zero; otherwise loads the horse rider's sprites,
   spawns the next wave and sets the state byte to 0x16. */
void horse_rider_spawn_next_wave(uint32_t horse_rider, uint32_t *p_state_byte, uint32_t *p_speed_byte, uint32_t *p_sprite_index, uint32_t *p_sprite_attributes, uint32_t *p_sprite_count, uint32_t *p_object_slot)
{
	uint32_t ignored_7 = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0;

	if (OBJECT(horse_rider)->frame_time != 0u)
		return;
	horse_rider_load_sprites(horse_rider, &ignored, p_sprite_count, &ignored_2, &ignored_3, &ignored_4);
	*p_state_byte = 0x13u;
	player_spawn_next_wave(horse_rider, p_state_byte, p_speed_byte, p_sprite_index, p_sprite_attributes, &ignored_5, &ignored_6, &ignored_2, &ignored_3, p_object_slot, &ignored_7);
	OBJECT(horse_rider + 0x80u)->animations = (OBJECT(horse_rider + 0x80u)->animations & 0xFF00FFFFu) | 0x160000u;
}

/* Spawns the player on its first activation by clearing its active flag and calling
   player_spawn_with_facing, then optionally plays a sound and sets its animation state. */
void spawn_player_on_first_activation(uint32_t player, uint32_t *p_spawn_flags, uint32_t *p_sprite_index, uint32_t *p_sprite_attributes, uint32_t *p_sprite_count, uint32_t *p_sound_data)
{
	uint8_t sound_byte = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;

	if (OBJECT(player)->frame_time == 0u)
	{
		OBJECT(player)->ride_state = 0u;
		rider_spawn_with_facing(player, p_spawn_flags, p_sprite_index, p_sprite_attributes, p_sprite_count, &ignored, &ignored_2, &ignored_3, &ignored_4, p_sound_data);
		if ((uint8_t)(OBJECT(player + 0x80u)->link >> 16u) != 0u)
		{
			sound_byte = 0x84u;
			*p_sound_data = queue_or_play_sound(sound_byte, *p_sound_data);
			boss_phase_armed += 2u;
			OBJECT(player)->sub_step = 0xCu;
		}
		OBJECT(player + 0x80u)->animations = (OBJECT(player + 0x80u)->animations & 0xFF00FFFFu) | 0x60000u;
		skip_player_state_noop();
	}
}

/* Empty function that does nothing. */
void skip_mount_update(void)
{
}
