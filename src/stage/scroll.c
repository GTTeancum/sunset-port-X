/**
 *    Name:        stage/scroll.c
 *    Description: the stage's scroll and camera
 *    Version:     0.1.0
 *    Created:     29-11-2026
 *    Modified:    12-12-2026
 *    Author:      Sebastian Toyos
 *
 *    Sunset Riders (arcade, Konami 1991): the game's 68000 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Resets player 1's lives and continue data, then sets player 1's lives to the credits times lives per
   credit (one credit in free play) up to 255 and clears the credits. */
void give_player_one_lives_from_credits(uint32_t *p_count, uint32_t *p_result)
{
	uint32_t lives = 0;

	clear_player_one_state(p_count, p_result);
	lives = COIN_CREDIT(COIN_CREDIT_ADDRESS(0))->credits;
	if (free_play != 0u)
		lives = 1u;
	fetch_x_offset_16_31 = 0u;
	lives = lives * lives_per_credit;
	if (lives >= 0x100u)
		lives = 0xFFu;
	PLAYER_RECORD(PLAYER_RECORD_ADDRESS(0))->lives = lives;
	COIN_CREDIT(COIN_CREDIT_ADDRESS(0))->credits = 0u;
}

/* Resets player 2's lives and continue data, then sets player 2's lives to the credits times lives per
   credit (one credit in free play) up to 255 and clears the credits. */
void give_player_two_lives_from_credits(uint32_t *p_count, uint32_t *p_result)
{
	uint32_t lives = 0;

	clear_player_two_state(p_count, p_result);
	lives = COIN_CREDIT(COIN_CREDIT_ADDRESS(1))->credits;
	if (free_play != 0u)
		lives = 1u;
	fetch_x_offset_16_31 = 0u;
	lives = lives * lives_per_credit;
	if (lives >= 0x100u)
		lives = 0xFFu;
	PLAYER_RECORD(PLAYER_RECORD_ADDRESS(1))->lives = lives;
	COIN_CREDIT(COIN_CREDIT_ADDRESS(1))->credits = 0u;
}

/* Resets player 3's lives and continue data, then sets player 3's lives to the credits times lives per
   credit (one credit in free play) up to 255 and clears the credits. */
void give_player_three_lives_from_credits(uint32_t *p_count, uint32_t *p_result)
{
	uint32_t lives = 0;

	clear_player_three_state(p_count, p_result);
	lives = COIN_CREDIT(COIN_CREDIT_ADDRESS(2))->credits;
	if (free_play != 0u)
		lives = 1u;
	fetch_x_offset_16_31 = 0u;
	lives = lives * lives_per_credit;
	if (lives >= 0x100u)
		lives = 0xFFu;
	PLAYER_RECORD(PLAYER_RECORD_ADDRESS(2))->lives = lives;
	COIN_CREDIT(COIN_CREDIT_ADDRESS(2))->credits = 0u;
}

/* Resets player 4's lives and continue data, then sets player 4's lives to the credits times lives per
   credit (one credit in free play) up to 255 and clears the credits. */
void give_player_four_lives_from_credits(uint32_t *p_count, uint32_t *p_result)
{
	uint32_t lives = 0;

	clear_player_four_state(p_count, p_result);
	lives = COIN_CREDIT(COIN_CREDIT_ADDRESS(3))->credits;
	if (free_play != 0u)
		lives = 1u;
	fetch_x_offset_16_31 = 0u;
	lives = lives * lives_per_credit;
	if (lives >= 0x100u)
		lives = 0xFFu;
	PLAYER_RECORD(PLAYER_RECORD_ADDRESS(3))->lives = lives;
	COIN_CREDIT(COIN_CREDIT_ADDRESS(3))->credits = 0u;
}

/* Moves the entering-player bits into the spawning-player bits and clears the entering bits when any are
   set. */
void propagate_pending_flag(void)
{
	uint8_t pending_flag = 0;
	uint8_t entering_count = 0;

	entering_count = players_entering;
	pending_flag = entering_count;
	if (entering_count != 0u)
	{
		players_spawning |= pending_flag;
		players_entering = 0u;
		return;
	}
}

/* Handles the players flagged as dying: counts a life lost and takes a life from each, marking the
   player as entering again while lives remain, and with none left removes the player from the game and,
   when continues are open, starts the continue timer with sound 0x39. Also switches to scene 6 when the
   attract scene timeout expires or when nobody is playing. */
void process_dying_players_and_continues(void)
{
	uint8_t sound_byte = 0;
	uint32_t ignored = 0;
	uint8_t saved_p1_lives = 0, saved_p2_lives = 0, saved_p3_lives = 0, saved_p4_lives = 0;
	uint16_t saved_scene_timeout = 0;

	if (game_on == 0u)
	{
		saved_scene_timeout = scene_timeout;
		scene_timeout = saved_scene_timeout - 1u;
		if (saved_scene_timeout <= 1u)
		{
			game_scene = 6u;
			scene_step = 0u;
			return;
		}
	}
	if (players_playing == 0u)
	{
		if ((vblank_count & 1u) != 0u)
			return;
		game_scene = 6u;
		scene_step = 0u;
		return;
	}
	if (players_dying == 0u)
		return;
	if ((players_dying & 1u) != 0u)
	{
		if (PLAYER_RECORD(PLAYER_RECORD_ADDRESS(0))->lives > 1u || scene_step == 0u)
		{
			if (p1_lives_lost != 0xFFu)
				p1_lives_lost++;
			saved_p1_lives = PLAYER_RECORD(PLAYER_RECORD_ADDRESS(0))->lives;
			PLAYER_RECORD(PLAYER_RECORD_ADDRESS(0))->lives = saved_p1_lives - 1u;
			if (saved_p1_lives == 0u)
				PLAYER_RECORD(PLAYER_RECORD_ADDRESS(0))->lives = 0u;
			if (PLAYER_RECORD(PLAYER_RECORD_ADDRESS(0))->lives == 0u)
			{
				players_playing &= ~1u;
				players_in_game &= ~1u;
				if (game_on != 0u)
				{
					if (continues_closed == 0u)
					{
						players_continuing |= 1u;
						PLAYER_RECORD(PLAYER_RECORD_ADDRESS(0))->continue_timer = 0x13u;
						sound_byte = 0x39u;
						queue_or_play_sound(sound_byte, 0u);
					}
					empty_player_one_game_over_hook();
				}
			}
			else
				players_entering |= 1u;
		}
		else
			players_entering |= 1u;
	}
	if ((players_dying & 2u) != 0u)
	{
		if (PLAYER_RECORD(PLAYER_RECORD_ADDRESS(1))->lives > 1u || scene_step == 0u)
		{
			if (p2_lives_lost != 0xFFu)
				p2_lives_lost++;
			saved_p2_lives = PLAYER_RECORD(PLAYER_RECORD_ADDRESS(1))->lives;
			PLAYER_RECORD(PLAYER_RECORD_ADDRESS(1))->lives = saved_p2_lives - 1u;
			if (saved_p2_lives == 0u)
				PLAYER_RECORD(PLAYER_RECORD_ADDRESS(1))->lives = 0u;
			if (PLAYER_RECORD(PLAYER_RECORD_ADDRESS(1))->lives == 0u)
			{
				players_playing &= ~2u;
				players_in_game &= ~2u;
				if (game_on != 0u)
				{
					if (continues_closed == 0u)
					{
						players_continuing |= 2u;
						PLAYER_RECORD(PLAYER_RECORD_ADDRESS(1))->continue_timer = 0x13u;
						sound_byte = 0x39u;
						queue_or_play_sound(sound_byte, ignored);
					}
					empty_player_two_game_over_hook();
				}
			}
			else
				players_entering |= 2u;
		}
		else
			players_entering |= 2u;
	}
	if ((players_dying & 4u) != 0u)
	{
		if (PLAYER_RECORD(PLAYER_RECORD_ADDRESS(2))->lives > 1u || scene_step == 0u)
		{
			if (p3_lives_lost != 0xFFu)
				p3_lives_lost++;
			saved_p3_lives = PLAYER_RECORD(PLAYER_RECORD_ADDRESS(2))->lives;
			PLAYER_RECORD(PLAYER_RECORD_ADDRESS(2))->lives = saved_p3_lives - 1u;
			if (saved_p3_lives == 0u)
				PLAYER_RECORD(PLAYER_RECORD_ADDRESS(2))->lives = 0u;
			if (PLAYER_RECORD(PLAYER_RECORD_ADDRESS(2))->lives == 0u)
			{
				players_playing &= ~4u;
				players_in_game &= ~4u;
				if (game_on != 0u && continues_closed == 0u)
				{
					players_continuing |= 4u;
					PLAYER_RECORD(PLAYER_RECORD_ADDRESS(2))->continue_timer = 0x13u;
					sound_byte = 0x39u;
					queue_or_play_sound(sound_byte, ignored);
				}
			}
			else
				players_entering |= 4u;
		}
		else
			players_entering |= 4u;
	}
	if ((players_dying & 8u) == 0u)
	{
		players_dying_copy = players_dying;
		players_dying = 0u;
		if (players_playing != 0u)
			return;
		if ((vblank_count & 1u) == 0u)
		{
			game_scene = 6u;
			scene_step = 0u;
		}
		return;
	}
	if (PLAYER_RECORD(PLAYER_RECORD_ADDRESS(3))->lives > 1u || scene_step == 0u)
	{
		if (p4_lives_lost != 0xFFu)
			p4_lives_lost++;
		saved_p4_lives = PLAYER_RECORD(PLAYER_RECORD_ADDRESS(3))->lives;
		PLAYER_RECORD(PLAYER_RECORD_ADDRESS(3))->lives = saved_p4_lives - 1u;
		if (saved_p4_lives == 0u)
			PLAYER_RECORD(PLAYER_RECORD_ADDRESS(3))->lives = 0u;
		if (PLAYER_RECORD(PLAYER_RECORD_ADDRESS(3))->lives == 0u)
		{
			players_playing &= ~8u;
			players_in_game &= ~8u;
			if (game_on == 0u || continues_closed != 0u)
			{
				players_dying_copy = players_dying;
				players_dying = 0u;
				if (players_playing == 0u)
				{
					if ((vblank_count & 1u) == 0u)
					{
						game_scene = 6u;
						scene_step = 0u;
					}
				}
				return;
			}
			players_continuing |= 8u;
			PLAYER_RECORD(PLAYER_RECORD_ADDRESS(3))->continue_timer = 0x13u;
			sound_byte = 0x39u;
			queue_or_play_sound(sound_byte, ignored);
			players_dying_copy = players_dying;
			players_dying = 0u;
			if (players_playing == 0u)
			{
				if ((vblank_count & 1u) == 0u)
				{
					game_scene = 6u;
					scene_step = 0u;
				}
			}
			return;
		}
		players_entering |= 8u;
		players_dying_copy = players_dying;
		players_dying = 0u;
		if (players_playing == 0u)
		{
			if ((vblank_count & 1u) == 0u)
			{
				game_scene = 6u;
				scene_step = 0u;
			}
		}
		return;
	}
	players_entering |= 8u;
	players_dying_copy = players_dying;
	players_dying = 0u;
	if (players_playing == 0u)
	{
		if ((vblank_count & 1u) == 0u)
		{
			game_scene = 6u;
			scene_step = 0u;
		}
	}
}

