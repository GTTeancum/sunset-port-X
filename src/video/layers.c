/**
 *    Name:        video/layers.c
 *    Description: the tile layers: their scroll, tile maps and the blocks written into the tile RAM
 *    Version:     0.1.0
 *    Created:     29-11-2026
 *    Modified:    10-12-2026
 *    Author:      Sebastian Toyos
 *
 *    Sunset Riders (arcade, Konami 1991): the game's 68000 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Sets each player's game controls and keeps last frame's: from the real controls during a game or while
   recording a demo (which also logs them), or from the demo recordings in the attract mode, where a
   recorded start press makes the player join. */
uint32_t update_game_controls(uint32_t palette_value)
{
	uint32_t a6 = 0, demo_stream_cursor = 0, demo_stream_pointer = 0, p3_p4_demo_stream_pointer = 0;
	uint8_t p1_hold_ticks = 0, p2_hold_ticks = 0, p3_hold_ticks = 0, p4_hold_ticks = 0;

	if (demo_recording != 0u)
	{
		palette_value = record_all_player_inputs(palette_value);
		p1_game_controls_last = p1_game_controls;
		p2_game_controls_last = p2_game_controls;
		p3_game_controls_last = p3_game_controls;
		p4_game_controls_last = p4_game_controls;
		p1_game_controls = CONTROLS_BYTE(CONTROLS_BYTE_ADDRESS(0))->buttons;
		p2_game_controls = CONTROLS_BYTE(CONTROLS_BYTE_ADDRESS(1))->buttons;
		p3_game_controls = CONTROLS_BYTE(CONTROLS_BYTE_ADDRESS(2))->buttons;
		p4_game_controls = CONTROLS_BYTE(CONTROLS_BYTE_ADDRESS(3))->buttons;
		return palette_value;
	}
	if (game_on == 0u)
	{
		p1_game_controls_last = p1_game_controls;
		p2_game_controls_last = p2_game_controls;
		p3_game_controls_last = p3_game_controls;
		p4_game_controls_last = p4_game_controls;
		demo_stream_cursor = p1_demo_stream;
		p1_hold_ticks = p1_demo_hold;
		p1_demo_hold = p1_hold_ticks - 1u;
		if (p1_hold_ticks == 1u)
		{
			palette_value = (palette_value & ~0xFFu) | mem_read8(demo_stream_cursor);
			demo_stream_cursor++;
			p1_demo_hold = mem_read8(demo_stream_cursor);
			start_pressed = palette_value;
			palette_value = palette_value & ~0xC0u;
			p1_game_controls = palette_value;
			p1_demo_stream = demo_stream_cursor + 1u;
			palette_value = join_player_one_on_start(palette_value);
		}
		demo_stream_pointer = p2_demo_stream;
		p2_hold_ticks = p2_demo_hold;
		p2_demo_hold = p2_hold_ticks - 1u;
		if (p2_hold_ticks == 1u)
		{
			palette_value = (palette_value & ~0xFFu) | mem_read8(demo_stream_pointer);
			demo_stream_pointer++;
			p2_demo_hold = mem_read8(demo_stream_pointer);
			start_pressed = palette_value;
			palette_value = palette_value & ~0xC0u;
			p2_game_controls = palette_value;
			p2_demo_stream = demo_stream_pointer + 1u;
			palette_value = join_player_two_on_start(palette_value);
		}
		p3_p4_demo_stream_pointer = p3_demo_stream;
		p3_hold_ticks = p3_demo_hold;
		p3_demo_hold = p3_hold_ticks - 1u;
		if (p3_hold_ticks == 1u)
		{
			palette_value = (palette_value & ~0xFFu) | mem_read8(p3_p4_demo_stream_pointer);
			p3_p4_demo_stream_pointer++;
			p3_demo_hold = mem_read8(p3_p4_demo_stream_pointer);
			start_pressed = palette_value;
			palette_value = palette_value & ~0xC0u;
			p3_game_controls = palette_value;
			p3_demo_stream = p3_p4_demo_stream_pointer + 1u;
			palette_value = join_player_three_on_start(palette_value);
		}
		a6 = p4_demo_stream;
		p4_hold_ticks = p4_demo_hold;
		p4_demo_hold = p4_hold_ticks - 1u;
		if (p4_hold_ticks == 1u)
		{
			palette_value = (palette_value & ~0xFFu) | mem_read8(a6);
			a6++;
			p4_demo_hold = mem_read8(a6);
			start_pressed = palette_value;
			palette_value = palette_value & ~0xC0u;
			p4_game_controls = palette_value;
			p4_demo_stream = a6 + 1u;
			palette_value = join_player_four_on_start(palette_value);
		}
		return palette_value;
	}
	p1_game_controls_last = p1_game_controls;
	p2_game_controls_last = p2_game_controls;
	p3_game_controls_last = p3_game_controls;
	p4_game_controls_last = p4_game_controls;
	p1_game_controls = CONTROLS_BYTE(CONTROLS_BYTE_ADDRESS(0))->buttons;
	p2_game_controls = CONTROLS_BYTE(CONTROLS_BYTE_ADDRESS(1))->buttons;
	p3_game_controls = CONTROLS_BYTE(CONTROLS_BYTE_ADDRESS(2))->buttons;
	p4_game_controls = CONTROLS_BYTE(CONTROLS_BYTE_ADDRESS(3))->buttons;
	return palette_value;
}

/* Logs the controls of the four players for this frame in their input logs, each as an input and repeat
   count pair; a changed input with start pressed makes that player join. */
uint32_t record_all_player_inputs(uint32_t palette_value)
{
	uint8_t next_repeat_count = 0;
	uint32_t input_log_pointer = 0;
	uint8_t incremented_count = 0;

	palette_value = record_player_one_input(palette_value);
	palette_value = record_player_two_input(palette_value);
	palette_value = record_player_three_input(palette_value);
	input_log_pointer = input_log_p4;
	palette_value = (palette_value & ~0xFFu) | CONTROLS_BYTE(CONTROLS_BYTE_ADDRESS(3))->buttons;
	palette_value = palette_value & ~0xBFu;
	palette_value = palette_value | (CONTROLS_BYTE(CONTROLS_BYTE_ADDRESS(3))->buttons & 0x3Fu);
	if ((uint8_t)palette_value == mem_read8(input_log_pointer))
	{
		incremented_count = mem_read8(input_log_pointer + 1u) + 1u;
		next_repeat_count = incremented_count;
		if (incremented_count == 0u)
		{
			input_log_pointer += 2u;
			mem_write8(input_log_pointer, palette_value);
			mem_write8(input_log_pointer + 1u, 1u);
			input_log_p4 = input_log_pointer;
			return palette_value;
		}
		mem_write8(input_log_pointer + 1u, next_repeat_count);
		return palette_value;
	}
	input_log_pointer += 2u;
	mem_write8(input_log_pointer, palette_value);
	start_pressed = palette_value;
	mem_write8(input_log_pointer + 1u, 1u);
	input_log_p4 = input_log_pointer;
	return join_player_four_on_start(palette_value);
}

/* Adds player 1's controls to input_log_p1 as an input and repeat count pair: it counts up while the
   input stays the same, and starts a new pair when it changes or the count overflows; a changed input
   with start pressed makes player 1 join. */
uint32_t record_player_one_input(uint32_t palette_value)
{
	uint8_t entry_count = 0;
	uint32_t input_log_head = 0;
	uint8_t next_count = 0;

	input_log_head = input_log_p1;
	palette_value = (palette_value & ~0xFFu) | CONTROLS_BYTE(CONTROLS_BYTE_ADDRESS(0))->buttons;
	palette_value = palette_value & ~0xBFu;
	palette_value = palette_value | (CONTROLS_BYTE(CONTROLS_BYTE_ADDRESS(0))->buttons & 0x3Fu);
	if ((uint8_t)palette_value == mem_read8(input_log_head))
	{
		next_count = mem_read8(input_log_head + 1u) + 1u;
		entry_count = next_count;
		if (next_count == 0u)
		{
			input_log_head += 2u;
			mem_write8(input_log_head, palette_value);
			mem_write8(input_log_head + 1u, 1u);
			input_log_p1 = input_log_head;
			return palette_value;
		}
		mem_write8(input_log_head + 1u, entry_count);
		return palette_value;
	}
	input_log_head += 2u;
	mem_write8(input_log_head, palette_value);
	start_pressed = palette_value;
	mem_write8(input_log_head + 1u, 1u);
	input_log_p1 = input_log_head;
	return join_player_one_on_start(palette_value);
}

/* Adds player 2's controls to input_log_p2 as an input and repeat count pair: it counts up while the
   input stays the same, and starts a new pair when it changes or the count overflows; a changed input
   with start pressed makes player 2 join. */
uint32_t record_player_two_input(uint32_t palette_value)
{
	uint8_t updated_count = 0;
	uint32_t entry_pointer = 0;
	uint8_t new_count = 0;

	entry_pointer = input_log_p2;
	palette_value = (palette_value & ~0xFFu) | CONTROLS_BYTE(CONTROLS_BYTE_ADDRESS(1))->buttons;
	palette_value = palette_value & ~0xBFu;
	palette_value = palette_value | (CONTROLS_BYTE(CONTROLS_BYTE_ADDRESS(1))->buttons & 0x3Fu);
	if ((uint8_t)palette_value == mem_read8(entry_pointer))
	{
		new_count = mem_read8(entry_pointer + 1u) + 1u;
		updated_count = new_count;
		if (new_count == 0u)
		{
			entry_pointer += 2u;
			mem_write8(entry_pointer, palette_value);
			mem_write8(entry_pointer + 1u, 1u);
			input_log_p2 = entry_pointer;
			return palette_value;
		}
		mem_write8(entry_pointer + 1u, updated_count);
		return palette_value;
	}
	entry_pointer += 2u;
	mem_write8(entry_pointer, palette_value);
	start_pressed = palette_value;
	mem_write8(entry_pointer + 1u, 1u);
	input_log_p2 = entry_pointer;
	return join_player_two_on_start(palette_value);
}

/* Adds player 3's controls to input_log_p3 as an input and repeat count pair: it counts up while the
   input stays the same, and starts a new pair when it changes or the count overflows; a changed input
   with start pressed makes player 3 join. */
uint32_t record_player_three_input(uint32_t digit_value)
{
	uint8_t next_repeat_count = 0;
	uint32_t input_log_pointer = 0;
	uint8_t repeat_count_plus_one = 0;

	input_log_pointer = input_log_p3;
	digit_value = (digit_value & ~0xFFu) | CONTROLS_BYTE(CONTROLS_BYTE_ADDRESS(2))->buttons;
	digit_value = digit_value & ~0xBFu;
	digit_value = digit_value | (CONTROLS_BYTE(CONTROLS_BYTE_ADDRESS(2))->buttons & 0x3Fu);
	if ((uint8_t)digit_value == mem_read8(input_log_pointer))
	{
		repeat_count_plus_one = mem_read8(input_log_pointer + 1u) + 1u;
		next_repeat_count = repeat_count_plus_one;
		if (repeat_count_plus_one == 0u)
		{
			input_log_pointer += 2u;
			mem_write8(input_log_pointer, digit_value);
			mem_write8(input_log_pointer + 1u, 1u);
			input_log_p3 = input_log_pointer;
			return digit_value;
		}
		mem_write8(input_log_pointer + 1u, next_repeat_count);
		return digit_value;
	}
	input_log_pointer += 2u;
	mem_write8(input_log_pointer, digit_value);
	start_pressed = digit_value;
	mem_write8(input_log_pointer + 1u, 1u);
	input_log_p3 = input_log_pointer;
	return join_player_three_on_start(digit_value);
}

/* Makes player 1 join when the input just read has start pressed and the player is not playing yet:
   marks it as playing and entering, resets its data and gives it one life. */
uint32_t join_player_one_on_start(uint32_t pattern_count)
{
	uint32_t ignored = 0;

	if ((start_pressed & 0x40u) != 0u && (players_playing & 1u) == 0u)
	{
		players_playing |= 1u;
		players_entering |= 1u;
		clear_player_one_state(&pattern_count, &ignored);
		PLAYER_RECORD(PLAYER_RECORD_ADDRESS(0))->lives = 1u;
	}
	return pattern_count;
}

/* Makes player 2 join when the input just read has start pressed and the player is not playing yet:
   marks it as playing and entering, resets its data and gives it one life. */
uint32_t join_player_two_on_start(uint32_t count)
{
	uint32_t ignored = 0;

	if ((start_pressed & 0x40u) != 0u && (players_playing & 2u) == 0u)
	{
		players_playing |= 2u;
		players_entering |= 2u;
		clear_player_two_state(&count, &ignored);
		PLAYER_RECORD(PLAYER_RECORD_ADDRESS(1))->lives = 1u;
	}
	return count;
}

/* Makes player 3 join when the input just read has start pressed and the player is not playing yet:
   marks it as playing and entering, resets its data and gives it one life. */
uint32_t join_player_three_on_start(uint32_t count)
{
	uint32_t ignored = 0;

	if ((start_pressed & 0x40u) != 0u && (players_playing & 4u) == 0u)
	{
		players_playing |= 4u;
		players_entering |= 4u;
		clear_player_three_state(&count, &ignored);
		PLAYER_RECORD(PLAYER_RECORD_ADDRESS(2))->lives = 1u;
	}
	return count;
}

/* Makes player 4 join when the input just read has start pressed and the player is not playing yet:
   marks it as playing and entering, resets its data and gives it one life. */
uint32_t join_player_four_on_start(uint32_t count)
{
	uint32_t ignored = 0;

	if ((start_pressed & 0x40u) != 0u && (players_playing & 8u) == 0u)
	{
		players_playing |= 8u;
		players_entering |= 8u;
		clear_player_four_state(&count, &ignored);
		PLAYER_RECORD(PLAYER_RECORD_ADDRESS(3))->lives = 1u;
	}
	return count;
}

/* Reads the colour the colour editor has selected from palette RAM and splits it into the five-bit
   fields colour_editor_red, colour_editor_green and colour_editor_blue. */
void unpack_palette_colour_into_red_green_blue_editor_fields(void)
{
	uint16_t colour_word = 0;
	uint32_t address = 0;

	address = compute_palette_entry_address();
	colour_word = mem_read16(address);
	colour_editor_blue = m68k_shift(M68K_ROL, colour_word, 6u, 0u, 16) & 0x1Fu;
	colour_editor_green = (colour_word >> 5) & 0x1Fu;
	colour_editor_red = colour_word & 0x1Fu;
}

/* Packs colour_editor_red, colour_editor_green and colour_editor_blue back into a colour and writes it
   to the palette entry the colour editor has selected. */
void pack_red_green_blue_editor_fields_into_palette_colour(void)
{
	uint32_t address = 0;

	address = compute_palette_entry_address();
	mem_write16(address, m68k_shift(M68K_ROR, colour_editor_blue, 6u, 0u, 16) + (colour_editor_green << 5) + colour_editor_red);
}

/* Writes the selected palette entry as white on some frames and black on the others, by vblank_count, so
   that the colour being edited blinks. */
void blink_edited_palette_colour_between_black_and_white(void)
{
	uint16_t blink_colour = 0;
	uint32_t address = 0;

	address = compute_palette_entry_address();
	blink_colour = 0u;
	if ((vblank_count & 8u) != 0u)
		blink_colour = 0x7FFFu;
	mem_write16(address, blink_colour);
}

/* Unused: Computes the palette RAM address of the colour the colour editor has selected, from its area,
   palette number and colour number. */
uint32_t compute_palette_entry_address(void)
{
	uint32_t address = 0;

	address = TABLE32(colour_editor_area_base_addresses, (uint32_t)(int16_t)(colour_editor_area << 2)) + (int16_t)(colour_editor_palette << 5) + (int16_t)(colour_editor_entry << 1);
	return address;
}

/* Draws the colour editor's screen: its labels, the area name (OBJ, VF, VA or VB), then the palette,
   colour, red, green and blue numbers, leaving the field of the current page blank on some frames so
   that it blinks. */
void draw_colour_editor_values_blinking_the_selected_field(void)
{
	uint8_t digit = 0;
	uint16_t score_value = 0;
	uint32_t buffer_pointer = 0, data_pointer = 0, ignored = 0, text_position = 0;

	data_pointer = text_00b842_ADDRESS;
	draw_text_entry(&ignored, &data_pointer);
	if (colour_editor_page != 0u || (vblank_count & 7u) != 0u)
	{
		data_pointer = TABLE32(text_table_00b876, (uint32_t)(int16_t)(colour_editor_area << 2));
		draw_text_entry(&ignored, &data_pointer);
	}
	if (colour_editor_page != 1u || (vblank_count & 7u) != 0u)
	{
		score_value = colour_editor_palette;
		buffer_pointer = colour_editor_palette_field_position;
		write_two_digit_value_cells(score_value, buffer_pointer);
	}
	if (colour_editor_page != 2u || (vblank_count & 7u) != 0u)
	{
		digit = colour_editor_entry;
		buffer_pointer = colour_editor_entry_field_position;
		write_one_digit_value_cell(digit, buffer_pointer);
	}
	if (colour_editor_page != 3u || (vblank_count & 7u) != 0u)
	{
		score_value = colour_editor_red;
		buffer_pointer = colour_editor_red_field_position;
		write_two_digit_value_cells(score_value, buffer_pointer);
	}
	if (colour_editor_page != 4u || (vblank_count & 7u) != 0u)
	{
		score_value = colour_editor_green;
		buffer_pointer = colour_editor_green_field_position;
		write_two_digit_value_cells(score_value, buffer_pointer);
	}
	if (colour_editor_page != 5u || (vblank_count & 7u) != 0u)
	{
		score_value = colour_editor_blue;
		buffer_pointer = colour_editor_blue_field_position;
		write_two_digit_value_cells(score_value, buffer_pointer);
	}
	if (colour_editor_area == 1u)
	{
		text_position = colour_editor_test_label;
		tile_ram_cursor = text_position;
		fetch_x_offset_0_7 = (uint8_t)(colour_editor_palette << 5);
		data_pointer = 0xB8CAu;
		draw_text_entry_chars(&text_position, &data_pointer);
	}
}

/* Copies a block of ten by eight metatiles into the fixed text layer's tile RAM near its top, with no
   attribute copy. */
