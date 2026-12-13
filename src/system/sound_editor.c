/**
 *    Name:        system/sound_editor.c
 *    Description: a sound and text editor left in the program: its scripts, font and entries
 *    Version:     0.1.0
 *    Created:     29-11-2026
 *    Modified:    12-12-2026
 *    Author:      Sebastian Toyos
 *
 *    Sunset Riders (arcade, Konami 1991): the game's 68000 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Queues the jobs of a cursor move on the game options page: the entry of its job table for the line the
   cursor left (the index) and for the line test_item_cursor now holds. */
void queue_game_options_cursor_jobs(uint8_t wave_index)
{
	uint32_t wave_table = 0;

	wave_table = game_options_job_table_ADDRESS;
	advance_wave_from_table(wave_index, wave_table);
}

/* Queues two jobs from a table of job word pairs: the first word of the entry of the line the cursor
   left (the index) and the second word of the entry of the line test_item_cursor now holds. */
void advance_wave_from_table(uint8_t index, uint32_t wave_table)
{
	uint16_t value = 0;

	value = mem_read16(wave_table + (uint16_t)(index << 2));
	enqueue_job_word(value);
	value = mem_read16(wave_table + 2u + (test_item_cursor << 2));
	enqueue_job_word(value);
}

/* The test mode's COIN OPTIONS page: while a job is pending it does nothing, otherwise it runs the step
   of scene_step from the page's list: draw the page, handle the input each frame, ask whether to save
   the changes, save the settings to the EEPROM and leave. */