/* Clears the scroll state memory block, resets the scroll state machine, loads the stage record, and
   updates the stage display. */
void reset_scroll_and_stage_state(void)
{
	uint16_t count = 0;
	uint32_t ignored = 0, ignored_2 = 0, scroll_buffer_pointer = 0, zero_word = 0;
	uint16_t rows_remaining = 0;

	zero_word = 0u;
	scroll_buffer_pointer = push_speed_x_ADDRESS;
	count = 0x1FFu;
	do
	{
		SCROLL_CLEAR_LONG(scroll_buffer_pointer) = zero_word;
		rows_remaining = count - 1u;
		count = rows_remaining;
		scroll_buffer_pointer += 4u;
	} while (rows_remaining != 0xFFFFu);
	init_scroll_state(&ignored, &ignored_2);
	load_stage_record();
	update_stage_display();
	camera_stopped = 0u;
	camera_stop_pending = 0u;
	stage_intro_active = 0u;
	stage_intro_step = 0u;
}

/* Sets up the tile layers for the current stage: resets them for stage 1, starts them for stage 4 and
   clears them for the other stages. */
void update_stage_display(void)
{
	switch (stage_number)
	{
	case 1:
		reset_stage_display();
		return;
	case 0:
	case 2:
	case 3:
	case 5:
	case 6:
	case 7:
		clear_stage_display();
		return;
	case 4:
		start_stage_display();
		return;
	}
}

/* Sets layer A's tile chip bits, flags it for parallax and sets its parallax start, divisors and row
   counts, then calls clear_stage_display. */
void reset_stage_display(void)
{
	io_write8(TILES_603900, io_read8(TILES_603900) & ~3u);
	io_write8(TILES_603900, io_read8(TILES_603900) | 2u);
	layer_a_scroll_flags |= 4u;
	a_parallax_one = layer_a_x;
	a_parallax_two = layer_a_x;
	a_parallax_divisor_one = 0x10u;
	a_parallax_divisor_two = 8u;
	parallax_rows_one = 9u;
	parallax_rows_two = 2u;
	clear_stage_display();
}

/* Does nothing; it is the no-op handler for the stages that need no layer setup. */
void clear_stage_display(void)
{
}

/* Sets layer B's tile chip bits, flags it for parallax and sets its parallax start, divisors and row
   counts. */
void start_stage_display(void)
{
	io_write8(TILES_603900, io_read8(TILES_603900) & 0xE7u);
	io_write8(TILES_603900, io_read8(TILES_603900) | 0x10u);
	layer_b_scroll_flags |= 4u;
	b_parallax_one = layer_b_x;
	b_parallax_two = layer_b_x;
	b_parallax_divisor_one = 0x10u;
	b_parallax_divisor_two = 8u;
	parallax_rows_one = 0xDu;
	parallax_rows_two = 2u;
}

/* Reads the current stage's record from the area table and loads all layer priorities, tile settings,
   and display parameters into the stage state. */
void load_stage_record(void)
{
	uint32_t record_pointer = 0;

	record_pointer = TABLE32(area_records, (uint32_t)(int16_t)((uint32_t)(int8_t)stage_number << 2));
	layer_control_flags = STAGE_RECORD(record_pointer)->control_flags;
	record_pointer++;
	layer_a_map_rows = STAGE_RECORD(record_pointer - 0x1u)->a_map_rows;
	record_pointer++;
	layer_a_tile_setting = STAGE_RECORD(record_pointer - 0x2u)->a_tile_setting;
	record_pointer += 2u;
	layer_b_tile_setting = STAGE_RECORD(record_pointer - 0x4u)->b_tile_setting;
	record_pointer += 2u;
	layer_b_map_rows = (layer_b_map_rows & 0xFFu) | ((STAGE_RECORD(record_pointer - 0x6u)->b_map_rows & 0xFFu) << 8u);
	record_pointer++;
	scroll_direction_flags = STAGE_RECORD(record_pointer - 0x7u)->scroll_directions;
	next_scroll_direction = scroll_direction_flags;
	record_pointer++;
	camera_end_progress = STAGE_RECORD(record_pointer - 0x8u)->camera_end;
	record_pointer += 2u;
	layer_a_camera_keys = STAGE_RECORD(record_pointer - 0xAu)->a_camera_keys;
	record_pointer += 4u;
	layer_b_camera_keys = STAGE_RECORD(record_pointer - 0xEu)->b_camera_keys;
	record_pointer += 4u;
	layer_a_map_data = STAGE_RECORD(record_pointer - 0x12u)->a_map;
	record_pointer += 4u;
	layer_b_map_data = STAGE_RECORD(record_pointer - 0x16u)->b_map;
	record_pointer += 4u;
	stage_record_spare_three = STAGE_RECORD(record_pointer - 0x1Au)->spare_pointer_one;
	record_pointer += 4u;
	stage_record_spare_four = STAGE_RECORD(record_pointer - 0x1Eu)->spare_pointer_two;
	record_pointer += 4u;
	stage_record_spare_one = STAGE_RECORD(record_pointer - 0x22u)->spare_pointer_three;
	record_pointer += 4u;
	stage_record_spare_two = STAGE_RECORD(record_pointer - 0x26u)->spare_pointer_four;
	record_pointer += 4u;
	layer_a_block_table = STAGE_RECORD(record_pointer - 0x2Au)->a_block_table;
	record_pointer += 4u;
	layer_b_block_table = STAGE_RECORD(record_pointer - 0x2Eu)->b_block_table;
	record_pointer += 4u;
	layer_a_x = (layer_a_x & 0xFFFFu) | ((STAGE_RECORD(record_pointer - 0x32u)->a_x & 0xFFFFu) << 16u);
	record_pointer += 2u;
	layer_a_y = (layer_a_y & 0xFFFFu) | ((STAGE_RECORD(record_pointer - 0x34u)->a_y & 0xFFFFu) << 16u);
	layer_a_base_y = (layer_a_base_y & 0xFFFFu) | (((uint16_t)(layer_a_y >> 16u) & 0xFFFFu) << 16u);
	record_pointer += 2u;
	layer_b_x = (layer_b_x & 0xFFFFu) | ((STAGE_RECORD(record_pointer - 0x36u)->b_x & 0xFFFFu) << 16u);
	record_pointer += 2u;
	layer_b_y = (layer_b_y & 0xFFFFu) | ((STAGE_RECORD(record_pointer - 0x38u)->b_y & 0xFFFFu) << 16u);
	layer_b_base_y = (layer_b_base_y & 0xFFFFu) | (((uint16_t)(layer_b_y >> 16u) & 0xFFFFu) << 16u);
	record_pointer += 2u;
	layer_a_rate_x = STAGE_RECORD(record_pointer - 0x3Au)->a_rate_x;
	record_pointer += 4u;
	layer_a_rate_y = STAGE_RECORD(record_pointer - 0x3Eu)->a_rate_y;
	record_pointer += 4u;
	layer_b_rate_x = STAGE_RECORD(record_pointer - 0x42u)->b_rate_x;
	record_pointer += 4u;
	layer_b_rate_y = STAGE_RECORD(record_pointer - 0x46u)->b_rate_y;
	record_pointer += 4u;
	layer_a_progress = STAGE_RECORD(record_pointer - 0x4Au)->a_progress;
	record_pointer += 2u;
	layer_b_progress = (layer_b_progress & 0xFFFFu) | ((STAGE_RECORD(record_pointer - 0x4Cu)->b_progress & 0xFFFFu) << 16u);
	record_pointer += 2u;
	io_write8(PRIORITY_5C0709, STAGE_RECORD(record_pointer - 0x4Eu)->priority_a);
	record_pointer++;
	io_write8(PRIORITY_5C0707, STAGE_RECORD(record_pointer - 0x4Fu)->priority_b);
	record_pointer++;
	io_write8(TILES_603B00, STAGE_RECORD(record_pointer - 0x50u)->tile_bank_a);
	record_pointer++;
	io_write8(TILES_603E00, STAGE_RECORD(record_pointer - 0x51u)->tile_bank_b);
	record_pointer++;
	layer_a_wrap_one = STAGE_RECORD(record_pointer - 0x52u)->a_wrap_one;
	record_pointer++;
	layer_a_wrap_two = STAGE_RECORD(record_pointer - 0x53u)->a_wrap_two;
	record_pointer++;
	layer_a_wrap_three = STAGE_RECORD(record_pointer - 0x54u)->a_wrap_three;
	record_pointer++;
	layer_a_wrap_four = STAGE_RECORD(record_pointer - 0x55u)->a_wrap_four;
	record_pointer++;
	layer_b_wrap_one = STAGE_RECORD(record_pointer - 0x56u)->b_wrap_one;
	record_pointer++;
	layer_b_wrap_two = STAGE_RECORD(record_pointer - 0x57u)->b_wrap_two;
	record_pointer++;
	layer_b_wrap_three = STAGE_RECORD(record_pointer - 0x58u)->b_wrap_three;
	record_pointer++;
	layer_b_wrap_four = STAGE_RECORD(record_pointer - 0x59u)->b_wrap_four;
	record_pointer++;
	layer_a_animated_tile_list = STAGE_RECORD(record_pointer - 0x5Au)->a_animated_tile_list;
	record_pointer += 4u;
	layer_b_animated_tile_list = STAGE_RECORD(record_pointer - 0x5Eu)->b_animated_tile_list;
	record_pointer += 4u;
	layer_a_tile_base = STAGE_RECORD(record_pointer - 0x62u)->a_tile_base;
	record_pointer += 4u;
	layer_b_tile_base = STAGE_RECORD(record_pointer - 0x66u)->b_tile_base;
	record_pointer += 4u;
	layer_a_palette_base = STAGE_RECORD(record_pointer - 0x6Au)->a_palette_base;
	layer_b_palette_base = STAGE_RECORD(record_pointer - 0x6Au)->b_palette_base;
}