uint32_t copy_text_tile_block(uint32_t source_data, uint32_t source_table, uint32_t source_pointer)
{
	uint8_t copy_flags = 0;
	uint16_t row_count = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, tile_dest = 0;

	tile_dest = TILE_RAM + 0x118u;
	copy_flags = 0u;
	probe_tile_number_8_15 = 0u;
	second_probe_x_0_15 = 9u;
	source_data = (((source_data & ~0xFFu) | (probe_x_0_7 & 0xFFu)) & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	row_count = 9u;
	tile_ram_cursor = tile_dest;
	probe_y_0_15 = 7u;
	copy_metatile_block(source_data, row_count, copy_flags, tile_dest, source_table, &ignored, &ignored_2, &ignored_3, &source_pointer);
	return source_pointer;
}

/* Copies a block of ten by eight metatiles from layer A's map data into layer A's tile RAM near its top,
   with the copy options taken from layer_control_flags. */
void load_upper_small_map_section(uint32_t map_base_address, uint32_t *p_source_data_pointer, uint32_t *p_source_pointer)
{
	uint8_t copy_flags = 0;
	uint16_t row_count = 0;
	uint32_t attribute_map_destination = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, tile_ram_write_cursor = 0;

	tile_ram_write_cursor = TILE_RAM + 0x1118u;
	attribute_map_destination = 0x10688Cu;
	copy_flags = layer_control_flags & 2u;
	*p_source_data_pointer = layer_a_map_data;
	second_probe_x_0_15 = 9u;
	map_base_address = (((map_base_address & ~0xFFu) | (probe_x_0_7 & 0xFFu)) & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	row_count = 9u;
	nearby_player = attribute_map_destination;
	tile_ram_cursor = tile_ram_write_cursor;
	probe_y_0_15 = 7u;
	copy_metatile_block(map_base_address, row_count, copy_flags, tile_ram_write_cursor, *p_source_data_pointer, &ignored, &ignored_2, &ignored_3, p_source_pointer);
}

/* Copies a block of ten by eight metatiles from layer B's map data into layer B's tile RAM near its top,
   with the copy options taken from layer_control_flags. */
void load_lower_small_map_section(uint32_t map_base_address, uint32_t *p_source_data_pointer, uint32_t *p_source_pointer)
{
	uint8_t copy_flags = 0;
	uint16_t row_count = 0;
	uint32_t attribute_map_destination = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, lower_small_map_tile_ram_dest = 0;

	lower_small_map_tile_ram_dest = TILE_RAM + 0x2118u;
	attribute_map_destination = 0x10688Cu;
	copy_flags = layer_control_flags & 0x20u;
	*p_source_data_pointer = layer_b_map_data;
	second_probe_x_0_15 = 9u;
	map_base_address = (((map_base_address & ~0xFFu) | (probe_x_0_7 & 0xFFu)) & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	row_count = 9u;
	nearby_player = attribute_map_destination;
	tile_ram_cursor = lower_small_map_tile_ram_dest;
	probe_y_0_15 = 7u;
	copy_metatile_block(map_base_address, row_count, copy_flags, lower_small_map_tile_ram_dest, *p_source_data_pointer, &ignored, &ignored_2, &ignored_3, p_source_pointer);
}

/* Copies a whole layer, sixteen by eight metatiles, from layer A's map data into layer A's tile RAM,
   with the copy options taken from layer_control_flags. */
void load_upper_large_map_section(uint32_t map_base_address, uint32_t *p_source_data_pointer, uint32_t *p_source_pointer)
{
	uint8_t copy_flags = 0;
	uint16_t row_count = 0;
	uint32_t attribute_map_destination = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, tile_ram_write_address = 0;

	tile_ram_write_address = TILE_RAM + 0x1000u;
	attribute_map_destination = 0x106800u;
	copy_flags = layer_control_flags & 2u;
	*p_source_data_pointer = layer_a_map_data;
	second_probe_x_0_15 = 0xFu;
	map_base_address = (((map_base_address & ~0xFFu) | (probe_x_0_7 & 0xFFu)) & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	row_count = 0xFu;
	nearby_player = attribute_map_destination;
	tile_ram_cursor = tile_ram_write_address;
	probe_y_0_15 = 7u;
	copy_metatile_block(map_base_address, row_count, copy_flags, tile_ram_write_address, *p_source_data_pointer, &ignored, &ignored_2, &ignored_3, p_source_pointer);
}

/* Copies a whole layer, sixteen by eight metatiles, from layer B's map data into layer B's tile RAM,
   with the copy options taken from layer_control_flags. */
void load_lower_large_map_section(uint32_t map_base_address, uint32_t *p_source_data_pointer, uint32_t *p_source_pointer)
{
	uint8_t copy_flags = 0;
	uint16_t row_count = 0;
	uint32_t attribute_map_destination = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, tile_ram_write_address = 0;

	tile_ram_write_address = TILE_RAM + 0x2000u;
	attribute_map_destination = 0x106800u;
	copy_flags = layer_control_flags & 0x20u;
	*p_source_data_pointer = layer_b_map_data;
	second_probe_x_0_15 = 0xFu;
	map_base_address = (((map_base_address & ~0xFFu) | (probe_x_0_7 & 0xFFu)) & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	row_count = 0xFu;
	nearby_player = attribute_map_destination;
	tile_ram_cursor = tile_ram_write_address;
	probe_y_0_15 = 7u;
	copy_metatile_block(map_base_address, row_count, copy_flags, tile_ram_write_address, *p_source_data_pointer, &ignored, &ignored_2, &ignored_3, p_source_pointer);
}

/* Reads a map block record (tile RAM destination, layer end address, metatile source, columns and rows)
   and copies the block into tile RAM with one-byte metatile numbers, returning the layer end address. */
uint32_t load_map_block_from_record(uint32_t record_pointer)
{
	uint8_t block_columns = 0, copy_flags = 0;
	uint16_t row_count = 0, rows_minus_one = 0;
	uint32_t ignored = 0, layer_end_address = 0, source_data = 0, tile_ram_destination = 0, updated_tile_index = 0, updated_tile_offset = 0;

	tile_ram_destination = mem_read32(record_pointer);
	record_pointer += 4u;
	layer_end_address = mem_read32(record_pointer);
	probe_x_0_7 = layer_end_address;
	probe_x_8_15 = layer_end_address;
	record_pointer += 4u;
	source_data = mem_read32(record_pointer);
	copy_flags = 0u;
	probe_tile_number_8_15 = 0u;
	record_pointer += 4u;
	block_columns = mem_read8(record_pointer);
	record_pointer++;
	rows_minus_one = mem_read8(record_pointer);
	rows_minus_one = (uint8_t)(rows_minus_one - 1u);
	second_probe_x_0_15 = (uint8_t)(block_columns - 1u);
	layer_end_address = (((layer_end_address & ~0xFFu) | (probe_x_0_7 & 0xFFu)) & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	row_count = second_probe_x_0_15;
	tile_ram_cursor = tile_ram_destination;
	probe_y_0_15 = rows_minus_one;
	record_pointer++;
	copy_metatile_block(layer_end_address, row_count, copy_flags, tile_ram_destination, source_data, &ignored, &updated_tile_offset, &updated_tile_index, &record_pointer);
	return layer_end_address;
}

/* Loads a map block into layer A or B (the table index's low bit picks it), writing the tiles only, from
   16-bit metatile numbers. */
void load_map_block_tiles_only(uint32_t tile_offset, uint32_t *p_base_address, uint32_t *p_column_count, uint32_t *p_row_count, uint32_t *p_copy_flags, uint32_t *p_table_index, uint32_t *p_tile_index, uint32_t *p_source_data_pointer, uint32_t *p_source_pointer)
{
	*p_copy_flags = 2u;
	probe_tile_number_8_15 = 2u;
	*p_table_index = *p_table_index & 1u;
	load_map_block_from_table(*p_copy_flags, p_base_address, p_column_count, p_row_count, p_table_index, p_tile_index, &tile_offset, p_source_data_pointer, p_source_pointer);
}

/* Loads a map block into layer A reading metatile numbers with their attribute pointers, but writing
   only the attributes to the work RAM map and not the tiles; hands back the tile offset it used. */
void load_map_block_attributes_only(uint32_t source_pointer, uint32_t *p_base_address, uint32_t *p_column_count, uint32_t *p_row_count, uint32_t *p_copy_flags, uint32_t *p_table_index, uint32_t *p_tile_index, uint32_t *p_tile_offset, uint32_t *p_source_data_pointer)
{
	*p_copy_flags = 0xFFFFFF81u;
	probe_tile_number_8_15 = 0xFFFFFF81u;
	*p_table_index = 0u;
	load_map_block_from_table(*p_copy_flags, p_base_address, p_column_count, p_row_count, p_table_index, p_tile_index, p_tile_offset, p_source_data_pointer, &source_pointer);
}

/* Loads a map block into layer A reading metatile numbers with their attribute pointers, writing both
   the tiles and the attributes. */
void load_map_block_tiles_and_attributes(uint32_t tile_offset, uint32_t source_pointer, uint32_t *p_column_count, uint32_t *p_row_count, uint32_t *p_copy_flags, uint32_t *p_table_index, uint32_t *p_tile_index, uint32_t *p_source_data_pointer)
{
	uint32_t ignored = 0;

	*p_copy_flags = 1u;
	probe_tile_number_8_15 = 1u;
	*p_table_index = 0u;
	load_map_block_from_table(*p_copy_flags, &ignored, p_column_count, p_row_count, p_table_index, p_tile_index, &tile_offset, p_source_data_pointer, &source_pointer);
}

/* Loads a map block into the layer the table index picks: takes the layer's scroll position, tile RAM
   and map data from the table entry, finds where the block starts, reads its columns and rows from the
   stream and copies it with copy_metatile_block. */
void load_map_block_from_table(uint8_t copy_flags, uint32_t *p_base_address, uint32_t *p_column_count, uint32_t *p_row_count, uint32_t *p_table_index, uint32_t *p_tile_offset, uint32_t *p_tile_index, uint32_t *p_source_data_pointer, uint32_t *p_source_pointer)
{
	uint16_t tile_offset = (uint16_t)*p_tile_offset;
	uint8_t tile_index = (uint8_t)*p_tile_index;
	uint32_t block_columns = 0, ignored = 0, table = 0, table_data_base = 0, table_entry_pointer = 0, tile_ram_address = 0, updated_tile_index = 0, updated_tile_offset = 0;

	*p_table_index = *p_table_index * 0x14u;
	table_entry_pointer = scroll_layer_entries_ADDRESS + *p_table_index;
	table_data_base = SCROLL_LAYER_ENTRY(table_entry_pointer)->x_position_place;
	table_entry_pointer += 4u;
	script_arguments = SCROLL_LAYER_ENTRY(table_entry_pointer - 0x4u)->base_y_place;
	table_entry_pointer += 4u;
	tile_ram_address = SCROLL_LAYER_ENTRY(table_entry_pointer - 0x8u)->page_start;
	table = script_arguments;
	table_entry_pointer += 4u;
	calculate_tile_offset(tile_offset, tile_index, table, &ignored, &table_data_base, &tile_ram_address);
	*p_base_address = SCROLL_LAYER_ENTRY(table_entry_pointer - 0xCu)->page_end;
	probe_x_8_15 = *p_base_address;
	*p_source_data_pointer = mem_read32(SCROLL_LAYER_ENTRY(table_entry_pointer - 0xCu)->map_data_place);
	block_columns = mem_read8(*p_source_pointer);
	(*p_source_pointer)++;
	*p_column_count = mem_read8(*p_source_pointer);
	*p_column_count = (uint8_t)(*p_column_count - 1u);
	second_probe_x_0_15 = (uint8_t)(block_columns - 1u);
	*p_base_address = (*p_base_address & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	*p_row_count = second_probe_x_0_15;
	nearby_player = table_data_base;
	tile_ram_cursor = tile_ram_address;
	probe_y_0_15 = *p_column_count;
	(*p_source_pointer)++;
	copy_metatile_block(*p_base_address, *p_row_count, copy_flags, tile_ram_address, *p_source_data_pointer, p_table_index, &updated_tile_offset, &updated_tile_index, p_source_pointer);
	*p_tile_offset = updated_tile_offset;
	*p_tile_index = (*p_tile_index & 0xFFFF0000u) | (updated_tile_index & 0xFFFFu);
}

/* Reads a metatile block header from the command stream (tile RAM destination, layer end address,
   attribute map destination, metatile source, copy flags, columns and rows) and copies the block into
   tile RAM with copy_metatile_block. */
void load_metatile_block(uint32_t *p_result, uint32_t *p_source_data, uint32_t *p_command_stream)
{
	uint8_t block_columns = 0;
	uint16_t copy_flags_word = 0, row_count = 0, rows_minus_one = 0;
	uint32_t attribute_map_destination = 0, ignored = 0, tile_ram_base = 0, updated_tile_index = 0, updated_tile_offset = 0;

	tile_ram_base = mem_read32(*p_command_stream);
	*p_command_stream += 4u;
	*p_result = mem_read32(*p_command_stream);
	probe_x_0_7 = *p_result;
	probe_x_8_15 = *p_result;
	*p_command_stream += 4u;
	attribute_map_destination = mem_read32(*p_command_stream);
	*p_command_stream += 4u;
	*p_source_data = mem_read32(*p_command_stream);
	*p_command_stream += 4u;
	copy_flags_word = mem_read16(*p_command_stream);
	probe_tile_number_8_15 = copy_flags_word;
	*p_command_stream += 2u;
	block_columns = mem_read8(*p_command_stream);
	(*p_command_stream)++;
	rows_minus_one = mem_read8(*p_command_stream);
	rows_minus_one = (uint8_t)(rows_minus_one - 1u);
	second_probe_x_0_15 = (uint8_t)(block_columns - 1u);
	*p_result = (((*p_result & ~0xFFu) | (probe_x_0_7 & 0xFFu)) & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	row_count = second_probe_x_0_15;
	nearby_player = attribute_map_destination;
	tile_ram_cursor = tile_ram_base;
	probe_y_0_15 = rows_minus_one;
	(*p_command_stream)++;
	copy_metatile_block(*p_result, row_count, copy_flags_word, tile_ram_base, *p_source_data, &ignored, &updated_tile_offset, &updated_tile_index, p_command_stream);
}

/* Copies a block of metatiles into tile RAM: for each metatile number read from the stream (a byte or a
   16-bit value, by the copy flags) it writes the metatile's four rows of four tiles, moving along each
   row of the block and down the rows and wrapping inside the layer; flag bit 0 also copies the
   metatile's attribute bytes to the work RAM map, and bit 7 skips writing the tiles. */
void copy_metatile_block(uint32_t source_limit, uint16_t row_count, uint8_t copy_flags, uint32_t tile_ram_base, uint32_t source_data, uint32_t *p_count, uint32_t *p_tile_ram_offset, uint32_t *p_source_offset, uint32_t *p_source_pointer)
{
	uint8_t adjusted_tile_ram_low_byte = 0;
	uint16_t count = 0, count_2 = 0, source_offset = 0;
	uint32_t adjusted_tile_ram_base = 0, attribute_dest_pointer = 0, attribute_source_pointer = 0, value = 0, wrapped_row_cursor = 0;
	uint32_t stack = 0, saved_nearby_player = 0, saved_source_data = 0;
	uint16_t inner_loop_remaining = 0, row_metatiles_left = 0, outer_loop_remaining = 0;
	uint32_t unrolled_tile_ram_addr = 0, unrolled_tile_ram_addr_1 = 0, unrolled_tile_ram_addr_2 = 0, unrolled_tile_ram_addr_3 = 0, unrolled_tile_ram_addr_4 = 0, unrolled_tile_ram_addr_5 = 0, unrolled_tile_ram_addr_6 = 0, unrolled_tile_ram_addr_7 = 0, attribute_dest_second = 0, attribute_dest_third = 0;

	do
	{
		count = row_count;
		saved_nearby_player = nearby_player;
		tile_ram_base = (tile_ram_base & ~0xFFFFu) | (tile_ram_cursor & 0xFFFFu);
		stack = tile_ram_base;
		do
		{
			read_metatile_data(copy_flags, &value, p_source_pointer);
			saved_source_data = source_data;
			source_data += (int16_t)(value << 5);
			count_2 = 3u;
			do
			{
				if ((copy_flags & 0x80u) == 0u)
				{
					tile_ram_base = (tile_ram_base & ~0xFFFFu) | (tile_ram_cursor & 0xFFFFu);
					unrolled_tile_ram_addr = tile_ram_base;
					tile_ram_base++;
					mem_write8(unrolled_tile_ram_addr, mem_read8(source_data));
					source_data++;
					unrolled_tile_ram_addr_1 = tile_ram_base;
					tile_ram_base++;
					mem_write8(unrolled_tile_ram_addr_1, mem_read8(source_data));
					source_data++;
					unrolled_tile_ram_addr_2 = tile_ram_base;
					tile_ram_base++;
					mem_write8(unrolled_tile_ram_addr_2, mem_read8(source_data));
					source_data++;
					unrolled_tile_ram_addr_3 = tile_ram_base;
					tile_ram_base++;
					mem_write8(unrolled_tile_ram_addr_3, mem_read8(source_data));
					source_data++;
					unrolled_tile_ram_addr_4 = tile_ram_base;
					tile_ram_base++;
					mem_write8(unrolled_tile_ram_addr_4, mem_read8(source_data));
					source_data++;
					unrolled_tile_ram_addr_5 = tile_ram_base;
					tile_ram_base++;
					mem_write8(unrolled_tile_ram_addr_5, mem_read8(source_data));
					source_data++;
					unrolled_tile_ram_addr_6 = tile_ram_base;
					tile_ram_base++;
					mem_write8(unrolled_tile_ram_addr_6, mem_read8(source_data));
					source_data++;
					unrolled_tile_ram_addr_7 = tile_ram_base;
					mem_write8(unrolled_tile_ram_addr_7, mem_read8(source_data));
					tile_ram_base += 0x79u;
					tile_ram_cursor = tile_ram_base;
					source_data++;
				}
				if ((copy_flags & 1u) != 0u)
				{
					attribute_source_pointer = script_arguments + 1u;
					attribute_dest_pointer = nearby_player + 1u;
					mem_write8(nearby_player, mem_read8(script_arguments));
					attribute_dest_second = attribute_dest_pointer;
					attribute_dest_pointer++;
					mem_write8(attribute_dest_second, mem_read8(attribute_source_pointer));
					attribute_source_pointer++;
					attribute_dest_third = attribute_dest_pointer;
					attribute_dest_pointer++;
					mem_write8(attribute_dest_third, mem_read8(attribute_source_pointer));
					attribute_source_pointer++;
					script_arguments = attribute_source_pointer + 1u;
					mem_write8(attribute_dest_pointer, mem_read8(attribute_source_pointer));
					nearby_player = attribute_dest_pointer + 0x3Du;
				}
				inner_loop_remaining = count_2 - 1u;
				count_2 = inner_loop_remaining;
			} while (inner_loop_remaining != 0xFFFFu);
			source_data = saved_source_data;
			adjusted_tile_ram_base = ((tile_ram_base & ~0xFFFFu) | (tile_ram_cursor & 0xFFFFu)) - 0x200u;
			adjusted_tile_ram_low_byte = (uint16_t)adjusted_tile_ram_base;
			adjusted_tile_ram_base &= ~0x7Fu;
			adjusted_tile_ram_base = (adjusted_tile_ram_base & ~0xFFFFu) | (uint16_t)(adjusted_tile_ram_base + ((adjusted_tile_ram_low_byte + 8u) & 0x7Fu));
			tile_ram_base = adjusted_tile_ram_base;
			tile_ram_cursor = tile_ram_base;
			*p_tile_ram_offset = nearby_player - 0x100u;
			source_offset = *p_tile_ram_offset;
			*p_tile_ram_offset &= ~0x3Fu;
			source_offset = (source_offset + 4u) & 0x3Fu;
			*p_tile_ram_offset = (*p_tile_ram_offset & ~0xFFFFu) | (uint16_t)(*p_tile_ram_offset + source_offset);
			nearby_player = *p_tile_ram_offset;
			row_metatiles_left = count - 1u;
			count = row_metatiles_left;
		} while (row_metatiles_left != 0xFFFFu);
		wrapped_row_cursor = saved_nearby_player;
		tile_ram_base = stack + 0x200u;
		tile_ram_cursor = tile_ram_base;
		if (source_limit <= tile_ram_base)
		{
			tile_ram_base -= 0x1000u;
			tile_ram_cursor = tile_ram_base;
		}
		wrapped_row_cursor += 0x100u;
		nearby_player = wrapped_row_cursor;
		if (wrapped_row_cursor >= input_log_p1_ADDRESS)
			nearby_player = wrapped_row_cursor - 0x800u;
		outer_loop_remaining = probe_y_0_15 - 1u;
		probe_y_0_15 = outer_loop_remaining;
	} while (outer_loop_remaining != 0xFFFFu);
	ground_distance_0_7 = count;
	fetch_x_offset_0_7 = *p_tile_ram_offset;
	fetch_x_offset_16_31 = *p_tile_ram_offset;
	*p_count = (*p_count & 0xFFFF0000u) | count;
	*p_source_offset = (*p_source_offset & 0xFFFF0000u) | source_offset;
}

/* Reads the next metatile number from the stream by the read type: a byte, or a 16-bit value which for
   type 1 is split into the number and a pointer to the metatile's attribute bytes in script_arguments. */
void read_metatile_data(uint8_t read_type, uint32_t *p_value, uint32_t *p_source)
{
	uint32_t read_type_masked = 0;

	read_type_masked = read_type;
	read_type_masked = read_type_masked & 3u;
	if (read_type_masked == 0u)
	{
		*p_value = mem_read8(*p_source);
		(*p_source)++;
		return;
	}
	if (read_type_masked == 1u)
	{
		*p_value = mem_read16(*p_source);
		script_arguments = metatile_attributes_05e1da_ADDRESS + (((*p_value >> 8) & 0xFEu) << 3);
		*p_value = *p_value & 0x1FFu;
		*p_source += 2u;
		return;
	}
	*p_value = mem_read16(*p_source);
	*p_source += 2u;
}

/* Turns a layer's scroll position and the block's offsets into a position in the layer: sets the work
   RAM attribute map address and adds the matching offset to the tile RAM address. */
void calculate_tile_offset(uint16_t base_offset, uint16_t index, uint32_t table, uint32_t *p_value, uint32_t *p_destination, uint32_t *p_buffer)
{
	uint16_t value = 0;

	value = (uint16_t)(mem_read16(table) - 0xF8u);
	index = (((((uint8_t)~index - value) & 0xFFu) << 3) & 0xFF00u) + 0x80u + ((((base_offset + (mem_read16(*p_destination) - 0x160u)) & 0x1FFu) >> 3) & ~3u);
	*p_destination = 0x106800u + index;
	*p_buffer += (uint16_t)(index << 1);
	*p_value = (*p_value & 0xFFFF0000u) | value;
}

/* Reads a display command header from the stream (the tile RAM destination, the width and height of the
   rectangle and the sub-command), then runs the sub-command, one of fill_display_rows,
   write_tile_run_from_stream, write_tile_pair_run_from_stream, read_tile_run_first_byte or
   write_counting_tile_run, and returns where the stream ends. */
uint32_t dispatch_display_command(uint32_t command_stream)
{
	uint8_t count = 0;
	uint16_t rectangle_width = 0;
	uint32_t subcommand_address = 0, tile_ram_write_pos = 0;

	tile_ram_write_pos = mem_read32(command_stream);
	tile_ram_cursor = tile_ram_write_pos;
	count = 0xFFu;
	probe_tile_number_8_15 = 0xFFFFFFFFu;
	command_stream += 4u;
	rectangle_width = mem_read8(command_stream);
	command_stream++;
	probe_x_0_7 = (uint16_t)(0u - ((rectangle_width << 1) - 0x80u));
	probe_x_8_15 = probe_x_0_7;
	probe_y_0_15 = (uint8_t)(mem_read8(command_stream) - 1u);
	second_probe_x_0_15 = (uint8_t)(rectangle_width - 1u);
	command_stream++;
	subcommand_address = TABLE32(code_table_00c532, (uint32_t)(int16_t)((uint32_t)(int8_t)mem_read8(command_stream) << 2));
	command_stream++;
	switch (subcommand_address)
	{
	case fill_display_rows_ADDRESS:
		nearby_player = subcommand_address;
		return fill_display_rows(count, tile_ram_write_pos, command_stream);
	case skip_display_command_ADDRESS:
		nearby_player = subcommand_address;
		skip_display_command();
		return command_stream;
	case write_tile_run_from_stream_ADDRESS:
		nearby_player = subcommand_address;
		return write_tile_run_from_stream(count, tile_ram_write_pos, command_stream);
	case write_tile_pair_run_from_stream_ADDRESS:
		nearby_player = subcommand_address;
		return write_tile_pair_run_from_stream(count, tile_ram_write_pos, command_stream);
	case read_tile_run_first_byte_ADDRESS:
		return read_tile_run_first_byte(count, tile_ram_write_pos, command_stream);
	case write_counting_tile_run_ADDRESS:
		nearby_player = subcommand_address;
		return write_counting_tile_run(count, tile_ram_write_pos, command_stream);
	}
	unreachable();
}

/* Fills the rectangle of tile RAM with runs of tiles: each record is a repeat count and a tile's two
   bytes, moving to the next row of the rectangle when a row is full, and the sub-command byte after the
   run chains to the next fill or to another sub-command. */
uint32_t fill_display_rows(uint16_t count, uint32_t destination, uint32_t command_stream)
{
	uint8_t colour_byte = 0, repeat_count = 0, tile_code_byte = 0;
	uint32_t subcommand_address = 0;
	uint8_t repeat_before_decrement = 0;
	uint16_t row_tiles_left = 0, rows_left = 0, row_tiles_left_at_run_end = 0, rows_left_after_run = 0;
	uint32_t code_vram_address = 0;

	for (;;)
	{
		repeat_count = mem_read8(command_stream);
		command_stream++;
		colour_byte = mem_read8(command_stream);
		command_stream++;
		tile_code_byte = mem_read8(command_stream);
		count = (count & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
		command_stream++;
		if ((int16_t)count < 0)
		{
			count = second_probe_x_0_15;
			probe_tile_number_8_15 = count;
		}
		for (;;)
		{
			destination = LINKED(destination, tile_ram_cursor & 0xFFFFu);
			mem_write8(destination, colour_byte);
			destination++;
			code_vram_address = destination;
			destination++;
			tile_ram_cursor = destination;
			mem_write8(code_vram_address, tile_code_byte);
			repeat_before_decrement = repeat_count;
			repeat_count = (uint8_t)(repeat_before_decrement - 1u);
			if (repeat_before_decrement == 1u)
				break;
			count = (count & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
			row_tiles_left = count - 1u;
			count = row_tiles_left;
			probe_tile_number_8_15 = count;
			if (row_tiles_left != 0xFFFFu)
				continue;
			destination += (int16_t)((probe_x_0_7 & 0xFFu) | (probe_x_8_15 & 0xFF00u));
			tile_ram_cursor = destination;
			rows_left = probe_y_0_15 - 1u;
			probe_y_0_15 = rows_left;
			if (rows_left == 0xFFFFu)
			{
				probe_tile_kind_0_15 = colour_byte;
				ground_distance_0_7 = tile_code_byte;
				fetch_x_offset_0_7 = repeat_count;
				skip_display_command();
				return command_stream;
			}
			count = second_probe_x_0_15;
			probe_tile_number_8_15 = count;
		}
		count = (count & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
		row_tiles_left_at_run_end = count;
		count = (uint16_t)(row_tiles_left_at_run_end - 1u);
		probe_tile_number_8_15 = count;
		if (row_tiles_left_at_run_end == 0u)
		{
			destination += (int16_t)((probe_x_0_7 & 0xFFu) | (probe_x_8_15 & 0xFF00u));
			tile_ram_cursor = destination;
			rows_left_after_run = probe_y_0_15 - 1u;
			probe_y_0_15 = rows_left_after_run;
			if (rows_left_after_run == 0xFFFFu)
			{
				probe_tile_kind_0_15 = colour_byte;
				ground_distance_0_7 = tile_code_byte;
				fetch_x_offset_0_7 = repeat_count;
				return command_stream;
			}
		}
		subcommand_address = TABLE32(code_table_00c532, (uint32_t)(int16_t)((uint32_t)(int8_t)mem_read8(command_stream) << 2));
		nearby_player = subcommand_address;
		command_stream++;
		switch (subcommand_address)
		{
		case fill_display_rows_ADDRESS:
			continue;
		case skip_display_command_ADDRESS:
			break;
		case write_tile_run_from_stream_ADDRESS:
			probe_tile_kind_0_15 = (probe_tile_kind_0_15 & ~0xFFu) | colour_byte;
			ground_distance_0_7 = tile_code_byte;
			return write_tile_run_from_stream(count, destination, command_stream);
		case write_tile_pair_run_from_stream_ADDRESS:
			probe_tile_kind_0_15 = (probe_tile_kind_0_15 & ~0xFFu) | colour_byte;
			ground_distance_0_7 = tile_code_byte;
			return write_tile_pair_run_from_stream(count, destination, command_stream);
		case read_tile_run_first_byte_ADDRESS:
			ground_distance_0_7 = tile_code_byte;
			fetch_x_offset_0_7 = repeat_count;
			return read_tile_run_first_byte(count, destination, command_stream);
		case write_counting_tile_run_ADDRESS:
			probe_tile_kind_0_15 = (probe_tile_kind_0_15 & ~0xFFu) | colour_byte;
			return write_counting_tile_run(count, destination, command_stream);
		}
		break;
	}
	probe_tile_kind_0_15 = colour_byte;
	ground_distance_0_7 = tile_code_byte;
	fetch_x_offset_0_7 = repeat_count;
	skip_display_command();
	return command_stream;
}

/* Does nothing: the sub-command that ends a display command, a single return. */
void skip_display_command(void)
{
}

/* Tile-stream command: writes a run of tile entries into tile RAM, each pairing the kept first byte with
   a second byte read from the stream, wrapping to the next row of the rectangle at its edge, then
   dispatches the stream's next command through the command table. */
uint32_t write_tile_run_from_stream(uint16_t count, uint32_t destination, uint32_t script)
{
	uint8_t tiles_remaining = 0;
	uint32_t subcommand_address = 0;
	uint8_t tiles_before_decrement = 0;
	uint16_t columns_left_in_row = 0, rows_left_in_rectangle = 0, columns_left_at_command = 0, rows_left_at_command = 0;
	uint32_t second_byte_address = 0;

	for (;;)
	{
		tiles_remaining = mem_read8(script);
		count = (count & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
		script++;
		if ((int16_t)count < 0)
		{
			count = second_probe_x_0_15;
			probe_tile_number_8_15 = count;
		}
		for (;;)
		{
			destination = LINKED(destination, tile_ram_cursor & 0xFFFFu);
			mem_write8(destination, probe_tile_kind_0_15);
			destination++;
			second_byte_address = destination;
			destination++;
			tile_ram_cursor = destination;
			mem_write8(second_byte_address, mem_read8(script));
			tiles_before_decrement = tiles_remaining;
			tiles_remaining = (uint8_t)(tiles_before_decrement - 1u);
			script++;
			if (tiles_before_decrement == 1u)
				break;
			count = (count & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
			columns_left_in_row = count - 1u;
			count = columns_left_in_row;
			probe_tile_number_8_15 = count;
			if (columns_left_in_row != 0xFFFFu)
				continue;
			destination += (int16_t)((probe_x_0_7 & 0xFFu) | (probe_x_8_15 & 0xFF00u));
			tile_ram_cursor = destination;
			rows_left_in_rectangle = probe_y_0_15 - 1u;
			probe_y_0_15 = rows_left_in_rectangle;
			if (rows_left_in_rectangle == 0xFFFFu)
			{
				fetch_x_offset_0_7 = tiles_remaining;
				return script;
			}
			count = second_probe_x_0_15;
			probe_tile_number_8_15 = count;
		}
		count = (count & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
		columns_left_at_command = count;
		count = (uint16_t)(columns_left_at_command - 1u);
		probe_tile_number_8_15 = count;
		if (columns_left_at_command == 0u)
		{
			destination += (int16_t)((probe_x_0_7 & 0xFFu) | (probe_x_8_15 & 0xFF00u));
			tile_ram_cursor = destination;
			rows_left_at_command = probe_y_0_15 - 1u;
			probe_y_0_15 = rows_left_at_command;
			if (rows_left_at_command == 0xFFFFu)
			{
				fetch_x_offset_0_7 = tiles_remaining;
				return script;
			}
		}
		subcommand_address = TABLE32(code_table_00c532, (uint32_t)(int16_t)((uint32_t)(int8_t)mem_read8(script) << 2));
		nearby_player = subcommand_address;
		script++;
		switch (subcommand_address)
		{
		case fill_display_rows_ADDRESS:
			return fill_display_rows(count, destination, script);
		case skip_display_command_ADDRESS:
			fetch_x_offset_0_7 = tiles_remaining;
			skip_display_command();
			return script;
		case write_tile_run_from_stream_ADDRESS:
			continue;
		case write_tile_pair_run_from_stream_ADDRESS:
			return write_tile_pair_run_from_stream(count, destination, script);
		case read_tile_run_first_byte_ADDRESS:
			fetch_x_offset_0_7 = tiles_remaining;
			return read_tile_run_first_byte(count, destination, script);
		case write_counting_tile_run_ADDRESS:
			return write_counting_tile_run(count, destination, script);
		}
	}
	unreachable();
}

/* Tile-stream command: writes a run of tile entries into tile RAM, taking both bytes of each entry from
   the stream, wrapping to the next row of the rectangle at its edge, then dispatches the stream's next
   command through the command table. */
uint32_t write_tile_pair_run_from_stream(uint16_t count, uint32_t destination, uint32_t source)
{
	uint8_t repeat_count = 0;
	uint32_t subcommand_address = 0;
	uint8_t repeat_before_decrement = 0;
	uint16_t columns_left_in_row = 0, rows_left_in_rectangle = 0, columns_left_at_command = 0, rows_left_at_command = 0;
	uint32_t second_byte_address = 0;

	for (;;)
	{
		repeat_count = mem_read8(source);
		count = (count & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
		source++;
		if ((int16_t)count < 0)
		{
			count = second_probe_x_0_15;
			probe_tile_number_8_15 = count;
		}
		for (;;)
		{
			destination = LINKED(destination, tile_ram_cursor & 0xFFFFu);
			mem_write8(destination, mem_read8(source));
			source++;
			destination++;
			second_byte_address = destination;
			destination++;
			tile_ram_cursor = destination;
			mem_write8(second_byte_address, mem_read8(source));
			repeat_before_decrement = repeat_count;
			repeat_count = (uint8_t)(repeat_before_decrement - 1u);
			source++;
			if (repeat_before_decrement == 1u)
				break;
			count = (count & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
			columns_left_in_row = count - 1u;
			count = columns_left_in_row;
			probe_tile_number_8_15 = count;
			if (columns_left_in_row != 0xFFFFu)
				continue;
			destination += (int16_t)((probe_x_0_7 & 0xFFu) | (probe_x_8_15 & 0xFF00u));
			tile_ram_cursor = destination;
			rows_left_in_rectangle = probe_y_0_15 - 1u;
			probe_y_0_15 = rows_left_in_rectangle;
			if (rows_left_in_rectangle == 0xFFFFu)
			{
				fetch_x_offset_0_7 = repeat_count;
				return source;
			}
			count = second_probe_x_0_15;
			probe_tile_number_8_15 = count;
		}
		count = (count & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
		columns_left_at_command = count;
		count = (uint16_t)(columns_left_at_command - 1u);
		probe_tile_number_8_15 = count;
		if (columns_left_at_command == 0u)
		{
			destination += (int16_t)((probe_x_0_7 & 0xFFu) | (probe_x_8_15 & 0xFF00u));
			tile_ram_cursor = destination;
			rows_left_at_command = probe_y_0_15 - 1u;
			probe_y_0_15 = rows_left_at_command;
			if (rows_left_at_command == 0xFFFFu)
			{
				fetch_x_offset_0_7 = repeat_count;
				return source;
			}
		}
		subcommand_address = TABLE32(code_table_00c532, (uint32_t)(int16_t)((uint32_t)(int8_t)mem_read8(source) << 2));
		nearby_player = subcommand_address;
		source++;
		switch (subcommand_address)
		{
		case fill_display_rows_ADDRESS:
			return fill_display_rows(count, destination, source);
		case skip_display_command_ADDRESS:
			fetch_x_offset_0_7 = repeat_count;
			skip_display_command();
			return source;
		case write_tile_run_from_stream_ADDRESS:
			return write_tile_run_from_stream(count, destination, source);
		case write_tile_pair_run_from_stream_ADDRESS:
			continue;
		case read_tile_run_first_byte_ADDRESS:
			fetch_x_offset_0_7 = repeat_count;
			return read_tile_run_first_byte(count, destination, source);
		case write_counting_tile_run_ADDRESS:
			return write_counting_tile_run(count, destination, source);
		}
	}
	unreachable();
}

/* Tile-stream command: takes a new first byte for the following tile entries from the stream, then
   dispatches the stream's next command through the command table. */
uint32_t read_tile_run_first_byte(uint8_t count, uint32_t destination, uint32_t source)
{
	uint32_t subcommand_address = 0;

	for (;;)
	{
		probe_tile_kind_0_15 = (probe_tile_kind_0_15 & ~0xFFu) | mem_read8(source);
		source++;
		subcommand_address = TABLE32(code_table_00c532, (uint32_t)(int16_t)((uint32_t)(int8_t)mem_read8(source) << 2));
		source++;
		switch (subcommand_address)
		{
		case fill_display_rows_ADDRESS:
			nearby_player = subcommand_address;
			return fill_display_rows(count, destination, source);
		case skip_display_command_ADDRESS:
			nearby_player = subcommand_address;
			skip_display_command();
			return source;
		case write_tile_run_from_stream_ADDRESS:
			nearby_player = subcommand_address;
			return write_tile_run_from_stream(count, destination, source);
		case write_tile_pair_run_from_stream_ADDRESS:
			nearby_player = subcommand_address;
			return write_tile_pair_run_from_stream(count, destination, source);
		case read_tile_run_first_byte_ADDRESS:
			continue;
		case write_counting_tile_run_ADDRESS:
			break;
		}
		break;
	}
	nearby_player = subcommand_address;
	return write_counting_tile_run(count, destination, source);
}

/* Tile-stream command: writes a run of tile entries into tile RAM with the kept first byte and second
   bytes counting up from a start value read from the stream, wrapping to the next row of the rectangle
   at its edge, then dispatches the next command. */
uint32_t write_counting_tile_run(uint16_t count, uint32_t destination, uint32_t command_stream)
{
	uint8_t next_tile_number = 0, run_tiles_left = 0;
	uint32_t subcommand_address = 0;
	uint8_t run_before_decrement = 0;
	uint16_t columns_left_in_row = 0, rows_left_in_rectangle = 0, columns_left_at_command = 0, rows_left_at_command = 0;
	uint32_t second_byte_address = 0;

	for (;;)
	{
		next_tile_number = mem_read8(command_stream);
		command_stream++;
		run_tiles_left = mem_read8(command_stream);
		count = (count & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
		command_stream++;
		if ((int16_t)count < 0)
		{
			count = second_probe_x_0_15;
			probe_tile_number_8_15 = count;
		}
		for (;;)
		{
			destination = LINKED(destination, tile_ram_cursor & 0xFFFFu);
			mem_write8(destination, probe_tile_kind_0_15);
			destination++;
			second_byte_address = destination;
			destination++;
			tile_ram_cursor = destination;
			mem_write8(second_byte_address, next_tile_number);
			next_tile_number++;
			run_before_decrement = run_tiles_left;
			run_tiles_left = (uint8_t)(run_before_decrement - 1u);
			if (run_before_decrement == 1u)
				break;
			count = (count & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
			columns_left_in_row = count - 1u;
			count = columns_left_in_row;
			probe_tile_number_8_15 = count;
			if (columns_left_in_row != 0xFFFFu)
				continue;
			destination += (int16_t)((probe_x_0_7 & 0xFFu) | (probe_x_8_15 & 0xFF00u));
			tile_ram_cursor = destination;
			rows_left_in_rectangle = probe_y_0_15 - 1u;
			probe_y_0_15 = rows_left_in_rectangle;
			if (rows_left_in_rectangle == 0xFFFFu)
			{
				ground_distance_0_7 = next_tile_number;
				fetch_x_offset_0_7 = run_tiles_left;
				return command_stream;
			}
			count = second_probe_x_0_15;
			probe_tile_number_8_15 = count;
		}
		count = (count & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
		columns_left_at_command = count;
		count = (uint16_t)(columns_left_at_command - 1u);
		probe_tile_number_8_15 = count;
		if (columns_left_at_command == 0u)
		{
			destination += (int16_t)((probe_x_0_7 & 0xFFu) | (probe_x_8_15 & 0xFF00u));
			tile_ram_cursor = destination;
			rows_left_at_command = probe_y_0_15 - 1u;
			probe_y_0_15 = rows_left_at_command;
			if (rows_left_at_command == 0xFFFFu)
			{
				ground_distance_0_7 = next_tile_number;
				fetch_x_offset_0_7 = run_tiles_left;
				return command_stream;
			}
		}
		subcommand_address = TABLE32(code_table_00c532, (uint32_t)(int16_t)((uint32_t)(int8_t)mem_read8(command_stream) << 2));
		nearby_player = subcommand_address;
		command_stream++;
		switch (subcommand_address)
		{
		case fill_display_rows_ADDRESS:
			return fill_display_rows(count, destination, command_stream);
		case skip_display_command_ADDRESS:
			ground_distance_0_7 = next_tile_number;
			fetch_x_offset_0_7 = run_tiles_left;
			skip_display_command();
			return command_stream;
		case write_tile_run_from_stream_ADDRESS:
			ground_distance_0_7 = next_tile_number;
			return write_tile_run_from_stream(count, destination, command_stream);
		case write_tile_pair_run_from_stream_ADDRESS:
			ground_distance_0_7 = next_tile_number;
			return write_tile_pair_run_from_stream(count, destination, command_stream);
		case read_tile_run_first_byte_ADDRESS:
			ground_distance_0_7 = next_tile_number;
			fetch_x_offset_0_7 = run_tiles_left;
			return read_tile_run_first_byte(count, destination, command_stream);
		case write_counting_tile_run_ADDRESS:
			continue;
		}
	}
	unreachable();
}

/* Sets or clears bit 0 of tile_flip_latch, the tile chip's screen flip bit, from the low bit of the
   argument and writes the latch to the chip. */
void set_screen_flip(uint8_t enable_flag)
{
	tile_flip_latch &= ~1u;
	tile_flip_latch |= enable_flag & 1u;
	io_write8(TILES_603D00, tile_flip_latch);
}

/* Toggles the sixth game option of the test-mode settings (option_five_switch) between off and on. */
void toggle_option_five_switch(uint32_t unused)
{
	option_five_switch ^= 1u;
}

/* Toggles the seventh game option of the test-mode settings (option_six_switch) between off and on. */
void toggle_option_six_switch(uint32_t unused)
{
	option_six_switch ^= 0xFFu;
}

/* Toggles the eighth game option of the test-mode settings (option_seven_switch) between off and on. */
void toggle_option_seven_switch(uint32_t unused)
{
	option_seven_switch ^= 0xFFu;
}

/* Toggles the ninth game option of the test-mode settings (option_eight_switch) between off and on. */
void toggle_option_eight_switch(uint32_t unused)
{
	option_eight_switch ^= 0xFFu;
}

/* Advances scene_step by three, moving the current scene on by three steps. */
void advance_scene_step_by_three(void)
{
	scene_step += 3u;
}

/* Advances scene_step by one, moving the current scene on to its next step. */
void advance_scene_step(void)
{
	scene_step++;
}

/* Restores the test-mode game options, the extend scores and the trailing settings longs from the
   defaults table in the program, then applies the fifth option to the tile chip as the screen flip bit. */
void load_default_settings(uint32_t parameter_table, uint32_t unused_value)
{
	uint8_t enable_flag = 0;

	AT32(option_zero_value, -3) = mem_read32(parameter_table + 0x10u);
	AT32(option_five_switch, -3) = mem_read32(parameter_table + 0x14u);
	AT32(first_extend_score, -2) = mem_read32(parameter_table + 0x18u);
	AT32(next_extend_score, -2) = mem_read32(parameter_table + 0x1Cu);
	AT32(option_eight_switch, -3) = mem_read32(parameter_table + 0x20u);
	settings_tail_one = mem_read32(parameter_table + 0x24u);
	settings_tail_two = mem_read32(parameter_table + 0x28u);
	settings_tail_three = mem_read32(parameter_table + 0x2Cu);
	enable_flag = option_four_switch;
	set_screen_flip(enable_flag);
}

/* Advances layer A by one frame: saves its previous position, then unless the camera is stopped moves it
   by its step, advances its parallax bands, ramps its scroll speed toward the target rate, streams its
   tile strips into tile RAM and updates its scroll values; with the camera stopped it only updates the
   screen shake and vertical scroll. */
void render_normal_scroll_layer(uint32_t *p_scroll_offset, uint32_t *p_camera_position, uint32_t *p_tile_index, uint32_t *p_x_position, uint32_t *p_row_count, uint32_t *p_scroll_word, uint32_t *p_sprite_flags, uint32_t *p_tile_value, uint32_t *p_scroll_state)
{
	uint16_t first_band_divisor = 0, parallax_divisor = 0;
	uint32_t clamped_speed_x = 0, divided_speed_x = 0, parallax_step = 0, scaled_rate_step = 0, target_speed_x = 0;
	uint32_t rate_step = 0, speed_x_snapshot = 0;

	layer_a_prev_x = layer_a_x;
	layer_a_prev_y = layer_a_base_y;
	if (camera_stopped != 0u)
		tick_scroll_state_machine(p_scroll_offset, p_camera_position, p_scroll_state);
	else
	{
		*p_sprite_flags = (uint32_t)layer_a_step_y << 8;
		fetch_x_offset_16_31 = *p_sprite_flags;
		layer_a_x += (uint32_t)layer_a_step_x << 8;
		layer_a_base_y += *p_sprite_flags;
		if ((layer_a_scroll_flags & 4u) != 0u)
		{
			parallax_step = layer_a_speed_x;
			first_band_divisor = a_parallax_divisor_one;
			parallax_step = first_band_divisor == 0u ? parallax_step : m68k_divu(parallax_step, first_band_divisor);
			if (first_band_divisor == 0u)
				halt_forever();
			a_parallax_one += parallax_step;
			divided_speed_x = layer_a_speed_x;
			parallax_divisor = a_parallax_divisor_two;
			divided_speed_x = parallax_divisor == 0u ? divided_speed_x : m68k_divu(divided_speed_x, parallax_divisor);
			if (parallax_divisor == 0u)
				halt_forever();
			a_parallax_two += divided_speed_x;
		}
		if ((layer_a_scroll_flags & 1u) != 0u)
		{
			rate_step = layer_a_rate_step;
			scaled_rate_step = rate_step;
			if ((int32_t)rate_step < 0)
			{
				scaled_rate_step = scaled_rate_step << 8;
				layer_a_speed_x += scaled_rate_step;
				layer_a_rate_x += scaled_rate_step;
				speed_x_snapshot = layer_a_speed_x;
				clamped_speed_x = speed_x_snapshot;
				if ((int32_t)speed_x_snapshot < 0 || (uint16_t)(clamped_speed_x >> 8) <= layer_a_rate_target)
				{
					target_speed_x = (uint32_t)(int16_t)layer_a_rate_target << 8;
					layer_a_speed_x = target_speed_x;
					layer_a_rate_x = target_speed_x;
					layer_a_rate_step = 0;
					layer_a_scroll_flags &= ~1u;
				}
			}
			else
			{
				scaled_rate_step = scaled_rate_step << 8;
				layer_a_speed_x += scaled_rate_step;
				layer_a_rate_x += scaled_rate_step;
				if (layer_a_rate_target <= (uint16_t)((uint32_t)layer_a_speed_x >> 8))
				{
					target_speed_x = (uint32_t)(int16_t)layer_a_rate_target << 8;
					layer_a_speed_x = target_speed_x;
					layer_a_rate_x = target_speed_x;
					layer_a_rate_step = 0;
					layer_a_scroll_flags &= ~1u;
				}
			}
		}
		layer_a_y = layer_a_base_y;
		render_normal_layer(p_tile_index, p_x_position, p_row_count, p_scroll_word, p_sprite_flags, p_tile_value, p_scroll_state);
		tick_scroll_camera_position(p_scroll_offset, p_camera_position, p_scroll_state);
	}
}

/* Sets layer A's horizontal scroll value and both of its parallax band scroll values from their
   positions, each reduced by a fixed screen offset, then updates its vertical scroll with the screen
   shake. */
void tick_scroll_camera_position(uint32_t *p_scroll_offset, uint32_t *p_camera_position, uint32_t *p_scroll_state)
{
	AT32(layer_a_scroll_x_high, -3) = layer_a_x - 0x15A0000u;
	a_band_one_scroll = a_parallax_one - 0x15A0000u;
	a_band_two_scroll = a_parallax_two - 0x15A0000u;
	tick_scroll_state_machine(p_scroll_offset, p_camera_position, p_scroll_state);
}

/* Applies the screen shake to layer A: starts from its base y, runs the shake state machine, adds the
   shake offset to get layer A's y and stores the negated, offset result as its vertical scroll value. */
void tick_scroll_state_machine(uint32_t *p_scroll_offset, uint32_t *p_camera_position, uint32_t *p_scroll_state)
{
	layer_a_y = layer_a_base_y;
	*p_scroll_state = run_scroll_state_machine(*p_scroll_state);
	*p_camera_position = layer_a_y;
	shake_offset_a += (uint16_t)shake_step_a;
	*p_scroll_offset = AT32(shake_offset_a, -2);
	*p_camera_position += *p_scroll_offset;
	layer_a_y = *p_camera_position;
	*p_camera_position = 0u - (*p_camera_position + 0x80000u);
	layer_a_scroll_y = *p_camera_position;
	probe_x_0_7 = *p_scroll_offset;
	probe_x_8_15 = *p_scroll_offset;
}

/* Steps the screen shake: counts down shake_timer (a timer with bit 7 set never runs out) and resets the
   shake when it runs out; otherwise runs the handler for the current shake_phase, which clears the
   shake, starts it or swings it down or up. */
uint32_t run_scroll_state_machine(uint32_t state)
{
	uint32_t phase_handler = 0;
	uint8_t timer_before_decrement = 0;

	if (shake_timer != 0u && (int8_t)shake_timer >= 0)
	{
		timer_before_decrement = shake_timer;
		shake_timer = timer_before_decrement - 1u;
		if (timer_before_decrement == 1u)
		{
			stop_screen_shake();
			return state;
		}
	}
	phase_handler = code_table_04e5ce[shake_phase];
	switch (phase_handler)
	{
	case clear_screen_shake_ADDRESS:
		clear_screen_shake();
		return phase_handler;
	case start_screen_shake_ADDRESS:
		start_screen_shake();
		return phase_handler;
	case swing_screen_shake_down_ADDRESS:
		swing_screen_shake_down();
		return phase_handler;
	case swing_screen_shake_up_ADDRESS:
		swing_screen_shake_up();
		return phase_handler;
	}
	unreachable();
}

/* Stops the screen shake by setting both layers' shake offsets and shake steps to zero. */
void clear_screen_shake(void)
{
	AT32(shake_offset_a, -2) = 0u;
	shake_step_a = 0u;
	shake_offset_b = 0u;
	shake_step_b = 0u;
}

/* Starts the screen shake: sets shake_step_timer to two, moves shake_phase on and sets both layers'
   shake steps to plus one. */
void start_screen_shake(void)
{
	shake_step_timer = 2u;
	shake_phase++;
	shake_step_a = (shake_step_a & 0xFFFF0000u) | 0x1u;
	shake_step_b = 1u;
}

/* Counts down shake_step_timer; when it runs out sets it to four, sets both layers' shake steps to minus
   one and moves shake_phase on. */
void swing_screen_shake_down(void)
{
	uint8_t timer_before_decrement = 0;

	timer_before_decrement = shake_step_timer;
	shake_step_timer = timer_before_decrement - 1u;
	if (timer_before_decrement != 1u)
		return;
	shake_step_timer = 4u;
	shake_step_a = (shake_step_a & 0xFFFF0000u) | 0xFFFFu;
	shake_step_b = 0xFFFFu;
	shake_phase++;
}

/* Counts down shake_step_timer; when it runs out sets it to four, sets both layers' shake steps back to
   plus one and moves shake_phase back. */
void swing_screen_shake_up(void)
{
	uint8_t timer_before_decrement = 0;

	timer_before_decrement = shake_step_timer;
	shake_step_timer = timer_before_decrement - 1u;
	if (timer_before_decrement == 1u)
	{
		shake_step_timer = 4u;
		shake_phase--;
		shake_step_a = (shake_step_a & 0xFFFF0000u) | 0x1u;
		shake_step_b = 1u;
	}
}

/* Gives layer A's horizontal and vertical scroll speed for the frame: zero while the camera is stopped,
   its raw speeds (and the raw flag set) when the section flags or layer control bit say so, otherwise
   its speeds scaled by the push speeds. */
void compute_scroll_speed(uint32_t *p_x_speed, uint32_t *p_y_speed, uint32_t *p_frame_flag)
{
	uint32_t x_speed = 0, y_speed = 0;

	*p_frame_flag = 0u;
	if (camera_stopped != 0u)
	{
		*p_x_speed = 0u;
		*p_y_speed = 0u;
	}
	else if ((section_flags & 0x80u) != 0u || (layer_control_flags & 1u) != 0u)
	{
		*p_frame_flag = (uint8_t)(*p_frame_flag + 1u);
		*p_x_speed = layer_a_speed_x;
		*p_y_speed = layer_a_speed_y;
	}
	else
	{
		x_speed = layer_a_speed_x;
		y_speed = layer_a_speed_y;
		scale_scroll_speed(x_speed, y_speed, p_x_speed, p_y_speed);
	}
}

/* Advances layer B by one frame like layer A: saves its previous position, moves it by its step (or by
   its raw speed in one stage), advances its parallax bands, ramps its scroll speed toward the target
   rate, streams its tile strips and updates its scroll values; with the camera stopped and no push
   scrolling it only updates its shake and vertical scroll. */
void CONSOLE_ORIGINAL(render_flipped_scroll_layer)(uint32_t *p_scroll_accumulator, uint32_t *p_scroll_x_position, uint32_t *p_tile_index, uint32_t *p_x_position, uint32_t *p_row_count, uint32_t *p_scroll_word, uint32_t *p_scroll_y_position, uint32_t *p_sprite_flags, uint32_t *p_tile_value)
{
	uint16_t parallax_divisor = 0, parallax_divisor_copy = 0;
	uint32_t ignored = 0, rate_delta = 0;
	uint32_t rate_step = 0;

	layer_b_prev_x = layer_b_x;
	layer_b_prev_y = layer_b_base_y;
	if (stage_number == 4u)
	{
		read_layer_b_raw_scroll_speed(p_scroll_x_position, p_scroll_y_position, &ignored);
		fetch_x_offset_16_31 = *p_scroll_y_position;
	}
	else
	{
		if (push_scroll_mode == 0u && camera_stopped != 0u)
		{
			update_scroll_accumulator(p_scroll_accumulator, p_scroll_x_position);
			return;
		}
		*p_scroll_x_position = (uint32_t)layer_b_step_x << 8;
		*p_scroll_y_position = (uint32_t)layer_b_step_y << 8;
		fetch_x_offset_16_31 = *p_scroll_y_position;
	}
	layer_b_x += *p_scroll_x_position;
	*p_scroll_y_position = (*p_scroll_y_position & 0xFFFFu) | (fetch_x_offset_16_31 & ~0xFFFFu);
	layer_b_base_y += *p_scroll_y_position;
	if ((layer_b_scroll_flags & 4u) != 0u)
	{
		*p_scroll_x_position = layer_b_speed_x;
		parallax_divisor_copy = b_parallax_divisor_one;
		*p_scroll_x_position = parallax_divisor_copy == 0u ? *p_scroll_x_position : m68k_divu(*p_scroll_x_position, parallax_divisor_copy);
		if (parallax_divisor_copy == 0u)
			halt_forever();
		b_parallax_one += *p_scroll_x_position;
		*p_scroll_x_position = layer_b_speed_x;
		parallax_divisor = b_parallax_divisor_two;
		*p_scroll_x_position = parallax_divisor == 0u ? *p_scroll_x_position : m68k_divu(*p_scroll_x_position, parallax_divisor);
		if (parallax_divisor == 0u)
			halt_forever();
		b_parallax_two += *p_scroll_x_position;
	}
	if ((layer_b_scroll_flags & 1u) == 0u)
	{
		layer_b_y = layer_b_base_y;
		render_flipped_layer(p_tile_index, p_x_position, p_row_count, p_scroll_word, p_scroll_y_position, p_sprite_flags, p_tile_value);
		update_scroll_accumulator_pair(p_scroll_accumulator, p_scroll_x_position);
		return;
	}
	rate_step = layer_b_rate_step;
	rate_delta = rate_step;
	if ((int32_t)rate_step < 0)
	{
		rate_delta = rate_delta << 8;
		layer_b_speed_x += rate_delta;
		layer_b_rate_x += rate_delta;
		if ((int16_t)layer_b_rate_target < (int16_t)((uint32_t)layer_b_speed_x >> 8))
		{
			layer_b_y = layer_b_base_y;
			render_flipped_layer(p_tile_index, p_x_position, p_row_count, p_scroll_word, p_scroll_y_position, p_sprite_flags, p_tile_value);
			update_scroll_accumulator_pair(p_scroll_accumulator, p_scroll_x_position);
			return;
		}
		*p_scroll_accumulator = (uint32_t)(int16_t)layer_b_rate_target << 8;
		layer_b_speed_x = *p_scroll_accumulator;
		layer_b_rate_x = *p_scroll_accumulator;
		layer_b_scroll_flags &= ~1u;
		layer_b_y = layer_b_base_y;
		render_flipped_layer(p_tile_index, p_x_position, p_row_count, p_scroll_word, p_scroll_y_position, p_sprite_flags, p_tile_value);
		update_scroll_accumulator_pair(p_scroll_accumulator, p_scroll_x_position);
		return;
	}
	rate_delta = rate_delta << 8;
	layer_b_speed_x += rate_delta;
	layer_b_rate_x += rate_delta;
	if ((uint16_t)((uint32_t)layer_b_speed_x >> 8) < layer_b_rate_target)
	{
		layer_b_y = layer_b_base_y;
		render_flipped_layer(p_tile_index, p_x_position, p_row_count, p_scroll_word, p_scroll_y_position, p_sprite_flags, p_tile_value);
		update_scroll_accumulator_pair(p_scroll_accumulator, p_scroll_x_position);
		return;
	}
	*p_scroll_accumulator = (uint32_t)(int16_t)layer_b_rate_target << 8;
	layer_b_speed_x = *p_scroll_accumulator;
	layer_b_rate_x = *p_scroll_accumulator;
	layer_b_scroll_flags &= ~1u;
	layer_b_y = layer_b_base_y;
	render_flipped_layer(p_tile_index, p_x_position, p_row_count, p_scroll_word, p_scroll_y_position, p_sprite_flags, p_tile_value);
	update_scroll_accumulator_pair(p_scroll_accumulator, p_scroll_x_position);
}

/* Sets layer B's horizontal scroll value and both of its parallax band scroll values from their
   positions, each reduced by a fixed screen offset, then updates its vertical scroll with the screen
   shake. */
void update_scroll_accumulator_pair(uint32_t *p_x_accumulator, uint32_t *p_y_accumulator)
{
	layer_b_scroll_x = layer_b_x - 0x15A0000u;
	b_band_one_scroll = b_parallax_one - 0x15A0000u;
	b_band_two_scroll = b_parallax_two - 0x15A0000u;
	update_scroll_accumulator(p_x_accumulator, p_y_accumulator);
}

/* Applies the screen shake to layer B: starts from its base y, adds its shake offset to get layer B's y
   and stores the negated, offset result as its vertical scroll value. */
void update_scroll_accumulator(uint32_t *p_scroll_accumulator, uint32_t *p_scroll_position)
{
	layer_b_y = layer_b_base_y;
	*p_scroll_position = layer_b_y;
	shake_offset_b += shake_step_b;
	*p_scroll_accumulator = (((uint32_t)shake_offset_b << 16u) | (shake_step_a >> 16u));
	*p_scroll_position += *p_scroll_accumulator;
	layer_b_y = *p_scroll_position;
	*p_scroll_position = 0u - (*p_scroll_position + 0x80000u);
	layer_b_scroll_y = *p_scroll_position;
	probe_x_0_7 = *p_scroll_accumulator;
	probe_x_8_15 = *p_scroll_accumulator;
	probe_y_0_15 = *p_scroll_position & 0xFF00u;
}

/* Gives layer B's horizontal and vertical scroll speed for the frame: when push scrolling is on it first
   copies layer A's speeds to layer B if layer B follows A; then zero while the camera is stopped, raw
   speeds when the section flags or layer control bit say so, otherwise scaled speeds (layer A's in one
   stage, layer B's otherwise). */
void compute_scroll_speed_multi(uint32_t *p_x_speed, uint32_t *p_y_speed, uint32_t *p_subpixel_flag)
{
	uint32_t x_speed = 0, y_speed = 0;

	*p_subpixel_flag = 0u;
	if (push_scroll_mode != 0u)
	{
		if ((layer_b_scroll_flags & 2u) != 0u)
		{
			layer_b_speed_x = layer_a_speed_x;
			layer_b_rate_x = layer_a_rate_x;
			layer_b_speed_y = layer_a_speed_y;
			layer_b_rate_y = layer_a_rate_y;
		}
		if ((section_flags & 0x80u) != 0u || (layer_control_flags & 0x10u) != 0u)
			read_layer_b_raw_scroll_speed(p_x_speed, p_y_speed, p_subpixel_flag);
		else if (stage_number == 5u)
		{
			x_speed = layer_a_speed_x;
			y_speed = layer_a_speed_y;
			scale_scroll_speed(x_speed, y_speed, p_x_speed, p_y_speed);
		}
		else
		{
			x_speed = layer_b_speed_x;
			y_speed = layer_b_speed_y;
			scale_scroll_speed(x_speed, y_speed, p_x_speed, p_y_speed);
		}
	}
	else if (camera_stopped != 0u)
	{
		*p_x_speed = 0u;
		*p_y_speed = 0u;
	}
	else if ((section_flags & 0x80u) != 0u || (layer_control_flags & 0x10u) != 0u)
		read_layer_b_raw_scroll_speed(p_x_speed, p_y_speed, p_subpixel_flag);
	else if (stage_number == 5u)
	{
		x_speed = layer_a_speed_x;
		y_speed = layer_a_speed_y;
		scale_scroll_speed(x_speed, y_speed, p_x_speed, p_y_speed);
	}
	else
	{
		x_speed = layer_b_speed_x;
		y_speed = layer_b_speed_y;
		scale_scroll_speed(x_speed, y_speed, p_x_speed, p_y_speed);
	}
}

/* Returns layer B's horizontal and vertical scroll speeds unscaled and increments the caller's flag byte
   to mark them as raw. */
void read_layer_b_raw_scroll_speed(uint32_t *p_scroll_x, uint32_t *p_scroll_y, uint32_t *p_subpixel_offset)
{
	uint8_t subpixel_offset = (uint8_t)*p_subpixel_offset;

	subpixel_offset++;
	*p_scroll_x = layer_b_speed_x;
	*p_scroll_y = layer_b_speed_y;
	*p_subpixel_offset = (*p_subpixel_offset & 0xFFFFFF00u) | subpixel_offset;
}

/* Scales a layer's horizontal and vertical speeds, in whole pixels, by push_speed_x and push_speed_y to
   give the camera speeds. */
void scale_scroll_speed(uint32_t x_speed, uint32_t y_speed, uint32_t *p_scaled_x_speed, uint32_t *p_scaled_y_speed)
{
	*p_scaled_x_speed = (uint32_t)push_speed_x * (int16_t)(x_speed >> 8);
	*p_scaled_y_speed = (uint32_t)push_speed_y * (int16_t)(y_speed >> 8);
}

/* Draws a stage's first screen: runs both layers' strip handlers, scrolls layers A and B through
   prescroll_frames steps, then scrolls each up to its start position and resets its speeds from the
   camera path's rates, and if layer A's map is more than one block high redraws the layers' strips until
   scroll_pass_state reaches two; ends by clearing screen_building. */
void prescroll_stage_layers(uint32_t *p_scroll_accumulator, uint32_t *p_result_flags, uint32_t *p_scroll_base, uint32_t *p_x_speed, uint32_t *p_y_speed, uint32_t *p_speed_flags, uint32_t *p_extra_flags, uint32_t *p_handler_type, uint32_t *p_scroll_state)
{
	uint8_t snap_flag = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, speed_factor = 0;
	uint8_t prescroll_remaining = 0, vertical_catchup_remaining = 0;

	scroll_pass_spare_one = 0u;
	scroll_pass_spare_two = 0u;
	scroll_pass_spare_three = 0u;
	scroll_pass_state = 0u;
	run_layer_a_handler();
	run_layer_b_handler(p_scroll_base, p_speed_flags, p_extra_flags, p_handler_type, p_scroll_state);
	do
	{
		speed_factor = 0x40000u;
		snap_flag = 1u;
		get_horizontal_camera_speed(speed_factor, snap_flag, &ignored, &ignored_2);
		speed_factor = 0x40000u;
		snap_flag = 1u;
		get_vertical_camera_speed(speed_factor, snap_flag, p_x_speed, p_y_speed);
		render_normal_scroll_layer(&ignored_3, &ignored_4, p_scroll_base, p_x_speed, p_y_speed, p_speed_flags, p_extra_flags, p_handler_type, p_scroll_state);
		render_flipped_scroll_layer(p_scroll_accumulator, p_result_flags, p_scroll_base, p_x_speed, p_y_speed, p_speed_flags, p_extra_flags, p_handler_type, p_scroll_state);
		prescroll_remaining = prescroll_frames;
		prescroll_frames = prescroll_remaining - 1u;
	} while (prescroll_remaining != 1u);
	if (stage_number == 4u)
	{
		prescroll_frames = 0x28u;
		do
		{
			speed_factor = 0x40000u;
			snap_flag = 1u;
			get_vertical_camera_speed(speed_factor, snap_flag, p_x_speed, p_y_speed);
			render_flipped_scroll_layer(p_scroll_accumulator, p_result_flags, p_scroll_base, p_x_speed, p_y_speed, p_speed_flags, p_extra_flags, p_handler_type, p_scroll_state);
			vertical_catchup_remaining = prescroll_frames;
			prescroll_frames = vertical_catchup_remaining - 1u;
		} while (vertical_catchup_remaining != 1u);
	}
	for (;;)
	{
		*p_result_flags = (*p_result_flags & ~0xFFFFu) | (uint16_t)(layer_a_x >> 16u);
		if ((uint16_t)(layer_a_start_x >> 16u) <= (uint16_t)*p_result_flags)
			break;
		speed_factor = 0x40000u;
		snap_flag = 1u;
		get_horizontal_camera_speed(speed_factor, snap_flag, p_x_speed, p_y_speed);
		render_normal_scroll_layer(p_scroll_accumulator, p_result_flags, p_scroll_base, p_x_speed, p_y_speed, p_speed_flags, p_extra_flags, p_handler_type, p_scroll_state);
	}
	layer_a_x = layer_a_start_x;
	layer_a_prev_x = layer_a_x;
	layer_a_prev_y = layer_a_base_y;
	layer_a_speed_x = layer_a_rate_x;
	layer_a_speed_y = layer_a_rate_y;
	a_parallax_one = layer_a_x;
	a_parallax_two = layer_a_x;
	for (;;)
	{
		*p_result_flags = (*p_result_flags & ~0xFFFFu) | (uint16_t)(layer_b_x >> 16u);
		probe_y_0_15 = *p_result_flags;
		if ((uint16_t)(layer_b_start_x >> 16u) <= (uint16_t)*p_result_flags)
			break;
		speed_factor = 0x40000u;
		snap_flag = 1u;
		get_vertical_camera_speed(speed_factor, snap_flag, p_x_speed, p_y_speed);
		render_flipped_scroll_layer(p_scroll_accumulator, p_result_flags, p_scroll_base, p_x_speed, p_y_speed, p_speed_flags, p_extra_flags, p_handler_type, p_scroll_state);
	}
	layer_b_x = layer_b_start_x;
	layer_b_prev_x = layer_b_x;
	layer_b_prev_y = layer_b_base_y;
	layer_b_speed_x = layer_b_rate_x;
	layer_b_speed_y = layer_b_rate_y;
	b_parallax_one = layer_b_x;
	b_parallax_two = layer_b_x;
	layer_control_flags = saved_layer_control;
	*p_result_flags = (*p_result_flags & ~0xFFu) | layer_a_map_rows;
	if ((int8_t)*p_result_flags > 1)
	{
		render_background_layer(p_x_speed, p_y_speed, p_speed_flags, p_extra_flags);
		render_layer_b_flipped(p_scroll_accumulator, p_scroll_base, p_x_speed, p_y_speed, p_speed_flags, p_extra_flags, p_handler_type, p_scroll_state);
		do
		{
			dispatch_layer_render_normal(p_scroll_accumulator, p_scroll_base, p_x_speed, p_y_speed, p_speed_flags, p_extra_flags, p_handler_type, p_scroll_state);
			dispatch_layer_render_flipped(p_scroll_accumulator, p_scroll_base, p_x_speed, p_y_speed, p_speed_flags, p_extra_flags, p_handler_type, p_scroll_state);
			*p_result_flags = (*p_result_flags & ~0xFFu) | scroll_pass_state;
		} while ((uint8_t)*p_result_flags != 2u);
	}
	screen_building = 0u;
	probe_y_0_15 = (probe_y_0_15 & ~0xFFu) | (*p_result_flags & 0xFFu);
}

/* Works out layer A's next row strip from its position and the layer control bits and stores its map
   source, tile and offset in a_row_source, a_row_tile and a_row_offset, setting the strip's flag byte. */
void update_scroll_layer_one(uint32_t scroll_accumulator, uint32_t *p_scroll_base, uint32_t *p_speed_flags, uint32_t *p_extra_flags)
{
	uint8_t flags = 0;
	uint16_t scroll_base = 0, tile_offset = 0;
	uint32_t priority_register = 0, row_start_tile = 0, speed_flags_low = 0, tile_index = 0, tile_ram = 0;

	*p_scroll_base = AT16(layer_a_map_rows, -1);
	scroll_base = (uint16_t)(layer_a_x >> 16u);
	tile_offset = (uint16_t)(layer_a_base_y >> 16u);
	speed_flags_low = layer_control_flags;
	flags = scroll_direction_flags;
	tile_ram = a_row_flags_ADDRESS;
	priority_register = a_row_attribute_ADDRESS;
	compute_scroll_offset(*p_scroll_base, scroll_base, tile_offset, flags, tile_ram, priority_register, &tile_index, &speed_flags_low, &row_start_tile, &scroll_accumulator);
	fetch_x_offset_0_7 = row_start_tile;
	a_row_source = scroll_accumulator;
	a_row_tile = fetch_x_offset_0_7;
	a_row_offset = tile_index;
	*p_speed_flags = (*p_speed_flags & 0xFFFF0000u) | (speed_flags_low & 0xFFFFu);
	*p_extra_flags = (*p_extra_flags & 0xFFFF0000u) | (row_start_tile & 0xFFFFu);
}

/* Works out layer B's next row strip from its position and the layer control bits and stores its map
   source, tile and offset in b_row_source, b_row_tile and b_row_offset, setting the strip's flag byte. */
void update_scroll_layer_two(uint32_t scroll_accumulator, uint32_t *p_scroll_base, uint32_t *p_speed_flags, uint32_t *p_extra_flags)
{
	uint8_t flags = 0;
	uint16_t scroll_base = 0, tile_offset = 0;
	uint32_t priority_register = 0, row_start_tile = 0, speed_flags = 0, tile_index = 0, tile_ram = 0;

	speed_flags = layer_control_flags >> 4;
	flags = scroll_direction_flags >> 2;
	*p_scroll_base = layer_b_map_rows;
	scroll_base = (uint16_t)(layer_b_x >> 16u);
	tile_offset = (uint16_t)(layer_b_base_y >> 16u);
	tile_ram = 0x1060BBu;
	priority_register = b_row_attribute_ADDRESS;
	compute_scroll_offset(*p_scroll_base, scroll_base, tile_offset, flags, tile_ram, priority_register, &tile_index, &speed_flags, &row_start_tile, &scroll_accumulator);
	fetch_x_offset_0_7 = row_start_tile;
	b_row_source = scroll_accumulator;
	b_row_tile = fetch_x_offset_0_7;
	b_row_offset = tile_index;
	*p_speed_flags = (*p_speed_flags & 0xFFFF0000u) | (speed_flags & 0xFFFFu);
	*p_extra_flags = (*p_extra_flags & 0xFFFF0000u) | (row_start_tile & 0xFFFFu);
}

/* Works out where a layer's next row strip starts in its map from its position and the layer control and
   scroll direction bits: sets the strip's flag byte and attribute byte in work RAM and returns the tile
   within the block, the offset and the map source address. */
void compute_scroll_offset(uint32_t x_position, uint16_t scroll_base, uint16_t tile_offset, uint8_t flags, uint32_t tile_ram, uint32_t priority_register, uint32_t *p_tile_index, uint32_t *p_speed, uint32_t *p_extra_offset, uint32_t *p_scroll_accumulator)
{
	uint16_t tile_index = (uint16_t)*p_tile_index;
	uint8_t speed = (uint8_t)*p_speed;
	uint16_t extra_offset = 0, scroll_tile_span = 0, tile_offset_excess = 0, tile_overshoot = 0;
	uint16_t scroll_base_copy = 0, tile_offset_copy = 0, scroll_base_shifted = 0;

	flags = (flags & 3u) | ((speed & 0xFu) << 2);
	extra_offset = tile_offset;
	scroll_tile_span = x_position >> 8;
	tile_index = (tile_index & ~0xFFu) | 0x1Fu;
	if (stage_number == 7u)
		tile_index = (tile_index & ~0xFFu) | 0x1Eu;
	tile_offset += 0x11u;
	scroll_base_copy = tile_offset;
	tile_offset_excess = (uint16_t)(scroll_base_copy - x_position);
	if ((int16_t)scroll_base_copy <= (int16_t)x_position)
	{
		tile_offset_copy = extra_offset;
		tile_overshoot = (uint16_t)(tile_offset_copy - 0xF8u);
		if (tile_offset_copy < 0xF8u)
			tile_index -= (uint16_t)(0u - tile_overshoot) >> 2;
		mem_write8(tile_ram, 1u);
		extra_offset = (uint16_t)(0u - ((((uint16_t)(extra_offset + 0x10u) >> 3) & 3u) - 3u));
		x_position = (uint16_t)(x_position - tile_offset);
		x_position = x_position >> 2;
		x_position = x_position & ~7u;
	}
	else
	{
		x_position = 0u;
		extra_offset &= ~0xFFu;
		tile_offset_excess = tile_offset_excess >> 3;
		tile_offset_excess = (tile_offset_excess & ~0xFFu) | (uint8_t)(tile_offset_excess + 1u);
		mem_write8(priority_register, tile_offset_excess);
		tile_index -= tile_offset_excess;
		mem_write8(tile_ram, 3u);
	}
	if ((flags & 1u) != 0u)
	{
		scroll_base_shifted = scroll_base;
		scroll_base = (uint16_t)(scroll_base_shifted - 0x180u);
		if (scroll_base_shifted < 0x180u)
			mem_write8(tile_ram, mem_read8(tile_ram) & ~1u);
	}
	if ((flags & 0x10u) != 0u)
		scroll_base &= 0x1FFu;
	scroll_base = scroll_base >> 5;
	x_position = (uint16_t)(x_position + ((scroll_base & 7u) + ((uint32_t)((scroll_base >> 3) * scroll_tile_span) << 6)));
	if ((flags & 8u) != 0u)
		x_position = (uint16_t)(x_position << 1);
	*p_scroll_accumulator += x_position;
	probe_tile_kind_0_15 = tile_offset;
	ground_distance_0_7 = scroll_tile_span;
	*p_tile_index = (*p_tile_index & 0xFFFF0000u) | tile_index;
	*p_speed = (*p_speed & 0xFFFF0000u) | scroll_tile_span;
	*p_extra_offset = (*p_extra_offset & 0xFFFF0000u) | extra_offset;
}

/* Works out layer A's next column strip from its position and the layer control bits and stores its map
   source, tile and offset in a_column_source, a_column_tile and a_column_offset. */
void compute_layer_a_background_scroll(uint32_t scroll_address, uint32_t *p_tile_index, uint32_t *p_x_position, uint32_t *p_scroll_flags)
{
	uint32_t scroll_flags = *p_scroll_flags;
	uint8_t scroll_flags_2 = 0, tile_flags = 0;
	uint16_t tile_x = 0, y_position = 0;
	uint32_t tile_data = 0, y_offset = 0;

	*p_x_position = AT16(layer_a_map_rows, -1);
	y_position = (uint16_t)(layer_a_x >> 16u);
	tile_x = (uint16_t)(layer_a_base_y >> 16u);
	tile_flags = layer_control_flags;
	scroll_flags_2 = scroll_direction_flags;
	tile_data = a_column_flags_ADDRESS;
	scroll_flags = (scroll_flags & ~0xFFu) | (fetch_x_offset_0_7 & 0xFFu);
	compute_tile_scroll_offset(*p_x_position, y_position, tile_x, tile_flags, scroll_flags_2, tile_data, p_tile_index, &y_offset, &scroll_flags, &scroll_address);
	fetch_x_offset_0_7 = scroll_flags;
	a_column_source = scroll_address;
	a_column_tile = fetch_x_offset_0_7;
	a_column_offset = y_offset;
	*p_scroll_flags = (*p_scroll_flags & 0xFFFF0000u) | (scroll_flags & 0xFFFFu);
}

/* Works out layer B's next column strip from its position and the layer control bits and stores its map
   source, tile and offset in b_column_source, b_column_tile and b_column_offset. */
void compute_layer_b_background_scroll(uint32_t scroll_address, uint32_t *p_tile_index, uint32_t *p_x_position, uint32_t *p_scroll_flags)
{
	uint32_t scroll_flags = *p_scroll_flags;
	uint8_t scroll_flags_2 = 0, tile_flags = 0;
	uint16_t tile_x = 0, y_position = 0;
	uint32_t tile_data = 0, y_offset = 0;

	tile_flags = layer_control_flags >> 4;
	scroll_flags_2 = scroll_direction_flags >> 2;
	*p_x_position = layer_b_map_rows;
	y_position = (uint16_t)(layer_b_x >> 16u);
	tile_x = (uint16_t)(layer_b_base_y >> 16u);
	tile_data = 0x1060BDu;
	scroll_flags = (scroll_flags & ~0xFFu) | (fetch_x_offset_0_7 & 0xFFu);
	compute_tile_scroll_offset(*p_x_position, y_position, tile_x, tile_flags, scroll_flags_2, tile_data, p_tile_index, &y_offset, &scroll_flags, &scroll_address);
	fetch_x_offset_0_7 = scroll_flags;
	b_column_source = scroll_address;
	b_column_tile = fetch_x_offset_0_7;
	b_column_offset = y_offset;
	*p_scroll_flags = (*p_scroll_flags & 0xFFFF0000u) | (scroll_flags & 0xFFFFu);
}

/* Works out where a layer's next column strip starts in its map from its position and the layer control
   and scroll direction bits: sets the strip's flag byte and returns the tile within the block, the
   offset and the map source address. */
void compute_tile_scroll_offset(uint32_t x_position, uint16_t y_position, uint16_t tile_x, uint8_t tile_flags, uint8_t scroll_flags, uint32_t tile_data, uint32_t *p_tile_index, uint32_t *p_y_offset, uint32_t *p_scroll_flags_out, uint32_t *p_scroll_address)
{
	uint16_t y_offset = (uint16_t)*p_y_offset;
	uint16_t scroll_flags_out = (uint16_t)*p_scroll_flags_out;
	uint16_t map_height_blocks = 0, tile_base_offset = 0, tile_y_offset = 0;
	uint16_t tile_x_original = 0, tile_y_position = 0;

	scroll_flags = (scroll_flags & 3u) | ((tile_flags & 0xFu) << 2);
	map_height_blocks = x_position;
	tile_x += 0x11u;
	if ((scroll_flags & 2u) == 0u)
	{
		scroll_flags_out = tile_x;
		if ((int16_t)tile_x <= (int16_t)x_position)
		{
			mem_write8(tile_data, 1u);
			scroll_flags_out = (uint16_t)(0u - ((((uint16_t)(scroll_flags_out - 1u) >> 3) & 3u) - 3u));
			x_position = (uint16_t)(x_position - tile_x);
			x_position = x_position >> 2;
			x_position = x_position & ~7u;
		}
		else
			mem_write8(tile_data, 0u);
	}
	else
	{
		tile_x_original = tile_x;
		tile_x = (uint16_t)(tile_x_original - 0xF0u);
		if (tile_x_original < 0xF0u)
			mem_write8(tile_data, 0u);
		else
		{
			scroll_flags_out = tile_x;
			if ((int16_t)tile_x <= (int16_t)x_position)
			{
				mem_write8(tile_data, 1u);
				scroll_flags_out = (uint16_t)(0u - ((((uint16_t)(scroll_flags_out - 1u) >> 3) & 3u) - 3u));
				x_position = (uint16_t)(x_position - tile_x);
				x_position = x_position >> 2;
				x_position = x_position & ~7u;
			}
			else
				mem_write8(tile_data, 0u);
		}
	}
	map_height_blocks = map_height_blocks >> 8;
	y_offset = (y_offset & ~0xFFu) | 8u;
	tile_base_offset = 0x160u;
	if ((scroll_flags & 1u) != 0u)
		tile_base_offset = 0x180u;
	tile_y_position = y_position;
	tile_y_offset = (uint16_t)(tile_y_position - tile_base_offset);
	if (tile_y_position < tile_base_offset)
		tile_y_offset += 0x20u;
	if ((scroll_flags & 0x10u) != 0u)
		tile_y_offset &= 0x1FFu;
	tile_y_offset = tile_y_offset >> 5;
	*p_tile_index = tile_y_offset >> 3;
	scroll_flags_out |= *p_tile_index << 7;
	*p_tile_index = *p_tile_index * map_height_blocks;
	*p_tile_index = (uint16_t)(*p_tile_index << 6);
	tile_y_offset &= 7u;
	y_offset -= tile_y_offset;
	x_position = (uint16_t)(x_position + (tile_y_offset + *p_tile_index));
	if ((scroll_flags & 8u) != 0u)
		x_position = (uint16_t)(x_position << 1);
	*p_scroll_address += x_position;
	*p_y_offset = (*p_y_offset & 0xFFFF0000u) | y_offset;
	*p_scroll_flags_out = (*p_scroll_flags_out & 0xFFFF0000u) | scroll_flags_out;
}

/* Finds where layer A's next row strip goes: its start in tile RAM, stored in a_row_vram, and its
   matching tile attribute buffer address, stored in a_row_map_cursor when layer control bit 1 is set;
   returns the strip's byte offset. */
uint32_t locate_layer_a_row_strip(uint32_t y_offset)
{
	uint8_t scroll_flags = 0, tile_x = 0;
	uint16_t y_position = 0;
	uint32_t attribute_buffer_address = 0, strip_vram_address = 0;

	strip_vram_address = TILE_RAM + 0x1000u;
	y_position = (uint16_t)(layer_a_x >> 16u);
	tile_x = (uint16_t)(layer_a_base_y >> 16u);
	scroll_flags = scroll_direction_flags;
	nearby_player = a_row_flags_ADDRESS;
	locate_row_strip_address(y_position, tile_x, scroll_flags, &y_offset, &strip_vram_address, &attribute_buffer_address);
	script_arguments = strip_vram_address;
	stage_script_place = attribute_buffer_address;
	if ((layer_control_flags & 2u) != 0u)
	{
		attribute_buffer_address = (attribute_buffer_address & ~0xFFFFu) | (stage_script_place & 0xFFFFu);
		a_row_map_cursor = attribute_buffer_address;
	}
	a_row_vram = script_arguments;
	return y_offset;
}

/* Finds where layer B's next row strip goes: its start in tile RAM, stored in b_row_vram; returns the
   strip's byte offset. */
uint32_t locate_layer_b_row_strip(uint32_t y_offset)
{
	uint8_t scroll_flags = 0, tile_x = 0;
	uint16_t y_position = 0;
	uint32_t tile_index = 0, tile_ram_base = 0;

	scroll_flags = scroll_direction_flags >> 2;
	tile_ram_base = TILE_RAM + 0x2000u;
	y_position = (uint16_t)(layer_b_x >> 16u);
	tile_x = (uint16_t)(layer_b_base_y >> 16u);
	nearby_player = 0x1060BBu;
	locate_row_strip_address(y_position, tile_x, scroll_flags, &y_offset, &tile_ram_base, &tile_index);
	script_arguments = tile_ram_base;
	stage_script_place = tile_index;
	b_row_vram = script_arguments;
	return y_offset;
}

/* Works out a row strip's start from a layer's position and scroll direction bits: its byte offset into
   the layer's tile RAM, added to the tile RAM address passed in, and its matching address in the tile
   attribute buffer. */
void locate_row_strip_address(uint16_t y_position, uint16_t tile_x, uint8_t scroll_flags, uint32_t *p_y_offset, uint32_t *p_scroll_address, uint32_t *p_tile_index)
{
	uint16_t y_offset = 0;

	*p_tile_index = 0x106800u;
	y_position += 0x60u;
	tile_x = ((uint8_t)~tile_x >> 3) << 6;
	y_offset = tile_x;
	if ((scroll_flags & 1u) != 0u)
		y_position -= 0x180u;
	y_position = (y_position & 0x1E0u) >> 3;
	tile_x += y_position;
	y_offset = (uint16_t)((y_offset + y_position) << 1);
	*p_scroll_address += y_offset;
	*p_tile_index += tile_x;
	second_probe_x_0_15 = tile_x;
	probe_tile_number_8_15 = y_offset;
	*p_y_offset = (*p_y_offset & 0xFFFF0000u) | y_offset;
}

/* Finds where layer A's next column strip goes: its start in tile RAM, stored in a_column_vram, and its
   tile attribute buffer address, stored in a_column_map_cursor when layer control bit 1 is set; returns
   the strip's byte offset. */
uint32_t locate_layer_a_column_strip(uint32_t y_offset)
{
	uint8_t scroll_flags = 0, tile_x = 0;
	uint16_t y_position = 0;
	uint32_t strip_vram_address = 0, tile_index = 0;

	strip_vram_address = TILE_RAM + 0x1000u;
	y_position = (uint16_t)(layer_a_x >> 16u);
	tile_x = (uint16_t)(layer_a_base_y >> 16u);
	scroll_flags = scroll_direction_flags;
	locate_column_strip_address(y_position, tile_x, scroll_flags, &y_offset, &strip_vram_address, &tile_index);
	if ((layer_control_flags & 2u) != 0u)
		a_column_map_cursor = tile_index;
	a_column_vram = strip_vram_address;
	return y_offset;
}

/* Finds where layer B's next column strip goes: its start in tile RAM, stored in b_column_vram, and when
   layer control bit 5 is set its tile attribute buffer address, stored in a_column_map_cursor; returns
   the strip's byte offset. */
uint32_t locate_layer_b_column_strip(uint32_t y_offset)
{
	uint8_t scroll_flags = 0, tile_x = 0;
	uint16_t y_position = 0;
	uint32_t tile_index = 0, tile_ram_base = 0;

	scroll_flags = scroll_direction_flags >> 2;
	tile_ram_base = TILE_RAM + 0x2000u;
	y_position = (uint16_t)(layer_b_x >> 16u);
	tile_x = (uint16_t)(layer_b_base_y >> 16u);
	locate_column_strip_address(y_position, tile_x, scroll_flags, &y_offset, &tile_ram_base, &tile_index);
	if ((layer_control_flags & 0x20u) != 0u)
		a_column_map_cursor = tile_index;
	b_column_vram = tile_ram_base;
	return y_offset;
}

/* Works out a column strip's start from a layer's position and scroll direction bits, with horizontal
   wrap: its byte offset into the layer's tile RAM, added to the tile RAM address passed in, and its
   matching address in the tile attribute buffer. */
void locate_column_strip_address(uint16_t y_position, uint16_t tile_x, uint8_t scroll_flags, uint32_t *p_y_offset, uint32_t *p_scroll_address, uint32_t *p_tile_index)
{
	uint16_t tile_line_base = 0, tile_scroll_offset = 0, y_offset = 0;
	uint16_t adjusted_y_position = 0;

	*p_tile_index = 0x106800u;
	y_position += 0x60u;
	if ((scroll_flags & 2u) != 0u)
		tile_x -= 0xF0u;
	tile_x = ((uint8_t)~tile_x >> 3) << 6;
	y_offset = tile_x;
	tile_line_base = 0x160u;
	if ((scroll_flags & 1u) != 0u)
		tile_line_base = 0x180u;
	adjusted_y_position = y_position;
	tile_scroll_offset = (uint16_t)(adjusted_y_position - tile_line_base);
	if (adjusted_y_position < tile_line_base)
		tile_scroll_offset += 0x20u;
	tile_scroll_offset = (tile_scroll_offset & 0x1E0u) >> 3;
	tile_x += tile_scroll_offset;
	y_offset = (uint16_t)((y_offset + tile_scroll_offset) << 1);
	*p_scroll_address += y_offset;
	*p_tile_index += tile_x;
	probe_y_0_15 = 0u;
	second_probe_x_0_15 = tile_x;
	probe_tile_number_8_15 = y_offset;
	probe_tile_kind_0_15 = tile_line_base;
	*p_y_offset = (*p_y_offset & 0xFFFF0000u) | y_offset;
}

/* Draws layer A's next row strip into tile RAM: loads its map data, block table, tile RAM start
   (a_row_vram) and map source (a_row_source) and passes them to render_scroll_layer_rows. */
void draw_layer_a_row_strip(uint32_t *p_count, uint32_t *p_scroll_word, uint32_t *p_tile_value, uint32_t *p_tile_base, uint32_t *p_data_address)
{
	uint8_t flags = 0, tile_index = 0;
	uint32_t block_table_base = 0, source_start = 0, tile_base = 0, tile_ram_address = 0, tile_ram_end = 0;

	tile_base = layer_a_map_data;
	tile_ram_address = a_row_vram;
	source_start = a_row_source;
	block_table_base = layer_a_block_table;
	stage_script_place = block_table_base;
	tile_ram_end = TILE_RAM + 0x2000u;
	tile_ram_cursor = TILE_RAM + 0x2000u;
	*p_tile_base = a_row_flags_ADDRESS;
	tile_index = a_row_tile;
	flags = layer_control_flags;
	second_probe_x_0_15 = (second_probe_x_0_15 & ~0xFFu) | a_row_offset;
	fetch_x_offset_0_7 = a_row_attribute;
	block_table_base = (block_table_base & ~0xFFFFu) | (stage_script_place & 0xFFFFu);
	render_scroll_layer_rows(tile_index, flags, tile_base, tile_ram_address, source_start, block_table_base, tile_ram_end, p_count, p_scroll_word, p_tile_value, p_tile_base, p_data_address);
}

/* Draws layer B's next row strip into tile RAM: loads its map data, block table, tile RAM start
   (b_row_vram) and map source (b_row_source) and passes them to render_scroll_layer_rows. */
void draw_layer_b_row_strip(uint32_t *p_count, uint32_t *p_scroll_word, uint32_t *p_tile_value, uint32_t *p_data_address, uint32_t *p_wrapped_address)
{
	uint8_t flags = 0, tile_index = 0;
	uint32_t block_table_address = 0, source_start = 0, tile_base = 0, tile_ram_address = 0, tile_ram_end = 0;

	tile_base = layer_b_map_data;
	tile_ram_address = b_row_vram;
	source_start = b_row_source;
	block_table_address = layer_b_block_table;
	stage_script_place = block_table_address;
	tile_ram_end = TILE_RAM + 0x3000u;
	tile_ram_cursor = TILE_RAM + 0x3000u;
	*p_data_address = 0x1060BBu;
	flags = layer_control_flags >> 4;
	second_probe_x_0_15 = (second_probe_x_0_15 & ~0xFFu) | b_row_offset;
	tile_index = b_row_tile;
	fetch_x_offset_0_7 = b_row_attribute;
	block_table_address = (block_table_address & ~0xFFFFu) | (stage_script_place & 0xFFFFu);
	render_scroll_layer_rows(tile_index, flags, tile_base, tile_ram_address, source_start, block_table_address, tile_ram_end, p_count, p_scroll_word, p_tile_value, p_data_address, p_wrapped_address);
}

/* Draws a strip of tile entries into tile RAM, four tiles wide and one tile row per step: unless the
   strip's flag byte says it is empty it copies each block's tile row from the block table, moving down
   with wrap_scroll_address, and fills blank tiles where the map has none. */
void render_scroll_layer_rows(uint8_t tile_index, uint8_t flags, uint32_t tile_base, uint32_t tile_ram_address, uint32_t source_start, uint32_t source_end, uint32_t tile_ram_end, uint32_t *p_count, uint32_t *p_scroll_word, uint32_t *p_tile_value, uint32_t *p_data_address, uint32_t *p_wrapped_address)
{
	uint8_t row_count = 0;
	uint16_t entries_left = 0, tile_count = 0;

	if ((flags & 8u) == 0u)
	{
		if ((mem_read8(*p_data_address) & 1u) == 0u)
		{
			*p_tile_value = (*p_tile_value & ~0xFFu) | 0x1Eu;
			fetch_x_offset_0_7 = *p_tile_value;
			fill_scroll_rows_with_blank(tile_ram_end, p_count, &tile_ram_address, p_wrapped_address);
			return;
		}
		if ((uint8_t)fetch_x_offset_0_7 != 0u)
			fill_scroll_rows_with_blank(tile_ram_end, p_count, &tile_ram_address, p_wrapped_address);
		*p_scroll_word = compute_scroll_byte(tile_index, *p_scroll_word);
		probe_tile_kind_0_15 = *p_scroll_word;
		while (source_start <= source_end)
		{
			locate_block_tile_row(tile_index, flags, tile_base, source_start, p_tile_value, p_data_address);
			do
			{
				*p_count = 3u;
				do
				{
					mem_write8(tile_ram_address, METATILE_BYTE(*p_data_address));
					(*p_data_address)++;
					tile_ram_address++;
					mem_write8(tile_ram_address, METATILE_BYTE(*p_data_address));
					entries_left = *p_count - 1u;
					*p_count = entries_left;
					probe_tile_number_8_15 = *p_count;
					(*p_data_address)++;
					tile_ram_address++;
				} while (entries_left != 0xFFFFu);
				tile_ram_end = (tile_ram_end & ~0xFFFFu) | (tile_ram_cursor & 0xFFFFu);
				wrap_scroll_address(tile_ram_end, &tile_ram_address, p_wrapped_address);
				row_count = second_probe_x_0_15;
				second_probe_x_0_15 = (uint8_t)(row_count - 1u);
				if (row_count == 1u)
				{
					return;
				}
				tile_count = probe_tile_kind_0_15 - 1u;
				probe_tile_kind_0_15 = tile_count;
			} while (tile_count != 0xFFFFu);
			source_start += 8u;
			if ((flags & 2u) != 0u)
				source_start += 8u;
			tile_index = 0u;
			*p_scroll_word = 3u;
			probe_tile_kind_0_15 = 3u;
		}
		fetch_x_offset_0_7 = (uint8_t)second_probe_x_0_15;
		if ((uint8_t)second_probe_x_0_15 != 0u)
			fill_scroll_rows_with_blank(tile_ram_end, p_count, &tile_ram_address, p_wrapped_address);
	}
}

/* Moves a tile RAM address on to the start of the next tile row and, if that passes the end of the
   layer's tile RAM, wraps it back to the layer's start; stores how far past the end it went. */
void wrap_scroll_address(uint32_t wrap_boundary, uint32_t *p_scroll_address, uint32_t *p_wrapped_address)
{
	*p_scroll_address += 0x78u;
	if (wrap_boundary <= *p_scroll_address)
	{
		*p_wrapped_address = *p_scroll_address - wrap_boundary;
		*p_scroll_address = wrap_boundary - 0x1000u + *p_wrapped_address;
	}
}

/* Fills rows of tile RAM with blank tile entries (zero and a fixed filler byte), wrapping the address at
   each row boundary, for a set number of rows. */
void fill_scroll_rows_with_blank(uint32_t tile_address, uint32_t *p_count, uint32_t *p_tile_ram_address, uint32_t *p_wrapped_address)
{
	uint8_t rows_remaining = 0;
	uint16_t columns_remaining = 0;

	do
	{
		*p_count = 3u;
		do
		{
			mem_write8(*p_tile_ram_address, 0u);
			(*p_tile_ram_address)++;
			mem_write8(*p_tile_ram_address, 0x10u);
			columns_remaining = *p_count - 1u;
			*p_count = columns_remaining;
			(*p_tile_ram_address)++;
		} while (columns_remaining != 0xFFFFu);
		tile_address = (tile_address & ~0xFFFFu) | (tile_ram_cursor & 0xFFFFu);
		wrap_scroll_address(tile_address, p_tile_ram_address, p_wrapped_address);
		rows_remaining = fetch_x_offset_0_7;
		fetch_x_offset_0_7 = (uint8_t)(rows_remaining - 1u);
	} while (rows_remaining != 1u);
	probe_tile_number_8_15 = *p_count;
}

/* Returns the scroll word with its low byte set to three minus the given tile index within a block: how
   many more tile rows of the block follow the first. */
uint32_t compute_scroll_byte(uint8_t low_byte, uint32_t scroll_word)
{
	scroll_word = (scroll_word & ~0xFFFFu) | low_byte;
	scroll_word = (scroll_word & ~0xFFu) | (uint8_t)(scroll_word - 3u);
	scroll_word = (scroll_word & ~0xFFu) | (uint8_t)(0u - scroll_word);
	return scroll_word;
}

/* Reads a block number from the map (a byte, or a word when bit 1 of the flags is set) and works out the
   address of the given tile row of that block in the block table: the block number times 32 plus the row
   times 8. */
void locate_block_tile_row(uint8_t tile_index, uint8_t read_flags, uint32_t base_address, uint32_t tile_data, uint32_t *p_tile_value, uint32_t *p_data_address)
{
	uint32_t tile_scroll_address = 0;

	if ((read_flags & 2u) == 0u)
	{
		fetch_x_offset_16_31 = 0u;
		*p_tile_value = mem_read8(tile_data);
	}
	else
	{
		*p_tile_value = (*p_tile_value & ~0xFFFFu) | mem_read16(tile_data);
		*p_tile_value = *p_tile_value & ~0xFE00u;
	}
	*p_tile_value = (*p_tile_value & ~0xFFFFu) | (uint16_t)(*p_tile_value << 5);
	tile_scroll_address = tile_index;
	tile_scroll_address = (uint16_t)(tile_scroll_address << 3);
	tile_scroll_address = (uint16_t)(tile_scroll_address + *p_tile_value);
	*p_data_address = base_address + tile_scroll_address;
	fetch_x_offset_0_7 = *p_tile_value;
}

/* Draws layer A's next column strip into tile RAM: loads its map data, block table, tile RAM start
   (a_column_vram) and map source (a_column_source) and passes them to render_scroll_tile_rows. */
void draw_layer_a_column_strip(uint32_t *p_row_count, uint32_t *p_scroll_word, uint32_t *p_tile_value, uint32_t *p_data_address)
{
	uint8_t flags = 0, tile_index = 0;
	uint32_t map_block_pointer = 0, source_index = 0, tile_base = 0, tile_ram_address = 0;

	tile_base = layer_a_map_data;
	tile_ram_address = a_column_vram;
	source_index = a_column_source;
	map_block_pointer = layer_a_block_table;
	stage_script_place = map_block_pointer;
	*p_data_address = a_column_flags_ADDRESS;
	tile_index = a_column_tile;
	ground_distance_0_7 = layer_control_flags;
	second_probe_x_0_15 = (second_probe_x_0_15 & ~0xFFu) | a_column_offset;
	probe_tile_number_8_15 = 0u;
	*p_row_count = layer_a_map_rows;
	flags = ground_distance_0_7;
	map_block_pointer = (map_block_pointer & ~0xFFFFu) | (stage_script_place & 0xFFFFu);
	render_scroll_tile_rows(tile_index, flags, tile_base, tile_ram_address, source_index, map_block_pointer, p_row_count, p_scroll_word, p_tile_value, p_data_address);
}

/* Draws layer B's next column strip into tile RAM: loads its map data, block table, tile RAM start
   (b_column_vram) and map source (b_column_source) and passes them to render_scroll_tile_rows. */
void draw_layer_b_column_strip(uint32_t *p_row_count, uint32_t *p_scroll_word, uint32_t *p_tile_value, uint32_t *p_data_address)
{
	uint8_t flags = 0, tile_index = 0;
	uint32_t block_table_address = 0, source_index = 0, tile_base = 0, tile_ram_address = 0;

	tile_base = layer_b_map_data;
	tile_ram_address = b_column_vram;
	source_index = b_column_source;
	block_table_address = layer_b_block_table;
	stage_script_place = block_table_address;
	*p_data_address = 0x1060BDu;
	ground_distance_0_7 = layer_control_flags >> 4;
	second_probe_x_0_15 = (second_probe_x_0_15 & ~0xFFu) | b_column_offset;
	probe_tile_number_8_15 = 0u;
	*p_row_count = (uint8_t)(layer_b_map_rows >> 8u);
	tile_index = b_column_tile;
	flags = ground_distance_0_7;
	block_table_address = (block_table_address & ~0xFFFFu) | (stage_script_place & 0xFFFFu);
	render_scroll_tile_rows(tile_index, flags, tile_base, tile_ram_address, source_index, block_table_address, p_row_count, p_scroll_word, p_tile_value, p_data_address);
}

/* Draws one full tile row of 64 tile entries into tile RAM, four tiles per map block copied from the
   block table and wrapped at the row end; when the strip's flag byte says it is empty or the map runs
   out it writes blank tiles instead. */
void render_scroll_tile_rows(uint8_t tile_index, uint8_t flags, uint32_t tile_base, uint32_t tile_ram_address, uint32_t source_index, uint32_t source_end, uint32_t *p_count, uint32_t *p_count_2, uint32_t *p_tile_value, uint32_t *p_source_address)
{
	uint16_t doubled_strip_count = 0;
	uint32_t row_boundary_address = 0;
	uint8_t x_tiles_remaining = 0;
	uint16_t blank_entries_left = 0, blank_pieces_left = 0, entries_left = 0, pieces_left = 0;
	uint32_t entry_address = 0, next_entry_address = 0;

	row_boundary_address = (tile_ram_address & ~0x7Fu) + 0x80u;
	tile_ram_cursor = row_boundary_address;
	if ((mem_read8(*p_source_address) & 1u) == 0u)
	{
		*p_count_2 = 0xFu;
		if ((int32_t)*p_count_2 < 0)
		{
			probe_tile_kind_0_15 = *p_count_2;
			return;
		}
		do
		{
			*p_count = 3u;
			do
			{
				tile_ram_address = write_blank_tile_entry(tile_ram_address);
				blank_entries_left = *p_count - 1u;
				*p_count = blank_entries_left;
			} while (blank_entries_left != 0xFFFFu);
			row_boundary_address = (row_boundary_address & ~0xFFFFu) | (tile_ram_cursor & 0xFFFFu);
			tile_ram_address = wrap_address_past_limit(tile_ram_address, row_boundary_address);
			blank_pieces_left = *p_count_2 - 1u;
			*p_count_2 = blank_pieces_left;
		} while (blank_pieces_left != 0xFFFFu);
		probe_tile_number_8_15 = *p_count;
		probe_tile_kind_0_15 = *p_count_2;
		return;
	}
	*p_count = (uint16_t)((*p_count | (probe_tile_number_8_15 & 0xFF00u)) << 6);
	doubled_strip_count = (uint16_t)(*p_count << 1);
	*p_count = (uint16_t)(*p_count - 8u);
	if ((flags & 4u) != 0u && (tile_index & 0x80u) != 0u)
		*p_count = (uint16_t)(*p_count - doubled_strip_count);
	tile_index &= 0x7Fu;
	if ((flags & 2u) != 0u)
		*p_count = (uint16_t)(*p_count << 1);
	*p_count = (int16_t)*p_count;
	probe_tile_number_8_15 = *p_count;
	strip_count_save = *p_count;
	*p_count_2 = 0xFu;
	while (source_index <= source_end)
	{
		locate_block_tile_row(tile_index, flags, tile_base, source_index, p_tile_value, p_source_address);
		*p_count = 3u;
		do
		{
			entry_address = tile_ram_address;
			tile_ram_address++;
			mem_write8(entry_address, mem_read8(*p_source_address));
			(*p_source_address)++;
			next_entry_address = tile_ram_address;
			tile_ram_address++;
			mem_write8(next_entry_address, mem_read8(*p_source_address));
			entries_left = *p_count - 1u;
			*p_count = entries_left;
			probe_tile_number_8_15 = *p_count;
			(*p_source_address)++;
		} while (entries_left != 0xFFFFu);
		row_boundary_address = (row_boundary_address & ~0xFFFFu) | (tile_ram_cursor & 0xFFFFu);
		tile_ram_address = wrap_address_past_limit(tile_ram_address, row_boundary_address);
		source_index++;
		if ((flags & 2u) != 0u)
			source_index++;
		x_tiles_remaining = second_probe_x_0_15;
		second_probe_x_0_15 = (uint8_t)(x_tiles_remaining - 1u);
		if (x_tiles_remaining == 1u)
		{
			*p_count = strip_count_save;
			probe_tile_number_8_15 = *p_count;
			source_index += *p_count;
			second_probe_x_0_15 = 8u;
		}
		pieces_left = *p_count_2 - 1u;
		*p_count_2 = pieces_left;
		if (pieces_left == 0xFFFFu)
		{
			probe_tile_kind_0_15 = *p_count_2;
			return;
		}
	}
	if ((int32_t)*p_count_2 < 0)
	{
		probe_tile_kind_0_15 = *p_count_2;
		return;
	}
	do
	{
		*p_count = 3u;
		do
		{
			tile_ram_address = write_blank_tile_entry(tile_ram_address);
			blank_entries_left = *p_count - 1u;
			*p_count = blank_entries_left;
		} while (blank_entries_left != 0xFFFFu);
		row_boundary_address = (row_boundary_address & ~0xFFFFu) | (tile_ram_cursor & 0xFFFFu);
		tile_ram_address = wrap_address_past_limit(tile_ram_address, row_boundary_address);
		blank_pieces_left = *p_count_2 - 1u;
		*p_count_2 = blank_pieces_left;
	} while (blank_pieces_left != 0xFFFFu);
	probe_tile_number_8_15 = *p_count;
	probe_tile_kind_0_15 = *p_count_2;
}

/* Wraps a tile address back by 128 when it reaches or passes the limit. */
uint32_t wrap_address_past_limit(uint32_t address, uint32_t limit)
{
	if (limit <= address)
		address -= 0x80u;
	return address;
}

/* Writes one blank filler tile entry (two bytes) at a tile RAM address and returns the next address; in
   layer B's tile RAM during one stage it writes a different filler tile instead. */
uint32_t write_blank_tile_entry(uint32_t tile_address)
{
	if (stage_number != 5u || tile_address < TILE_RAM + 0x2000u)
	{
		mem_write8(tile_address, 0u);
		tile_address++;
		mem_write8(tile_address, 0x10u);
		tile_address++;
		return tile_address;
	}
	mem_write8(tile_address, 5u);
	tile_address++;
	mem_write8(tile_address, 0x61u);
	tile_address++;
	return tile_address;
}

/* Fills the tile attribute buffer in work RAM (one byte per tile) for layer A's next row strip: copies
   four attribute bytes per block row from the block attribute table, or clears the strip when its flag
   byte says it is empty or the map ends. */
void fill_row_strip_attributes(uint32_t *p_count, uint32_t *p_scroll_word, uint32_t *p_byte_offset, uint32_t *p_layer_flags, uint32_t *p_tile_ram_pointer, uint32_t *p_wrap_offset)
{
	uint32_t layer_flags = *p_layer_flags;
	uint8_t row_tile_base = 0, rows_to_copy = 0;
	uint32_t attribute_write_ptr = 0, base_address = 0, buffer_end_address = 0, metatile_row_cursor = 0, metatile_row_end = 0;
	uint8_t rows_before_decrement = 0;
	uint16_t bytes_left = 0, block_rows_left = 0;

	metatile_row_end = a_row_source;
	metatile_row_cursor = layer_a_block_table;
	row_tile_base = a_row_tile;
	rows_to_copy = a_row_offset;
	*p_tile_ram_pointer = a_row_flags_ADDRESS;
	layer_flags = (layer_flags & ~0xFFu) | a_row_attribute;
	attribute_write_ptr = a_row_map_cursor;
	buffer_end_address = input_log_p1_ADDRESS;
	tile_ram_cursor = input_log_p1_ADDRESS;
	if ((a_row_flags & 1u) == 0u)
	{
		layer_flags = (layer_flags & ~0xFFu) | 0x1Eu;
		stage_script_place = metatile_row_cursor;
		second_probe_x_0_15 = rows_to_copy;
		fetch_x_offset_0_7 = layer_flags;
		clear_attribute_strip(buffer_end_address, p_count, &attribute_write_ptr, p_wrap_offset);
	}
	else
	{
		if ((uint8_t)layer_flags != 0u)
		{
			fetch_x_offset_0_7 = layer_flags;
			clear_attribute_strip(buffer_end_address, p_count, &attribute_write_ptr, p_wrap_offset);
		}
		base_address = metatile_attributes_05e1da_ADDRESS;
		*p_scroll_word = compute_scroll_byte(row_tile_base, *p_scroll_word);
		probe_tile_kind_0_15 = *p_scroll_word;
		for (;;)
		{
			if (metatile_row_cursor < metatile_row_end)
			{
				layer_flags = (layer_flags & ~0xFFu) | rows_to_copy;
				if (rows_to_copy != 0u)
				{
					stage_script_place = metatile_row_cursor;
					second_probe_x_0_15 = rows_to_copy;
					fetch_x_offset_0_7 = layer_flags;
					clear_attribute_strip(buffer_end_address, p_count, &attribute_write_ptr, p_wrap_offset);
					break;
				}
				stage_script_place = metatile_row_cursor;
				second_probe_x_0_15 = rows_to_copy;
				fetch_x_offset_0_7 = layer_flags;
				break;
			}
			locate_block_attribute_row(row_tile_base, base_address, metatile_row_end, p_byte_offset, &layer_flags, p_tile_ram_pointer);
			do
			{
				*p_count = 3u;
				do
				{
					layer_flags = (layer_flags & ~0xFFu) | METATILE_BYTE(*p_tile_ram_pointer);
					mem_write8(attribute_write_ptr, layer_flags);
					bytes_left = *p_count - 1u;
					*p_count = bytes_left;
					probe_tile_number_8_15 = *p_count;
					(*p_tile_ram_pointer)++;
					attribute_write_ptr++;
				} while (bytes_left != 0xFFFFu);
				buffer_end_address = (buffer_end_address & ~0xFFFFu) | (tile_ram_cursor & 0xFFFFu);
				wrap_tile_address_range(buffer_end_address, &attribute_write_ptr, p_wrap_offset);
				rows_before_decrement = rows_to_copy;
				rows_to_copy = (uint8_t)(rows_before_decrement - 1u);
				if (rows_before_decrement == 1u)
				{
					stage_script_place = metatile_row_cursor;
					second_probe_x_0_15 = rows_to_copy;
					fetch_x_offset_0_7 = layer_flags;
					*p_layer_flags = (*p_layer_flags & 0xFFFF0000u) | (layer_flags & 0xFFFFu);
					return;
				}
				block_rows_left = probe_tile_kind_0_15 - 1u;
				probe_tile_kind_0_15 = block_rows_left;
			} while (block_rows_left != 0xFFFFu);
			row_tile_base = 0u;
			*p_scroll_word = 3u;
			probe_tile_kind_0_15 = 3u;
			metatile_row_end += 0x10u;
		}
	}
	*p_layer_flags = (*p_layer_flags & 0xFFFF0000u) | (layer_flags & 0xFFFFu);
}

/* Moves a tile attribute buffer address on to the next row after four entries (adds the rest of the row)
   and wraps it back to the start of the buffer when it passes the end, storing how far past it went. */
void wrap_tile_address_range(uint32_t limit, uint32_t *p_tile_address, uint32_t *p_offset)
{
	*p_tile_address += 0x3Cu;
	if (limit <= *p_tile_address)
	{
		*p_offset = *p_tile_address - limit;
		*p_tile_address = limit - 0x800u + *p_offset;
	}
}

/* Clears a strip of the tile attribute buffer, four bytes per row, moving down a row each time with
   wrap_tile_address_range, for a set number of rows. */
void clear_attribute_strip(uint32_t tile_address, uint32_t *p_count, uint32_t *p_tile_ram_pointer, uint32_t *p_wrap_offset)
{
	uint8_t rows_left = 0;
	uint16_t bytes_left = 0;

	do
	{
		*p_count = 3u;
		do
		{
			mem_write8(*p_tile_ram_pointer, 0u);
			bytes_left = *p_count - 1u;
			*p_count = bytes_left;
			(*p_tile_ram_pointer)++;
		} while (bytes_left != 0xFFFFu);
		tile_address = (tile_address & ~0xFFFFu) | (tile_ram_cursor & 0xFFFFu);
		wrap_tile_address_range(tile_address, p_tile_ram_pointer, p_wrap_offset);
		rows_left = fetch_x_offset_0_7;
		fetch_x_offset_0_7 = (uint8_t)(rows_left - 1u);
	} while (rows_left != 1u);
	probe_tile_number_8_15 = *p_count;
}

/* Fills the tile attribute buffer for layer A's next column strip: copies four attribute bytes per block
   from the block attribute table for sixteen blocks along a row of the buffer, or clears them when the
   strip's flag byte says it is empty or the map ends. */
void fill_column_strip_attributes(uint32_t *p_count, uint32_t *p_count_2, uint32_t *p_tile_attributes, uint32_t *p_colour, uint32_t *p_map_entry, uint32_t *p_metatile_table)
{
	uint32_t colour = *p_colour;
	uint8_t column_offset_counter = 0, column_tile_index = 0;
	uint16_t tile_stride_bytes = 0;
	uint32_t attribute_write_ptr = 0, base_address = 0, layer_block_table_ptr = 0, metatile_read_ptr = 0, row_end_address = 0, row_start_address = 0;
	uint8_t offset_before_decrement = 0;
	uint16_t blank_bytes_left = 0, blank_pieces_left = 0, copy_bytes_left = 0, pieces_left = 0;

	metatile_read_ptr = a_column_source;
	layer_block_table_ptr = layer_a_block_table;
	column_tile_index = a_column_tile;
	column_offset_counter = a_column_offset;
	*p_tile_attributes = (*p_tile_attributes & ~0xFFu) | layer_control_flags;
	ground_distance_0_7 = *p_tile_attributes;
	*p_count = layer_a_map_rows;
	*p_metatile_table = a_column_flags_ADDRESS;
	attribute_write_ptr = a_column_map_cursor;
	row_start_address = (attribute_write_ptr & ~0x3Fu) + 0x40u;
	row_end_address = row_start_address;
	tile_ram_cursor = row_end_address;
	strip_fill_save = row_start_address;
	if ((a_column_flags & 1u) == 0u)
	{
		*p_count_2 = 0xFu;
		if ((int32_t)*p_count_2 < 0)
		{
			stage_script_place = layer_block_table_ptr;
			second_probe_x_0_15 = column_offset_counter;
			probe_tile_number_8_15 = *p_count;
			probe_tile_kind_0_15 = *p_count_2;
		}
		else
		{
			do
			{
				*p_count = 3u;
				do
				{
					io_write8(attribute_write_ptr, 0u);
					blank_bytes_left = *p_count - 1u;
					*p_count = blank_bytes_left;
					attribute_write_ptr++;
				} while (blank_bytes_left != 0xFFFFu);
				row_end_address = (row_end_address & ~0xFFFFu) | (tile_ram_cursor & 0xFFFFu);
				attribute_write_ptr = wrap_address_by_sixty_four(attribute_write_ptr, row_end_address);
				blank_pieces_left = *p_count_2 - 1u;
				*p_count_2 = blank_pieces_left;
			} while (blank_pieces_left != 0xFFFFu);
			stage_script_place = layer_block_table_ptr;
			second_probe_x_0_15 = column_offset_counter;
			probe_tile_number_8_15 = *p_count;
			probe_tile_kind_0_15 = *p_count_2;
		}
	}
	else
	{
		*p_count = (uint16_t)(*p_count << 6);
		tile_stride_bytes = (uint16_t)(*p_count << 1);
		*p_count = (uint16_t)(*p_count - 8u);
		if ((*p_tile_attributes & 4u) != 0u && (column_tile_index & 0x80u) != 0u)
			*p_count = (uint16_t)(*p_count - tile_stride_bytes);
		column_tile_index &= 0x7Fu;
		*p_count = (int16_t)(*p_count << 1);
		strip_count_save = *p_count;
		base_address = metatile_attributes_05e1da_ADDRESS;
		*p_count_2 = 0xFu;
		while (metatile_read_ptr <= layer_block_table_ptr)
		{
			locate_block_attribute_row(column_tile_index, base_address, metatile_read_ptr, p_tile_attributes, &colour, p_map_entry);
			*p_count = 3u;
			do
			{
				colour = (colour & ~0xFFu) | METATILE_BYTE(*p_map_entry);
				fetch_x_offset_0_7 = colour;
				io_write8(attribute_write_ptr, colour);
				copy_bytes_left = *p_count - 1u;
				*p_count = copy_bytes_left;
				(*p_map_entry)++;
				attribute_write_ptr++;
			} while (copy_bytes_left != 0xFFFFu);
			row_end_address = (row_end_address & ~0xFFFFu) | (tile_ram_cursor & 0xFFFFu);
			attribute_write_ptr = wrap_address_by_sixty_four(attribute_write_ptr, row_end_address);
			offset_before_decrement = column_offset_counter;
			column_offset_counter = (uint8_t)(offset_before_decrement - 1u);
			metatile_read_ptr += 2u;
			if (offset_before_decrement == 1u)
			{
				*p_count = strip_count_save;
				metatile_read_ptr += *p_count;
				column_offset_counter = 8u;
			}
			pieces_left = *p_count_2 - 1u;
			*p_count_2 = pieces_left;
			if (pieces_left != 0xFFFFu)
				continue;
			stage_script_place = layer_block_table_ptr;
			second_probe_x_0_15 = column_offset_counter;
			probe_tile_number_8_15 = *p_count;
			probe_tile_kind_0_15 = *p_count_2;
			*p_colour = (*p_colour & 0xFFFF0000u) | (colour & 0xFFFFu);
			return;
		}
		if ((int32_t)*p_count_2 < 0)
		{
			stage_script_place = layer_block_table_ptr;
			second_probe_x_0_15 = column_offset_counter;
			probe_tile_number_8_15 = *p_count;
			probe_tile_kind_0_15 = *p_count_2;
		}
		else
		{
			do
			{
				*p_count = 3u;
				do
				{
					io_write8(attribute_write_ptr, 0u);
					blank_bytes_left = *p_count - 1u;
					*p_count = blank_bytes_left;
					attribute_write_ptr++;
				} while (blank_bytes_left != 0xFFFFu);
				row_end_address = (row_end_address & ~0xFFFFu) | (tile_ram_cursor & 0xFFFFu);
				attribute_write_ptr = wrap_address_by_sixty_four(attribute_write_ptr, row_end_address);
				blank_pieces_left = *p_count_2 - 1u;
				*p_count_2 = blank_pieces_left;
			} while (blank_pieces_left != 0xFFFFu);
			stage_script_place = layer_block_table_ptr;
			second_probe_x_0_15 = column_offset_counter;
			probe_tile_number_8_15 = *p_count;
			probe_tile_kind_0_15 = *p_count_2;
		}
	}
	*p_colour = (*p_colour & 0xFFFF0000u) | (colour & 0xFFFFu);
}

/* Wraps a tile attribute buffer address back by one row (64 bytes) when it reaches or passes the end of
   its row. */
uint32_t wrap_address_by_sixty_four(uint32_t address, uint32_t limit)
{
	if (limit <= address)
		address -= 0x40u;
	return address;
}

/* Works out the address of a block's attribute bytes for one row: the block number from the map word
   times 16 plus the row times 4, added to the attribute table base. */
void locate_block_attribute_row(uint8_t index, uint32_t base_address, uint32_t map_entry, uint32_t *p_byte_offset, uint32_t *p_combined_result, uint32_t *p_final_address)
{
	uint16_t combined_result = 0;

	*p_byte_offset = index;
	*p_byte_offset = (uint8_t)(*p_byte_offset << 2);
	combined_result = (uint16_t)(((mem_read16(map_entry) >> 5) & 0x7F0u) + *p_byte_offset);
	*p_final_address = base_address + combined_result;
	ground_distance_0_7 = *p_byte_offset;
	*p_combined_result = (*p_combined_result & 0xFFFF0000u) | combined_result;
}

/* Refreshes layer A's tile strips for the frame: runs render_scroll_layer_normal, then
   dispatch_layer_render_normal. */
void render_normal_layer(uint32_t *p_tile_index, uint32_t *p_x_position, uint32_t *p_row_count, uint32_t *p_scroll_word, uint32_t *p_sprite_flags, uint32_t *p_tile_value, uint32_t *p_data_address)
{
	uint32_t ignored = 0;

	render_scroll_layer_normal(p_tile_index, p_x_position, p_row_count, p_scroll_word, p_sprite_flags, p_tile_value, p_data_address);
	dispatch_layer_render_normal(&ignored, p_tile_index, p_x_position, p_row_count, p_scroll_word, p_sprite_flags, p_tile_value, p_data_address);
}

/* Refreshes layer B's tile strips for the frame: runs render_scroll_layer_flipped, then
   dispatch_layer_render_flipped. */
void render_flipped_layer(uint32_t *p_tile_index, uint32_t *p_x_position, uint32_t *p_row_count, uint32_t *p_scroll_word, uint32_t *p_sprite_flags, uint32_t *p_tile_value, uint32_t *p_data_address)
{
	uint32_t ignored = 0;

	render_scroll_layer_flipped(p_tile_index, p_x_position, p_row_count, p_scroll_word, p_sprite_flags, p_tile_value, p_data_address);
	dispatch_layer_render_flipped(&ignored, p_tile_index, p_x_position, p_row_count, p_scroll_word, p_sprite_flags, p_tile_value, p_data_address);
}

/* Runs layer A's strip handler once, with its handler record and the layer control flags without bit 7,
   as the stage's first draw begins. */
void run_layer_a_handler(void)
{
	uint32_t handler_object = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0, speed_flags = 0;

	handler_object = scroll_layer_records_ADDRESS;
	speed_flags = layer_control_flags & 0x7Fu;
	run_scroll_layer_handler(handler_object, &ignored, &ignored_2, &ignored_3, &speed_flags, &ignored_4, &ignored_5, &ignored_6);
}

/* Runs layer B's strip handler once, with its handler record and the upper nibble of the layer control
   flags plus bit 7, and hands the resulting flags back. */
void run_layer_b_handler(uint32_t *p_scroll_base, uint32_t *p_speed_flags, uint32_t *p_extra_flags, uint32_t *p_handler_type, uint32_t *p_scroll_state)
{
	uint32_t handler_object = 0, ignored = 0, ignored_2 = 0, speed_flags = 0;

	handler_object = scroll_layer_b_handler_record_ADDRESS;
	speed_flags = (layer_control_flags >> 4) | 0x80u;
	run_scroll_layer_handler(handler_object, p_scroll_base, &ignored, &ignored_2, &speed_flags, p_extra_flags, p_handler_type, p_scroll_state);
	*p_speed_flags = (*p_speed_flags & 0xFFFF0000u) | (speed_flags & 0xFFFFu);
}

/* Builds layer A's render flags from the layer control and scroll direction bytes and calls
   render_scroll_layer with layer A's handler record. */
void render_scroll_layer_normal(uint32_t *p_scroll_word, uint32_t *p_row_count, uint32_t *p_tile_value, uint32_t *p_layer_flags, uint32_t *p_tile_base, uint32_t *p_data_address, uint32_t *p_wrap_offset)
{
	uint32_t layer_handler = 0;

	layer_handler = scroll_layer_records_ADDRESS;
	*p_layer_flags = (*p_layer_flags & ~0xFFu) | layer_control_flags;
	*p_layer_flags = *p_layer_flags & ~0xF0u;
	*p_tile_base |= scroll_direction_flags;
	*p_tile_base = *p_tile_base & ~0xFCu;
	*p_tile_base = (*p_tile_base & ~0xFFu) | (uint8_t)(*p_tile_base << 4);
	*p_layer_flags = *p_layer_flags | (uint8_t)*p_tile_base;
	fetch_x_offset_0_7 = *p_tile_base;
	render_scroll_layer(layer_handler, p_scroll_word, p_row_count, p_tile_value, p_layer_flags, p_tile_base, p_data_address, p_wrap_offset);
}

/* Unused: empty function, nothing calls it. */
void empty_handler_before_flipped_scroll_layer_render(void)
{
}

/* Builds layer B's render flags from the layer control and scroll direction bytes and calls
   render_scroll_layer with layer B's handler record. */
void render_scroll_layer_flipped(uint32_t *p_scroll_word, uint32_t *p_row_count, uint32_t *p_tile_value, uint32_t *p_layer_flags, uint32_t *p_tile_base, uint32_t *p_data_address, uint32_t *p_wrap_offset)
{
	uint32_t layer_handler = 0;

	layer_handler = scroll_layer_b_handler_record_ADDRESS;
	*p_layer_flags = (*p_layer_flags & ~0xFFu) | layer_control_flags;
	*p_layer_flags = (*p_layer_flags & ~0xFFu) | ((uint8_t)*p_layer_flags >> 4);
	*p_layer_flags = *p_layer_flags | 0x80u;
	*p_tile_base = (*p_tile_base & ~0xFFu) | scroll_direction_flags;
	*p_tile_base = *p_tile_base & ~0xF3u;
	*p_tile_base = (*p_tile_base & ~0xFFu) | (uint8_t)(*p_tile_base << 2);
	*p_layer_flags = *p_layer_flags | (uint8_t)*p_tile_base;
	fetch_x_offset_0_7 = *p_tile_base;
	render_scroll_layer(layer_handler, p_scroll_word, p_row_count, p_tile_value, p_layer_flags, p_tile_base, p_data_address, p_wrap_offset);
}

/* Per-frame step of a layer's strip drawing: if the layer has not moved into a new block it runs the
   handler's current step through the dispatch table, which draws or fills the strip over several frames;
   otherwise it restarts the handler with run_scroll_layer_handler. */
void render_scroll_layer(uint32_t layer_handler, uint32_t *p_scroll_word, uint32_t *p_row_count, uint32_t *p_tile_value, uint32_t *p_layer_flags, uint32_t *p_tile_base, uint32_t *p_data_address, uint32_t *p_wrap_offset)
{
	uint8_t cached_scroll_byte = 0;
	uint16_t current_scroll_x = 0, target_scroll_x = 0;
	uint32_t render_dispatch_code = 0;

	current_scroll_x = LAYER_POSITION(SCROLL_LAYER_RECORD(layer_handler)->previous_position_place)->pixels;
	target_scroll_x = LAYER_POSITION(SCROLL_LAYER_RECORD(layer_handler)->position_place)->pixels;
	*p_scroll_word = (*p_scroll_word & ~0xFFFFu) | target_scroll_x;
	if (target_scroll_x != current_scroll_x && target_scroll_x >> 5 != current_scroll_x >> 5)
	{
		run_scroll_layer_handler(layer_handler, p_scroll_word, p_row_count, p_tile_value, p_layer_flags, p_tile_base, p_data_address, p_wrap_offset);
		return;
	}
	if ((*p_layer_flags & 0x10u) != 0u)
		*p_scroll_word = (*p_scroll_word & ~0xFFFFu) | (uint16_t)~*p_scroll_word;
	*p_scroll_word = (*p_scroll_word & ~0xFFFFu) | ((uint16_t)*p_scroll_word >> 3);
	*p_scroll_word = *p_scroll_word & ~0xFFFCu;
	cached_scroll_byte = LAYER_STEP(SCROLL_LAYER_RECORD(layer_handler)->step_place)->step;
	if ((uint8_t)*p_scroll_word != cached_scroll_byte)
	{
		second_probe_x_0_15 = *p_scroll_word;
		noop_scroll_render_end();
		return;
	}
	render_dispatch_code = TABLE32(code_table_04f2fe, (uint32_t)(int16_t)((uint32_t)(int8_t)cached_scroll_byte << 2));
	stage_script_place = render_dispatch_code;
	switch (render_dispatch_code)
	{
	case dispatch_scroll_render_if_enabled_ADDRESS:
		second_probe_x_0_15 = *p_scroll_word;
		dispatch_scroll_render_if_enabled(*p_layer_flags, layer_handler, p_row_count, p_tile_value, p_tile_base, p_data_address, p_wrap_offset);
		return;
	case dispatch_scroll_render_if_disabled_ADDRESS:
		second_probe_x_0_15 = *p_scroll_word;
		dispatch_scroll_render_if_disabled(*p_layer_flags, layer_handler, p_row_count, p_tile_value, p_tile_base, p_data_address, p_wrap_offset);
		return;
	case dispatch_scroll_handler_ADDRESS:
		second_probe_x_0_15 = *p_scroll_word;
		dispatch_scroll_handler(layer_handler, p_row_count, p_tile_value, p_layer_flags, p_tile_base, p_data_address, p_wrap_offset);
		return;
	case noop_scroll_render_end_ADDRESS:
		second_probe_x_0_15 = *p_scroll_word;
		noop_scroll_render_end();
		return;
	}
}

/* Restarts a layer's strip handler: clears its step byte, calls copy_scroll_tile_strips when bit 2 of
   the flags is set, then runs the layer's update routine to find the next strip's map source and its
   tile RAM position. */
void run_scroll_layer_handler(uint32_t handler_object, uint32_t *p_scroll_base, uint32_t *p_scroll_accumulator, uint32_t *p_column_offset, uint32_t *p_speed_flags, uint32_t *p_extra_flags, uint32_t *p_handler_type, uint32_t *p_scroll_state)
{
	uint8_t speed_flags = (uint8_t)*p_speed_flags;
	uint32_t restored_handler_record = 0, scroll_accumulator = 0, speed_flags_result = 0, update_routine_address = 0;
	uint32_t stack = 0;

	LAYER_STEP(SCROLL_LAYER_RECORD(handler_object)->step_place)->step = 0u;
	if ((speed_flags & 4u) != 0u)
		copy_scroll_tile_strips(speed_flags, handler_object, p_scroll_accumulator, p_column_offset);
	stack = handler_object;
	update_routine_address = SCROLL_LAYER_RECORD(handler_object)->update_routine;
	*p_scroll_state = SCROLL_LAYER_RECORD(handler_object)->data_place;
	scroll_accumulator = mem_read32(*p_scroll_state);
	switch (update_routine_address)
	{
	case update_scroll_layer_one_ADDRESS:
		update_scroll_layer_one(scroll_accumulator, p_scroll_base, &speed_flags_result, p_extra_flags);
		break;
	case update_scroll_layer_two_ADDRESS:
		update_scroll_layer_two(scroll_accumulator, p_scroll_base, &speed_flags_result, p_extra_flags);
		break;
	}
	restored_handler_record = stack;
	*p_handler_type = SCROLL_LAYER_RECORD(restored_handler_record)->locate_routine;
	switch (*p_handler_type)
	{
	case locate_layer_a_row_strip_ADDRESS:
		*p_scroll_accumulator = locate_layer_a_row_strip(*p_scroll_accumulator);
		break;
	case locate_layer_b_row_strip_ADDRESS:
		*p_scroll_accumulator = locate_layer_b_row_strip(*p_scroll_accumulator);
		break;
	}
	*p_speed_flags = (*p_speed_flags & 0xFFFF0000u) | (speed_flags_result & 0xFFFFu);
}

/* Draws the layer's tile rows through the handler record (draw_layer_a_row_strip or
   draw_layer_b_row_strip) only when bit 7 of the layer flags is clear, then advances the record's step
   counter. */
void dispatch_scroll_render_if_enabled(uint8_t flags, uint32_t handler_record, uint32_t *p_row_count, uint32_t *p_scroll_word, uint32_t *p_tile_value, uint32_t *p_tile_base, uint32_t *p_data_address)
{
	uint32_t step_counter_address = 0;
	uint32_t stack = 0;
	uint32_t jump_target = 0;

	if ((flags & 0x80u) == 0u)
	{
		stack = handler_record;
		jump_target = SCROLL_LAYER_RECORD(handler_record)->draw_routine;
		switch (jump_target)
		{
		case draw_layer_a_row_strip_ADDRESS:
			draw_layer_a_row_strip(p_row_count, p_scroll_word, p_tile_value, p_tile_base, p_data_address);
			break;
		case draw_layer_b_row_strip_ADDRESS:
			draw_layer_b_row_strip(p_row_count, p_scroll_word, p_tile_value, p_tile_base, p_data_address);
			break;
		}
		handler_record = stack;
	}
	step_counter_address = SCROLL_LAYER_RECORD(handler_record)->step_place;
	LAYER_STEP(step_counter_address)->step++;
	noop_scroll_render_end();
}

/* Draws the layer's tile rows through the handler record (draw_layer_a_row_strip or
   draw_layer_b_row_strip) only when bit 7 of the layer flags is set (the flipped layer), then advances
   the record's step counter. */
void dispatch_scroll_render_if_disabled(uint8_t flags, uint32_t handler_record, uint32_t *p_row_count, uint32_t *p_scroll_word, uint32_t *p_tile_value, uint32_t *p_tile_base, uint32_t *p_data_address)
{
	uint32_t step_counter_address = 0;
	uint32_t stack = 0;
	uint32_t jump_target = 0;

	if ((flags & 0x80u) != 0u)
	{
		stack = handler_record;
		jump_target = SCROLL_LAYER_RECORD(handler_record)->draw_routine;
		switch (jump_target)
		{
		case draw_layer_a_row_strip_ADDRESS:
			draw_layer_a_row_strip(p_row_count, p_scroll_word, p_tile_value, p_tile_base, p_data_address);
			break;
		case draw_layer_b_row_strip_ADDRESS:
			draw_layer_b_row_strip(p_row_count, p_scroll_word, p_tile_value, p_tile_base, p_data_address);
			break;
		}
		handler_record = stack;
	}
	step_counter_address = SCROLL_LAYER_RECORD(handler_record)->step_place;
	LAYER_STEP(step_counter_address)->step++;
	noop_scroll_render_end();
}

/* When bit 7 of the layer flags is set it only sets the record's step counter to 2; otherwise it calls
   fill_row_strip_attributes through the handler record (or noop_tile_map_handler for a layer without
   one) and advances the step counter. */
void dispatch_scroll_handler(uint32_t handler_record, uint32_t *p_count, uint32_t *p_scroll_word, uint32_t *p_byte_offset, uint32_t *p_layer_flags, uint32_t *p_tile_ram_pointer, uint32_t *p_wrap_offset)
{
	uint32_t restored_handler_record = 0, step_counter_address = 0;
	uint32_t stack = 0;
	uint32_t jump_target = 0;

	if ((*p_byte_offset & 0x80u) != 0u)
	{
		LAYER_STEP(SCROLL_LAYER_RECORD(handler_record)->step_place)->step = 2u;
		return;
	}
	stack = handler_record;
	jump_target = SCROLL_LAYER_RECORD(handler_record)->fill_routine;
	switch (jump_target)
	{
	case fill_row_strip_attributes_ADDRESS:
		fill_row_strip_attributes(p_count, p_scroll_word, p_byte_offset, p_layer_flags, p_tile_ram_pointer, p_wrap_offset);
		break;
	case noop_tile_map_handler_ADDRESS:
		noop_tile_map_handler();
		break;
	}
	restored_handler_record = stack;
	step_counter_address = SCROLL_LAYER_RECORD(restored_handler_record)->step_place;
	LAYER_STEP(step_counter_address)->step++;
	noop_scroll_render_end();
}

/* Does nothing and returns at once. It is the empty entry of the scroll render dispatch table and the
   call that ends each scroll render handler. */
void noop_scroll_render_end(void)
{
}

/* Copies the layer's tile strips into its strip buffer: for each entry of the row list it copies eight
   values from the layer's tile base (words instead of bytes when bit 1 of the flags is set). An entry
   with the high bit set ends the list, so the layer's scroll position is reset to zero and the copy
   restarts. Returns the row count and the column offset. */
void copy_scroll_tile_strips(uint8_t flags, uint32_t sprite_data, uint32_t *p_rows_remaining, uint32_t *p_column_offset)
{
	uint32_t negative = 0;
	uint16_t count = 0, dest_line_base = 0, tile_x_index = 0;
	uint32_t count_2 = 0, dest_write_ptr = 0, pixel_row_offset = 0, pixel_step = 0, source_pixel_addr = 0, source_row_ptr = 0, tile_line_offset = 0;
	uint8_t row_terminator = 0;
	uint16_t pixel_count_left = 0, rows_left = 0;

	for (;;)
	{
		*p_rows_remaining = mem_read8(SCROLL_LAYER_RECORD(sprite_data)->row_count_place);
		tile_x_index = LAYER_POSITION(SCROLL_LAYER_RECORD(sprite_data)->position_place)->pixels >> 5;
		*p_column_offset = tile_x_index;
		tile_x_index = tile_x_index >> 3;
		tile_line_offset = (tile_x_index & 1u) * *p_rows_remaining;
		source_row_ptr = mem_read32(SCROLL_LAYER_RECORD(sprite_data)->row_list_place) + tile_x_index * *p_rows_remaining;
		dest_write_ptr = SCROLL_LAYER_RECORD(sprite_data)->strip_buffer;
		dest_line_base = 0x106046u + tile_line_offset;
		tile_line_offset = tile_line_offset << 6;
		*p_column_offset &= 7u;
		if ((flags & 2u) != 0u)
		{
			tile_line_offset = tile_line_offset << 1;
			*p_column_offset = *p_column_offset << 1;
		}
		dest_write_ptr = dest_write_ptr + *p_column_offset + tile_line_offset;
		count_2 = *p_rows_remaining;
		fetch_x_offset_16_31 = count_2;
		count_2 = (uint16_t)(count_2 - 1u);
		for (;;)
		{
			row_terminator = mem_read8(source_row_ptr);
			negative = row_terminator >> 7;
			pixel_row_offset = row_terminator;
			source_row_ptr++;
			if (row_terminator != 0u)
			{
				if (negative)
					break;
				pixel_step = 8u;
				pixel_row_offset = (pixel_row_offset - 1u) << 6;
				if ((flags & 2u) != 0u)
				{
					pixel_row_offset = pixel_row_offset << 1;
					pixel_step = pixel_step << 1;
				}
				count = 7u;
				source_pixel_addr = mem_read32(SCROLL_LAYER_RECORD(sprite_data)->tile_base_place) + *p_column_offset + pixel_row_offset;
				do
				{
					if ((flags & 2u) != 0u)
						mem_write16(dest_write_ptr, mem_read16(source_pixel_addr));
					else
						mem_write8(dest_write_ptr, mem_read8(source_pixel_addr));
					source_pixel_addr += pixel_step;
					dest_write_ptr += pixel_step;
					pixel_count_left = count - 1u;
					count = pixel_count_left;
				} while (pixel_count_left != 0xFFFFu);
			}
			rows_left = count_2 - 1u;
			count_2 = rows_left;
			dest_line_base++;
			if (rows_left == 0xFFFFu)
			{
				tile_ram_cursor = dest_line_base;
				noop_tile_map_handler();
				return;
			}
		}
		LAYER_POSITION(SCROLL_LAYER_RECORD(sprite_data)->position_place)->pixels = 0u;
	}
}

/* Does nothing and returns at once. It is the handler record entry for a layer that has no tile map
   step, and it is also called at the end of the strip copy. */
void noop_tile_map_handler(void)
{
}

/* Renders layer A: copies layer_control_flags into the layer flags with bit 7 (flipped) clear and calls
   prepare_layer_render_state with the first handler record. */
void render_background_layer(uint32_t *p_scroll_word, uint32_t *p_tile_value, uint32_t *p_layer_flags, uint32_t *p_tile_base)
{
	uint32_t handler_record = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;

	handler_record = layer_render_records_ADDRESS;
	*p_layer_flags = (*p_layer_flags & ~0xFFu) | layer_control_flags;
	*p_layer_flags = *p_layer_flags & ~0x80u;
	prepare_layer_render_state(handler_record, &ignored, &ignored_2, p_scroll_word, p_tile_value, p_layer_flags, p_tile_base, &ignored_3, &ignored_4);
}

/* Renders layer B flipped: takes the high nibble of layer_control_flags as the layer flags, sets bit 7
   (flipped) and calls prepare_layer_render_state with the second handler record. */
void render_layer_b_flipped(uint32_t *p_tile_index, uint32_t *p_x_position, uint32_t *p_y_offset, uint32_t *p_scroll_word, uint32_t *p_sprite_flags, uint32_t *p_scroll_flags, uint32_t *p_tile_value, uint32_t *p_data_address)
{
	uint32_t handler_record = 0;

	handler_record = background_layer_b_handler_record_ADDRESS;
	*p_sprite_flags = (*p_sprite_flags & ~0xFFu) | layer_control_flags;
	*p_sprite_flags = (*p_sprite_flags & ~0xFFu) | ((uint8_t)*p_sprite_flags >> 4);
	*p_sprite_flags = *p_sprite_flags | 0x80u;
	prepare_layer_render_state(handler_record, p_tile_index, p_x_position, p_y_offset, p_scroll_word, p_sprite_flags, p_scroll_flags, p_tile_value, p_data_address);
}

/* Layer A's step: loads the layer flags from layer_control_flags with the flipped bit clear and calls
   dispatch_layer_render with the first handler record. */
void dispatch_layer_render_normal(uint32_t *p_tile_index, uint32_t *p_x_position, uint32_t *p_row_count, uint32_t *p_scroll_word, uint32_t *p_sprite_flags, uint32_t *p_tile_value, uint32_t *p_data_address, uint32_t *p_metatile_table)
{
	uint32_t handler_record = 0;

	nearby_player = layer_render_records_ADDRESS;
	*p_sprite_flags = (*p_sprite_flags & ~0xFFu) | layer_control_flags;
	ground_distance_0_7 = *p_sprite_flags & 0x7Fu;
	handler_record = layer_render_records_ADDRESS;
	dispatch_layer_render(handler_record, p_tile_index, p_x_position, p_row_count, p_scroll_word, p_sprite_flags, p_tile_value, p_data_address, p_metatile_table);
}

/* Unused: Empty function that nothing calls. */
void empty_handler_before_flipped_layer_dispatch(void)
{
}

/* Layer B's step: loads the layer flags from the high nibble of layer_control_flags with the flipped bit
   set and calls dispatch_layer_render with the second handler record. */
void dispatch_layer_render_flipped(uint32_t *p_tile_index, uint32_t *p_x_position, uint32_t *p_row_count, uint32_t *p_scroll_word, uint32_t *p_sprite_flags, uint32_t *p_tile_value, uint32_t *p_data_address, uint32_t *p_metatile_table)
{
	uint32_t handler_record = 0;

	nearby_player = background_layer_b_handler_record_ADDRESS;
	*p_sprite_flags = (*p_sprite_flags & ~0xFFu) | layer_control_flags;
	*p_sprite_flags = (*p_sprite_flags & ~0xFFu) | ((uint8_t)*p_sprite_flags >> 4);
	ground_distance_0_7 = (uint8_t)(*p_sprite_flags | 0x80u);
	handler_record = background_layer_b_handler_record_ADDRESS;
	dispatch_layer_render(handler_record, p_tile_index, p_x_position, p_row_count, p_scroll_word, p_sprite_flags, p_tile_value, p_data_address, p_metatile_table);
}

/* Continues a layer's render sequence. Unless the step byte is 1, a layer whose speed is zero is marked
   done (step 2) and one whose scroll position moved to another 8-pixel tile column restarts through
   prepare_layer_render_state. Otherwise it dispatches the step byte through the step table (scroll
   render, sprite layer handler or nothing). */
void dispatch_layer_render(uint32_t handler_record, uint32_t *p_tile_index, uint32_t *p_x_position, uint32_t *p_row_count, uint32_t *p_scroll_word, uint32_t *p_sprite_flags, uint32_t *p_tile_value, uint32_t *p_data_address, uint32_t *p_metatile_table)
{
	uint16_t layer_scroll_x = 0;
	uint32_t done_step_pointer = 0, layer_dispatch_code = 0, step_counter_address = 0;

	step_counter_address = SCROLL_LAYER_RECORD(handler_record)->step_place;
	*p_tile_index = IN_PAGE(*p_tile_index, LAYER_STEP(step_counter_address)->step);
	if ((uint8_t)*p_tile_index != 1u)
	{
		if ((uint32_t)LAYER_SPEED(SCROLL_LAYER_RECORD(handler_record)->speed_place)->speed == 0u)
		{
			done_step_pointer = SCROLL_LAYER_RECORD(handler_record)->step_place;
			LAYER_STEP(done_step_pointer)->step = 2u;
			script_arguments = done_step_pointer;
			probe_x_0_7 = *p_tile_index;
			return;
		}
		*p_tile_index = LAYER_POSITION(SCROLL_LAYER_RECORD(handler_record)->previous_position_place)->pixels;
		layer_scroll_x = LAYER_POSITION(SCROLL_LAYER_RECORD(handler_record)->position_place)->pixels;
		probe_y_0_15 = layer_scroll_x;
		if (layer_scroll_x != *p_tile_index)
		{
			*p_tile_index = *p_tile_index >> 3;
			layer_scroll_x = layer_scroll_x >> 3;
			probe_y_0_15 = layer_scroll_x;
			if (layer_scroll_x != *p_tile_index)
			{
				*p_sprite_flags = (*p_sprite_flags & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
				prepare_layer_render_state(handler_record, p_tile_index, p_x_position, p_row_count, p_scroll_word, p_sprite_flags, p_tile_value, p_data_address, p_metatile_table);
				return;
			}
		}
		step_counter_address = SCROLL_LAYER_RECORD(handler_record)->step_place;
		*p_tile_index = IN_PAGE(*p_tile_index, LAYER_STEP(step_counter_address)->step);
	}
	*p_tile_index = (uint16_t)(int8_t)*p_tile_index;
	*p_tile_index = (uint16_t)(*p_tile_index << 2);
	layer_dispatch_code = TABLE32(code_table_04f51c, (uint32_t)(int16_t)*p_tile_index);
	switch (layer_dispatch_code)
	{
	case dispatch_scroll_render_ADDRESS:
		probe_x_0_7 = *p_tile_index;
		probe_x_8_15 = *p_tile_index;
		dispatch_scroll_render(handler_record, p_row_count, p_scroll_word, p_tile_value, p_data_address);
		return;
	case run_sprite_layer_handler_ADDRESS:
		stage_script_place = layer_dispatch_code;
		probe_x_0_7 = *p_tile_index;
		probe_x_8_15 = *p_tile_index;
		run_sprite_layer_handler(handler_record, p_row_count, p_scroll_word, p_sprite_flags, p_tile_value, p_data_address, p_metatile_table);
		return;
	case noop_layer_render_end_ADDRESS:
		script_arguments = step_counter_address;
		stage_script_place = layer_dispatch_code;
		probe_x_0_7 = *p_tile_index;
		probe_x_8_15 = *p_tile_index;
		noop_layer_render_end();
		return;
	}
}

/* Computes the background scroll, wide sprite scroll, and dispatches the layer render for the handler
   record. */
void prepare_layer_render_state(uint32_t handler_record, uint32_t *p_tile_index, uint32_t *p_x_position, uint32_t *p_y_offset, uint32_t *p_scroll_word, uint32_t *p_sprite_flags, uint32_t *p_scroll_flags, uint32_t *p_tile_value, uint32_t *p_data_address)
{
	uint32_t layer_dispatch_code = 0, layer_scroll_handler = 0, restored_handler_record = 0, saved_handler_record = 0, scroll_address = 0, step_counter_address = 0;
	uint32_t stack = 0, saved_sprite_flags = 0;

	LAYER_STEP(SCROLL_LAYER_RECORD(handler_record)->step_place)->step = 0u;
	saved_sprite_flags = *p_sprite_flags;
	stack = handler_record;
	layer_scroll_handler = SCROLL_LAYER_RECORD(handler_record)->update_routine;
	*p_data_address = SCROLL_LAYER_RECORD(handler_record)->data_place;
	scroll_address = mem_read32(*p_data_address);
	switch (layer_scroll_handler)
	{
	case compute_layer_a_background_scroll_ADDRESS:
		compute_layer_a_background_scroll(scroll_address, p_tile_index, p_x_position, p_scroll_flags);
		break;
	case compute_layer_b_background_scroll_ADDRESS:
		compute_layer_b_background_scroll(scroll_address, p_tile_index, p_x_position, p_scroll_flags);
		break;
	}
	saved_handler_record = stack;
	*p_tile_value = SCROLL_LAYER_RECORD(saved_handler_record)->locate_routine;
	stack = saved_handler_record;
	switch (*p_tile_value)
	{
	case locate_layer_a_column_strip_ADDRESS:
		*p_y_offset = locate_layer_a_column_strip(*p_y_offset);
		break;
	case locate_layer_b_column_strip_ADDRESS:
		*p_y_offset = locate_layer_b_column_strip(*p_y_offset);
		break;
	}
	*p_sprite_flags = saved_sprite_flags;
	ground_distance_0_7 = *p_sprite_flags;
	restored_handler_record = stack;
	step_counter_address = SCROLL_LAYER_RECORD(restored_handler_record)->step_place;
	*p_tile_index = IN_PAGE(*p_tile_index, LAYER_STEP(step_counter_address)->step);
	*p_tile_index = (uint16_t)(int8_t)*p_tile_index;
	*p_tile_index = (uint16_t)(*p_tile_index << 2);
	layer_dispatch_code = TABLE32(code_table_04f51c, (uint32_t)(int16_t)*p_tile_index);
	switch (layer_dispatch_code)
	{
	case dispatch_scroll_render_ADDRESS:
		probe_x_0_7 = *p_tile_index;
		probe_x_8_15 = *p_tile_index;
		dispatch_scroll_render(restored_handler_record, p_y_offset, p_scroll_word, p_scroll_flags, p_tile_value);
		return;
	case run_sprite_layer_handler_ADDRESS:
		stage_script_place = layer_dispatch_code;
		probe_x_0_7 = *p_tile_index;
		probe_x_8_15 = *p_tile_index;
		run_sprite_layer_handler(restored_handler_record, p_y_offset, p_scroll_word, p_sprite_flags, p_scroll_flags, p_tile_value, p_data_address);
		return;
	case noop_layer_render_end_ADDRESS:
		script_arguments = step_counter_address;
		stage_script_place = layer_dispatch_code;
		probe_x_0_7 = *p_tile_index;
		probe_x_8_15 = *p_tile_index;
		noop_layer_render_end();
		return;
	}
}

/* Dispatches a scroll layer render to draw_layer_a_column_strip or draw_layer_b_column_strip, then
   advances the step counter. */
void dispatch_scroll_render(uint32_t handler_record, uint32_t *p_row_count, uint32_t *p_scroll_word, uint32_t *p_tile_value, uint32_t *p_data_address)
{
	uint32_t page_byte_pointer = 0, scroll_layer_record = 0;
	uint32_t stack = 0;
	uint32_t jump_target = 0;

	stack = handler_record;
	jump_target = SCROLL_LAYER_RECORD(handler_record)->draw_routine;
	switch (jump_target)
	{
	case draw_layer_a_column_strip_ADDRESS:
		draw_layer_a_column_strip(p_row_count, p_scroll_word, p_tile_value, p_data_address);
		break;
	case draw_layer_b_column_strip_ADDRESS:
		draw_layer_b_column_strip(p_row_count, p_scroll_word, p_tile_value, p_data_address);
		break;
	}
	scroll_layer_record = stack;
	page_byte_pointer = SCROLL_LAYER_RECORD(scroll_layer_record)->step_place;
	LAYER_STEP(page_byte_pointer)->step++;
	script_arguments = page_byte_pointer;
	noop_layer_render_end();
}

/* When bit 7 of the layer flags is set it only sets the layer's step byte to 2; otherwise it calls
   fill_column_strip_attributes through the handler record (or noop_tile_map_handler when the layer has
   none) and advances the step byte. */
void run_sprite_layer_handler(uint32_t handler_object, uint32_t *p_count, uint32_t *p_count_2, uint32_t *p_tile_attributes, uint32_t *p_colour, uint32_t *p_map_entry, uint32_t *p_metatile_table)
{
	uint32_t done_step_pointer = 0, page_byte_pointer = 0, restored_handler_record = 0;
	uint32_t stack = 0;
	uint32_t jump_target = 0;

	if ((ground_distance_0_7 & 0x80u) != 0u)
	{
		done_step_pointer = SCROLL_LAYER_RECORD(handler_object)->step_place;
		LAYER_STEP(done_step_pointer)->step = 2u;
		script_arguments = done_step_pointer;
		return;
	}
	stack = handler_object;
	jump_target = SCROLL_LAYER_RECORD(handler_object)->fill_routine;
	switch (jump_target)
	{
	case fill_column_strip_attributes_ADDRESS:
		fill_column_strip_attributes(p_count, p_count_2, p_tile_attributes, p_colour, p_map_entry, p_metatile_table);
		break;
	case noop_tile_map_handler_ADDRESS:
		noop_tile_map_handler();
		break;
	}
	restored_handler_record = stack;
	page_byte_pointer = SCROLL_LAYER_RECORD(restored_handler_record)->step_place;
	LAYER_STEP(page_byte_pointer)->step++;
	script_arguments = page_byte_pointer;
	noop_layer_render_end();
}

/* Does nothing and returns at once. It is the empty entry of the layer step table and the call that ends
   each layer step. */
void noop_layer_render_end(void)
{
}

/* Sets camera_stop_pending, which becomes camera_stopped at the end of the frame so that the camera
   stops at its stop point. */
void set_camera_stop_pending(void)
{
	camera_stop_pending = 0x80u;
}

/* Clears camera_stop_pending so that the camera is not stopped at the end of the frame. */
void clear_camera_stop_pending(void)
{
	camera_stop_pending = 0u;
}

/* Tile probe with attribute mask 8: looks up the tile attributes at the scroll object's position through
   fetch_scroll_tile_line_simple and returns the hit in carry. */
void fetch_scroll_line_scroll_layer(uint8_t scroll_flags, uint32_t scroll_object, uint32_t *p_map_base, uint32_t *p_tile_index, uint32_t *p_tile_offset, uint32_t *p_scroll_offset, uint32_t *p_tile_position, uint32_t *p_tile_data_table, uint32_t *p_tile_pattern_table, uint32_t *p_carry)
{
	uint32_t scroll_offset = *p_scroll_offset;
	uint32_t ignored = 0;

	probe_y_0_15 = 8u;
	scroll_offset = (scroll_offset & ~0xFFu) | (fetch_x_offset_0_7 & 0xFFu);
	fetch_scroll_tile_line_simple(scroll_flags, scroll_object, &ignored, p_map_base, p_tile_index, p_tile_offset, &scroll_offset, p_tile_position, p_tile_data_table, p_tile_pattern_table, p_carry);
	*p_scroll_offset = (*p_scroll_offset & 0xFFFF0000u) | (scroll_offset & 0xFFFFu);
}

/* Tile probe with attribute mask 8 that also returns the zero, negative, overflow and carry results:
   looks up the tile attributes at the scroll object's position through fetch_scroll_tile_line. */
void fetch_scroll_line_full_scroll_layer(uint32_t scroll_object, uint32_t *p_scroll_flags, uint32_t *p_map_base, uint32_t *p_tile_index, uint32_t *p_tile_offset, uint32_t *p_scroll_offset, uint32_t *p_tile_position, uint32_t *p_tile_data_table, uint32_t *p_tile_pattern_table, uint32_t *p_tile_wrapped)
{
	uint32_t ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, tile_position_wrapped = 0;
	uint32_t ignored = 0;

	probe_y_0_15 = 8u;
	fetch_scroll_tile_line(scroll_object, p_scroll_flags, &ignored, p_map_base, p_tile_index, p_tile_offset, p_scroll_offset, p_tile_position, p_tile_data_table, p_tile_pattern_table, &ignored_2, &ignored_3, &ignored_4, p_tile_wrapped, &tile_position_wrapped);
}

/* Tile probe with attribute mask 16: looks up the tile attributes at the scroll object's position
   through fetch_scroll_tile_line_simple and returns the hit in carry. */
void fetch_scroll_line_map_layer(uint8_t scroll_flags, uint32_t scroll_object, uint32_t *p_map_base, uint32_t *p_tile_index, uint32_t *p_tile_offset, uint32_t *p_tile_line, uint32_t *p_scroll_offset, uint32_t *p_tile_position, uint32_t *p_tile_data_table, uint32_t *p_carry)
{
	uint32_t ignored = 0;

	probe_y_0_15 = 0x10u;
	fetch_scroll_tile_line_simple(scroll_flags, scroll_object, p_map_base, p_tile_index, p_tile_offset, p_tile_line, p_scroll_offset, p_tile_position, p_tile_data_table, &ignored, p_carry);
}

/* Tile probe with attribute mask 16 that also returns the zero, negative, overflow and carry results:
   looks up the tile attributes at the scroll object's position through fetch_scroll_tile_line. */
void fetch_scroll_line_full_map_layer(uint32_t scroll_flags, uint32_t scroll_object, uint32_t *p_map_base, uint32_t *p_tile_index, uint32_t *p_tile_offset, uint32_t *p_tile_line, uint32_t *p_scroll_offset, uint32_t *p_tile_position, uint32_t *p_tile_data_table, uint32_t *p_zero, uint32_t *p_negative, uint32_t *p_overflow, uint32_t *p_tile_wrapped, uint32_t *p_tile_position_wrapped)
{
	uint32_t scroll_offset = *p_scroll_offset;
	uint32_t ignored = 0;

	probe_y_0_15 = 0x10u;
	scroll_offset = (scroll_offset & ~0xFFu) | (fetch_x_offset_0_7 & 0xFFu);
	fetch_scroll_tile_line(scroll_object, &scroll_flags, p_map_base, p_tile_index, p_tile_offset, p_tile_line, &scroll_offset, p_tile_position, p_tile_data_table, &ignored, p_zero, p_negative, p_overflow, p_tile_wrapped, p_tile_position_wrapped);
	*p_scroll_offset = (*p_scroll_offset & 0xFFFF0000u) | (scroll_offset & 0xFFFFu);
}

/* Tile probe with attribute mask 32 that also returns the zero, negative, overflow and carry results:
   looks up the tile attributes at the scroll object's position through fetch_scroll_tile_line. */
void fetch_scroll_line_full(uint32_t scroll_flags, uint32_t scroll_object, uint32_t *p_map_base, uint32_t *p_tile_index, uint32_t *p_tile_offset, uint32_t *p_tile_line, uint32_t *p_tile_position, uint32_t *p_tile_data_table, uint32_t *p_tile_pattern_table, uint32_t *p_tile_wrapped)
{
	uint32_t ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, tile_position_wrapped = 0;
	uint32_t ignored = 0;

	probe_y_0_15 = 0x20u;
	fetch_scroll_tile_line(scroll_object, &scroll_flags, &ignored, p_map_base, p_tile_index, p_tile_offset, p_tile_line, p_tile_position, p_tile_data_table, p_tile_pattern_table, &ignored_2, &ignored_3, &ignored_4, p_tile_wrapped, &tile_position_wrapped);
}

/* Computes the scroll offset and tile position from the scroll object, then fetches the tile attributes
   for the current scroll line. */
void fetch_scroll_tile_line(uint32_t scroll_object, uint32_t *p_scroll_flags, uint32_t *p_map_base, uint32_t *p_tile_index, uint32_t *p_tile_offset, uint32_t *p_tile_line, uint32_t *p_scroll_offset, uint32_t *p_tile_position, uint32_t *p_tile_data_table, uint32_t *p_tile_pattern_table, uint32_t *p_zero, uint32_t *p_negative, uint32_t *p_overflow, uint32_t *p_tile_wrapped, uint32_t *p_tile_position_wrapped)
{
	uint32_t scroll_flags = *p_scroll_flags;
	uint32_t scroll_offset = *p_scroll_offset;
	uint32_t tile_position = *p_tile_position;
	uint8_t tile_mask = 0;

	scroll_flags = (uint8_t)(scroll_flags | 0x80u);
	scroll_offset = (uint16_t)(scroll_offset + OBJECT(scroll_object)->x - 0x60u);
	fetch_x_offset_0_7 = scroll_offset;
	tile_position = (uint16_t)(tile_position + OBJECT(scroll_object)->y);
	tile_mask = probe_y_0_15 & 0xFFu;
	fetch_scroll_tile_attributes(tile_mask, &scroll_flags, p_map_base, p_tile_index, p_tile_offset, p_tile_line, &scroll_offset, &tile_position, p_tile_data_table, p_tile_pattern_table, p_zero, p_negative, p_overflow, p_tile_wrapped, p_tile_position_wrapped);
	*p_scroll_flags = (*p_scroll_flags & 0xFFFFFF00u) | (scroll_flags & 0xFFu);
	*p_scroll_offset = (*p_scroll_offset & 0xFFFF0000u) | (scroll_offset & 0xFFFFu);
	*p_tile_position = (*p_tile_position & 0xFFFF0000u) | (tile_position & 0xFFFFu);
}

/* Tile probe with attribute mask 32: looks up the tile attributes at the scroll object's position
   through fetch_scroll_tile_line_simple and returns the hit in carry. */
void fetch_scroll_line_simple(uint8_t scroll_flags, uint32_t tile_position, uint32_t scroll_object, uint32_t *p_map_base, uint32_t *p_tile_index, uint32_t *p_tile_offset, uint32_t *p_tile_line, uint32_t *p_scroll_offset, uint32_t *p_tile_data_table, uint32_t *p_carry)
{
	uint32_t ignored = 0;

	probe_y_0_15 = 0x20u;
	fetch_scroll_tile_line_simple(scroll_flags, scroll_object, p_map_base, p_tile_index, p_tile_offset, p_tile_line, p_scroll_offset, &tile_position, p_tile_data_table, &ignored, p_carry);
}

/* Computes the scroll offset and tile position from the scroll object and fetches the tile attributes
   for the current line. */
void fetch_scroll_tile_line_simple(uint32_t scroll_flags, uint32_t scroll_object, uint32_t *p_map_base, uint32_t *p_tile_index, uint32_t *p_tile_offset, uint32_t *p_tile_line, uint32_t *p_scroll_offset, uint32_t *p_tile_position, uint32_t *p_tile_data_table, uint32_t *p_tile_pattern_table, uint32_t *p_carry)
{
	uint32_t scroll_offset = *p_scroll_offset;
	uint32_t tile_position = *p_tile_position;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;
	uint8_t tile_mask = 0;

	scroll_offset = (uint16_t)(scroll_offset + OBJECT(scroll_object)->x - 0x60u);
	fetch_x_offset_0_7 = scroll_offset;
	tile_position = (uint16_t)(tile_position + OBJECT(scroll_object)->y);
	tile_mask = probe_y_0_15 & 0xFFu;
	fetch_scroll_tile_attributes(tile_mask, &scroll_flags, p_map_base, p_tile_index, p_tile_offset, p_tile_line, &scroll_offset, &tile_position, p_tile_data_table, p_tile_pattern_table, &ignored, &ignored_2, &ignored_3, p_carry, &ignored_4);
	*p_scroll_offset = (*p_scroll_offset & 0xFFFF0000u) | (scroll_offset & 0xFFFFu);
	*p_tile_position = (*p_tile_position & 0xFFFF0000u) | (tile_position & 0xFFFFu);
}

/* Fetches the tile attributes for the current scroll position by adjusting the scroll, looking up the
   metatile and tile pattern, and storing the result in the tile cache registers. */
void fetch_scroll_tile_attributes(uint8_t tile_mask, uint32_t *p_scroll_flags, uint32_t *p_map_base, uint32_t *p_tile_index, uint32_t *p_tile_offset, uint32_t *p_tile_line, uint32_t *p_scroll_speed, uint32_t *p_scroll_offset, uint32_t *p_tile_data_table, uint32_t *p_tile_pattern_table, uint32_t *p_zero, uint32_t *p_negative, uint32_t *p_overflow, uint32_t *p_carry, uint32_t *p_extend)
{
	uint32_t scroll_flags = *p_scroll_flags;
	uint16_t scroll_speed = (uint16_t)*p_scroll_speed;
	uint32_t scroll_offset = *p_scroll_offset;
	uint8_t subtile_column = 0;
	uint16_t attribute_table_base = 0, subtile_row = 0;
	uint32_t attribute_pointer = 0, protection_data_address = 0;
	uint32_t stack = 0;
	uint8_t masked_attribute = 0, masked_next_attribute = 0, attribute_minus_two = 0;
	uint16_t pixels_to_previous_tile = 0, pixels_to_next_tile = 0, adjusted_scroll_x = 0;

	scroll_speed = (scroll_speed & ~0xFFu) | (fetch_x_offset_0_7 & 0xFFu);
	tile_fetch_step = scroll_speed;
	tile_fetch_offset = scroll_offset;
	if (stage_number != 1u || (scroll_flags & 1u) == 0u)
	{
		set_scroll_layer_parameters(&scroll_flags, p_tile_index, p_tile_offset, p_tile_line, p_tile_data_table, p_tile_pattern_table);
		tile_fetch_line = *p_tile_line;
		*p_map_base = LINKED(*p_map_base, second_probe_x_0_15 & 0xFFFFu);
		scroll_speed = (scroll_speed & ~0xFFu) | (fetch_x_offset_0_7 & 0xFFu);
		adjust_scroll_position(*p_map_base, scroll_speed, &scroll_flags, p_tile_index, p_tile_offset, p_tile_line, &scroll_offset);
		if ((scroll_flags & 0x40u) == 0u)
		{
			*p_tile_offset = LINKED(*p_tile_offset, (uint16_t)(0u - *p_tile_offset));
			*p_tile_line = (*p_tile_line & ~0xFFFFu) | (uint16_t)(*p_tile_line - 0x100u);
			*p_tile_line = (*p_tile_line & ~0xFFFFu) | (uint16_t)(*p_tile_line + *p_tile_offset);
			scroll_offset = (uint16_t)(scroll_offset + *p_tile_line);
			*p_tile_line = (*p_tile_line & ~0xFFFFu) | map_lookup_x;
			map_lookup_x = scroll_offset + *p_tile_line;
			protection_data_address = 0x106800u + (int16_t)io_read16(PROTECTION_1C0800);
			script_arguments = protection_data_address;
			*p_tile_offset = IN_PAGE(*p_tile_offset, mem_read8(protection_data_address));
		}
		else if ((scroll_flags & 0x20u) == 0u)
		{
			*p_map_base = ((uint16_t)*p_tile_index >> 3) & 3u;
			second_probe_x_0_15 = *p_map_base;
			*p_tile_index = LINKED(*p_tile_index, (uint16_t)*p_tile_index >> 5);
			*p_tile_line = ((uint16_t)*p_tile_offset >> 3) & 3u;
			*p_tile_offset = (uint16_t)*p_tile_offset >> 5;
			subtile_column = *p_tile_offset;
			*p_tile_offset = (*p_tile_offset >> 3) * ((uint16_t)scroll_offset >> 8);
			if ((scroll_flags & 4u) != 0u)
			{
				stack = *p_tile_index;
				*p_tile_offset = mem_read8(*p_tile_pattern_table + (int16_t)(((uint16_t)*p_tile_index >> 3) + *p_tile_offset));
				*p_tile_offset = (uint16_t)(*p_tile_offset - 1u);
				*p_tile_index = stack & ~0xFFF8u;
			}
			*p_tile_index = LINKED(*p_tile_index, (uint16_t)(*p_tile_index << 3));
			*p_tile_offset = (uint16_t)(*p_tile_offset << 6);
			*p_tile_offset = (uint16_t)(*p_tile_offset + (subtile_column & 7u));
			*p_tile_index = LINKED(*p_tile_index, (uint16_t)(*p_tile_index + *p_tile_offset));
			*p_tile_index = LINKED(*p_tile_index, (uint16_t)(*p_tile_index << 1));
			*p_tile_offset = mem_read16(*p_tile_data_table + (int16_t)*p_tile_index);
			*p_tile_index = LINKED(*p_tile_index, *p_tile_offset) << 7;
			*p_tile_index = (*p_tile_index << 16) | (*p_tile_index >> 16);
			*p_tile_index = LINKED(*p_tile_index, *p_tile_index & 0x7Fu);
			*p_tile_index = LINKED(*p_tile_index, (uint16_t)(*p_tile_index << 4));
			scroll_speed = (uint16_t)(*p_map_base << 2);
			fetch_x_offset_0_7 = scroll_speed;
			*p_tile_index = LINKED(*p_tile_index, (uint16_t)(*p_tile_index + scroll_speed));
			*p_tile_index = LINKED(*p_tile_index, (uint16_t)(*p_tile_index + *p_tile_line));
			*p_tile_offset = IN_PAGE(*p_tile_offset, metatile_attributes_05e1da[(uint16_t)*p_tile_index]);
		}
		attribute_table_base = 0xE9DAu;
		*p_tile_offset = LINKED(*p_tile_offset, *p_tile_offset & 0xFFu);
		*p_tile_offset = LINKED(*p_tile_offset, (uint16_t)(*p_tile_offset << 1));
		*p_tile_offset = LINKED(*p_tile_offset, attribute_words_05e9da[(uint16_t)*p_tile_offset / 2u]);
		*p_tile_index = LINKED(*p_tile_index, (uint16_t)*p_tile_offset);
		*p_tile_line = (*p_tile_line & ~0xFFFFu) | (uint16_t)*p_tile_offset;
		*p_tile_line = *p_tile_line & ~0xFFF8u;
		*p_tile_index = LINKED(*p_tile_index, (uint16_t)(*p_tile_index << 2));
		*p_tile_index = LINKED(*p_tile_index, *p_tile_index & 0xF00u);
		*p_tile_index = LINKED(*p_tile_index, (uint16_t)(*p_tile_index | *p_tile_line));
		subtile_row = (tile_fetch_offset + tile_fetch_line) & 7u;
		masked_attribute = *p_tile_offset & tile_mask;
		*p_tile_offset = IN_PAGE(*p_tile_offset, masked_attribute);
		if (masked_attribute == 0u)
		{
			pixels_to_previous_tile = 0u - subtile_row;
			*p_overflow = 0u - subtile_row != (uint32_t)(int16_t)(0u - subtile_row);
			*p_negative = pixels_to_previous_tile >> 15;
			*p_zero = pixels_to_previous_tile == 0u;
			scroll_offset = pixels_to_previous_tile;
			*p_extend = 0u;
			*p_carry = 0u;
			tile_ram_cursor = attribute_table_base;
			probe_tile_number_8_15 = *p_tile_index;
			probe_tile_kind_0_15 = *p_tile_offset;
			ground_distance_0_7 = *p_tile_line;
		}
		else
		{
			pixels_to_next_tile = subtile_row ^ 7u;
			*p_negative = pixels_to_next_tile >> 15;
			*p_overflow = 0u;
			scroll_offset = pixels_to_next_tile;
			*p_zero = (scroll_flags & 0x10u) == 0u;
			if ((scroll_flags & 0x10u) != 0u)
			{
				*p_zero = (scroll_flags & 0x40u) == 0u;
				if ((scroll_flags & 0x40u) == 0u)
				{
					*p_tile_offset = LINKED(*p_tile_offset, (uint16_t)*p_tile_index);
					*p_tile_offset = (*p_tile_offset & ~0xFFu) | (uint8_t)(*p_tile_offset - 1u);
					if ((uint8_t)*p_tile_offset < 2u)
					{
						*p_map_base = LINKED(*p_map_base, (uint16_t)(layer_a_x >> 16u));
						*p_map_base = LINKED(*p_map_base, (uint16_t)(*p_map_base + tile_fetch_step));
						*p_map_base = LINKED(*p_map_base, *p_map_base & 7u);
						if ((uint8_t)*p_tile_offset != 0u)
							*p_map_base = LINKED(*p_map_base, (uint16_t)(*p_map_base ^ 7u));
						*p_map_base = LINKED(*p_map_base, (uint16_t)(*p_map_base - 8u));
						second_probe_x_0_15 = *p_map_base;
						adjusted_scroll_x = scroll_offset + *p_map_base;
						*p_overflow = scroll_offset + (int16_t)*p_map_base != (uint32_t)(int16_t)(scroll_offset + *p_map_base);
						*p_negative = adjusted_scroll_x >> 15;
						*p_zero = adjusted_scroll_x == 0u;
						scroll_offset = adjusted_scroll_x;
					}
					else
					{
						attribute_pointer = script_arguments - 0x40u;
						script_arguments = attribute_pointer;
						if (attribute_pointer < 0x106800u)
						{
							attribute_pointer = attribute_pointer - 0x106800u + input_log_p1_ADDRESS;
							script_arguments = attribute_pointer;
						}
						*p_map_base = IN_PAGE(*p_map_base, mem_read8(attribute_pointer));
						attribute_table_base = 0xE9DAu;
						*p_map_base = LINKED(*p_map_base, *p_map_base & 0xFFu);
						*p_map_base = LINKED(*p_map_base, (uint16_t)(*p_map_base << 1));
						*p_map_base = LINKED(*p_map_base, attribute_words_05e9da[(uint16_t)*p_map_base / 2u]);
						*p_tile_offset = LINKED(*p_tile_offset, (uint16_t)*p_map_base);
						masked_next_attribute = *p_map_base & tile_mask;
						*p_negative = masked_next_attribute >> 7;
						*p_zero = masked_next_attribute == 0u;
						*p_overflow = 0u;
						second_probe_x_0_15 = IN_PAGE(*p_map_base, masked_next_attribute);
						if (masked_next_attribute != 0u)
						{
							*p_map_base = LINKED(*p_map_base, (uint16_t)*p_tile_offset);
							second_probe_x_0_15 = *p_map_base;
							*p_tile_offset = LINKED(*p_tile_offset, *p_tile_offset & 7u);
							*p_tile_offset = (*p_tile_offset & ~0xFFu) | (uint8_t)(*p_tile_offset - 1u);
							attribute_minus_two = *p_tile_offset - 2u;
							*p_overflow = (int8_t)*p_tile_offset - 2u != (uint32_t)(int8_t)(*p_tile_offset - 2u);
							*p_negative = attribute_minus_two >> 7;
							*p_zero = attribute_minus_two == 0u;
							if ((uint8_t)*p_tile_offset < 2u)
							{
								*p_tile_index = LINKED(*p_tile_index, *p_tile_index & 0xFC00u);
								*p_tile_index = LINKED(*p_tile_index, (uint16_t)(*p_tile_index | *p_tile_offset));
								*p_tile_index = (*p_tile_index & ~0xFFu) | (uint8_t)(*p_tile_index + 1u);
								*p_map_base = LINKED(*p_map_base, (uint16_t)(*p_map_base << 2));
								*p_map_base = LINKED(*p_map_base, *p_map_base & 0xF00u);
								*p_tile_index = LINKED(*p_tile_index, (uint16_t)(*p_tile_index | *p_map_base));
								scroll_offset = (uint16_t)(scroll_offset + 8u);
								*p_map_base = LINKED(*p_map_base, (uint16_t)(layer_a_x >> 16u));
								*p_map_base = LINKED(*p_map_base, (uint16_t)(*p_map_base + tile_fetch_step));
								*p_map_base = LINKED(*p_map_base, *p_map_base & 7u);
								if ((uint8_t)*p_tile_offset != 0u)
									*p_map_base = LINKED(*p_map_base, (uint16_t)(*p_map_base ^ 7u));
								*p_map_base = LINKED(*p_map_base, (uint16_t)(*p_map_base - 8u));
								second_probe_x_0_15 = *p_map_base;
								adjusted_scroll_x = scroll_offset + *p_map_base;
								*p_overflow = scroll_offset + (int16_t)*p_map_base != (uint32_t)(int16_t)(scroll_offset + *p_map_base);
								*p_negative = adjusted_scroll_x >> 15;
								*p_zero = adjusted_scroll_x == 0u;
								scroll_offset = adjusted_scroll_x;
							}
						}
					}
				}
			}
			*p_extend = 1u;
			*p_carry = 1u;
			tile_ram_cursor = attribute_table_base;
			probe_tile_number_8_15 = *p_tile_index;
			probe_tile_kind_0_15 = *p_tile_offset;
			ground_distance_0_7 = *p_tile_line;
		}
	}
	else
	{
		*p_negative = 0u;
		*p_zero = 0u == 0u;
		*p_overflow = 0u;
		*p_tile_index = 0u;
		probe_tile_number_8_15 = 0u;
		*p_extend = 1u;
		*p_carry = 1u;
	}
	*p_scroll_flags = (*p_scroll_flags & 0xFFFFFF00u) | (scroll_flags & 0xFFu);
	*p_scroll_speed = (*p_scroll_speed & 0xFFFF0000u) | scroll_speed;
	*p_scroll_offset = (*p_scroll_offset & 0xFFFF0000u) | (scroll_offset & 0xFFFFu);
}

/* Sets scroll layer parameters (scroll positions, tile and palette bases, map data) from the active
   configuration selected by the flag bit. */
void set_scroll_layer_parameters(uint32_t *p_flags, uint32_t *p_map_base, uint32_t *p_scroll_x, uint32_t *p_scroll_y, uint32_t *p_tile_base, uint32_t *p_palette_base)
{
	uint32_t flags = *p_flags;
	uint8_t low_byte = 0;
	uint16_t map_base = 0;

	if ((flags & 1u) != 0u)
	{
		*p_scroll_x = (*p_scroll_x & ~0xFFu) | layer_control_flags;
		*p_scroll_x = (*p_scroll_x & ~0xFFu) | ((uint8_t)*p_scroll_x >> 4);
		*p_scroll_x = *p_scroll_x & ~0xF9u;
		*p_scroll_x = *p_scroll_x | 0x80u;
		flags = combine_byte_pair(flags, *p_scroll_x);
		*p_scroll_x = (*p_scroll_x & ~0xFFFFu) | (uint16_t)(layer_b_x >> 16u);
		if ((int16_t)(uint16_t)(layer_b_scroll_x >> 16u) < 0)
			*p_scroll_x += 0xFF00u;
		*p_scroll_x = (*p_scroll_x << 16) | (*p_scroll_x >> 16);
		*p_scroll_y = (*p_scroll_y & ~0xFFFFu) | (uint16_t)(layer_b_y >> 16u);
		if ((int16_t)(uint16_t)(layer_b_scroll_y >> 16u) < 0)
			*p_scroll_y += 0xFF00u;
		*p_scroll_y = (*p_scroll_y << 16) | (*p_scroll_y >> 16);
		second_probe_x_0_15 = layer_b_tile_setting;
		map_base = layer_b_map_rows;
		*p_tile_base = layer_b_tile_base;
		*p_palette_base = layer_b_palette_base;
		active_wrap_one = layer_b_wrap_one;
		active_wrap_two = layer_b_wrap_two;
		active_wrap_three = layer_b_wrap_three;
		active_wrap_four = layer_b_wrap_four;
	}
	else
	{
		low_byte = layer_control_flags & 6u;
		flags = combine_byte_pair(flags, low_byte);
		*p_scroll_x = layer_a_x;
		if ((int16_t)(((uint32_t)layer_a_scroll_x_high << 8u) | layer_a_scroll_x_low) < 0)
			*p_scroll_x += 0xFF00u;
		*p_scroll_x = (*p_scroll_x << 16) | (*p_scroll_x >> 16);
		*p_scroll_y = layer_a_y;
		if ((int16_t)(uint16_t)(layer_a_scroll_y >> 16u) < 0)
			*p_scroll_y += 0xFF00u;
		*p_scroll_y = (*p_scroll_y << 16) | (*p_scroll_y >> 16);
		second_probe_x_0_15 = layer_a_tile_setting;
		map_base = AT16(layer_a_map_rows, -1);
		*p_tile_base = layer_a_tile_base;
		*p_palette_base = layer_a_palette_base;
		active_wrap_one = layer_a_wrap_one;
		active_wrap_two = layer_a_wrap_two;
		active_wrap_three = layer_a_wrap_three;
		active_wrap_four = layer_a_wrap_four;
	}
	*p_flags = (*p_flags & 0xFFFFFF00u) | (flags & 0xFFu);
	*p_map_base = (*p_map_base & 0xFFFF0000u) | map_base;
}

/* Shifts the low byte of the value right by three and ORs the given byte into it, returning the result;
   set_scroll_layer_parameters uses it to build a scroll layer's flag byte. */
uint32_t combine_byte_pair(uint32_t value, uint8_t low_byte)
{
	value = (value & ~0xFFu) | ((uint8_t)value >> 3);
	value = value | low_byte;
	return value;
}

/* Adjusts the scroll position by the speed, wrapping the map base and tile index when the offset goes
   out of range. */
void adjust_scroll_position(uint16_t screen_width, uint16_t scroll_speed, uint32_t *p_flags, uint32_t *p_map_base, uint32_t *p_scroll_x, uint32_t *p_scroll_y, uint32_t *p_new_offset)
{
	uint32_t flags = *p_flags;
	uint32_t map_base = *p_map_base;
	uint32_t scroll_x = *p_scroll_x;
	uint32_t scroll_y = *p_scroll_y;
	uint32_t carry = 0;
	uint8_t left_wrap_tile_index = 0, right_wrap_tile_index = 0;

	set_screen_offset(scroll_x, scroll_y, scroll_speed, &flags, p_new_offset, &carry);
	if (carry)
	{
		subtract_and_check_range(&flags, &map_base, &scroll_x, &scroll_y, p_new_offset, &carry);
		if (carry == 0u)
		{
			scroll_x = (uint16_t)(scroll_x - 0x160u + scroll_speed);
			if ((int16_t)scroll_x < 0)
			{
				left_wrap_tile_index = active_wrap_four;
				scroll_x = (scroll_x & ~0xFFu) | left_wrap_tile_index;
				if (left_wrap_tile_index == 0u)
				{
					map_base = (map_base & ~0xFFu) | (uint8_t)scroll_x;
					flags = (uint8_t)(flags | 0x20u);
				}
				else
					scroll_x = 0u;
			}
			else if (screen_width <= scroll_x)
			{
				right_wrap_tile_index = active_wrap_three;
				scroll_x = (scroll_x & ~0xFFu) | right_wrap_tile_index;
				if (right_wrap_tile_index == 0u)
				{
					map_base = (map_base & ~0xFFu) | (uint8_t)scroll_x;
					flags = (uint8_t)(flags | 0x20u);
				}
				else
					scroll_x = (uint16_t)(screen_width - 8u);
			}
		}
	}
	*p_flags = (*p_flags & 0xFFFFFF00u) | (flags & 0xFFu);
	*p_map_base = (*p_map_base & 0xFFFF0000u) | (map_base & 0xFFFFu);
	*p_scroll_x = (*p_scroll_x & 0xFFFF0000u) | (scroll_x & 0xFFFFu);
	*p_scroll_y = (*p_scroll_y & 0xFFFF0000u) | (scroll_y & 0xFFFFu);
}

/* Range check for the tile lookup: when the position is negative or beyond the limit it loads the
   layer's active wrap limit byte, sets bit 5 of the flags and sets the carry. */
void subtract_and_check_range(uint32_t *p_flags, uint32_t *p_low_result, uint32_t *p_low_byte, uint32_t *p_difference, uint32_t *p_old_value, uint32_t *p_carry)
{
	uint8_t flags = (uint8_t)*p_flags;
	uint16_t low_result = (uint16_t)*p_low_result;
	uint8_t low_byte = (uint8_t)*p_low_byte;
	uint16_t difference = (uint16_t)*p_difference;
	uint16_t old_value = (uint16_t)*p_old_value;
	uint16_t adjusted_low_result = 0;

	difference = (uint16_t)(difference - 0xF8u + old_value);
	old_value = low_result;
	if ((int16_t)difference < 0)
	{
		low_byte = active_wrap_two;
		low_result = (low_result & ~0xFFu) | low_byte;
		flags |= 0x20u;
		*p_carry = 1u;
	}
	else
	{
		adjusted_low_result = low_result - 0x21u;
		*p_carry = adjusted_low_result < difference;
		low_result = (uint16_t)(adjusted_low_result - difference);
		if (adjusted_low_result < difference)
		{
			low_byte = active_wrap_one;
			low_result = (low_result & ~0xFFu) | low_byte;
			flags |= 0x20u;
			*p_carry = 1u;
		}
	}
	*p_flags = (*p_flags & 0xFFFFFF00u) | flags;
	*p_low_result = (*p_low_result & 0xFFFF0000u) | low_result;
	*p_low_byte = (*p_low_byte & 0xFFFFFF00u) | low_byte;
	*p_difference = (*p_difference & 0xFFFF0000u) | difference;
	*p_old_value = (*p_old_value & 0xFFFF0000u) | old_value;
}

/* Stores screen offset values and sets a flag byte when the offset exceeds a threshold or a scroll
   position is too large. */
void set_screen_offset(uint16_t x_value, uint16_t y_value, uint16_t scroll_pos, uint32_t *p_flags, uint32_t *p_new_offset, uint32_t *p_carry)
{
	uint8_t flags = (uint8_t)*p_flags;
	uint16_t new_offset = (uint16_t)*p_new_offset;

	map_lookup_x = x_value;
	protection_argument = y_value;
	new_offset -= 0x10u;
	if ((flags & 0x80u) != 0u)
	{
		map_lookup_scroll = scroll_pos;
		map_lookup_y = new_offset;
		protection_command = 0x8ABCu;
		flags |= 0x40u;
		*p_carry = 1u;
	}
	else
	{
		map_lookup_scroll = scroll_pos;
		if (new_offset >= 0xE0u)
		{
			map_lookup_y = new_offset;
			protection_command = 0x8ABCu;
			flags |= 0x40u;
			*p_carry = 1u;
		}
		else
		{
			map_lookup_y = new_offset;
			if (scroll_pos >= 0x160u)
			{
				protection_command = 0x8ABCu;
				flags |= 0x40u;
				*p_carry = 1u;
			}
			else
			{
				protection_command = 0x8ABCu;
				*p_carry = 0u;
			}
		}
	}
	*p_flags = (*p_flags & 0xFFFFFF00u) | flags;
	*p_new_offset = (*p_new_offset & 0xFFFF0000u) | new_offset;
}

/* Stage 6 only: turns the object's position into layer A map coordinates and, inside a fixed area,
   returns a tile value that marks which zone it is in, with carry set; in any other stage it just clears
   carry. */
void check_screen_boundary(uint32_t object, uint32_t *p_tile_value, uint32_t *p_threshold, uint32_t *p_screen_y, uint32_t *p_offset, uint32_t *p_inside_zone)
{
	uint16_t threshold = (uint16_t)*p_threshold;
	uint16_t screen_y = (uint16_t)*p_screen_y;
	uint16_t offset = (uint16_t)*p_offset;
	uint16_t layer_a_scroll_offset = 0;

	*p_tile_value = 0u;
	if (stage_number != 6u)
		*p_inside_zone = 0u;
	else
	{
		layer_a_scroll_offset = (uint16_t)((uint16_t)(layer_a_x >> 16u) - 0x160u);
		screen_y = (uint16_t)((fetch_x_offset_0_7 & 0xFFu) + OBJECT(object)->x - 0x60u + layer_a_scroll_offset);
		*p_inside_zone = screen_y < 0x24C0u;
		if (screen_y < 0x24C0u)
		{
			if (screen_y < 0x2000u)
				*p_tile_value = 0x100u;
			offset += OBJECT(object)->y;
			*p_inside_zone = offset < 0x58u;
			if (offset < 0x58u)
			{
				threshold = 0x2420u;
				ground_distance_0_7 = 0x2420u;
				if (offset < 0x40u)
				{
					threshold += 0x10u;
					ground_distance_0_7 = threshold;
					if (offset < 0x30u)
					{
						threshold += 0x20u;
						ground_distance_0_7 = threshold;
					}
				}
				*p_inside_zone = screen_y < threshold;
				if (screen_y < threshold)
				{
					*p_tile_value |= (uint8_t)(*p_tile_value + 4u);
					*p_inside_zone = 1u;
				}
			}
		}
		probe_tile_kind_0_15 = layer_a_scroll_offset;
		fetch_x_offset_0_7 = screen_y;
	}
	*p_threshold = (*p_threshold & 0xFFFF0000u) | threshold;
	*p_screen_y = (*p_screen_y & 0xFFFF0000u) | screen_y;
	*p_offset = (*p_offset & 0xFFFF0000u) | offset;
}

/* Sets the layer priorities, clears the scroll tile RAM, initialises the scroll state, loads display
   commands from the protection maps, and fills tile RAM with a colour pattern. */
void init_scroll_layer_display(uint16_t row_count, uint32_t *p_scroll_index, uint32_t *p_tile_data, uint32_t *p_tile_pattern)
{
	uint16_t command_offset = 0;
	uint32_t command_source = 0, command_stream = 0, first_command_stream = 0, ignored = 0;
	uint32_t stack = 0, saved_command_stream = 0;

	io_write8(PRIORITY_5C0709, 0x34u);
	io_write8(PRIORITY_5C0707, 0x2Cu);
	io_write8(TILES_603B00, 0x10u);
	io_write8(TILES_603E00, 0x32u);
	io_write8(PRIORITY_5C0713, 4u);
	io_write8(PRIORITY_5C0715, 0x25u);
	stack = row_count;
	clear_scroll_layer_tiles(row_count);
	init_scroll_state(p_scroll_index, &ignored);
	protection_argument = stack;
	protection_command = 0x6003u;
	command_offset = io_read16(PROTECTION_1C0800) * 0xCu;
	stack = protection_maps_ADDRESS + (int16_t)command_offset;
	clear_tile_ram_region(command_offset);
	command_source = stack;
	first_command_stream = PROTECTION_MAP_SET(command_source)->text_layer_map;
	command_source += 4u;
	*p_tile_data = PROTECTION_MAP_SET(command_source - 0x4u)->layer_a_map;
	command_stream = PROTECTION_MAP_SET(command_source - 0x4u)->layer_b_map;
	saved_command_stream = first_command_stream;
	stack = *p_tile_data;
	dispatch_display_command(command_stream);
	command_stream = saved_command_stream;
	dispatch_display_command(command_stream);
	command_stream = stack;
	dispatch_display_command(command_stream);
	*p_tile_pattern = init_tile_ram_pattern();
	screen_building = 0u;
}

/* Fills the entire sprite RAM with zeros, clearing all sprites on screen. */
void clear_all_sprite_ram(void)
{
	uint16_t count = 0;
	uint32_t sprite_ram_address = 0, zero_data = 0;
	uint16_t remaining = 0;

	sprite_ram_address = SPRITE_RAM;
	count = 0xFFFu;
	zero_data = 0u;
	do
	{
		mem_write32(sprite_ram_address, zero_data);
		remaining = count - 1u;
		count = remaining;
		sprite_ram_address += 4u;
	} while (remaining != 0xFFFFu);
	fetch_x_offset_0_7 = count;
}

/* Initializes a wave stage scene by loading object data from a table, setting scroll layers and
   priorities, processing display commands, and dispatching the scene setup routine. */
void setup_wave_stage_scene(uint16_t wave_count, uint32_t *p_scroll_accumulators, uint32_t *p_fill_mask, uint32_t *p_command_stream)
{
	uint8_t layer_a_priority_flag = 0, layer_b_priority = 0, layer_priority_byte = 0;
	uint16_t layer_b_priority_flag = 0;
	uint32_t command_stream = 0, data_read_ptr = 0, first_command_stream = 0, ignored = 0, ignored_2 = 0;
	uint32_t scene_routine_slot = 0, stack = 0, saved_layer_b_priority_flag = 0, saved_layer_a_priority_flag = 0;
	uint32_t jump_target = 0;

	scene_routine_slot = wave_count;
	if (wave_count != 0x13u)
		clear_all_sprite_ram();
	clear_scroll_layer_tiles(wave_count);
	init_scroll_state(&ignored, &ignored_2);
	second_probe_x_0_15 = 0u;
	stop_screen_shake();
	layer_a_x &= 0xFFFF0000u;
	layer_b_x &= 0xFFFF0000u;
	layer_a_base_y &= 0xFFFF0000u;
	layer_b_base_y &= 0xFFFF0000u;
	layer_a_speed_x = 0;
	layer_b_speed_x = 0;
	layer_a_speed_y = 0;
	layer_b_speed_y = 0u;
	protection_argument = scene_routine_slot;
	protection_command = 0x6004u;
	data_read_ptr = 0x5A938u + (int16_t)(io_read16(PROTECTION_1C0800) * 0x18u);
	layer_a_x = (layer_a_x & 0xFFFFu) | ((PROTECTION_RECORD(data_read_ptr)->layer_a_x_start & 0xFFFFu) << 16u);
	data_read_ptr += 2u;
	layer_b_x = (layer_b_x & 0xFFFFu) | ((PROTECTION_RECORD(data_read_ptr - 0x2u)->layer_b_x_start & 0xFFFFu) << 16u);
	data_read_ptr += 2u;
	layer_a_base_y = (layer_a_base_y & 0xFFFFu) | ((PROTECTION_RECORD(data_read_ptr - 0x4u)->layer_a_y_start & 0xFFFFu) << 16u);
	data_read_ptr += 2u;
	layer_b_base_y = (layer_b_base_y & 0xFFFFu) | ((PROTECTION_RECORD(data_read_ptr - 0x6u)->layer_b_y_start & 0xFFFFu) << 16u);
	data_read_ptr += 2u;
	layer_priority_byte = PROTECTION_RECORD(data_read_ptr - 0x8u)->layer_a_priority;
	layer_a_priority_flag = layer_priority_byte & 0x80u;
	io_write8(PRIORITY_5C0709, layer_priority_byte & 0x7Fu);
	data_read_ptr++;
	layer_b_priority = PROTECTION_RECORD(data_read_ptr - 0x9u)->layer_b_priority;
	layer_b_priority_flag = layer_b_priority & 0x80u;
	second_probe_x_0_15 = (second_probe_x_0_15 & ~0xFFu) | layer_b_priority_flag;
	io_write8(PRIORITY_5C0707, layer_b_priority & 0x7Fu);
	data_read_ptr++;
	io_write8(TILES_603B00, PROTECTION_RECORD(data_read_ptr - 0xAu)->tile_bank_first);
	data_read_ptr++;
	io_write8(TILES_603E00, PROTECTION_RECORD(data_read_ptr - 0xBu)->tile_bank_second);
	data_read_ptr++;
	first_command_stream = PROTECTION_RECORD(data_read_ptr - 0xCu)->first_map;
	tile_ram_cursor = first_command_stream;
	data_read_ptr += 4u;
	*p_fill_mask = PROTECTION_RECORD(data_read_ptr - 0x10u)->second_map;
	saved_layer_a_priority_flag = layer_a_priority_flag;
	layer_b_priority_flag |= second_probe_x_0_15 & 0xFF00u;
	saved_layer_b_priority_flag = layer_b_priority_flag;
	stack = *p_fill_mask;
	scene_routine_slot = data_read_ptr + 4u;
	*p_scroll_accumulators = update_scroll_accumulators();
	io_write8(TILES_603402, layer_a_scroll_x_high);
	io_write8(TILES_603400, layer_a_scroll_x_low);
	io_write8(TILES_603018, (uint8_t)(layer_a_scroll_y >> 16u));
	io_write8(TILES_603403, (uint8_t)(layer_b_scroll_x >> 24u));
	io_write8(TILES_603401, (uint8_t)(layer_b_scroll_x >> 16u));
	io_write8(TILES_603019, (uint8_t)(layer_b_scroll_y >> 16u));
	command_stream = first_command_stream;
	probe_y_0_15 = saved_layer_a_priority_flag;
	process_display_command(command_stream, p_scroll_accumulators, p_fill_mask);
	probe_y_0_15 = saved_layer_b_priority_flag;
	*p_command_stream = stack;
	process_display_command(*p_command_stream, p_scroll_accumulators, p_fill_mask);
	jump_target = PROTECTION_RECORD(scene_routine_slot - 0x14u)->scene_setup;
	switch (jump_target)
	{
	case noop_tile_fill_end_ADDRESS:
		noop_tile_fill_end();
		break;
	case load_palette_and_clear_screen_ADDRESS:
		load_palette_and_clear_screen(p_fill_mask, p_command_stream);
		break;
	case set_pose_table_pointers_ADDRESS:
		set_pose_table_pointers();
		break;
	case parse_picture_block_fc_ADDRESS:
		parse_picture_block_fc(p_scroll_accumulators, p_fill_mask, p_command_stream);
		break;
	case parse_picture_block_fd_ADDRESS:
		parse_picture_block_fd(p_scroll_accumulators, p_fill_mask, p_command_stream);
		break;
	case clear_and_parse_picture_block_ADDRESS:
		clear_and_parse_picture_block(p_scroll_accumulators, p_fill_mask, p_command_stream);
		break;
	case load_first_object_batch_ADDRESS:
		load_first_object_batch(p_fill_mask, p_command_stream);
		break;
	case load_second_object_batch_ADDRESS:
		load_second_object_batch(p_fill_mask, p_command_stream);
		break;
	case load_picture_script_with_palette_clear_ADDRESS:
		load_picture_script_with_palette_clear(p_scroll_accumulators, p_fill_mask, p_command_stream);
		break;
	case load_third_object_batch_ADDRESS:
		load_third_object_batch(p_scroll_accumulators, p_fill_mask, p_command_stream);
		break;
	case load_fourth_object_batch_ADDRESS:
		load_fourth_object_batch(p_scroll_accumulators, p_fill_mask, p_command_stream);
		break;
	case load_picture_script_ADDRESS:
		load_picture_script(p_scroll_accumulators, p_fill_mask, p_command_stream);
		break;
	case init_scroll_layer_state_ADDRESS:
		init_scroll_layer_state();
		break;
	case noop_scene_setup_ADDRESS:
		noop_scene_setup();
		break;
	case init_wave_stage_scene_ADDRESS:
		init_wave_stage_scene(p_fill_mask, p_command_stream);
		break;
	case init_sprite_ram_batch_ADDRESS:
		init_sprite_ram_batch(p_fill_mask, p_command_stream);
		break;
	}
	screen_building = 0u;
}

/* Reads a display command header and either dispatches it or, when the high flag is set, fills tile RAM
   layers and stores the tile RAM address and source data back. */
void process_display_command(uint32_t command_stream, uint32_t *p_tile_ram_address, uint32_t *p_source_data)
{
	uint16_t count = 0, row_stride = 0, rows_per_plane = 0;
	uint32_t tile_fill_limit = 0, tile_ram_address = 0;

	if (command_stream == 0xFFFFFFFFu)
		return;
	if ((probe_y_0_15 & 0x80u) == 0u)
	{
		dispatch_display_command(command_stream);
		return;
	}
	tile_ram_address = mem_read32(command_stream);
	command_stream += 4u;
	tile_fill_limit = mem_read32(command_stream);
	probe_x_0_7 = tile_fill_limit;
	probe_x_8_15 = tile_fill_limit;
	command_stream += 4u;
	*p_source_data = mem_read32(command_stream);
	second_probe_x_0_15 = 0u;
	command_stream += 4u;
	rows_per_plane = mem_read8(command_stream);
	command_stream++;
	count = mem_read8(command_stream);
	command_stream++;
	row_stride = mem_read16(command_stream);
	command_stream = mem_read32(command_stream + 2u);
	tile_fill_limit = (((tile_fill_limit & ~0xFFu) | (probe_x_0_7 & 0xFFu)) & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	tile_ram_cursor = tile_ram_address;
	probe_y_0_15 = 0u;
	fill_tile_ram_layers(tile_fill_limit, count, rows_per_plane, row_stride, tile_ram_address, *p_source_data, command_stream);
	*p_tile_ram_address = tile_fill_limit;
}

/* Fills a block of tile RAM from the source tile data: each byte of the command stream picks a 32-byte
   block, which is written as four rows of eight bytes, and the rows and then the planes advance with a
   wrap at the tile RAM limit. */
void fill_tile_ram_layers(uint32_t tile_ram_limit, uint16_t count, uint16_t rows_per_plane, uint32_t row_stride, uint32_t tile_ram_address, uint32_t source_data, uint32_t command_stream)
{
	uint16_t command_byte = 0, count_2 = 0;
	uint32_t count_3 = 0;
	uint32_t stack = 0, saved_source_data = 0;
	uint16_t block_rows_left = 0, rows_remaining = 0, plane_index = 0;
	uint32_t pixel_write_addr = 0, pixel_write_addr_1 = 0, pixel_write_addr_2 = 0, pixel_write_addr_3 = 0, pixel_write_addr_4 = 0, pixel_write_addr_5 = 0, pixel_write_addr_6 = 0, pixel_write_addr_7 = 0;

	row_stride = (int16_t)row_stride;
	count = (uint8_t)(count - 1u);
	rows_per_plane = (uint8_t)(rows_per_plane - 1u);
	do
	{
		count_2 = rows_per_plane;
		tile_ram_address = (tile_ram_address & ~0xFFFFu) | (tile_ram_cursor & 0xFFFFu);
		stack = tile_ram_address;
		do
		{
			command_byte = mem_read8(command_stream);
			command_stream++;
			saved_source_data = source_data;
			source_data += (uint16_t)(command_byte << 5);
			count_3 = 3u;
			do
			{
				tile_ram_address = (tile_ram_address & ~0xFFFFu) | (tile_ram_cursor & 0xFFFFu);
				pixel_write_addr = tile_ram_address;
				tile_ram_address++;
				mem_write8(pixel_write_addr, mem_read8(source_data));
				source_data++;
				pixel_write_addr_1 = tile_ram_address;
				tile_ram_address++;
				mem_write8(pixel_write_addr_1, mem_read8(source_data));
				source_data++;
				pixel_write_addr_2 = tile_ram_address;
				tile_ram_address++;
				mem_write8(pixel_write_addr_2, mem_read8(source_data));
				source_data++;
				pixel_write_addr_3 = tile_ram_address;
				tile_ram_address++;
				mem_write8(pixel_write_addr_3, mem_read8(source_data));
				source_data++;
				pixel_write_addr_4 = tile_ram_address;
				tile_ram_address++;
				mem_write8(pixel_write_addr_4, mem_read8(source_data));
				source_data++;
				pixel_write_addr_5 = tile_ram_address;
				tile_ram_address++;
				mem_write8(pixel_write_addr_5, mem_read8(source_data));
				source_data++;
				pixel_write_addr_6 = tile_ram_address;
				tile_ram_address++;
				mem_write8(pixel_write_addr_6, mem_read8(source_data));
				source_data++;
				pixel_write_addr_7 = tile_ram_address;
				mem_write8(pixel_write_addr_7, mem_read8(source_data));
				tile_ram_address += 0x79u;
				tile_ram_cursor = tile_ram_address;
				block_rows_left = count_3 - 1u;
				count_3 = block_rows_left;
				source_data++;
			} while (block_rows_left != 0xFFFFu);
			source_data = saved_source_data;
			tile_ram_address -= 0x1F8u;
			tile_ram_cursor = tile_ram_address;
			rows_remaining = count_2 - 1u;
			count_2 = rows_remaining;
		} while (rows_remaining != 0xFFFFu);
		tile_ram_address = stack + 0x200u;
		tile_ram_cursor = tile_ram_address;
		if (tile_ram_limit <= tile_ram_address)
		{
			tile_ram_address -= 0x1000u;
			tile_ram_cursor = tile_ram_address;
		}
		command_stream += row_stride;
		count = (count & ~0xFF00u) | (probe_y_0_15 & 0xFF00u);
		plane_index = count - 1u;
		count = plane_index;
		probe_y_0_15 = count;
	} while (plane_index != 0xFFFFu);
	second_probe_x_0_15 = rows_per_plane;
	probe_tile_number_8_15 = row_stride;
	ground_distance_0_7 = count_2;
	fetch_x_offset_0_7 = count_3;
	fetch_x_offset_16_31 = count_3;
	noop_tile_fill_end();
}

/* Does nothing and returns at once. It ends the tile RAM fill and is also an entry of the scene setup
   step table. */
void noop_tile_fill_end(void)
{
}

/* Sets up layer A for a parallax scene: changes its scroll mode bits in the tile chip's control
   register, seeds both of its parallax positions from layer A's x position, sets the parallax row counts
   and divisors, and starts layer A scrolling at 6 pixels per frame. */
void init_scroll_layer_state(void)
{
	io_write8(TILES_603900, io_read8(TILES_603900) & ~3u);
	io_write8(TILES_603900, io_read8(TILES_603900) | 2u);
	layer_a_scroll_flags |= 4u;
	a_parallax_one = layer_a_x;
	a_parallax_two = layer_a_x;
	b_parallax_divisor_one = 0u;
	b_parallax_divisor_two = 0u;
	parallax_rows_one = 0x13u;
	parallax_rows_two = 1u;
	layer_a_speed_x = 0x60000;
	a_parallax_divisor_one = 0x100u;
	a_parallax_divisor_two = 0x300u;
}

/* Does nothing and returns at once; it is an empty entry of the wave scene's setup step table. */
void noop_scene_setup(void)
{
}

/* Loads the wave scene's first batch of stage objects, changes layer B's scroll mode bits, seeds its
   parallax positions from layer B's x position and sets the parallax row counts and the layers' rate
   targets and steps. */
void init_wave_stage_scene(uint32_t *p_speed_result, uint32_t *p_data_pointer)
{
	uint32_t object_table = 0;

	object_table = object_list_069bc2_ADDRESS;
	load_stage_object_batch_setup(object_table, p_speed_result, p_data_pointer);
	io_write8(TILES_603900, io_read8(TILES_603900) & 0xE7u);
	io_write8(TILES_603900, io_read8(TILES_603900) | 0x10u);
	layer_b_scroll_flags |= 4u;
	b_parallax_one = layer_b_x;
	b_parallax_two = layer_b_x;
	a_parallax_divisor_one = 0u;
	a_parallax_divisor_two = 0u;
	parallax_rows_one = 7u;
	parallax_rows_two = 7u;
	layer_a_rate_target = 4u;
	scene_spare_word = 2u;
	layer_b_rate_target = 4u;
	layer_a_rate_step = 0x40;
	parallax_divisor_step = 0x20u;
	layer_b_rate_step = 0x40;
}

/* Loads a batch of scenery objects starting at the fourth object slot, sets twelve objects (four groups
   of three) to scale 160, gives the first object of each group its scroll speed, wait and step values,
   then calls scale_four_objects_by_height. */
void init_sprite_ram_batch(uint32_t *p_speed_result, uint32_t *p_data_pointer)
{
	uint32_t object_ram_base = 0, object_table = 0;

	object_table = object_list_069da6_ADDRESS;
	object_ram_base = SPRITE_RAM + 0x180u;
	fetch_x_offset_16_31 = 4u;
	tile_ram_cursor = SPRITE_RAM + 0x180u;
	fetch_x_offset_0_7 = 4u;
	load_stage_object_batch(object_table, object_ram_base, p_speed_result, p_data_pointer);
	OBJECT(SPRITE_RAM)->scale = 0xA0u;
	OBJECT(SPRITE_RAM + 0x80u)->scale = 0xA0u;
	OBJECT(SPRITE_RAM + 0x100u)->scale = 0xA0u;
	OBJECT(SPRITE_RAM)->scroll_speed = -0x100;
	OBJECT(SPRITE_RAM)->wait = 0u;
	OBJECT(SPRITE_RAM)->step = 0xD0u;
	OBJECT(SPRITE_RAM + 0x180u)->scale = 0xA0u;
	OBJECT(SPRITE_RAM + 0x200u)->scale = 0xA0u;
	OBJECT(SPRITE_RAM + 0x280u)->scale = 0xA0u;
	OBJECT(SPRITE_RAM + 0x180u)->scroll_speed = -0x80;
	OBJECT(SPRITE_RAM + 0x180u)->wait = 0u;
	OBJECT(SPRITE_RAM + 0x180u)->step = 0xE0u;
	OBJECT(SPRITE_RAM + 0x300u)->scale = 0xA0u;
	OBJECT(SPRITE_RAM + 0x380u)->scale = 0xA0u;
	OBJECT(SPRITE_RAM + 0x400u)->scale = 0xA0u;
	OBJECT(SPRITE_RAM + 0x300u)->scroll_speed = 0x80;
	OBJECT(SPRITE_RAM + 0x300u)->wait = 0u;
	OBJECT(SPRITE_RAM + 0x300u)->step = 0xF0u;
	OBJECT(SPRITES_180480_ADDRESS)->scale = 0xA0u;
	OBJECT(SPRITE_RAM + 0x500u)->scale = 0xA0u;
	OBJECT(SPRITE_RAM + 0x580u)->scale = 0xA0u;
	OBJECT(SPRITES_180480_ADDRESS)->scroll_speed = 0x100;
	OBJECT(SPRITES_180480_ADDRESS)->wait = 1u;
	OBJECT(SPRITES_180480_ADDRESS)->step = 0u;
	scale_four_objects_by_height();
	probe_x_0_7 = 0xA0u;
}

/* Clears a section of palette RAM to black and fills the remaining entries with white. */
void clear_palette_ram(void)
{
	uint16_t count = 0;
	uint32_t black_color_word = 0, palette_write_ptr = 0, white_color_word = 0;
	uint16_t black_loop_counter = 0, white_loop_counter = 0;

	white_color_word = 0x7FFF7FFFu;
	black_color_word = 0u;
	palette_write_ptr = PALETTE_RAM + 0xC00u;
	count = 0xFu;
	do
	{
		io_write32(palette_write_ptr, black_color_word);
		palette_write_ptr += 4u;
		io_write32(palette_write_ptr, black_color_word);
		palette_write_ptr += 4u;
		io_write32(palette_write_ptr, black_color_word);
		palette_write_ptr += 4u;
		io_write32(palette_write_ptr, black_color_word);
		palette_write_ptr += 4u;
		io_write32(palette_write_ptr, black_color_word);
		palette_write_ptr += 4u;
		io_write32(palette_write_ptr, black_color_word);
		palette_write_ptr += 4u;
		io_write32(palette_write_ptr, black_color_word);
		palette_write_ptr += 4u;
		io_write32(palette_write_ptr, black_color_word);
		black_loop_counter = count - 1u;
		count = black_loop_counter;
		palette_write_ptr += 4u;
	} while (black_loop_counter != 0xFFFFu);
	count = 7u;
	do
	{
		io_write32(palette_write_ptr, white_color_word);
		palette_write_ptr += 4u;
		io_write32(palette_write_ptr, white_color_word);
		palette_write_ptr += 4u;
		io_write32(palette_write_ptr, white_color_word);
		palette_write_ptr += 4u;
		io_write32(palette_write_ptr, white_color_word);
		palette_write_ptr += 4u;
		io_write32(palette_write_ptr, white_color_word);
		palette_write_ptr += 4u;
		io_write32(palette_write_ptr, white_color_word);
		palette_write_ptr += 4u;
		io_write32(palette_write_ptr, white_color_word);
		palette_write_ptr += 4u;
		io_write32(palette_write_ptr, white_color_word);
		white_loop_counter = count - 1u;
		count = white_loop_counter;
		palette_write_ptr += 4u;
	} while (white_loop_counter != 0xFFFFu);
}

/* Fills the 40 by 28 cell screen area of tile RAM with one blank background tile, or, when clear_flags
   is nonzero, clears the region chosen by clear_tile_ram_region instead. */
uint32_t fill_screen_tile_background(uint8_t clear_flags)
{
	uint8_t first_value = 0, second_value = 0;
	uint16_t count = 0, pair_count = 0;
	uint32_t tile_ram_address = 0;

	if (clear_flags != 0u)
		return clear_tile_ram_region(clear_flags);
	count = 0x1Bu;
	fetch_x_offset_16_31 = 0x1Bu;
	ground_distance_0_7 = 0x27u;
	tile_ram_address = TILE_RAM + 0x118u;
	probe_x_0_7 = 0u;
	probe_y_0_15 = 0x90u;
	first_value = 0u;
	second_value = 0x90u;
	pair_count = 0x27u;
	fetch_x_offset_0_7 = 0x1Bu;
	return fill_tile_ram_pairs(first_value, second_value, pair_count, count, tile_ram_address);
}

/* Fills 36 columns of tile RAM cells with the blank tile 16: 28 rows from the top when bit 7 of the
   flags is set, otherwise 24 rows starting lower down. Returns the next tile RAM address. */
uint32_t clear_tile_ram_region(uint8_t flags)
{
	uint8_t first_value = 0, second_value = 0;
	uint16_t count = 0, pair_count = 0;
	uint32_t tile_ram_address = 0;

	if ((flags & 0x80u) != 0u)
	{
		count = 0x1Bu;
		fetch_x_offset_16_31 = 0x1Bu;
		ground_distance_0_7 = 0x23u;
		tile_ram_address = TILE_RAM + 0x11Cu;
		probe_x_0_7 = 0u;
		probe_y_0_15 = 0x10u;
		first_value = 0u;
		second_value = 0x10u;
		pair_count = 0x23u;
		fetch_x_offset_0_7 = 0x1Bu;
		return fill_tile_ram_pairs(first_value, second_value, pair_count, count, tile_ram_address);
	}
	count = 0x17u;
	fetch_x_offset_16_31 = 0x17u;
	ground_distance_0_7 = 0x23u;
	tile_ram_address = TILE_RAM + 0x21Cu;
	probe_x_0_7 = 0u;
	probe_y_0_15 = 0x10u;
	first_value = 0u;
	second_value = 0x10u;
	pair_count = 0x23u;
	fetch_x_offset_0_7 = 0x17u;
	return fill_tile_ram_pairs(first_value, second_value, pair_count, count, tile_ram_address);
}

/* Writes a rectangle of tile RAM cells (an attribute byte and a tile byte per cell), row after row with
   a 64-cell row stride, and returns the end address. */
uint32_t fill_tile_ram_pairs(uint8_t first_value, uint8_t second_value, uint16_t pair_count, uint16_t count, uint32_t tile_ram_address)
{
	uint16_t count_2 = 0;
	uint16_t remaining_pair_count = 0, remaining_row_count = 0;

	do
	{
		count_2 = pair_count;
		do
		{
			io_write8(tile_ram_address, first_value);
			tile_ram_address++;
			io_write8(tile_ram_address, second_value);
			remaining_pair_count = count_2 - 1u;
			count_2 = remaining_pair_count;
			tile_ram_address++;
		} while (remaining_pair_count != 0xFFFFu);
		tile_ram_address += (int16_t)((0u - (pair_count - 0x3Fu)) << 1);
		count = (count & ~0xFFu) | (fetch_x_offset_0_7 & 0xFFu);
		remaining_row_count = count - 1u;
		count = remaining_row_count;
		fetch_x_offset_0_7 = count;
	} while (remaining_row_count != 0xFFFFu);
	screen_building = 0u;
	return tile_ram_address;
}

/* Sets the display-init flag, copies the palette from the record, resets priority and scroll layers,
   fills tile RAM with a pattern, and dispatches the display command. */
void init_stage_display(uint32_t fill_mask, uint32_t *p_scroll_index, uint32_t *p_first_entry, uint32_t *p_command_stream)
{
	uint32_t ignored = 0, ignored_2 = 0, record = 0;

	screen_building = 1u;
	record = palette_record_00e084_ADDRESS;
	copy_palette_from_record(record, &ignored, &fill_mask, p_first_entry);
	io_write8(PRIORITY_5C0709, 0x34u);
	io_write8(PRIORITY_5C0707, 0x2Cu);
	io_write8(TILES_603B00, 0x10u);
	io_write8(TILES_603E00, 0x32u);
	clear_scroll_layer_tiles(fill_mask);
	init_scroll_state(p_scroll_index, &ignored_2);
	init_tile_ram_pattern();
	*p_command_stream = tile_map_0a60da_ADDRESS;
	*p_command_stream = dispatch_display_command(*p_command_stream);
	screen_building = 0u;
}

/* Unused: Writes a fixed pattern of tile data into tile RAM starting at offset 0x120, building a grid of
   two-byte tile entries with bit-manipulated high bytes. */
void write_sequential_tile_grid_to_tilemap_memory(void)
{
	uint8_t tile_high_byte = 0;
	uint16_t count = 0, count_2 = 0, tile_code = 0;
	uint32_t tile_ram_ptr = 0;
	uint16_t inner_count = 0, outer_count = 0;

	tile_ram_ptr = TILE_RAM + 0x120u;
	tile_code = 0x446u;
	count = 0x1Bu;
	do
	{
		count_2 = 0xFu;
		do
		{
			tile_high_byte = tile_code >> 8;
			io_write8(tile_ram_ptr, (tile_high_byte & 3u) | ((tile_high_byte & 4u) << 2) | ((tile_high_byte & 0x18u) >> 1));
			tile_ram_ptr++;
			io_write8(tile_ram_ptr, tile_code);
			tile_code++;
			inner_count = count_2 - 1u;
			count_2 = inner_count;
			tile_ram_ptr++;
		} while (inner_count != 0xFFFFu);
		tile_ram_ptr += 0x60u;
		outer_count = count - 1u;
		count = outer_count;
	} while (outer_count != 0xFFFFu);
	screen_building = 0u;
}

/* Draws the strings of one text table (such as the test mode menus) into tile RAM: each entry gives a
   tile RAM address and an attribute byte followed by characters stored as the character code minus 48,
   with 0x7F ending the entry and 0x7E the table. With bit 9 of the index set it writes blank tiles
   instead, erasing the text. Returns the address past the end marker. */
uint32_t draw_text_strings(uint16_t compressed_index)
{
	uint8_t character_code = 0, text_char = 0, tile_color = 0;
	uint32_t text_read_ptr = 0, tile_write_ptr = 0;

	compressed_index = (uint16_t)(compressed_index << 2);
	if ((compressed_index & 0x200u) != 0u)
	{
		text_read_ptr = TABLE32(text_block_pointers, compressed_index & 0x1FFu);
		for (;;)
		{
			tile_write_ptr = mem_read32(text_read_ptr);
			text_read_ptr += 4u;
			tile_color = mem_read8(text_read_ptr);
			text_read_ptr++;
			for (;;)
			{
				text_char = mem_read8(text_read_ptr);
				text_read_ptr++;
				if (text_char == 0x7Eu)
				{
					tile_ram_cursor = tile_write_ptr;
					fetch_x_offset_0_7 = tile_color;
					return text_read_ptr;
				}
				if (text_char == 0x7Fu)
					break;
				mem_write8(tile_write_ptr, tile_color);
				tile_write_ptr++;
				mem_write8(tile_write_ptr, 0x10u);
				tile_write_ptr++;
			}
		}
	}
	text_read_ptr = TABLE32(text_block_pointers, compressed_index);
	for (;;)
	{
		tile_write_ptr = mem_read32(text_read_ptr);
		text_read_ptr += 4u;
		tile_color = mem_read8(text_read_ptr);
		text_read_ptr++;
		for (;;)
		{
			character_code = mem_read8(text_read_ptr);
			text_read_ptr++;
			if (character_code == 0x7Eu)
			{
				tile_ram_cursor = tile_write_ptr;
				fetch_x_offset_0_7 = tile_color;
				return text_read_ptr;
			}
			if (character_code == 0x7Fu)
				break;
			mem_write8(tile_write_ptr, tile_color);
			tile_write_ptr++;
			mem_write8(tile_write_ptr, character_code - 0x30u);
			tile_write_ptr++;
		}
	}
	unreachable();
}

/* Unused: An empty function body with no operations. */
void empty_handler_before_display_init_for_stage(void)
{
}

/* Sets layer priorities, clears the scroll layer tiles, initialises the scroll state and tile RAM
   pattern, then dispatches the stage's display scripts and stores the resulting command stream. */
void init_display_for_stage(uint16_t count, uint32_t *p_scroll_index, uint32_t *p_command_stream)
{
	uint32_t ignored = 0;

	io_write8(PRIORITY_5C0709, 0x2Cu);
	io_write8(PRIORITY_5C0707, 0x34u);
	io_write8(TILES_603B00, 0x70u);
	io_write8(TILES_603E00, 0x32u);
	clear_scroll_layer_tiles(count);
	init_scroll_state(p_scroll_index, &ignored);
	init_tile_ram_pattern();
	*p_command_stream = tile_map_0a56a4_ADDRESS;
	dispatch_display_command(*p_command_stream);
	*p_command_stream = tile_map_0a59f0_ADDRESS;
	*p_command_stream = dispatch_display_command(*p_command_stream);
	screen_building = 0u;
}

/* Sets layer priorities, reads tile values from the protection map, clears the scroll tiles, initialises
   the scroll state, then dispatches the display script and stores the command stream. */
void init_display_with_protection(uint16_t protection_index, uint32_t *p_scroll_index, uint32_t *p_command_stream)
{
	uint16_t protection_offset = 0;
	uint32_t ignored = 0, tile_address = 0;
	uint32_t map_pointer_slot = 0;

	io_write8(PRIORITY_5C0709, 0x34u);
	io_write8(PRIORITY_5C0707, 0x2Cu);
	protection_argument = protection_index;
	protection_command = 0x6000u;
	protection_offset = io_read16(PROTECTION_1C0800) * 6u;
	tile_address = protection_map_records_ADDRESS + (int16_t)protection_offset;
	io_write8(TILES_603B00, PROTECTION_BANK_MAP(tile_address)->tile_bank_first);
	tile_address++;
	io_write8(TILES_603E00, PROTECTION_BANK_MAP(tile_address - 0x1u)->tile_bank_second);
	map_pointer_slot = tile_address + 1u;
	clear_scroll_layer_tiles(protection_offset);
	init_scroll_state(p_scroll_index, &ignored);
	init_tile_ram_pattern();
	*p_command_stream = PROTECTION_BANK_MAP(map_pointer_slot - 0x2u)->map;
	*p_command_stream = dispatch_display_command(*p_command_stream);
	screen_building = 0u;
}

/* Advances layers A and B by their speeds and their parallax positions by their divisors, then ticks the
   scroll camera position and the accumulator pair, returning the x accumulator. */
uint32_t update_scroll_accumulators(void)
{
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, scroll_accumulator_x = 0;

	layer_a_x += layer_a_speed_x;
	layer_a_base_y += layer_a_speed_y;
	layer_b_x += layer_b_speed_x;
	layer_b_base_y += layer_b_speed_y;
	a_parallax_one += (uint32_t)(int16_t)a_parallax_divisor_one << 8;
	a_parallax_two += (uint32_t)(int16_t)a_parallax_divisor_two << 8;
	b_parallax_one += (uint32_t)(int16_t)b_parallax_divisor_one << 8;
	b_parallax_two += (uint32_t)(int16_t)b_parallax_divisor_two << 8;
	tick_scroll_camera_position(&ignored, &ignored_2, &ignored_3);
	update_scroll_accumulator_pair(&scroll_accumulator_x, &ignored_2);
	return scroll_accumulator_x;
}

/* Feeds tile RAM for both scroll layers: runs load_background_layer for layer A, then the same
   visibility check for layer B's progress record. */
void render_scroll_tile_layers(void)
{
	uint32_t scroll_pointer = 0, scroll_position = 0, table_pointer = 0;

	load_background_layer();
	table_pointer = layer_b_progress_ADDRESS;
	scroll_position = layer_b_x;
	scroll_pointer = layer_b_speed_x_ADDRESS;
	load_tile_layer_if_visible(scroll_position, table_pointer, scroll_pointer);
}

/* Loads the background tile layer record from the stage table and draws it if the layer is visible on
   screen. */
void load_background_layer(void)
{
	uint32_t scroll_pointer = 0, scroll_position = 0, table_pointer = 0;

	table_pointer = layer_a_progress_ADDRESS;
	scroll_position = layer_a_x;
	scroll_pointer = layer_a_speed_x_ADDRESS;
	load_tile_layer_if_visible(scroll_position, table_pointer, scroll_pointer);
}

/* Reads a tile layer record from a table and, if the layer's scroll position is on screen, fills the
   tile RAM layers with its data. */
void load_tile_layer_if_visible(uint32_t scroll_position, uint32_t table_pointer, uint32_t scroll_pointer)
{
	uint16_t columns = 0, rows = 0, stride = 0;
	uint32_t command_stream = 0, record_cursor = 0, scroll_threshold = 0, source = 0, tile_ram_limit = 0, tile_ram_start = 0;

	record_cursor = TILE_LAYER_LIST(table_pointer)->next_record;
	scroll_threshold = TILE_LAYER_RECORD(record_cursor)->threshold;
	record_cursor += 4u;
	if (scroll_threshold == 0xFFFFFFFFu)
		return;
	if (LAYER_SPEED(scroll_pointer)->direction < 0)
	{
		if (scroll_position <= scroll_threshold)
		{
			tile_ram_start = TILE_LAYER_RECORD(record_cursor - 0x4u)->tile_ram_start;
			record_cursor += 4u;
			tile_ram_limit = TILE_LAYER_RECORD(record_cursor - 0x8u)->tile_ram_limit;
			record_cursor += 4u;
			source = TILE_LAYER_RECORD(record_cursor - 0xCu)->source;
			record_cursor += 4u;
			rows = TILE_LAYER_RECORD(record_cursor - 0x10u)->rows;
			record_cursor++;
			columns = TILE_LAYER_RECORD(record_cursor - 0x11u)->columns;
			record_cursor++;
			stride = TILE_LAYER_RECORD(record_cursor - 0x12u)->stride;
			record_cursor += 2u;
			command_stream = TILE_LAYER_RECORD(record_cursor - 0x14u)->command_stream;
			TILE_LAYER_LIST(table_pointer)->next_record = record_cursor + 4u;
			tile_ram_cursor = tile_ram_start;
			probe_y_0_15 = 0u;
			fill_tile_ram_layers(tile_ram_limit, columns, rows, stride, tile_ram_start, source, command_stream);
		}
	}
	else if (scroll_threshold <= scroll_position)
	{
		tile_ram_start = TILE_LAYER_RECORD(record_cursor - 0x4u)->tile_ram_start;
		record_cursor += 4u;
		tile_ram_limit = TILE_LAYER_RECORD(record_cursor - 0x8u)->tile_ram_limit;
		record_cursor += 4u;
		source = TILE_LAYER_RECORD(record_cursor - 0xCu)->source;
		record_cursor += 4u;
		rows = TILE_LAYER_RECORD(record_cursor - 0x10u)->rows;
		record_cursor++;
		columns = TILE_LAYER_RECORD(record_cursor - 0x11u)->columns;
		record_cursor++;
		stride = TILE_LAYER_RECORD(record_cursor - 0x12u)->stride;
		record_cursor += 2u;
		command_stream = TILE_LAYER_RECORD(record_cursor - 0x14u)->command_stream;
		TILE_LAYER_LIST(table_pointer)->next_record = record_cursor + 4u;
		tile_ram_cursor = tile_ram_start;
		probe_y_0_15 = 0u;
		fill_tile_ram_layers(tile_ram_limit, columns, rows, stride, tile_ram_start, source, command_stream);
		return;
	}
}

/* Counts down subsubstep_timer and, when it reaches 1, takes the next entry of the wave command list
   (six bytes each: a delay and a handler) and runs it: a layer priority change or filling the palette
   with black or white. The list ends at an entry whose delay is all ones. */
void run_wave_command_list(uint32_t command_list)
{
	uint16_t command_delay = 0;
	uint8_t subsubstep_countdown = 0;
	uint32_t jump_target = 0;

	subsubstep_countdown = subsubstep_timer;
	subsubstep_timer = subsubstep_countdown - 1u;
	if (subsubstep_countdown == 1u)
	{
		command_list += scene_minor_step * 6u;
		command_delay = mem_read16(command_list);
		command_list += 2u;
		if (command_delay != 0xFFFFu)
		{
			subsubstep_timer = command_delay;
			jump_target = mem_read32(command_list);
			switch (jump_target)
			{
			case set_priority_layer_four_ADDRESS:
				set_priority_layer_four();
				break;
			case fill_palette_with_black_ADDRESS:
				fill_palette_with_black();
				break;
			case set_priority_layer_four_alt_ADDRESS:
				set_priority_layer_four_alt();
				break;
			case fill_palette_with_white_ADDRESS:
				fill_palette_with_white();
				break;
			case set_priority_layer_four_max_ADDRESS:
				set_priority_layer_four_max();
				break;
			}
			scene_minor_step++;
		}
	}
}