void run_coin_options_page(void)
{
	uint32_t jump_target = 0;

	if (jobs_pending != 0u)
	{
		skip_wave_command();
		return;
	}
	jump_target = code_table_01821c[scene_step];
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

/* Starts the COIN OPTIONS page: moves scene_step on, puts the cursor on line 0, queues one tile data
   job, draws the page's labels and queues the cursor jobs for line 0. */
void start_coin_options_page(void)
{
	uint8_t table_index = 0;
	uint16_t value = 0;

	scene_step++;
	test_item_cursor = 0u;
	value = 0x1941u;
	enqueue_job_word(value);
	draw_coin_options_labels();
	table_index = test_item_cursor;
	queue_coin_cursor_jobs(table_index);
}

/* The COIN OPTIONS page's step that runs every frame: handles the input, redraws the labels and then the
   value of each of the five value lines from the settings block, in another colour when the value
   differs from the factory default, and queues one more tile data job, a different one when the cursor
   is on line 5 or later. */
void update_coin_options_page(void)
{
	uint8_t value_colour = 0;
	uint16_t count = 0, setting_index = 0, setting_value = 0, value = 0;
	uint32_t line_tile_address = 0, record_cursor = 0, record_list_cursor = 0, settings_block_address = 0;
	uint16_t lines_left = 0;
	uint32_t jump_target = 0;

	handle_coin_options_input();
	draw_coin_options_labels();
	count = 4u;
	settings_block_address = sound_wave_block_ADDRESS;
	record_list_cursor = coin_options_line_addresses_ADDRESS;
	do
	{
		record_cursor = SETTINGS_SCREEN_LINE_POINTER(record_list_cursor);
		line_tile_address = SETTINGS_SCREEN_LINE(record_cursor)->value_place;
		record_cursor += 4u;
		setting_index = SETTINGS_SCREEN_LINE(record_cursor - 0x4u)->setting_index;
		value_colour = 0x60u;
		setting_value = sound_wave_block((uint32_t)(int16_t)setting_index);
		record_list_cursor += 4u;
		record_cursor += 2u;
		if (setting_value != TABLE8(default_eeprom_image, (uint32_t)(int16_t)setting_index))
			value_colour = 0x20u;
		jump_target = SETTINGS_SCREEN_LINE(record_cursor - 0x6u)->draw_routine;
		switch (jump_target)
		{
		case draw_lives_per_credit_line_ADDRESS:
			draw_lives_per_credit_line(value_colour, setting_value, line_tile_address);
			break;
		case draw_extra_life_line_ADDRESS:
			draw_extra_life_line(value_colour, setting_value, line_tile_address);
			break;
		case draw_difficulty_line_ADDRESS:
			draw_difficulty_line(value_colour, setting_value, line_tile_address);
			break;
		case skip_cabinet_type_value_ADDRESS:
			skip_cabinet_type_value();
			break;
		case draw_screen_flip_value_ADDRESS:
			draw_screen_flip_value(value_colour, setting_value, line_tile_address);
			break;
		case draw_sound_output_value_ADDRESS:
			draw_sound_output_value(value_colour, setting_value, line_tile_address);
			break;
		case draw_attract_sound_value_ADDRESS:
			draw_attract_sound_value(value_colour, setting_value, line_tile_address);
			break;
		case skip_hidden_option_value_ADDRESS:
			skip_hidden_option_value();
			break;
		case draw_no_or_yes_ADDRESS:
			draw_no_or_yes(value_colour, setting_value, line_tile_address);
			break;
		case draw_no_value_ADDRESS:
			draw_no_value();
			break;
		case draw_premium_start_value_ADDRESS:
			draw_premium_start_value(value_colour, setting_value, line_tile_address);
			break;
		case draw_coin_a_rate_ADDRESS:
			draw_coin_a_rate(value_colour, line_tile_address);
			break;
		case draw_coin_b_rate_ADDRESS:
			draw_coin_b_rate(value_colour, line_tile_address);
			break;
		}
		lines_left = count - 1u;
		count = lines_left;
	} while (lines_left != 0xFFFFu);
	value = 0x1998u;
	if (test_item_cursor >= 5u)
		value = 0x1918u;
	enqueue_job_word(value);
}

/* Draws the word NO when the value is zero and YES otherwise as text in tile RAM at the destination, in
   the given colour. */
void draw_no_or_yes(uint8_t character, uint8_t variant, uint32_t destination)
{
	uint32_t source = 0;

	source = yes_no_font_tiles_ADDRESS;
	if (variant == 0u)
	{
		decode_font_encoding(character, destination, source);
		return;
	}
	source = yes_setting_text_ADDRESS;
	decode_font_encoding(character, destination, source);
}

/* Does nothing: the entry of the COIN OPTIONS value list for a line whose value needs no drawing. */
void draw_no_value(void)
{
}

/* Draws the word COMMON when the value is zero and INDEPENDENT otherwise as text at the destination, in
   the given colour, unless free play is on. */
void decode_font_variant_unless_wave_block_flag_set(uint8_t character, uint8_t variant, uint32_t destination)
{
	uint32_t source = 0;

	if (sound_wave_block(0) != 0u)
		return;
	source = common_coin_slot_text_ADDRESS;
	if (variant == 0u)
	{
		decode_font_encoding(character, destination, source);
		return;
	}
	source = independent_coin_slot_text_ADDRESS;
	decode_font_encoding(character, destination, source);
}

/* Draws the value of the premium start line: nothing in free play or when the coin slots are not linked,
   NO when the value is zero, otherwise YES followed by the extra start coins (start_coins_extra) as a
   digit. */
void draw_premium_start_value(uint8_t character, uint8_t variant, uint32_t destination)
{
	uint8_t coin_extra = 0;
	uint32_t source = 0;

	if (sound_wave_block(0) != 0u || coin_slots_linked == 0u)
		return;
	source = yes_no_font_tiles_ADDRESS;
	if (variant == 0u)
	{
		decode_font_encoding(character, destination, source);
		return;
	}
	source = yes_setting_text_ADDRESS;
	destination = decode_font_encoding(character, destination, source);
	destination += 2u;
	coin_extra = start_coins_extra;
	mem_write8(destination, character);
	mem_write8(destination + 1u, coin_extra);
}

/* Draws the coin slot A line of the COIN OPTIONS page: the COIN and CREDIT template filled with the
   coins needed (coin_a_coins plus start_coins_extra) and the credits given (coin_a_credits), each
   followed by the plural letter unless the number is one. */
void draw_coin_a_rate(uint8_t colour, uint32_t destination)
{
	uint8_t coins_needed = 0, coins_plural_tile = 0, credits_given_count = 0, plural_letter_tile = 0;
	uint32_t source = 0;

	if (sound_wave_block(0) != 0u)
		return;
	source = coin_credit_font_tiles_ADDRESS;
	destination = decode_font_encoding(colour, destination, source);
	destination -= 0x22u;
	coins_plural_tile = 0x10u;
	coins_needed = (uint8_t)(coin_a_coins + start_coins_extra);
	if (coins_needed != 1u)
		coins_plural_tile = 0x23u;
	mem_write8(destination, colour);
	destination++;
	mem_write8(destination, coins_needed);
	destination += 0xBu;
	mem_write8(destination, colour);
	destination++;
	mem_write8(destination, coins_plural_tile);
	destination += 3u;
	plural_letter_tile = 0x10u;
	credits_given_count = coin_a_credits;
	if (credits_given_count != 1u)
		plural_letter_tile = 0x23u;
	mem_write8(destination, colour);
	destination++;
	mem_write8(destination, credits_given_count);
	destination += 0xFu;
	mem_write8(destination, colour);
	mem_write8(destination + 1u, plural_letter_tile);
}

/* Draws the coin slot B line of the COIN OPTIONS page: the COIN and CREDIT template filled with the
   coins needed (coin_b_coins) and the credits given (coin_b_credits), each followed by the plural letter
   unless the number is one. */
void draw_coin_b_rate(uint8_t colour, uint32_t destination)
{
	uint8_t coins_needed = 0, coins_plural_tile = 0, credits_given_count = 0, plural_letter_tile = 0;
	uint32_t source = 0;

	if (sound_wave_block(0) != 0u)
		return;
	source = coin_credit_font_tiles_ADDRESS;
	destination = decode_font_encoding(colour, destination, source);
	destination -= 0x22u;
	coins_plural_tile = 0x10u;
	coins_needed = coin_b_coins;
	if (coins_needed != 1u)
		coins_plural_tile = 0x23u;
	mem_write8(destination, colour);
	destination++;
	mem_write8(destination, coins_needed);
	destination += 0xBu;
	mem_write8(destination, colour);
	destination++;
	mem_write8(destination, coins_plural_tile);
	destination += 3u;
	plural_letter_tile = 0x10u;
	credits_given_count = coin_b_credits;
	if (credits_given_count != 1u)
		plural_letter_tile = 0x23u;
	mem_write8(destination, colour);
	destination++;
	mem_write8(destination, credits_given_count);
	destination += 0xFu;
	mem_write8(destination, colour);
	mem_write8(destination + 1u, plural_letter_tile);
}

/* Draws the labels of the COIN OPTIONS page into tile RAM, highlighting the line test_item_cursor is on:
   in free play only one block, otherwise the premium start label (blanked when the coin slots are not
   linked) and the two coin lines, labelled STARTING and CONTINUATION when linked and COIN SLOT1 and COIN
   SLOT2 when not. */
void draw_coin_options_labels(void)
{
	uint8_t colour = 0;
	uint32_t destination = 0, source = 0;

	if (sound_wave_block(0) != 0u)
	{
		destination = TILE_RAM + 0x41Eu;
		source = coin_options_freeplay_labels_ADDRESS;
		colour = 0u;
		decode_font_encoding(colour, destination, source);
		return;
	}
	destination = TILE_RAM + 0x51Eu;
	source = premium_start_text_ADDRESS;
	colour = 0u;
	if (test_item_cursor == 2u)
		colour = 0x80u;
	decode_font_encoding(colour, destination, source);
	if (coin_slots_linked != 0u)
	{
		destination = TILE_RAM + 0x624u;
		source = starting_label_ADDRESS;
		colour = 0u;
		if (test_item_cursor == 3u)
			colour = 0x80u;
		decode_font_encoding(colour, destination, source);
		destination = TILE_RAM + 0x724u;
		source = continuation_setting_text_ADDRESS;
		colour = 0u;
		if (test_item_cursor == 4u)
			colour = 0x80u;
		decode_font_encoding(colour, destination, source);
		return;
	}
	destination = TILE_RAM + 0x624u;
	source = coin_slot1_label_ADDRESS;
	colour = 0u;
	if (test_item_cursor == 3u)
		colour = 0x80u;
	decode_font_encoding(colour, destination, source);
	destination = TILE_RAM + 0x724u;
	source = coin_slot2_label_ADDRESS;
	colour = 0u;
	if (test_item_cursor == 4u)
		colour = 0x80u;
	decode_font_encoding(colour, destination, source);
	destination = TILE_RAM + 0x51Eu;
	source = blank_setting_line_text_ADDRESS;
	colour = 0u;
	decode_font_encoding(colour, destination, source);
}

/* Handles one frame of input on the COIN OPTIONS page: one pair of directions moves the cursor to the
   previous or next line, the other pair (or the button on the lines from 5 on) changes the setting of
   the line the cursor is on (free play, coin mechanism, premium start, the two coin slots, the
   defaults), and the last two lines move scene_step on by three (save and exit) or by one (exit). */
void handle_coin_options_input(void)
{
	uint8_t cursor_mask = 0, direction = 0, input_copy = 0;
	uint16_t button_selector = 0, cursor_move_mask = 0;
	uint32_t settings_block_address = 0, source_table = 0;
	uint8_t cursor_move_bits = 0, value_change_bits = 0;

	button_selector = test_pressed_inputs;
	input_copy = button_selector;
	if (button_selector == 0u)
	{
		leave_setting_unchanged();
		return;
	}
	cursor_move_bits = button_selector & 0xCu;
	cursor_move_mask = cursor_move_bits;
	if (cursor_move_bits != 0u)
	{
		switch (cursor_move_mask)
		{
		case 4:
			move_coin_cursor_back();
			return;
		case 8:
			move_coin_cursor_forward();
			return;
		case 0:
		case 12:
		case 16:
			leave_setting_unchanged();
			return;
		}
	}
	cursor_mask = 3u;
	if (test_item_cursor >= 5u)
		cursor_mask = 0x10u;
	value_change_bits = input_copy & cursor_mask;
	direction = value_change_bits;
	if (value_change_bits == 0u)
	{
		leave_setting_unchanged();
		return;
	}
	settings_block_address = sound_wave_block_ADDRESS;
	source_table = default_eeprom_image_ADDRESS;
	switch (test_item_cursor)
	{
	case 6:
		advance_scene_step_by_three();
		return;
	case 7:
		advance_scene_step();
		return;
	case 0:
		toggle_free_play(settings_block_address);
		return;
	case 1:
		toggle_coin_mechanism(settings_block_address);
		return;
	case 2:
		step_premium_start_coins(direction, settings_block_address);
		return;
	case 3:
		step_coin_a_setting(direction, settings_block_address);
		return;
	case 4:
		step_coin_b_setting(direction, settings_block_address);
		return;
	case 5:
		reset_coin_settings_to_default(source_table, settings_block_address);
		return;
	}
}

/* Moves the cursor (test_item_cursor) one line back, wrapping from the first line to the last, skips the
   lines that the current settings hide, and queues the cursor jobs. */
void move_coin_cursor_back(void)
{
	uint8_t previous_cursor = 0;
	uint8_t old_cursor = 0;

	previous_cursor = test_item_cursor;
	old_cursor = test_item_cursor;
	test_item_cursor = old_cursor - 1u;
	if (old_cursor == 0u)
		test_item_cursor = 7u;
	if (test_item_cursor == 4u)
	{
		if (sound_wave_block(0) == 0u)
		{
			queue_coin_cursor_jobs(previous_cursor);
			return;
		}
		put_cursor_on_first_line(previous_cursor);
		return;
	}
	if (test_item_cursor != 3u)
	{
		if (test_item_cursor != 2u)
		{
			if (test_item_cursor != 1u)
			{
				queue_coin_cursor_jobs(previous_cursor);
				return;
			}
			test_item_cursor = 0u;
			queue_coin_cursor_jobs(previous_cursor);
			return;
		}
		if (sound_wave_block(0) != 0u)
		{
			put_cursor_on_first_line(previous_cursor);
			return;
		}
		if (coin_slots_linked != 0u)
		{
			queue_coin_cursor_jobs(previous_cursor);
			return;
		}
		test_item_cursor--;
		queue_coin_cursor_jobs(previous_cursor);
		return;
	}
	if (sound_wave_block(0) != 0u)
	{
		put_cursor_on_first_line(previous_cursor);
		return;
	}
	if (coin_slots_linked == 0u)
	{
		queue_coin_cursor_jobs(previous_cursor);
		return;
	}
	test_item_cursor--;
	queue_coin_cursor_jobs(previous_cursor);
}

/* Puts the cursor on the first line and queues the cursor jobs for the line it left (the index). */
void put_cursor_on_first_line(uint8_t wave_index)
{
	test_item_cursor = 0u;
	queue_coin_cursor_jobs(wave_index);
}

/* Unused: Queues the cursor jobs for the line the cursor left (the index), first putting the cursor on
   the first line when free play is on. */
void load_wave_sample_at_index_or_as_pair_by_wave_block_flag(uint8_t wave_index)
{
	if (sound_wave_block(0) != 0u)
	{
		put_cursor_on_first_line(wave_index);
		return;
	}
	queue_coin_cursor_jobs(wave_index);
}

/* Moves the cursor (test_item_cursor) one line forward, wrapping from the last line to the first, skips
   the lines that the current settings hide (in free play it jumps to line 5), and queues the cursor
   jobs. */
void move_coin_cursor_forward(void)
{
	uint8_t table_index = 0;

	table_index = test_item_cursor;
	test_item_cursor++;
	if (test_item_cursor >= 8u)
		test_item_cursor = 0u;
	if (test_item_cursor == 1u)
	{
		if (sound_wave_block(0) != 0u)
		{
			test_item_cursor = 5u;
			queue_coin_cursor_jobs(table_index);
			return;
		}
		test_item_cursor++;
		queue_coin_cursor_jobs(table_index);
		return;
	}
	if (test_item_cursor != 2u)
	{
		if (test_item_cursor != 3u)
		{
			if (test_item_cursor != 4u)
			{
				queue_coin_cursor_jobs(table_index);
				return;
			}
			if (sound_wave_block(0) != 0u)
			{
				test_item_cursor = 5u;
				queue_coin_cursor_jobs(table_index);
				return;
			}
			queue_coin_cursor_jobs(table_index);
			return;
		}
		if (sound_wave_block(0) != 0u)
		{
			test_item_cursor = 5u;
			queue_coin_cursor_jobs(table_index);
			return;
		}
		if (coin_slots_linked == 0u)
		{
			queue_coin_cursor_jobs(table_index);
			return;
		}
		test_item_cursor++;
		queue_coin_cursor_jobs(table_index);
		return;
	}
	if (sound_wave_block(0) != 0u)
	{
		test_item_cursor = 5u;
		queue_coin_cursor_jobs(table_index);
		return;
	}
	if (coin_slots_linked != 0u)
	{
		queue_coin_cursor_jobs(table_index);
		return;
	}
	test_item_cursor++;
	queue_coin_cursor_jobs(table_index);
}

/* Does nothing: where the COIN OPTIONS input handlers end when an input changes no setting. */
void leave_setting_unchanged(void)
{
}

/* Toggles free play: inverts every bit of the first byte of the settings block, the free play setting. */
void toggle_free_play(uint32_t unused)
{
	sound_wave_block(0) ^= 0xFFu;
}

/* Toggles whether the two coin slots are linked (coin_slots_linked) and clears start_coins_extra; when
   they become linked, coin slot A takes slot B's setting and its coins and credits are set from it. */
void toggle_coin_mechanism(uint32_t sample_index)
{
	coin_slots_linked ^= 0xFFu;
	start_coins_extra = 0u;
	if (coin_slots_linked == 0u)
	{
		leave_setting_unchanged();
		return;
	}
	coin_a_setting = coin_b_setting;
	apply_coin_a_setting(sample_index);
}

/* Steps the extra start coins (start_coins_extra) down or up between 0 and 4, wrapping at both ends, the
   direction coming from the low bit of the pressed input. */
void step_premium_start_coins(uint8_t direction, uint32_t sample_index)
{
	uint8_t extra_before_step = 0;

	if ((direction & 1u) != 0u)
	{
		extra_before_step = start_coins_extra;
		start_coins_extra = extra_before_step - 1u;
		if (extra_before_step != 0u)
		{
			leave_setting_unchanged();
			return;
		}
		start_coins_extra = 4u;
		return;
	}
	start_coins_extra++;
	if (start_coins_extra < 5u)
	{
		leave_setting_unchanged();
		return;
	}
	start_coins_extra = 0u;
}

/* Steps coin slot A's setting down or up through its 16 choices, wrapping at both ends, and sets its
   coins and credits from the table entry of the new choice. */
void step_coin_a_setting(uint8_t direction, uint32_t table)
{
	uint8_t setting_before_step = 0;

	if ((direction & 1u) != 0u)
	{
		setting_before_step = coin_a_setting;
		coin_a_setting = setting_before_step - 1u;
		if (setting_before_step != 0u)
		{
			apply_coin_a_setting(table);
			return;
		}
		coin_a_setting = 0xFu;
		apply_coin_a_setting(table);
		return;
	}
	coin_a_setting++;
	if (coin_a_setting < 0x10u)
	{
		apply_coin_a_setting(table);
		return;
	}
	coin_a_setting = 0u;
	apply_coin_a_setting(table);
}

/* Sets coin slot A's coins and credits from the table entry of coin_a_setting, a pair of bytes. */
void apply_coin_a_setting(uint32_t unused)
{
	AT16(coin_a_coins, -1) = coin_setting_coins_credits[coin_a_setting];
}

/* Steps coin slot B's setting down or up through its 16 choices, wrapping at both ends, and sets its
   coins and credits from the table entry of the new choice; when the coin slots are linked, slot A takes
   the same choice too. */
void step_coin_b_setting(uint8_t direction, uint32_t table)
{
	uint8_t linked_setting_before_step = 0, own_setting_before_step = 0;

	if (coin_slots_linked != 0u)
	{
		if ((direction & 1u) != 0u)
		{
			linked_setting_before_step = coin_b_setting;
			coin_b_setting = linked_setting_before_step - 1u;
			if (linked_setting_before_step == 0u)
				coin_b_setting = 0xFu;
		}
		else
		{
			coin_b_setting++;
			if (coin_b_setting >= 0x10u)
				coin_b_setting = 0u;
		}
		coin_a_setting = coin_b_setting;
		apply_coin_a_setting(table);
	}
	else if ((direction & 1u) != 0u)
	{
		own_setting_before_step = coin_b_setting;
		coin_b_setting = own_setting_before_step - 1u;
		if (own_setting_before_step == 0u)
			coin_b_setting = 0xFu;
	}
	else
	{
		coin_b_setting++;
		if (coin_b_setting >= 0x10u)
			coin_b_setting = 0u;
	}
	AT16(coin_b_coins, -1) = coin_setting_coins_credits[coin_b_setting];
}

/* Copies the first 16 bytes of the given table, the factory defaults, over the start of the settings
   block, putting free play, the premium start coins, both coin slots' settings and whether they are
   linked back to the defaults. */
void reset_coin_settings_to_default(uint32_t source_table, uint32_t destination_table)
{
	AT32(sound_wave_block(0), -3) = mem_read32(source_table);
	AT32(coin_b_coins, -3) = mem_read32(source_table + 4u);
	AT32(coin_b_setting, -3) = mem_read32(source_table + 8u);
	coin_settings_tail = mem_read32(source_table + 0xCu);
}

/* Queues the two jobs of a cursor move on the COIN OPTIONS page: the first word of the job table entry
   of the line the cursor left (the index) and the second word of the entry of the line test_item_cursor
   now holds, with fixed words for lines 3 and 4 when the coin slots are not linked. */
void queue_coin_cursor_jobs(uint32_t table_index)
{
	uint32_t new_line_job = 0, table = 0;

	table = coin_options_job_table_ADDRESS;
	table_index = table_index & 0xFFu;
	table_index = read_table_word_low(table_index, table);
	enqueue_job_word(table_index);
	new_line_job = test_item_cursor;
	new_line_job = read_table_word_high(new_line_job, table);
	enqueue_job_word(new_line_job);
}

/* Returns the first word of a line's job table entry, the entry being four bytes per line; when the coin
   slots are not linked, lines 3 and 4 give fixed words instead. */
uint32_t read_table_word_low(uint32_t index, uint32_t table)
{
	if (coin_slots_linked != 0u)
	{
		index = (uint16_t)(index << 2);
		index = mem_read16(table + index);
		return index;
	}
	if (index == 3u)
	{
		index = 0x1952u;
		return index;
	}
	if (index == 4u)
	{
		index = 0x1912u;
		return index;
	}
	index = (uint16_t)(index << 2);
	index = mem_read16(table + index);
	return index;
}

/* Returns the second word of a line's job table entry, the entry being four bytes per line; when the
   coin slots are not linked, lines 3 and 4 give fixed words instead. */
uint32_t read_table_word_high(uint32_t index, uint32_t table)
{
	if (coin_slots_linked != 0u)
	{
		index = (uint16_t)(index << 2);
		index = mem_read16(table + 2u + index);
		return index;
	}
	if (index == 3u)
	{
		index = 0x1953u;
		return index;
	}
	if (index == 4u)
	{
		index = 0x1913u;
		return index;
	}
	index = (uint16_t)(index << 2);
	index = mem_read16(table + 2u + index);
	return index;
}

/* Called when a settings page is left: compares the 128 bytes of the edited settings (sound_wave_block(0))
   with the settings in use; if they are the same it goes back to scene 0 of the test mode, otherwise it
   asks whether to save, setting settings_changed, moving scene_step on, putting the cursor on line 0 and
   queueing the question's jobs; if settings_changed is already set it leaves. */
void check_settings_changed(void)
{
	uint8_t wave_index = 0;
	uint16_t count = 0, value = 0;
	uint32_t edited_settings_cursor = 0, settings_in_use_cursor = 0;
	uint16_t entries_remaining = 0;
	uint32_t in_use_word = 0, edited_word_address = 0;

	settings_in_use_cursor = free_play_ADDRESS;
	edited_settings_cursor = sound_wave_block_ADDRESS;
	count = 0x1Fu;
	for (;;)
	{
		in_use_word = mem_read32(settings_in_use_cursor);
		edited_word_address = edited_settings_cursor;
		edited_settings_cursor += 4u;
		settings_in_use_cursor += 4u;
		if (mem_read32(edited_word_address) != in_use_word)
			break;
		entries_remaining = count - 1u;
		count = entries_remaining;
		if (entries_remaining == 0xFFFFu)
		{
			settings_changed = 0u;
			mode_timer = 0u;
			game_scene = 0u;
			scene_timer = 0u;
			scene_step = 0u;
			return;
		}
	}
	if (settings_changed != 0u)
	{
		settings_changed = 0u;
		mode_timer = 0u;
		game_scene = 0u;
		scene_timer = 0u;
		scene_step = 0u;
		return;
	}
	settings_changed = 0xFFu;
	scene_step++;
	if (test_item_cursor != 6u)
	{
		test_item_cursor = 0u;
		value = 0x1948u;
		enqueue_job_word(value);
		value = 0x1943u;
		enqueue_job_word(value);
		wave_index = test_item_cursor;
		advance_wave_from_secondary_table(wave_index);
		return;
	}
	test_item_cursor = 0u;
	value = 0x195Au;
	enqueue_job_word(value);
	value = 0x1943u;
	enqueue_job_word(value);
	wave_index = test_item_cursor;
	advance_wave_from_secondary_table(wave_index);
}

/* Queues the cursor jobs of the save question: the first word of the entry of the answer the cursor left
   (the index) and the second word of the entry of the answer test_item_cursor now holds, from a table of
   two entries. */
void advance_wave_from_secondary_table(uint8_t wave_index)
{
	uint32_t wave_table = 0;

	wave_table = test_menu_cursor_commands_ADDRESS;
	advance_wave_from_table(wave_index, wave_table);
}

/* Handles the input of the save question: one pair of directions moves the choice between the two
   answers, and the button decides, the first answer moving scene_step on to the save and the second
   skipping ahead to leaving without saving after a wait of 120 frames. */
void handle_save_prompt_input(void)
{
	uint8_t pressed_inputs = 0, pressed_inputs_copy = 0;
	uint16_t direction_key_value = 0, value = 0;
	uint16_t direction_bits = 0;

	pressed_inputs = test_pressed_inputs;
	pressed_inputs_copy = pressed_inputs;
	if (pressed_inputs == 0u)
	{
		leave_setting_unchanged();
		return;
	}
	direction_bits = pressed_inputs & 3u;
	direction_key_value = direction_bits;
	if (direction_bits != 0u)
	{
		switch ((uint16_t)(direction_key_value << 2))
		{
		case 0:
		case 12:
			leave_setting_unchanged();
			return;
		case 4:
			select_previous_save_choice();
			return;
		case 8:
			select_next_save_choice();
			return;
		}
	}
	if ((pressed_inputs_copy & 0x10u) == 0u)
	{
		leave_setting_unchanged();
		return;
	}
	if (test_item_cursor == 0u)
	{
		scene_step++;
		value = 0x19C3u;
		enqueue_job_word(value);
		return;
	}
	scene_step += 6u;
	value = 0x19C3u;
	enqueue_job_word(value);
	value = 0x1976u;
	enqueue_job_word(value);
	scene_timer = 0x78u;
}

/* Moves the cursor to the previous answer of the save question, wrapping from the first answer to the
   second, and queues the cursor jobs. */
void select_previous_save_choice(void)
{
	uint8_t wave_index = 0;
	uint8_t choice_before_step = 0;

	wave_index = test_item_cursor;
	choice_before_step = test_item_cursor;
	test_item_cursor = choice_before_step - 1u;
	if (choice_before_step != 0u)
	{
		advance_wave_from_secondary_table(wave_index);
		return;
	}
	test_item_cursor = 1u;
	advance_wave_from_secondary_table(wave_index);
}

/* Moves the cursor to the next answer of the save question, wrapping from the second answer to the
   first, and queues the cursor jobs. */
void select_next_save_choice(void)
{
	uint8_t wave_index = 0;

	wave_index = test_item_cursor;
	test_item_cursor++;
	if (test_item_cursor < 2u)
	{
		advance_wave_from_secondary_table(wave_index);
		return;
	}
	test_item_cursor = 0u;
	advance_wave_from_secondary_table(wave_index);
}

/* Moves scene_step on, queues one tile data job and copies the 128 bytes of the edited settings
   (sound_wave_block(0)) over the settings in use, starting at free_play; settings_write_wait is set to 3
   for the retries of the save. */
void copy_edited_settings_to_use(void)
{
	uint16_t count = 0, value = 0;
	uint32_t edited_settings_cursor = 0, settings_in_use_cursor = 0;
	uint16_t entries_remaining = 0;
	uint32_t dest_address = 0;

	scene_step++;
	value = 0x1963u;
	enqueue_job_word(value);
	settings_write_wait = 3u;
	edited_settings_cursor = sound_wave_block_ADDRESS;
	settings_in_use_cursor = free_play_ADDRESS;
	count = 0x1Fu;
	do
	{
		dest_address = settings_in_use_cursor;
		settings_in_use_cursor += 4u;
		mem_write32(dest_address, mem_read32(edited_settings_cursor));
		entries_remaining = count - 1u;
		count = entries_remaining;
		edited_settings_cursor += 4u;
	} while (entries_remaining != 0xFFFFu);
}

/* Moves scene_step on, flags a job as pending and queues the job that writes the settings block to the
   EEPROM. */
void queue_settings_save(void)
{
	uint16_t value = 0;

	scene_step++;
	jobs_pending = 1u;
	value = 0x1D00u;
	enqueue_job_word(value);
}

/* Unless a job is pending: clears settings_write_status, moves scene_step on, flags a job as pending and
   queues the job that reads the settings back from the EEPROM to check them. */
void queue_settings_check(void)
{
	uint16_t value = 0;

	if (jobs_pending != 0u)
		return;
	settings_write_status = 0u;
	scene_step++;
	jobs_pending = 1u;
	value = 0x1E00u;
	enqueue_job_word(value);
}

/* Waits for the pending job; then, if settings_write_status says the check failed, it counts
   settings_write_wait down and goes back two steps to save again until the count runs out and the job
   that runs the hardware test again is queued; otherwise it moves scene_step on. */
void retry_or_finish_settings_save(void)
{
	uint16_t value = 0;
	uint8_t settings_write_remaining = 0;

	if (jobs_pending != 0u)
		return;
	if (settings_write_status != 0u)
	{
		settings_write_remaining = settings_write_wait;
		settings_write_wait = settings_write_remaining - 1u;
		if (settings_write_remaining == 1u)
		{
			value = 0x1F00u;
			enqueue_job_word(value);
			return;
		}
		scene_step -= 2u;
		return;
	}
	scene_step++;
}

/* Moves scene_step on and sets scene_timer to 1, so that the next step leaves the page at once. */
void arm_page_exit(void)
{
	scene_step++;
	scene_timer = 1u;
}

/* Counts scene_timer down and, when it runs out, gives the scroll layers their enable flag back (with
   the flip screen setting) and sends the test mode back to scene 0 by clearing settings_changed,
   mode_timer, game_scene, scene_timer and scene_step. */
void leave_page_when_timer_ends(void)
{
	uint8_t enable_flag = 0;
	uint8_t current_scene_timer = 0;

	current_scene_timer = scene_timer;
	scene_timer = current_scene_timer - 1u;
	if (current_scene_timer == 1u)
	{
		enable_flag = flip_screen;
		set_screen_flip(enable_flag);
		settings_changed = 0u;
		mode_timer = 0u;
		game_scene = 0u;
		scene_timer = 0u;
		scene_step = 0u;
	}
}

/* The test mode's MASK ROM CHECK page: it passes to dispatch_rom_check_step, which runs the step of
   scene_step (clear the display, set the page up, start the ROM check job, show the results, tick the
   coin clear timer). */
void run_rom_check_page(void)
{
	dispatch_rom_check_step();
}

/* The test mode's SCREEN CHECK page: while a job is pending it does nothing, otherwise it runs the step
   of scene_step from the page's three-step list: the common first step, the load of the first palette
   record and leaving the page on the button. */
void run_screen_check_page(void)
{
	uint32_t jump_target = 0;

	if (jobs_pending != 0u)
	{
		skip_wave_command();
		return;
	}
	jump_target = code_table_018a58[scene_step];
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

/* Moves scene_step on, copies a palette record into palette RAM, flags a job as pending and queues the
   job that loads the graphics table. */
void load_wave_palette_one(void)
{
	uint16_t value = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, record = 0;

	scene_step++;
	record = palette_record_00e174_ADDRESS;
	copy_palette_from_record(record, &ignored, &ignored_2, &ignored_3);
	jobs_pending = 1u;
	value = 0x1C00u;
	enqueue_job_word(value);
}

/* Leaves the test page when the button is pressed: clears mode_timer, game_scene, scene_timer and
   scene_step, which sends the test mode back to scene 0. */
void leave_page_on_button(void)
{
	if ((test_pressed_inputs & 0x10u) != 0u)
	{
		mode_timer = 0u;
		game_scene = 0u;
		scene_timer = 0u;
		scene_step = 0u;
	}
}

/* The test mode's COLOR CHECK page: while a job is pending it does nothing, otherwise it runs the step
   of scene_step from the page's three-step list: the common first step, the load of the second palette
   record and leaving the page on the button. */
void run_color_check_page(void)
{
	uint32_t jump_target = 0;

	if (jobs_pending != 0u)
	{
		skip_wave_command();
		return;
	}
	jump_target = code_table_018aa6[scene_step];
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

/* Moves scene_step on, copies a second palette record into palette RAM and queues two tile data jobs. */
void load_wave_palette_two(void)
{
	uint16_t value = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, record = 0;

	scene_step++;
	record = palette_record_00e260_ADDRESS;
	copy_palette_from_record(record, &ignored, &ignored_2, &ignored_3);
	value = 0x1977u;
	enqueue_job_word(value);
	value = 0x1978u;
	enqueue_job_word(value);
}

/* The test mode's I/O CHECK page: while a job is pending it does nothing, otherwise it runs the step of
   scene_step from the page's three-step list: the common first step, the load of the third palette
   record and the display of the inputs. */
void run_io_check_page(void)
{
	uint32_t jump_target = 0;

	if (jobs_pending != 0u)
	{
		skip_wave_command();
		return;
	}
	jump_target = code_table_018ae2[scene_step];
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

/* Moves scene_step on, copies a third palette record into palette RAM and queues two tile data jobs. */
void load_wave_palette_three(void)
{
	uint16_t value = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, record = 0;

	scene_step++;
	record = palette_record_00e19a_ADDRESS;
	copy_palette_from_record(record, &ignored, &ignored_2, &ignored_3);
	value = 0x1902u;
	enqueue_job_word(value);
	value = 0x193Fu;
	enqueue_job_word(value);
}

/* Test mode input test screen, run each frame once no job is pending: draws each player's joystick
   picture and input marks from p1_controls to p4_controls and the coin bits of system_inputs, then the
   remaining system_inputs bits; players 1 and 2 holding their first button together restart the test
   mode scenes from the first one. */
void update_input_test_screen(void)
{
	uint8_t buttons = 0, coin_and_service_bits = 0, pattern_index = 0, switch_bits = 0;
	uint32_t byte_value = 0, destination = 0, io_address = 0, io_base_address = 0;

	if (jobs_pending != 0u)
		return;
	if (((CONTROLS_BYTE(CONTROLS_BYTE_ADDRESS(0))->buttons & 0x10u) | ((CONTROLS_BYTE(CONTROLS_BYTE_ADDRESS(1))->buttons & 0x10u) << 1)) == 0x30u)
	{
		mode_timer = 0u;
		game_scene = 0u;
		scene_timer = 0u;
		scene_step = 0u;
		return;
	}
	io_base_address = TILE_RAM + 0x52Au;
	destination = TILE_RAM + 0x31Eu;
	switch_bits = CONTROLS_BYTE(CONTROLS_BYTE_ADDRESS(0))->buttons;
	coin_and_service_bits = system_inputs >> 4;
	pattern_index = switch_bits;
	draw_player_input_marks(switch_bits, coin_and_service_bits, io_base_address);
	draw_joystick_picture(pattern_index, destination);
	io_base_address = TILE_RAM + 0x53Cu;
	destination = TILE_RAM + 0x330u;
	buttons = CONTROLS_BYTE(CONTROLS_BYTE_ADDRESS(1))->buttons;
	coin_and_service_bits = coin_and_service_bits >> 1;
	pattern_index = buttons;
	draw_player_input_marks(buttons, coin_and_service_bits, io_base_address);
	draw_joystick_picture(pattern_index, destination);
	io_base_address = TILE_RAM + 0x54Eu;
	destination = TILE_RAM + 0x342u;
	buttons = CONTROLS_BYTE(CONTROLS_BYTE_ADDRESS(2))->buttons;
	coin_and_service_bits = coin_and_service_bits >> 1;
	pattern_index = buttons;
	draw_player_input_marks(buttons, coin_and_service_bits, io_base_address);
	draw_joystick_picture(pattern_index, destination);
	io_base_address = TILE_RAM + 0x560u;
	destination = TILE_RAM + 0x354u;
	buttons = CONTROLS_BYTE(CONTROLS_BYTE_ADDRESS(3))->buttons;
	coin_and_service_bits = coin_and_service_bits >> 1;
	pattern_index = buttons;
	draw_player_input_marks(buttons, coin_and_service_bits, io_base_address);
	draw_joystick_picture(pattern_index, destination);
	byte_value = system_inputs;
	io_address = TILE_RAM + 0xAC8u;
	draw_bit_mark(&byte_value, &io_address);
	draw_bit_mark(&byte_value, &io_address);
	draw_bit_mark(&byte_value, &io_address);
	draw_bit_mark(&byte_value, &io_address);
}

/* Draws one player's input marks as a column of 0 and 1 tiles in tile RAM from the given address: four
   bits of data_bits (the directions), a blank row, two more (the buttons), another blank row, then the
   low bit of extra_bits (the coin). */
void draw_player_input_marks(uint32_t data_bits, uint8_t extra_bits, uint32_t io_base_address)
{
	uint32_t byte_value = 0;

	draw_bit_mark(&data_bits, &io_base_address);
	draw_bit_mark(&data_bits, &io_base_address);
	draw_bit_mark(&data_bits, &io_base_address);
	draw_bit_mark(&data_bits, &io_base_address);
	io_base_address += 0x80u;
	draw_bit_mark(&data_bits, &io_base_address);
	draw_bit_mark(&data_bits, &io_base_address);
	io_base_address += 0x80u;
	byte_value = extra_bits;
	draw_bit_mark(&byte_value, &io_base_address);
}

/* Draws the lowest bit of the byte as a 0 or 1 mark in the next two tile RAM bytes (the palette bits and
   the tile code), then shifts the byte right and moves the address one tile row down. */
void draw_bit_mark(uint32_t *p_byte_value, uint32_t *p_io_address)
{
	uint8_t byte_value = (uint8_t)*p_byte_value;
	uint32_t extend = 0;
	uint8_t bit_value = 0;

	extend = byte_value & 1u;
	byte_value = byte_value >> 1;
	bit_value = m68k_shift(M68K_ROXL, 0u, 1u, extend, 8);
	io_write8(*p_io_address, bit_value << 5);
	io_write8(*p_io_address + 1u, bit_value);
	*p_io_address += 0x80u;
	*p_byte_value = (*p_byte_value & 0xFFFFFF00u) | byte_value;
}

/* Draws a player's joystick picture: the low four bits of pattern_index (the stick directions) pick a
   tile list in the pattern table, whose bytes are copied into three rows of tile RAM from the
   destination. */
void draw_joystick_picture(uint8_t pattern_index, uint32_t destination)
{
	uint32_t source_address = 0;

	source_address = joystick_pattern_tile_addresses[pattern_index & 0xFu];
	io_write8(destination, mem_read8(source_address));
	source_address++;
	destination++;
	io_write8(destination, mem_read8(source_address));
	source_address++;
	destination++;
	io_write8(destination, mem_read8(source_address));
	source_address++;
	destination++;
	io_write8(destination, mem_read8(source_address));
	source_address++;
	destination++;
	io_write8(destination, mem_read8(source_address));
	source_address++;
	destination++;
	io_write8(destination, mem_read8(source_address));
	source_address++;
	destination += 0x7Bu;
	for (uint32_t repeat = 0; repeat < 15u; repeat++)
	{
		io_write8(destination, mem_read8(source_address));
		source_address++;
		destination++;
	}
	io_write8(destination, mem_read8(source_address));
	source_address++;
	destination += 0x71u;
	io_write8(destination, mem_read8(source_address));
	source_address++;
	destination++;
	io_write8(destination, mem_read8(source_address));
	source_address++;
	destination++;
	io_write8(destination, mem_read8(source_address));
	source_address++;
	destination++;
	io_write8(destination, mem_read8(source_address));
	source_address++;
	destination++;
	io_write8(destination, mem_read8(source_address));
	io_write8(destination + 1u, mem_read8(source_address + 1u));
}

/* Runs the current step of a test mode scene from the alternate step table: while jobs are pending it
   only calls the empty skip_wave_command, otherwise it looks scene_step up in the table and calls that
   step's routine. */
void dispatch_wave_editor_command_alt(void)
{
	uint32_t jump_target = 0;

	if (jobs_pending != 0u)
	{
		skip_wave_command();
		return;
	}
	jump_target = code_table_018e5a[scene_step];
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

/* Sound test screen set-up step: moves to the next scene step, loads the screen's palette, queues the
   job that draws its tiles, clears the sound test state (sound_test_sent, sound_test_mode,
   sound_test_code, sound_test_repeat), queues the markers for the first item and draws the code. */
void setup_sound_test_screen(void)
{
	uint8_t base_value = 0;
	uint16_t value = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, record = 0;

	scene_step++;
	record = palette_record_00e19a_ADDRESS;
	copy_palette_from_record(record, &ignored, &ignored_2, &ignored_3);
	value = 0x1979u;
	enqueue_job_word(value);
	sound_test_sent = 0u;
	sound_test_mode = 0u;
	sound_test_code = 0u;
	sound_test_repeat = 0u;
	base_value = sound_test_mode;
	queue_sound_test_item_jobs(base_value);
	draw_sound_test_code();
}

/* Sound test, run each frame: when bit 4 of test_pressed_inputs is newly pressed the test mode scenes
   restart from the first one; otherwise the player may change the selected item, and sound_test_mode
   then runs the first, second or third item (send_wave_start_command, send_wave_stop_command or
   send_wave_sound_command). */
void update_sound_test(void)
{
	if ((test_pressed_inputs & 0x10u) != 0u)
	{
		mode_timer = 0u;
		game_scene = 0u;
		scene_timer = 0u;
		scene_step = 0u;
		return;
	}
	select_sound_test_mode();
	switch ((sound_test_mode & 3u) << 2)
	{
	case 0:
		send_wave_start_command();
		return;
	case 4:
		send_wave_stop_command();
		return;
	case 8:
		send_wave_sound_command();
		return;
	}
}

/* Sound test menu: when one of the two keys in bits 2 and 3 of test_pressed_inputs was newly pressed,
   steps sound_test_mode back (wrapping from 0 to 2) or forward (wrapping from 2 to 0), clears
   sound_test_sent and sound_test_repeat, and queues the jobs that redraw the old and the new item. */
void select_sound_test_mode(void)
{
	uint8_t base_value = 0, test_button_flags = 0;
	uint8_t test_input_mask = 0, previous_test_mode = 0;

	base_value = sound_test_mode;
	test_input_mask = test_pressed_inputs & 0xCu;
	test_button_flags = test_input_mask;
	if (test_input_mask == 0u)
		return;
	if ((test_button_flags & 4u) != 0u)
	{
		previous_test_mode = sound_test_mode;
		sound_test_mode = previous_test_mode - 1u;
		if (previous_test_mode == 0u)
			sound_test_mode = 2u;
	}
	else
	{
		sound_test_mode++;
		if (sound_test_mode >= 3u)
			sound_test_mode = 0u;
	}
	sound_test_sent = 0u;
	sound_test_repeat = 0u;
	queue_sound_test_item_jobs(base_value);
}

/* Queues two tile data jobs in the job queue that redraw sound test items: the one numbered by
   base_value and then the one sound_test_mode selects. */
void queue_sound_test_item_jobs(uint16_t base_value)
{
	base_value = (uint16_t)(((uint8_t)(base_value << 1) + 0x7Au) | 0x1900u);
	enqueue_job_word(base_value);
	base_value = (base_value & ~0xFFu) | sound_test_mode;
	base_value = (uint16_t)((((base_value & ~0xFFu) | (uint8_t)(base_value << 1)) + 0x7Bu) | 0x1900u);
	enqueue_job_word(base_value);
}

/* Sound test, first item: the first time it runs it sends the sound board a fixed command byte through
   send_sound_command_byte and sets sound_test_sent so that it is not sent again. */
void send_wave_start_command(void)
{
	uint8_t sound_byte = 0;

	if (sound_test_sent == 0u)
	{
		sound_byte = 0x97u;
		send_sound_command_byte(sound_byte);
		sound_test_sent = 1u;
	}
}

/* Sound test, second item: the first time it runs it sends the sound board the command byte that the
   third item also sends before its code, and sets sound_test_sent so that it is not sent again. */
void send_wave_stop_command(void)
{
	uint8_t sound_byte = 0;

	if (sound_test_sent == 0u)
	{
		sound_byte = 0xF9u;
		send_sound_command_byte(sound_byte);
		sound_test_sent = 1u;
	}
}

/* Sound test, third item: lets update_sound_test_code change sound_test_code and, when sound_test_sent
   is clear, sends that command byte and then sound_test_code to the sound board and sets
   sound_test_sent. */
void send_wave_sound_command(void)
{
	uint8_t sound_byte = 0;

	update_sound_test_code();
	if (sound_test_sent != 0u)
		return;
	sound_test_sent = 1u;
	sound_byte = 0xF9u;
	send_sound_command_byte(sound_byte);
	sound_byte = sound_test_code;
	send_sound_command_byte(sound_byte);
}

/* Sends a single byte into the circular sound command buffer for the sound CPU. */
void send_sound_command_byte(uint8_t sound_byte)
{
	enqueue_sound_byte(sound_byte);
}

/* Edits sound_test_code: a newly pressed key in bits 0 and 1 of test_pressed_inputs lowers it by one
   (bit 0) or raises it by one (bit 1), clears sound_test_sent, starts the 30-frame wait before repeating
   and redraws the code; a player 1 key held down then steps it again each time sound_test_repeat counts
   out, every 8 frames. */
void update_sound_test_code(void)
{
	uint8_t button_bits_or_step = 0, code_step_amount = 0, d0 = 0, frequency_step = 0;
	uint8_t raw_input_buttons = 0, button_bit = 0, raw_p1_buttons = 0, repeat_countdown = 0, repeat_bit = 0;

	raw_input_buttons = test_pressed_inputs & 3u;
	frequency_step = raw_input_buttons;
	if (raw_input_buttons != 0u)
	{
		button_bit = frequency_step & 1u;
		d0 = button_bit;
		if (button_bit == 0u)
			d0 = 0xFFu;
		sound_test_code -= d0;
		sound_test_sent = 0u;
		sound_test_repeat = 0x1Eu;
		draw_sound_test_code();
		return;
	}
	raw_p1_buttons = CONTROLS_BYTE(CONTROLS_BYTE_ADDRESS(0))->buttons & 3u;
	button_bits_or_step = raw_p1_buttons;
	if (raw_p1_buttons == 0u)
		return;
	repeat_countdown = sound_test_repeat;
	sound_test_repeat = repeat_countdown - 1u;
	if (repeat_countdown != 1u)
		return;
	repeat_bit = button_bits_or_step & 1u;
	code_step_amount = repeat_bit;
	if (repeat_bit == 0u)
		code_step_amount = 0xFFu;
	sound_test_code -= code_step_amount;
	sound_test_sent = 0u;
	sound_test_repeat = 8u;
	draw_sound_test_code();
}

/* Draws sound_test_code as three hex digits in the text layer of tile RAM on the sound test screen, from
   the rightmost digit to the left, each through write_hex_digit_pair. */
void draw_sound_test_code(void)
{
	uint8_t digit = 0, value = 0;
	uint16_t sound_code = 0;
	uint32_t destination = 0;

	destination = TILE_RAM + 0x5C6u;
	sound_code = sound_test_code;
	value = 0u;
	digit = sound_code;
	destination = write_hex_digit_pair(value, digit, destination);
	digit = sound_code >> 4;
	destination = write_hex_digit_pair(value, digit, destination);
	digit = sound_code >> 8;
	write_hex_digit_pair(value, digit, destination);
}

/* Draws one hex digit at the destination in tile RAM: value goes in the first byte (the tile's palette
   bits) and the digit's tile code in the second (A to F skip the characters between), and it returns the
   address of the tile to the left. */
uint32_t write_hex_digit_pair(uint8_t value, uint8_t digit, uint32_t destination)
{
	digit &= 0xFu;
	io_write8(destination, value);
	destination++;
	if (digit >= 0xAu)
		digit += 7u;
	io_write8(destination, digit);
	destination -= 3u;
	return destination;
}

/* Queues job 20 hex in the job queue, the job that runs the current wave command
   (dispatch_wave_command_phase). */
void queue_wave_command_job(void)
{
	uint16_t value = 0;

	value = 0x2000u;
	enqueue_job_word(value);
}