/* Sets a pending event flag and initialises camera speeds or clears the stage flag depending on the
   current event mode. */
void trigger_camera_event(void)
{
	stage_intro_active = 1u;
	switch (stage_intro_step)
	{
	case 0:
		init_camera_speeds();
		return;
	case 1:
		clear_stage_flag();
		return;
	}
}

/* Resets the camera state and scroll speed accumulators for both axes, applying direction flags to set
   the initial scroll direction and speed, then writes a speed command into the wave buffer. */
void init_camera_speeds(void)
{
	uint16_t value = 0;
	uint32_t layer_b_initial_speed_x = 0, layer_b_initial_x_offset = 0, layer_b_speed = 0, layer_b_x_step = 0;

	push_speed_x = 0;
	push_speed_y = 0;
	push_speed_spare_x = 0u;
	push_speed_spare_y = 0u;
	section_flags = 0u;
	screen_building = 1u;
	layer_a_start_x = layer_a_x;
	layer_b_start_x = layer_b_x;
	saved_layer_control = layer_control_flags;
	layer_control_flags = (layer_control_flags | 0x11u) & 0x7Fu;
	layer_b_speed = 0x40000u;
	prescroll_frames = 0x58u;
	layer_b_x_step = 0xFEA00000u;
	if ((scroll_direction_flags & 1u) != 0u)
	{
		layer_b_speed = 0u - layer_b_speed;
		layer_b_x_step = 0u - layer_b_x_step;
	}
	layer_a_x += layer_b_x_step;
	layer_a_x &= ~0x1FFFFFu;
	layer_a_speed_x = layer_b_speed;
	layer_b_initial_speed_x = 0x40000u;
	layer_b_initial_x_offset = 0xFEA00000u;
	if ((scroll_direction_flags & 4u) != 0u)
	{
		layer_b_initial_speed_x = 0u - layer_b_initial_speed_x;
		layer_b_initial_x_offset = 0u - layer_b_initial_x_offset;
	}
	layer_b_x += layer_b_initial_x_offset;
	layer_b_x &= ~0x1FFFFFu;
	layer_b_speed_x = layer_b_initial_speed_x;
	if (stage_number == 4u)
		layer_b_x = 0u;
	value = 0x1300u;
	enqueue_job_word(value);
	stage_intro_step++;
}

/* Clears the stage intro active flag once the screen is built. */
void clear_stage_flag(void)
{
	if (screen_building == 0u)
		stage_intro_active = 0u;
}

/* Updates the camera and renders both scroll layers, applies the pending layer speeds, scroll directions
   and camera stop, dispatches the queued screen commands of layers A and B, and times the GO prompt,
   playing sound 0xD, 0xE or 0x5E. */
void render_scroll_and_camera(uint32_t *p_scroll_command_byte, uint32_t *p_flipped_scroll_accumulator, uint32_t *p_camera_x, uint32_t *p_camera_y, uint32_t *p_vertical_speed, uint32_t *p_horizontal_speed, uint32_t *p_source_table)
{
	uint8_t sound_byte = 0;
	uint32_t axis_value = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;
	uint8_t prompt_countdown = 0;

	place_layer_a_animated_tiles(p_camera_x, p_camera_y, p_horizontal_speed, p_source_table);
	place_layer_b_animated_tiles(p_camera_x, p_camera_y, p_horizontal_speed, p_source_table);
	update_animated_tiles(p_camera_x, p_camera_y, p_horizontal_speed, p_source_table);
	update_camera_scroll(p_camera_x, p_camera_y, p_vertical_speed, p_horizontal_speed);
	update_vertical_camera_scroll(p_camera_x, p_camera_y, p_vertical_speed, p_horizontal_speed);
	render_normal_scroll_layer(&ignored, &ignored_2, p_camera_x, p_camera_y, p_vertical_speed, p_horizontal_speed, &ignored_3, p_source_table, &ignored_4);
	render_flipped_scroll_layer(p_scroll_command_byte, p_flipped_scroll_accumulator, p_camera_x, p_camera_y, p_vertical_speed, p_horizontal_speed, &ignored_3, p_source_table, &ignored_4);
	layer_a_speed_x = layer_a_rate_x;
	layer_a_speed_y = layer_a_rate_y;
	layer_b_speed_x = layer_b_rate_x;
	layer_b_speed_y = layer_b_rate_y;
	scroll_direction_flags = next_scroll_direction;
	section_flags = next_camera_control;
	camera_stopped = camera_stop_pending;
	axis_value = layer_a_scroll_flags_ADDRESS;
	*p_scroll_command_byte = (*p_scroll_command_byte & ~0xFFu) | screen_command_a;
	probe_y_0_15 = (probe_y_0_15 & ~0xFFu) | screen_command_arg_a;
	dispatch_screen_command(*p_scroll_command_byte, axis_value, p_horizontal_speed, p_source_table);
	screen_command_a = 0u;
	axis_value = layer_b_scroll_flags_ADDRESS;
	*p_scroll_command_byte = (*p_scroll_command_byte & ~0xFFu) | screen_command_b;
	probe_y_0_15 = (probe_y_0_15 & ~0xFFu) | screen_command_arg_b;
	dispatch_screen_command(*p_scroll_command_byte, axis_value, p_horizontal_speed, p_source_table);
	screen_command_b = 0u;
	if (push_scroll_mode == 0u || (int8_t)push_scroll_mode < 0)
	{
		return;
	}
	if (go_prompt_timer != 0u)
	{
		prompt_countdown = go_prompt_timer;
		go_prompt_timer = prompt_countdown - 1u;
		if (prompt_countdown != 1u)
		{
			return;
		}
	}
	if (go_prompt_ready == 0u)
	{
		go_prompt_timer = 0x10u;
		sound_byte = 0xDu;
		queue_or_play_sound(sound_byte, ignored_4);
		return;
	}
	go_prompt_timer = 0x18u;
	*p_scroll_command_byte = (*p_scroll_command_byte & ~0xFFu) | go_prompt_count;
	*p_scroll_command_byte = (*p_scroll_command_byte & ~0xFFu) | (uint8_t)(*p_scroll_command_byte + 1u);
	go_prompt_count = *p_scroll_command_byte;
	if ((uint8_t)*p_scroll_command_byte < 2u)
	{
		if (camera_stopped != 0u)
		{
			sound_byte = 0x5Eu;
			queue_or_play_sound(sound_byte, ignored_4);
			return;
		}
		sound_byte = 0xEu;
		queue_or_play_sound(sound_byte, ignored_4);
		return;
	}
	if ((uint8_t)*p_scroll_command_byte == 2u)
	{
		return;
	}
	go_prompt_count = 0u;
	if (camera_stopped != 0u)
	{
		sound_byte = 0x5Eu;
		queue_or_play_sound(sound_byte, ignored_4);
		return;
	}
	sound_byte = 0xEu;
	queue_or_play_sound(sound_byte, ignored_4);
}

/* Updates the camera scroll position by computing the scroll speed, clamping it to the stage boundary,
   and reading a camera keyframe table when the camera reaches the end of the current segment. */
void update_camera_scroll(uint32_t *p_camera_x, uint32_t *p_scroll_speed, uint32_t *p_vertical_speed, uint32_t *p_horizontal_speed)
{
	uint32_t zero = 0;
	uint8_t command_byte = 0;
	uint32_t ignored = 0, keyframe_cursor = 0, overshoot_past_stage_end = 0, scroll_delta = 0, scroll_speed_word = 0, speed_index = 0, stage_end_position = 0;
	uint32_t current_camera_x = 0, camera_x_at_keyframe_check = 0, distance_to_keyframe = 0;

	set_stage_camera_pan();
	layer_a_step_x = 0;
	layer_a_step_y = 0;
	if ((layer_control_flags & 8u) != 0u)
		return;
	compute_scroll_speed(&scroll_delta, &scroll_speed_word, &speed_index);
	fetch_x_offset_16_31 = scroll_speed_word;
	if (scroll_delta == 0u)
	{
		scroll_speed_word = (scroll_speed_word & 0xFFFFu) | (fetch_x_offset_16_31 & ~0xFFFFu);
		scroll_delta = scroll_speed_word;
		if ((int32_t)scroll_speed_word < 0)
			scroll_delta = 0u - scroll_delta;
	}
	else if ((int32_t)scroll_delta < 0)
		scroll_delta = 0u - scroll_delta;
	*p_camera_x = AT32(layer_a_progress, -2) + scroll_delta;
	AT32(layer_a_progress, -2) = *p_camera_x;
	*p_horizontal_speed = scroll_delta;
	stage_end_position = camera_end_progress;
	stage_end_position = (stage_end_position << 16) | (stage_end_position >> 16);
	current_camera_x = *p_camera_x;
	overshoot_past_stage_end = current_camera_x - stage_end_position;
	if ((int32_t)stage_end_position <= (int32_t)current_camera_x)
	{
		AT32(layer_a_progress, -2) = stage_end_position;
		camera_stop_pending = 1u;
		next_camera_control &= 0x7Fu;
		scroll_delta -= overshoot_past_stage_end;
		second_probe_x_0_15 = *p_camera_x & 0xFF00u;
		get_horizontal_camera_speed(scroll_delta, speed_index, p_scroll_speed, p_vertical_speed);
		return;
	}
	keyframe_cursor = layer_a_camera_keys;
	*p_scroll_speed = mem_read16(keyframe_cursor);
	keyframe_cursor += 2u;
	if (*p_scroll_speed == 0xFFFFu)
	{
		nearby_player = keyframe_cursor;
		second_probe_x_0_15 = *p_camera_x & 0xFF00u;
		get_horizontal_camera_speed(scroll_delta, speed_index, p_scroll_speed, p_vertical_speed);
		return;
	}
	*p_scroll_speed = (*p_scroll_speed << 16) | (*p_scroll_speed >> 16);
	camera_x_at_keyframe_check = *p_camera_x;
	distance_to_keyframe = camera_x_at_keyframe_check - *p_scroll_speed;
	zero = distance_to_keyframe == 0u;
	*p_camera_x = distance_to_keyframe;
	if (camera_x_at_keyframe_check < *p_scroll_speed)
	{
		nearby_player = keyframe_cursor;
		second_probe_x_0_15 = *p_camera_x & 0xFF00u;
		get_horizontal_camera_speed(scroll_delta, speed_index, p_scroll_speed, p_vertical_speed);
		return;
	}
	if (zero == 0u && (mem_read32(keyframe_cursor) != (uint32_t)layer_a_speed_x || mem_read32(keyframe_cursor + 4u) != (uint32_t)layer_a_speed_y))
	{
		AT32(layer_a_progress, -2) = *p_scroll_speed;
		scroll_delta -= *p_camera_x;
	}
	get_horizontal_camera_speed(scroll_delta, speed_index, &ignored, p_vertical_speed);
	layer_a_rate_x = mem_read32(keyframe_cursor);
	keyframe_cursor += 4u;
	*p_scroll_speed = mem_read32(keyframe_cursor);
	layer_a_rate_y = *p_scroll_speed;
	keyframe_cursor += 4u;
	*p_scroll_speed = (*p_scroll_speed & ~0xFFu) | mem_read8(keyframe_cursor);
	next_scroll_direction &= ~3u;
	next_scroll_direction |= *p_scroll_speed;
	keyframe_cursor++;
	*p_scroll_speed = (*p_scroll_speed & ~0xFFu) | mem_read8(keyframe_cursor);
	next_camera_control = *p_scroll_speed;
	keyframe_cursor++;
	command_byte = mem_read8(keyframe_cursor);
	keyframe_cursor++;
	screen_command_a = mem_read8(keyframe_cursor);
	screen_command_arg_a = command_byte;
	keyframe_cursor++;
	layer_a_camera_keys = keyframe_cursor;
	nearby_player = keyframe_cursor;
	second_probe_x_0_15 = *p_camera_x & 0xFF00u;
	probe_tile_number_8_15 = *p_scroll_speed;
}

/* Computes the horizontal camera scroll speed by scaling or snapping the current rate, then stores and
   returns both speed components. */
void get_horizontal_camera_speed(uint32_t speed_factor, uint8_t snap_flag, uint32_t *p_x_speed, uint32_t *p_y_speed)
{
	uint32_t raw_x_speed = 0, raw_y_speed = 0;

	if (snap_flag == 0u)
	{
		*p_x_speed = layer_a_speed_x;
		*p_y_speed = layer_a_speed_y;
		scale_speed_pair(speed_factor, p_x_speed, p_y_speed);
	}
	else
	{
		raw_x_speed = layer_a_speed_x;
		*p_x_speed = raw_x_speed;
		if (raw_x_speed != 0u)
		{
			if (layer_a_speed_x >= 0)
				*p_x_speed = speed_factor;
			else
				*p_x_speed = 0u - speed_factor;
		}
		raw_y_speed = layer_a_speed_y;
		*p_y_speed = raw_y_speed;
		if (raw_y_speed != 0u)
		{
			if (layer_a_speed_y >= 0)
				*p_y_speed = speed_factor;
			else
				*p_y_speed = 0u - speed_factor;
		}
	}
	*p_x_speed = *p_x_speed >> 8;
	*p_y_speed = *p_y_speed >> 8;
	layer_a_step_x = *p_x_speed;
	layer_a_step_y = *p_y_speed;
	probe_tile_number_8_15 = *p_x_speed;
	probe_tile_kind_0_15 = *p_y_speed;
}

/* Scales both a speed pair by a fixed-point factor derived from the first argument's upper byte. */
void scale_speed_pair(uint32_t factor, uint32_t *p_scaled_x_speed, uint32_t *p_scaled_y_speed)
{
	factor = factor >> 8;
	*p_scaled_x_speed = (uint32_t)(int16_t)(*p_scaled_x_speed >> 8) * (int16_t)factor;
	*p_scaled_y_speed = (uint32_t)(int16_t)(*p_scaled_y_speed >> 8) * (int16_t)factor;
}

/* When bit 6 of the layer A scroll flags is set and the stage target has been matched, sets fixed speeds
   and rates for both layers, clears that flag and sets bits 0 and 4 of the layer control flags. */
void set_stage_camera_pan(void)
{
	if ((layer_a_scroll_flags & 0x40u) != 0u && stage_target_matched != 0u)
	{
		layer_a_speed_x = 0x8000;
		layer_a_rate_x = half_fraction_value_ADDRESS;
		layer_a_speed_y = -0x8000;
		layer_a_rate_y = 0xFFFF8000u;
		layer_b_speed_x = 0x1000;
		layer_b_rate_x = init_video_and_palette_ADDRESS;
		layer_b_speed_y = 0xFFFFF000u;
		layer_b_rate_y = 0xFFFFF000u;
		layer_a_scroll_flags &= 0xBFu;
		layer_control_flags |= 0x11u;
	}
}

/* Advances the vertical camera scroll by the current speed, clamping to the next scroll-table entry and
   calling get_vertical_camera_speed to set the new vertical rates. */
void update_vertical_camera_scroll(uint32_t *p_scroll_position, uint32_t *p_vertical_speed, uint32_t *p_vertical_subpixel_speed, uint32_t *p_scroll_distance)
{
	uint32_t zero = 0;
	uint8_t scroll_entry_argument = 0;
	uint32_t absolute_scroll_distance = 0, boundary_scroll_swapped = 0, camera_key_cursor = 0, ignored = 0, overshoot_past_stage_end = 0, scroll_speed_direction = 0, vertical_speed_word = 0;
	uint32_t scroll_position_copy = 0, scroll_position_at_keyframe_check = 0, distance_to_next_boundary = 0;

	layer_b_step_x = 0;
	layer_b_step_y = 0;
	if ((layer_control_flags & 0x80u) != 0u)
		return;
	compute_scroll_speed_multi(&absolute_scroll_distance, &vertical_speed_word, &scroll_speed_direction);
	fetch_x_offset_16_31 = vertical_speed_word;
	if (absolute_scroll_distance == 0u)
	{
		vertical_speed_word = (vertical_speed_word & 0xFFFFu) | (fetch_x_offset_16_31 & ~0xFFFFu);
		absolute_scroll_distance = vertical_speed_word;
		if ((int32_t)vertical_speed_word < 0)
			absolute_scroll_distance = 0u - absolute_scroll_distance;
	}
	else if ((int32_t)absolute_scroll_distance < 0)
		absolute_scroll_distance = 0u - absolute_scroll_distance;
	*p_scroll_position = layer_b_progress + absolute_scroll_distance;
	*p_scroll_distance = absolute_scroll_distance;
	layer_b_progress = *p_scroll_position;
	boundary_scroll_swapped = camera_end_progress;
	boundary_scroll_swapped = (boundary_scroll_swapped << 16) | (boundary_scroll_swapped >> 16);
	scroll_position_copy = *p_scroll_position;
	overshoot_past_stage_end = scroll_position_copy - boundary_scroll_swapped;
	if ((int32_t)boundary_scroll_swapped <= (int32_t)scroll_position_copy)
	{
		layer_b_progress = boundary_scroll_swapped;
		absolute_scroll_distance -= overshoot_past_stage_end;
		second_probe_x_0_15 = *p_scroll_position & 0xFF00u;
		get_vertical_camera_speed(absolute_scroll_distance, scroll_speed_direction, p_vertical_speed, p_vertical_subpixel_speed);
		return;
	}
	camera_key_cursor = layer_b_camera_keys;
	*p_vertical_speed = mem_read16(camera_key_cursor);
	camera_key_cursor += 2u;
	if (*p_vertical_speed == 0xFFFFu)
	{
		nearby_player = camera_key_cursor;
		second_probe_x_0_15 = *p_scroll_position & 0xFF00u;
		get_vertical_camera_speed(absolute_scroll_distance, scroll_speed_direction, p_vertical_speed, p_vertical_subpixel_speed);
		return;
	}
	*p_vertical_speed = (*p_vertical_speed << 16) | (*p_vertical_speed >> 16);
	scroll_position_at_keyframe_check = *p_scroll_position;
	distance_to_next_boundary = scroll_position_at_keyframe_check - *p_vertical_speed;
	zero = distance_to_next_boundary == 0u;
	*p_scroll_position = distance_to_next_boundary;
	if (scroll_position_at_keyframe_check < *p_vertical_speed)
	{
		nearby_player = camera_key_cursor;
		second_probe_x_0_15 = *p_scroll_position & 0xFF00u;
		get_vertical_camera_speed(absolute_scroll_distance, scroll_speed_direction, p_vertical_speed, p_vertical_subpixel_speed);
		return;
	}
	if (zero == 0u && (mem_read32(camera_key_cursor) != (uint32_t)layer_b_speed_x || mem_read32(camera_key_cursor + 4u) != layer_b_speed_y))
	{
		layer_b_progress = *p_vertical_speed;
		absolute_scroll_distance -= *p_scroll_position;
	}
	get_vertical_camera_speed(absolute_scroll_distance, scroll_speed_direction, &ignored, p_vertical_subpixel_speed);
	layer_b_rate_x = mem_read32(camera_key_cursor);
	camera_key_cursor += 4u;
	*p_vertical_speed = mem_read32(camera_key_cursor);
	layer_b_rate_y = *p_vertical_speed;
	camera_key_cursor += 4u;
	*p_vertical_speed = (*p_vertical_speed & ~0xFFu) | mem_read8(camera_key_cursor);
	next_scroll_direction &= ~0xCu;
	next_scroll_direction |= *p_vertical_speed;
	camera_key_cursor++;
	*p_vertical_speed = (*p_vertical_speed & ~0xFFu) | mem_read8(camera_key_cursor);
	next_camera_control |= *p_vertical_speed;
	camera_key_cursor++;
	scroll_entry_argument = mem_read8(camera_key_cursor);
	camera_key_cursor++;
	screen_command_b = mem_read8(camera_key_cursor);
	screen_command_arg_b = scroll_entry_argument;
	camera_key_cursor++;
	layer_b_camera_keys = camera_key_cursor;
	nearby_player = camera_key_cursor;
	second_probe_x_0_15 = *p_scroll_position & 0xFF00u;
	probe_tile_number_8_15 = *p_vertical_speed;
}

/* Computes the vertical camera scroll speed by scaling or snapping the current rate, then stores and
   returns both speed components. */
void get_vertical_camera_speed(uint32_t speed_factor, uint8_t snap_flag, uint32_t *p_x_speed, uint32_t *p_y_speed)
{
	uint32_t horizontal_scroll_base = 0, vertical_scroll_base = 0;

	if (snap_flag == 0u)
	{
		*p_x_speed = layer_b_speed_x;
		*p_y_speed = layer_b_speed_y;
		scale_speed_pair(speed_factor, p_x_speed, p_y_speed);
	}
	else
	{
		horizontal_scroll_base = layer_b_speed_x;
		*p_x_speed = horizontal_scroll_base;
		if (horizontal_scroll_base != 0u)
		{
			if (layer_b_speed_x >= 0)
				*p_x_speed = speed_factor;
			else
				*p_x_speed = 0u - speed_factor;
		}
		vertical_scroll_base = layer_a_speed_y;
		*p_y_speed = vertical_scroll_base;
		if (vertical_scroll_base != 0u)
		{
			if (layer_a_speed_y >= 0)
				*p_y_speed = speed_factor;
			else
				*p_y_speed = 0u - speed_factor;
		}
	}
	*p_x_speed = *p_x_speed >> 8;
	*p_y_speed = *p_y_speed >> 8;
	layer_b_step_x = *p_x_speed;
	layer_b_step_y = *p_y_speed;
	probe_tile_number_8_15 = *p_x_speed;
	probe_tile_kind_0_15 = *p_y_speed;
}

/* Fetches the scroll tile line for the object, then loads the appropriate sprite stream based on its
   state flags and resets its counters. */
void load_stage_scroll_sprite(uint32_t object, uint32_t *p_scroll_flags, uint32_t *p_map_base, uint32_t *p_tile_index, uint32_t *p_tile_line, uint32_t *p_tile_position, uint32_t *p_tile_data_table, uint32_t *p_tile_pattern_table, uint32_t *p_carry)
{
	uint32_t zero = 0;
	uint8_t object_low_byte = 0;
	uint16_t object_state_flags = 0;
	uint32_t sprite_data_source = 0;

	fetch_scroll_line_with_speed(object, p_scroll_flags, p_map_base, p_tile_index, p_tile_line, p_tile_position, p_tile_data_table, p_tile_pattern_table);
	zero = check_object_bit_clear(object);
	if (zero == 0u)
	{
		sprite_data_source = scroll_sprite_default_stream_ADDRESS;
		load_player_sprite_data(object, sprite_data_source, p_scroll_flags, p_map_base);
		*p_carry = reset_object_counters(object);
		return;
	}
	object_state_flags = OBJECT(object)->terrain_flags;
	probe_x_8_15 = object_state_flags;
	object_low_byte = object_state_flags;
	*p_carry = 0u;
	if ((object_state_flags & 0x30u) != 0u)
	{
		sprite_data_source = scroll_sprite_terrain_stream_ADDRESS;
		load_player_sprite_data(object, sprite_data_source, p_scroll_flags, p_map_base);
		*p_carry = reset_object_counters(object);
		return;
	}
	if ((object_low_byte & 0x40u) == 0u)
	{
		probe_y_0_15 = object_low_byte;
		return;
	}
	if ((object_low_byte & 7u) == 4u)
	{
		*p_tile_position = apply_speed_to_object_y(*p_tile_position, object);
		sprite_data_source = sprite_stream_0674a8_ADDRESS;
		load_player_sprite_data(object, sprite_data_source, p_scroll_flags, p_map_base);
		*p_carry = reset_object_counters(object);
		return;
	}
	*p_tile_position = apply_speed_to_object_y(*p_tile_position, object);
	sprite_data_source = horse_rider_scroll_sprite_stream_ADDRESS;
	load_player_sprite_data(object, sprite_data_source, p_scroll_flags, p_map_base);
	*p_carry = reset_object_counters(object);
}

/* Clears the object's x and y speeds and combat byte, steps its state forward by one and returns whether
   the state byte wrapped around. */
uint32_t reset_object_counters(uint32_t object)
{
	uint32_t counter_wrapped = 0;
	uint8_t state = 0;

	OBJECT(object)->x_speed = 0;
	OBJECT(object)->y_speed = 0;
	OBJECT(object)->combat = 0u;
	state = OBJECT(object)->state;
	counter_wrapped = (uint8_t)(state + 1u) < state;
	OBJECT(object)->state = state + 1u;
	return counter_wrapped;
}

/* Clears the player's object records if its state byte indicates the end of the sequence, otherwise
   leaves the records unchanged. */
void clear_player_shot_records_on_end(uint32_t player_object, uint32_t *p_updated_pointer, uint32_t *p_updated_count, uint32_t *p_not_ended)
{
	uint8_t player_state = 0;

	player_state = OBJECT(player_object)->script_end;
	*p_not_ended = player_state < 0xFFu;
	if (player_state == 0xFFu)
		clear_object_records(player_object, p_updated_pointer, p_updated_count, p_not_ended);
}

/* Finds the next object in memory from the object's source pointer and, if found, places this object at
   that object's sprite position plus the offsets kept in its link field; then counts its timer down and,
   when it expires, sets flags to 0x81, steps its state back by 3 and sets combat to 0x80. */
void update_scroll_object_position(uint32_t object, uint32_t *p_count, uint32_t *p_carry)
{
	uint32_t no_object_found = 0;
	uint16_t y = 0;
	uint32_t next_object_address = 0;
	uint8_t timer = 0;

	next_object_address = OBJECT(object)->source;
	find_next_object_in_memory(p_count, &next_object_address, &no_object_found);
	if (no_object_found == 0u)
	{
		OBJECT(object)->x = OBJECT(next_object_address)->sprite_x + (uint16_t)(OBJECT(object)->link >> 16u);
		y = (uint16_t)(OBJECT(next_object_address)->sprite_y + (uint16_t)OBJECT(object)->link);
		probe_x_8_15 = y;
		OBJECT(object)->y = y;
	}
	timer = OBJECT(object)->timer;
	*p_carry = timer == 0u;
	OBJECT(object)->timer = timer - 1u;
	if (timer == 1u)
	{
		OBJECT(object)->flags = 0x81u;
		OBJECT(object)->state -= 3u;
		*p_carry = 0u;
		OBJECT(object)->combat = 0x80u;
	}
}

/* Counts the object's timer down, fetches the scroll tile line, then loads the matching sprite stream
   and moves the object by its speed. */
void update_stage_scroll_sprite(uint32_t object, uint32_t *p_speed_flags, uint32_t *p_scroll_flags, uint32_t *p_map_base, uint32_t *p_tile_index, uint32_t *p_tile_line, uint32_t *p_tile_position, uint32_t *p_tile_data_table, uint32_t *p_tile_pattern_table, uint32_t *p_carry)
{
	uint32_t zero = 0;
	uint8_t movement_state_byte = 0;
	uint32_t sprite_data_source = 0;
	uint8_t timer = 0, movement_type_bits = 0;
	uint16_t y = 0;
	uint32_t new_x_fraction = 0, new_y_fraction = 0;

	timer = OBJECT(object)->timer;
	OBJECT(object)->timer = timer - 1u;
	if (timer == 1u)
	{
		OBJECT(object)->timer = 1u;
		if (OBJECT(object)->scale < 0x20u)
		{
			OBJECT(object)->scale++;
			new_x_fraction = OBJECT(object)->x_fixed + ((uint32_t)(int16_t)OBJECT(object)->box_x << 8);
			OBJECT(object)->x_fraction = new_x_fraction;
			OBJECT(object)->x = new_x_fraction >> 16;
			*p_speed_flags = (uint32_t)(int16_t)OBJECT(object)->box_y << 8;
			new_y_fraction = OBJECT(object)->y_fixed + *p_speed_flags;
			OBJECT(object)->y_fraction = new_y_fraction;
			OBJECT(object)->y = new_y_fraction >> 16;
			*p_speed_flags |= OBJECT(object)->scale;
			*p_speed_flags = *p_speed_flags & ~0xFF00u;
			*p_speed_flags = (*p_speed_flags & ~0xFFFFu) | ((uint16_t)*p_speed_flags >> 3);
			OBJECT(object)->box_width = *p_speed_flags;
			OBJECT(object)->box_height = *p_speed_flags;
		}
	}
	fetch_scroll_line_with_speed(object, p_scroll_flags, p_map_base, p_tile_index, p_tile_line, p_tile_position, p_tile_data_table, p_tile_pattern_table);
	zero = check_object_bit_clear(object);
	if (zero == 0u)
	{
		sprite_data_source = scroll_sprite_default_stream_ADDRESS;
		load_player_sprite_data(object, sprite_data_source, p_scroll_flags, p_map_base);
		OBJECT(object)->scale = 0x20u;
		reset_object_counters(object);
		*p_speed_flags = (*p_speed_flags & ~0xFFFFu) | (uint16_t)(OBJECT(object)->table >> 16u);
		OBJECT(object)->x += *p_speed_flags;
		*p_speed_flags = (*p_speed_flags & ~0xFFFFu) | (uint16_t)OBJECT(object)->table;
		*p_speed_flags = (*p_speed_flags & ~0xFFFFu) | (uint16_t)(*p_speed_flags + 4u);
		y = OBJECT(object)->y;
		*p_carry = (uint16_t)(y + *p_speed_flags) < y;
		OBJECT(object)->y = y + *p_speed_flags;
		probe_x_8_15 = *p_speed_flags;
		return;
	}
	*p_speed_flags = (*p_speed_flags & ~0xFFFFu) | OBJECT(object)->terrain_flags;
	probe_x_8_15 = *p_speed_flags;
	movement_state_byte = *p_speed_flags;
	movement_type_bits = *p_speed_flags & 0x30u;
	*p_carry = 0u;
	*p_speed_flags = (*p_speed_flags & ~0xFFu) | movement_type_bits;
	if (movement_type_bits != 0u)
	{
		sprite_data_source = sprite_stream_06781a_ADDRESS;
		load_player_sprite_data(object, sprite_data_source, p_scroll_flags, p_map_base);
		OBJECT(object)->scale = 0x20u;
		reset_object_counters(object);
		*p_speed_flags = (*p_speed_flags & ~0xFFFFu) | (uint16_t)(OBJECT(object)->table >> 16u);
		OBJECT(object)->x += *p_speed_flags;
		*p_speed_flags = (*p_speed_flags & ~0xFFFFu) | (uint16_t)OBJECT(object)->table;
		*p_speed_flags = (*p_speed_flags & ~0xFFFFu) | (uint16_t)(*p_speed_flags + 4u);
		y = OBJECT(object)->y;
		*p_carry = (uint16_t)(y + *p_speed_flags) < y;
		OBJECT(object)->y = y + *p_speed_flags;
		probe_x_8_15 = *p_speed_flags;
		return;
	}
	if ((movement_state_byte & 0x40u) == 0u)
	{
		probe_y_0_15 = movement_state_byte;
		return;
	}
	if ((movement_state_byte & 7u) == 4u)
	{
		*p_tile_position = apply_speed_to_object_y(*p_tile_position, object);
		sprite_data_source = sprite_stream_0674a8_ADDRESS;
		load_player_sprite_data(object, sprite_data_source, p_scroll_flags, p_map_base);
		OBJECT(object)->scale = 0x20u;
		reset_object_counters(object);
		*p_speed_flags = (*p_speed_flags & ~0xFFFFu) | (uint16_t)(OBJECT(object)->table >> 16u);
		OBJECT(object)->x += *p_speed_flags;
		*p_speed_flags = (*p_speed_flags & ~0xFFFFu) | (uint16_t)OBJECT(object)->table;
		*p_speed_flags = (*p_speed_flags & ~0xFFFFu) | (uint16_t)(*p_speed_flags + 4u);
		y = OBJECT(object)->y;
		*p_carry = (uint16_t)(y + *p_speed_flags) < y;
		OBJECT(object)->y = y + *p_speed_flags;
		probe_x_8_15 = *p_speed_flags;
		return;
	}
	*p_tile_position = apply_speed_to_object_y(*p_tile_position, object);
	sprite_data_source = sprite_stream_0677e0_ADDRESS;
	load_player_sprite_data(object, sprite_data_source, p_scroll_flags, p_map_base);
	OBJECT(object)->scale = 0x20u;
	reset_object_counters(object);
	*p_speed_flags = (*p_speed_flags & ~0xFFFFu) | (uint16_t)(OBJECT(object)->table >> 16u);
	OBJECT(object)->x += *p_speed_flags;
	*p_speed_flags = (*p_speed_flags & ~0xFFFFu) | (uint16_t)OBJECT(object)->table;
	*p_speed_flags = (*p_speed_flags & ~0xFFFFu) | (uint16_t)(*p_speed_flags + 4u);
	y = OBJECT(object)->y;
	*p_carry = (uint16_t)(y + *p_speed_flags) < y;
	OBJECT(object)->y = y + *p_speed_flags;
	probe_x_8_15 = *p_speed_flags;
}

/* Fetches the scroll layer's tile line for the object and updates its animation state when the fetch
   succeeds. */
void fetch_scroll_layer_line(uint32_t scroll_object, uint32_t *p_scroll_flags, uint32_t *p_map_base, uint32_t *p_tile_index, uint32_t *p_scroll_offset, uint32_t *p_tile_data, uint32_t *p_tile_data_table, uint32_t *p_tile_pattern_table)
{
	uint32_t tile_wrapped = 0;
	uint16_t start_health = 0;
	uint32_t scroll_flags = 0, tile_line = 0;

	*p_scroll_offset = 0u;
	fetch_x_offset_16_31 = 0u;
	tile_line = 0xFFF4u;
	OBJECT(scroll_object)->terrain_flags = 0u;
	scroll_flags = 0u;
	fetch_scroll_line_full_scroll_layer(scroll_object, &scroll_flags, p_scroll_flags, p_map_base, p_tile_index, p_scroll_offset, &tile_line, p_tile_data_table, p_tile_pattern_table, &tile_wrapped);
	if (tile_wrapped)
		set_object_terrain_flags_by_kind(*p_scroll_flags, tile_line, scroll_object);
	*p_scroll_flags = (*p_scroll_flags & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
	OBJECT(scroll_object)->terrain_flags |= *p_scroll_flags;
	if (stage_number == 2u)
	{
		start_health = OBJECT(scroll_object)->start_health;
		probe_x_8_15 = start_health;
		if (OBJECT(scroll_object)->y <= start_health)
			OBJECT(scroll_object)->terrain_flags |= 0x40u;
	}
	*p_tile_data = (*p_tile_data & 0xFFFF0000u) | (tile_line & 0xFFFFu);
}

/* Reads the scroll object's speed values and fetches the scroll tile line with those offsets, updating
   the animation on success. */
void fetch_scroll_line_with_speed(uint32_t scroll_object, uint32_t *p_scroll_flags, uint32_t *p_map_base, uint32_t *p_tile_index, uint32_t *p_tile_line, uint32_t *p_tile_position, uint32_t *p_tile_data_table, uint32_t *p_tile_pattern_table)
{
	uint32_t tile_wrapped = 0;
	uint8_t scroll_flags = 0;

	*p_tile_line = 4u;
	fetch_x_offset_16_31 = 4u;
	if ((uint16_t)OBJECT(scroll_object)->x_speed == 0u)
	{
		*p_tile_line = 0u;
		fetch_x_offset_16_31 = 0u;
	}
	else if (OBJECT(scroll_object)->x_speed < 0)
		*p_tile_line = (uint16_t)(0u - *p_tile_line);
	*p_tile_position = 8u;
	if ((uint16_t)OBJECT(scroll_object)->y_speed == 0u)
		*p_tile_position = 0u;
	else if (OBJECT(scroll_object)->y_speed < 0)
		*p_tile_position = (uint16_t)(0u - *p_tile_position);
	OBJECT(scroll_object)->terrain_flags = 0u;
	scroll_flags = 0u;
	fetch_scroll_line_full(scroll_flags, scroll_object, p_scroll_flags, p_map_base, p_tile_index, p_tile_line, p_tile_position, p_tile_data_table, p_tile_pattern_table, &tile_wrapped);
	if (tile_wrapped)
		set_object_terrain_flags_by_kind(*p_scroll_flags, *p_tile_position, scroll_object);
	*p_scroll_flags = (*p_scroll_flags & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
	OBJECT(scroll_object)->terrain_flags |= *p_scroll_flags;
}

/* Records the low nibble of the first argument in probe_tile_kind_0_15; for kind 3 it sets bits 0x30 of
   OBJECT(object)->terrain_flags, otherwise it sets bit 0x40 and copies the given value into
   OBJECT(object)->speed. */
void set_object_terrain_flags_by_kind(uint8_t state_and_flags, uint16_t animation_value, uint32_t object)
{
	uint8_t anim_state = 0;

	anim_state = state_and_flags & 0xFu;
	if (anim_state == 3u)
	{
		OBJECT(object)->terrain_flags |= 0x30u;
		probe_tile_kind_0_15 = anim_state;
		return;
	}
	OBJECT(object)->terrain_flags |= 0x40u;
	OBJECT(object)->speed = animation_value;
	probe_tile_kind_0_15 = anim_state;
}

/* Moves the animated tiles on a frame: each of the 46 animated_tile_slots in use goes with its layer's
   scroll and is freed once its block is out of the kept range; otherwise (unless push_scroll_mode has
   bit 7 set) its delay counts down and, when it runs out, step_animated_tile_script runs the next step
   of its script. */
void update_animated_tiles(uint32_t *p_flags_or_x, uint32_t *p_delay_or_y, uint32_t *p_layer_entry_offset, uint32_t *p_metatile_table)
{
	uint32_t still_kept = 0;
	uint16_t count = 0;
	uint32_t slot = 0;
	uint8_t delay = 0;
	uint16_t slots_left = 0;

	slot = animated_tile_slots_ADDRESS;
	count = 0x2Du;
	do
	{
		if (ANIMATED_TILE_SLOT(slot)->layer != 0u)
		{
			scroll_animated_tile_slot(slot);
			still_kept = check_animated_tile_x_bounds(slot);
			if (still_kept == 0u)
				ANIMATED_TILE_SLOT(slot)->layer = 0u;
			else
			{
				still_kept = check_animated_tile_y_bounds(slot);
				if (still_kept == 0u)
					ANIMATED_TILE_SLOT(slot)->layer = 0u;
				else if ((push_scroll_mode & 0x80u) == 0u)
				{
					delay = ANIMATED_TILE_SLOT(slot)->delay;
					ANIMATED_TILE_SLOT(slot)->delay = delay - 1u;
					if (delay == 1u)
						step_animated_tile_script(slot, p_flags_or_x, p_delay_or_y, p_layer_entry_offset, p_metatile_table);
				}
			}
		}
		slot += 0xCu;
		slots_left = count - 1u;
		count = slots_left;
	} while (slots_left != 0xFFFFu);
	nearby_player = slot;
}

/* Returns 1 while an animated tile's x is within the kept range and 0 once it has scrolled out, by the x
   speed of its layer (A when the slot's layer is 1, otherwise B): moving one way the x must be at least
   0x60, the other way (a negative speed) below 0x1C0, and with the layer still it is always kept. */
uint32_t CONSOLE_ORIGINAL(check_animated_tile_x_bounds)(uint32_t slot)
{
	uint32_t still_kept = 0;
	uint16_t relative_x = 0;

	relative_x = (uint16_t)(ANIMATED_TILE_SLOT(slot)->x - 0x60u);
	if (ANIMATED_TILE_SLOT(slot)->layer != 1u)
	{
		if ((int16_t)(uint16_t)(layer_b_speed_x >> 16u) < 0)
		{
			if ((int16_t)relative_x < 0)
			{
				still_kept = 1u;
				second_probe_x_0_15 = relative_x & 0xFF00u;
				return still_kept;
			}
			still_kept = relative_x < 0x160u;
			second_probe_x_0_15 = relative_x & 0xFF00u;
			return still_kept;
		}
		if ((uint16_t)(layer_b_speed_x >> 16u) == 0u)
		{
			still_kept = 1u;
			second_probe_x_0_15 = relative_x & 0xFF00u;
			return still_kept;
		}
		if ((int16_t)relative_x < 0)
		{
			still_kept = 0u;
			second_probe_x_0_15 = relative_x & 0xFF00u;
			return still_kept;
		}
		still_kept = 1u;
		second_probe_x_0_15 = relative_x & 0xFF00u;
		return still_kept;
	}
	if ((int16_t)(uint16_t)(layer_a_speed_x >> 16u) >= 0)
	{
		if ((uint16_t)(layer_a_speed_x >> 16u) == 0u || (int16_t)relative_x >= 0)
		{
			still_kept = 1u;
			second_probe_x_0_15 = relative_x & 0xFF00u;
			return still_kept;
		}
		still_kept = 0u;
		second_probe_x_0_15 = relative_x & 0xFF00u;
		return still_kept;
	}
	if ((int16_t)relative_x < 0)
	{
		still_kept = 1u;
		second_probe_x_0_15 = relative_x & 0xFF00u;
		return still_kept;
	}
	still_kept = relative_x < 0x160u;
	second_probe_x_0_15 = relative_x & 0xFF00u;
	return still_kept;
}

/* Returns 1 while an animated tile's y is within the kept range and 0 once it has scrolled out, by the y
   speed of its layer (A when the slot's layer is 1, otherwise B): with a speed of 0 or more the y must
   be at least 0x10, with a negative one it must be negative or below 0xE0. */
uint32_t CONSOLE_ORIGINAL(check_animated_tile_y_bounds)(uint32_t slot)
{
	uint32_t still_kept = 0;
	uint16_t y = 0;

	y = ANIMATED_TILE_SLOT(slot)->y;
	if (ANIMATED_TILE_SLOT(slot)->layer != 1u)
	{
		if ((int16_t)(uint16_t)(layer_b_speed_y >> 16u) >= 0)
		{
			if ((int16_t)y < 0 || y < 0x10u)
			{
				still_kept = 0u;
				second_probe_x_0_15 = y & 0xFF00u;
				return still_kept;
			}
			still_kept = 1u;
			second_probe_x_0_15 = y & 0xFF00u;
			return still_kept;
		}
		if ((int16_t)y < 0)
		{
			still_kept = 1u;
			second_probe_x_0_15 = y & 0xFF00u;
			return still_kept;
		}
		still_kept = y < 0xE0u;
		second_probe_x_0_15 = y & 0xFF00u;
		return still_kept;
	}
	if ((int16_t)(uint16_t)(layer_a_speed_y >> 16u) >= 0)
	{
		if ((int16_t)y < 0 || y < 0x10u)
		{
			still_kept = 0u;
			second_probe_x_0_15 = y & 0xFF00u;
			return still_kept;
		}
		still_kept = 1u;
		second_probe_x_0_15 = y & 0xFF00u;
		return still_kept;
	}
	if ((int16_t)y < 0)
	{
		still_kept = 1u;
		second_probe_x_0_15 = y & 0xFF00u;
		return still_kept;
	}
	still_kept = y < 0xE0u;
	second_probe_x_0_15 = y & 0xFF00u;
	return still_kept;
}

/* Runs the next step of an animated tile's script: a byte of flags, a byte of delay and the number of a
   metatile. Flag bit 7 ends the script (none of the game's has it) and bit 6 goes on at the address that
   follows; otherwise the slot takes the delay and the metatile, 4 by 4 tiles, is copied to the block's
   place in the layer's page of the tile RAM, worked out from its x and y the first time and kept in the
   slot. A block whose x is 0x200 or more, or whose y is outside 0x20-0xFF, is not written: the step goes
   by. */
void CONSOLE_ORIGINAL(step_animated_tile_script)(uint32_t slot, uint32_t *p_flags_or_x, uint32_t *p_delay_or_y, uint32_t *p_layer_entry_offset, uint32_t *p_metatile_table)
{
	uint8_t y = 0;
	uint16_t x = 0;
	uint32_t block_tile_address = 0, destination = 0, ignored = 0, ignored_2 = 0, layer_entry = 0, layer_page_end = 0, script_pointer = 0, slot_tile_ram_address = 0, table = 0;
	uint32_t saved_slot = 0;

	script_pointer = ANIMATED_TILE_SLOT(slot)->script_pointer;
	for (;;)
	{
		*p_flags_or_x = (*p_flags_or_x & ~0xFFu) | mem_read8(script_pointer);
		script_pointer++;
		*p_delay_or_y = (*p_delay_or_y & ~0xFFu) | mem_read8(script_pointer);
		script_pointer++;
		if ((*p_flags_or_x & 0x80u) != 0u)
		{
			return;
		}
		if ((*p_flags_or_x & 0x40u) == 0u)
			break;
		script_pointer = mem_read32(script_pointer);
	}
	ANIMATED_TILE_SLOT(slot)->delay = *p_delay_or_y;
	if (ANIMATED_TILE_SLOT(slot)->layer != 1u)
	{
		layer_page_end = TILE_RAM + 0x3000u;
		*p_metatile_table = layer_b_map_data;
	}
	else
	{
		layer_page_end = TILE_RAM + 0x2000u;
		*p_metatile_table = layer_a_map_data;
	}
	*p_flags_or_x = (*p_flags_or_x & ~0xFFFFu) | ANIMATED_TILE_SLOT(slot)->x;
	if ((uint16_t)*p_flags_or_x >= 0x200u)
	{
		ANIMATED_TILE_SLOT(slot)->script_pointer = script_pointer + 2u;
		second_probe_x_0_15 = *p_flags_or_x & 0xFF00u;
		return;
	}
	*p_delay_or_y = (*p_delay_or_y & ~0xFFFFu) | ANIMATED_TILE_SLOT(slot)->y;
	*p_delay_or_y = (*p_delay_or_y & ~0xFFFFu) | (uint16_t)(*p_delay_or_y - 0x20u);
	probe_tile_number_8_15 = *p_delay_or_y;
	if ((uint16_t)*p_delay_or_y >= 0xE0u)
	{
		ANIMATED_TILE_SLOT(slot)->script_pointer = script_pointer + 2u;
		second_probe_x_0_15 = *p_flags_or_x & 0xFF00u;
		return;
	}
	if (ANIMATED_TILE_SLOT(slot)->tile_position == 0u)
	{
		saved_slot = slot;
		x = ANIMATED_TILE_SLOT(slot)->x;
		y = ANIMATED_TILE_SLOT(slot)->y;
		*p_layer_entry_offset = ANIMATED_TILE_SLOT(slot)->layer;
		*p_layer_entry_offset = (uint8_t)(*p_layer_entry_offset - 1u) * 0x14u;
		layer_entry = scroll_layer_entries_ADDRESS + *p_layer_entry_offset;
		destination = SCROLL_LAYER_ENTRY(layer_entry)->x_position_place;
		layer_entry += 4u;
		script_arguments = SCROLL_LAYER_ENTRY(layer_entry - 0x4u)->base_y_place;
		block_tile_address = SCROLL_LAYER_ENTRY(layer_entry - 0x4u)->page_start;
		table = script_arguments;
		calculate_tile_offset(x, y, table, &layer_page_end, &destination, &block_tile_address);
		slot = saved_slot;
		ANIMATED_TILE_SLOT(slot)->tile_position = block_tile_address - 0x600000u;
	}
	slot_tile_ram_address = ANIMATED_TILE_SLOT(slot)->tile_position + 0x600000u;
	saved_slot = slot;
	*p_delay_or_y = 2u;
	probe_tile_number_8_15 = 2u;
	second_probe_x_0_15 = 0u;
	*p_flags_or_x = 0u;
	nearby_player = slot;
	tile_ram_cursor = slot_tile_ram_address;
	probe_y_0_15 = 0u;
	copy_metatile_block(layer_page_end, *p_flags_or_x, *p_delay_or_y, slot_tile_ram_address, *p_metatile_table, p_layer_entry_offset, &ignored, &ignored_2, &script_pointer);
	mem_write32(saved_slot + 8u, script_pointer);
}

/* Moves an animated tile's slot with its layer's scroll this frame (A when the slot's layer is 1,
   otherwise B): what the layer moved in y is added to the slot's y, and what it moved in x taken from
   its x. */
void scroll_animated_tile_slot(uint32_t slot)
{
	if (ANIMATED_TILE_SLOT(slot)->layer != 1u)
	{
		ANIMATED_TILE_SLOT(slot)->y += layer_b_moved_y;
		ANIMATED_TILE_SLOT(slot)->x += 0u - layer_b_moved_x;
		return;
	}
	ANIMATED_TILE_SLOT(slot)->y += layer_a_moved_y;
	ANIMATED_TILE_SLOT(slot)->x += 0u - layer_a_moved_x;
}

/* Unused: Dispatches to the current bonus stage sub-state handler: scene init, map cursor update, or
   delay frame countdown. */
void bonus_stage_subsubstep_dispatch_init_cursors_or_delay(void)
{
	switch (scene_subsubstep)
	{
	case 0:
		init_character_select_scene();
		return;
	case 1:
		update_character_select_cursors();
		return;
	case 2:
		tick_delay_frame_counter();
		return;
	}
}
