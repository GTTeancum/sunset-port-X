/**
 *    Name:        video/sprites.c
 *    Description: the sprites: the objects' sprite lists, blocks and their clearing
 *    Version:     0.1.0
 *    Created:     29-11-2026
 *    Modified:    12-12-2026
 *    Author:      Sebastian Toyos
 *
 *    Sunset Riders (arcade, Konami 1991): the game's 68000 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Copies sprite table entries from the given source table into the sprite RAM buffer at a fixed
   destination address. */
void load_sprite_table_to_buffer(uint32_t source_table)
{
	uint32_t dest_address = 0;

	dest_address = 0x180000u;
	write_sprite_table_entries(dest_address, source_table);
}

/* Copies a table of sprite records into consecutive objects starting at dest_address: the table's first
   word is the record count, and each record sets the object's sprite_flags (a byte) and its sprite_code,
   sprite_attributes, sprite_y, sprite_x and the two zoom words, one record per object block. */
void write_sprite_table_entries(uint32_t dest_address, uint32_t source_table)
{
	uint16_t count = 0;
	uint16_t rows_left = 0;

	count = (uint16_t)(mem_read16(source_table) - 1u);
	source_table += 2u;
	do
	{
		OBJECT(dest_address)->sprite_flags = mem_read8(source_table);
		source_table += 2u;
		OBJECT(dest_address)->sprite_code = mem_read16(source_table);
		source_table += 2u;
		OBJECT(dest_address)->sprite_attributes = mem_read16(source_table);
		source_table += 2u;
		OBJECT(dest_address)->sprite_y = mem_read16(source_table);
		source_table += 2u;
		OBJECT(dest_address)->sprite_x = mem_read16(source_table);
		source_table += 2u;
		OBJECT(dest_address)->sprite_zoom_y = mem_read16(source_table);
		source_table += 2u;
		OBJECT(dest_address)->sprite_zoom_x = mem_read16(source_table);
		dest_address += 0x80u;
		rows_left = count - 1u;
		count = rows_left;
		source_table += 2u;
	} while (rows_left != 0xFFFFu);
}

/* Hands each of the four players' controls (p1_game_controls to p4_game_controls) to
   copy_controls_if_playing for that player's object, the four objects the scene sets up with
   setup_four_player_sprites. */
void copy_controls_to_player_objects(void)
{
	uint8_t channel_index = 0;
	uint32_t object = 0, source = 0;

	object = SPRITE_RAM + 0xE00u;
	source = p1_game_controls_ADDRESS;
	channel_index = 0u;
	copy_controls_if_playing(channel_index, object, source);
	object = SPRITE_RAM + 0xF00u;
	source = p2_game_controls_ADDRESS;
	channel_index = 1u;
	copy_controls_if_playing(channel_index, object, source);
	object = SPRITE_RAM + 0x1000u;
	source = p3_game_controls_ADDRESS;
	channel_index = 2u;
	copy_controls_if_playing(channel_index, object, source);
	object = SPRITE_RAM + 0x1100u;
	source = p4_game_controls_ADDRESS;
	channel_index = 3u;
	probe_x_8_15 = 3u;
	copy_controls_if_playing(channel_index, object, source);
}

/* When the player given by channel_index is playing (its bit in players_playing), copies the player's
   controls and the previous frame's controls (source and the byte four after it) into the top two bytes
   of the object's link field. */
void copy_controls_if_playing(uint8_t channel_index, uint32_t object, uint32_t source)
{
	if ((players_playing & shl32(1u, (int)(channel_index))) != 0u)
	{
		OBJECT(object)->link = (OBJECT(object)->link & 0xFFFFFFu) | ((mem_read8(source) & 0xFFu) << 24u);
		OBJECT(object)->link = (OBJECT(object)->link & 0xFF00FFFFu) | ((mem_read8(source + 4u) & 0xFFu) << 16u);
	}
}

/* Starts the timed object script of the scene: takes the script's pointer from a table by bounty_index
   less one, loads its first byte into timed_spawn_delay and points timed_spawn_cursor at the byte after
   it. */
void start_timed_spawn_script(void)
{
	uint32_t spawn_script_pointer = 0;

	spawn_script_pointer = TABLE32(bounty_spawn_script_pointers, (uint32_t)(int16_t)((bounty_index - 1u) << 2));
	timed_spawn_delay = mem_read8(spawn_script_pointer);
	timed_spawn_cursor = spawn_script_pointer + 1u;
}

/* Counts timed_spawn_delay down and, when it reaches 1, starts the next object of the timed object
   script: the slot number comes from the script (a random one from 0 to 7 when it is over 7) and moves
   on to the next free one of the eight two-block objects, whose state is set to 1 and target_angle taken
   from the script, then the next delay is loaded and timed_spawn_count goes up; a delay of 0 ends the
   script, advancing scene_minor_step and setting subsubstep_timer. */
void schedule_next_wave_event(uint32_t event_data)
{
	uint32_t object = 0, spawn_script_cursor = 0;
	uint8_t spawn_countdown = 0;

	if (timed_spawn_delay == 0u)
		return;
	spawn_countdown = timed_spawn_delay;
	timed_spawn_delay = spawn_countdown - 1u;
	if (spawn_countdown != 1u)
		return;
	spawn_script_cursor = timed_spawn_cursor;
	event_data = (event_data & ~0xFFu) | mem_read8(spawn_script_cursor);
	spawn_script_cursor++;
	if ((uint8_t)event_data > 7u)
	{
		event_data = generate_random_seed(event_data);
		event_data = event_data & 7u;
	}
	for (;;)
	{
		object = 0x180000u + (int16_t)((uint8_t)event_data << 8);
		if (OBJECT(object)->state == 0u)
			break;
		event_data = (event_data + 1u) & 7u;
	}
	OBJECT(object)->state = 1u;
	OBJECT(object)->target_angle = mem_read8(spawn_script_cursor);
	spawn_script_cursor += 2u;
	timed_spawn_delay = mem_read8(spawn_script_cursor);
	timed_spawn_cursor = spawn_script_cursor + 1u;
	timed_spawn_count++;
	if (timed_spawn_delay == 0u)
	{
		scene_minor_step++;
		subsubstep_timer = 0x60u;
		return;
	}
}

/* Runs the objects in the first part of sprite RAM: for each one in use, calls the handler for its kind
   (horse rider, boss, object command, animation phase action or object event) with its state, then
   applies its animation frame, scroll position and group members; it ends by writing the protection
   word. */
void run_sprite_ram_handlers(uint32_t flags, uint32_t extra_one, uint32_t extra_two, uint32_t sound_number, uint32_t next_object)
{
	uint16_t state_offset = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0, ignored_7 = 0, object = 0;

	object = SPRITE_RAM;
	do
	{
		if (OBJECT(object)->flags == 0u)
			object += 0x80u;
		else
		{
			state_offset = (uint16_t)((uint32_t)(int8_t)OBJECT(object)->state << 2);
			nearby_player = object + 0x80u;
			switch (OBJECT(object)->kind)
			{
			case 0:
				sound_number = dispatch_horse_rider_state(sound_number, state_offset, object);
				break;
			case 1:
				next_object = run_boss_state(state_offset, object, next_object);
				break;
			case 2:
				dispatch_object_command(state_offset, object);
				break;
			case 3:
				run_animation_phase_action(state_offset, object, &sound_number, &next_object);
				break;
			case 4:
				dispatch_object_event(state_offset, object);
				break;
			}
			apply_object_frame(&flags, &ignored, &extra_one, &extra_two, &sound_number, &ignored_2, &ignored_3, &object, &ignored_4, &ignored_5, &next_object, &ignored_6);
			update_entity_scroll_position(object);
			update_group_members(&flags, &ignored_3, &ignored_7, &object);
		}
	} while (object < SPRITE_RAM + 0x1300u);
	write_protection_word();
}

/* Sets up the four player objects of the scene, two blocks each: kind 3 with two parts, status the
   player number from 0 to 3, the low byte of speed the player's character (p1_character to
   p4_character), and flags and contact_mask initialised on both blocks. */
void setup_four_player_sprites(void)
{
	OBJECT(SPRITE_RAM + 0xE00u)->kind = 3u;
	OBJECT(SPRITE_RAM + 0xE00u)->parts = 2u;
	OBJECT(SPRITE_RAM + 0xE00u)->status = 0u;
	OBJECT(SPRITE_RAM + 0xE00u)->speed &= 0xFFu;
	OBJECT(SPRITE_RAM + 0xE00u)->speed = (OBJECT(SPRITE_RAM + 0xE00u)->speed & 0xFF00u) | (PLAYER_CHARACTER(PLAYER_CHARACTER_ADDRESS(0))->character & 0xFFu);
	OBJECT(SPRITE_RAM + 0xE00u)->flags = 0x41u;
	OBJECT(SPRITE_RAM + 0xE00u)->contact_mask = 0u;
	OBJECT(SPRITE_RAM + 0xE80u)->flags = 0x41u;
	OBJECT(SPRITE_RAM + 0xE80u)->contact_mask = 0u;
	OBJECT(SPRITE_RAM + 0xF00u)->kind = 3u;
	OBJECT(SPRITE_RAM + 0xF00u)->parts = 2u;
	OBJECT(SPRITE_RAM + 0xF00u)->status = 1u;
	OBJECT(SPRITE_RAM + 0xF00u)->speed &= 0xFFu;
	OBJECT(SPRITE_RAM + 0xF00u)->speed = (OBJECT(SPRITE_RAM + 0xF00u)->speed & 0xFF00u) | (PLAYER_CHARACTER(PLAYER_CHARACTER_ADDRESS(1))->character & 0xFFu);
	OBJECT(SPRITE_RAM + 0xF00u)->flags = 0x41u;
	OBJECT(SPRITE_RAM + 0xF00u)->contact_mask = 0u;
	OBJECT(SPRITE_RAM + 0xF80u)->flags = 0x41u;
	OBJECT(SPRITE_RAM + 0xF80u)->contact_mask = 0u;
	OBJECT(SPRITE_RAM + 0x1000u)->kind = 3u;
	OBJECT(SPRITE_RAM + 0x1000u)->parts = 2u;
	OBJECT(SPRITE_RAM + 0x1000u)->status = 2u;
	OBJECT(SPRITE_RAM + 0x1000u)->speed &= 0xFFu;
	OBJECT(SPRITE_RAM + 0x1000u)->speed = (OBJECT(SPRITE_RAM + 0x1000u)->speed & 0xFF00u) | (PLAYER_CHARACTER(PLAYER_CHARACTER_ADDRESS(2))->character & 0xFFu);
	OBJECT(SPRITE_RAM + 0x1000u)->flags = 0x41u;
	OBJECT(SPRITE_RAM + 0x1000u)->contact_mask = 0u;
	OBJECT(SPRITE_RAM + 0x1080u)->flags = 0x41u;
	OBJECT(SPRITE_RAM + 0x1080u)->contact_mask = 0u;
	OBJECT(SPRITE_RAM + 0x1100u)->kind = 3u;
	OBJECT(SPRITE_RAM + 0x1100u)->parts = 2u;
	OBJECT(SPRITE_RAM + 0x1100u)->status = 3u;
	OBJECT(SPRITE_RAM + 0x1100u)->speed &= 0xFFu;
	OBJECT(SPRITE_RAM + 0x1100u)->speed = (OBJECT(SPRITE_RAM + 0x1100u)->speed & 0xFF00u) | (PLAYER_CHARACTER(PLAYER_CHARACTER_ADDRESS(3))->character & 0xFFu);
	OBJECT(SPRITE_RAM + 0x1100u)->flags = 0x41u;
	OBJECT(SPRITE_RAM + 0x1100u)->contact_mask = 0u;
	OBJECT(SPRITE_RAM + 0x1180u)->flags = 0x41u;
	OBJECT(SPRITE_RAM + 0x1180u)->contact_mask = 0u;
	script_arguments = SPRITE_RAM + 0x1000u;
}

/* Sets up eight two-block objects at the start of sprite RAM as kind 0 (horse rider) objects with two
   parts, flags and contact_mask initialised on both blocks and angle set to the slot number from 0 to 7. */
void init_sprite_slots(void)
{
	uint16_t count = 0;
	uint32_t object = 0;
	uint16_t slot_index = 0;

	object = SPRITE_RAM;
	count = 7u;
	do
	{
		OBJECT(object)->flags = 0x41u;
		OBJECT(object)->contact_mask = 0u;
		OBJECT(object + 0x80u)->flags = 0x41u;
		OBJECT(object + 0x80u)->contact_mask = 0u;
		OBJECT(object)->kind = 0u;
		OBJECT(object)->parts = 2u;
		OBJECT(object)->angle = 7u - count;
		slot_index = count - 1u;
		count = slot_index;
		object += 0x100u;
	} while (slot_index != 0xFFFFu);
	probe_x_8_15 = count;
}

/* Sets up four two-block objects of kind 1 (boss) with two parts, status the player number from 0 to 3,
   the low byte of speed the player's character (p1_character to p4_character), and flags (bits 7, 6 and
   0 set) and contact_mask initialised on both blocks. */
void setup_four_sprites_high_priority(void)
{
	OBJECT(SPRITE_RAM + 0x800u)->kind = 1u;
	OBJECT(SPRITE_RAM + 0x800u)->parts = 2u;
	OBJECT(SPRITE_RAM + 0x800u)->status = 0u;
	OBJECT(SPRITE_RAM + 0x800u)->speed &= 0xFFu;
	OBJECT(SPRITE_RAM + 0x800u)->speed = (OBJECT(SPRITE_RAM + 0x800u)->speed & 0xFF00u) | (PLAYER_CHARACTER(PLAYER_CHARACTER_ADDRESS(0))->character & 0xFFu);
	OBJECT(SPRITE_RAM + 0x800u)->flags = 0xC1u;
	OBJECT(SPRITE_RAM + 0x800u)->contact_mask = 0u;
	OBJECT(SPRITE_RAM + 0x880u)->flags = 0xC1u;
	OBJECT(SPRITE_RAM + 0x880u)->contact_mask = 0u;
	OBJECT(SPRITE_RAM + 0x900u)->kind = 1u;
	OBJECT(SPRITE_RAM + 0x900u)->parts = 2u;
	OBJECT(SPRITE_RAM + 0x900u)->status = 1u;
	OBJECT(SPRITE_RAM + 0x900u)->speed &= 0xFFu;
	OBJECT(SPRITE_RAM + 0x900u)->speed = (OBJECT(SPRITE_RAM + 0x900u)->speed & 0xFF00u) | (PLAYER_CHARACTER(PLAYER_CHARACTER_ADDRESS(1))->character & 0xFFu);
	OBJECT(SPRITE_RAM + 0x900u)->flags = 0xC1u;
	OBJECT(SPRITE_RAM + 0x900u)->contact_mask = 0u;
	OBJECT(SPRITE_RAM + 0x980u)->flags = 0xC1u;
	OBJECT(SPRITE_RAM + 0x980u)->contact_mask = 0u;
	OBJECT(SPRITE_RAM + 0xA00u)->kind = 1u;
	OBJECT(SPRITE_RAM + 0xA00u)->parts = 2u;
	OBJECT(SPRITE_RAM + 0xA00u)->status = 2u;
	OBJECT(SPRITE_RAM + 0xA00u)->speed &= 0xFFu;
	OBJECT(SPRITE_RAM + 0xA00u)->speed = (OBJECT(SPRITE_RAM + 0xA00u)->speed & 0xFF00u) | (PLAYER_CHARACTER(PLAYER_CHARACTER_ADDRESS(2))->character & 0xFFu);
	OBJECT(SPRITE_RAM + 0xA00u)->flags = 0xC1u;
	OBJECT(SPRITE_RAM + 0xA00u)->contact_mask = 0u;
	OBJECT(SPRITE_RAM + 0xA80u)->flags = 0xC1u;
	OBJECT(SPRITE_RAM + 0xA80u)->contact_mask = 0u;
	OBJECT(SPRITE_RAM + 0xB00u)->kind = 1u;
	OBJECT(SPRITE_RAM + 0xB00u)->parts = 2u;
	OBJECT(SPRITE_RAM + 0xB00u)->status = 3u;
	OBJECT(SPRITE_RAM + 0xB00u)->speed &= 0xFFu;
	OBJECT(SPRITE_RAM + 0xB00u)->speed = (OBJECT(SPRITE_RAM + 0xB00u)->speed & 0xFF00u) | (PLAYER_CHARACTER(PLAYER_CHARACTER_ADDRESS(3))->character & 0xFFu);
	OBJECT(SPRITE_RAM + 0xB00u)->flags = 0xC1u;
	OBJECT(SPRITE_RAM + 0xB00u)->contact_mask = 0u;
	OBJECT(SPRITE_RAM + 0xB80u)->flags = 0xC1u;
	OBJECT(SPRITE_RAM + 0xB80u)->contact_mask = 0u;
}

/* Sets up two one-part objects of kind 2 (object command) with status 0 and 1, and initialises flags and
   contact_mask on them. */
void setup_two_command_objects(void)
{
	OBJECT(SPRITE_RAM + 0xC00u)->kind = 2u;
	OBJECT(SPRITE_RAM + 0xC00u)->parts = 1u;
	OBJECT(SPRITE_RAM + 0xC00u)->status = 0u;
	OBJECT(SPRITE_RAM + 0xC00u)->flags = 0xC1u;
	OBJECT(SPRITE_RAM + 0xC00u)->contact_mask = 0u;
	OBJECT(SPRITE_RAM + 0xC80u)->kind = 2u;
	OBJECT(SPRITE_RAM + 0xC80u)->parts = 1u;
	OBJECT(SPRITE_RAM + 0xC80u)->status = 1u;
	OBJECT(SPRITE_RAM + 0xC80u)->flags = 0xC1u;
	OBJECT(SPRITE_RAM + 0xC80u)->contact_mask = 0u;
}

/* Sets up an object of kind 4 (object event) with two parts and initialises flags and contact_mask on it
   and on its second block. */
void setup_event_object_pair(void)
{
	OBJECT(SPRITE_RAM + 0x1200u)->kind = 4u;
	OBJECT(SPRITE_RAM + 0x1200u)->parts = 2u;
	OBJECT(SPRITE_RAM + 0x1200u)->flags = 0xC1u;
	OBJECT(SPRITE_RAM + 0x1200u)->contact_mask = 0u;
	OBJECT(SPRITE_RAM + 0x1280u)->flags = 0xC1u;
	OBJECT(SPRITE_RAM + 0x1280u)->contact_mask = 0u;
}

/* Steps the state of the kind 4 object that setup_event_object_pair sets up on to its next value. */
void advance_event_object_state(void)
{
	OBJECT(SPRITE_RAM + 0x1200u)->state++;
}

/* Blanks the rest of a multi-record font string: each record gives a tile RAM position and skips its
   attribute byte, then each character blanks a glyph cell with clear_font_glyph (big or small by the
   font the caller chose); a slash character starts the next record and a question mark ends the string,
   handing back the final position and stream pointer. */
void clear_font_string_records(uint32_t *p_output_vram_pos, uint32_t *p_data_stream)
{
	uint8_t clear_count = 0, string_char = 0;

	for (;;)
	{
		*p_output_vram_pos = mem_read32(*p_data_stream);
		tile_ram_cursor = *p_output_vram_pos;
		*p_data_stream += 5u;
		for (;;)
		{
			string_char = mem_read8(*p_data_stream);
			(*p_data_stream)++;
			if (string_char == 0x3Fu)
			{
				fetch_x_offset_0_7 = string_char;
				return;
			}
			if (string_char == 0x2Fu)
				break;
			clear_count = ground_distance_0_7 & 0xFFu;
			*p_output_vram_pos = (*p_output_vram_pos & ~0xFFFFu) | (tile_ram_cursor & 0xFFFFu);
			*p_output_vram_pos = clear_font_glyph(clear_count, *p_output_vram_pos);
		}
	}
}

/* Blanks one glyph cell at tile_ram: two rows of blank tiles, two tiles wide when clear_count is nonzero
   (a big font glyph) and one wide otherwise (a small font glyph), and moves the text cursor past them. */
uint32_t clear_font_glyph(uint8_t clear_count, uint32_t tile_ram)
{
	uint32_t big_glyph_last_byte_address = 0, small_glyph_last_byte_address = 0;

	if (clear_count != 0u)
	{
		mem_write8(tile_ram + 0x80u, 0u);
		mem_write8(tile_ram + 0x81u, 0x10u);
		mem_write8(tile_ram, 0u);
		tile_ram++;
		mem_write8(tile_ram, 0x10u);
		tile_ram++;
		mem_write8(tile_ram + 0x80u, 0u);
		mem_write8(tile_ram + 0x81u, 0x10u);
		mem_write8(tile_ram, 0u);
		tile_ram++;
		big_glyph_last_byte_address = tile_ram;
		tile_ram++;
		tile_ram_cursor = tile_ram;
		mem_write8(big_glyph_last_byte_address, 0x10u);
		return tile_ram;
	}
	mem_write8(tile_ram + 0x80u, 0u);
	mem_write8(tile_ram + 0x81u, 0x10u);
	mem_write8(tile_ram, 0u);
	tile_ram++;
	small_glyph_last_byte_address = tile_ram;
	tile_ram++;
	tile_ram_cursor = tile_ram;
	mem_write8(small_glyph_last_byte_address, 0x10u);
	return tile_ram;
}

/* Reads the tile RAM position at the start of the record into the text cursor, then draws the string
   that follows it with draw_mixed_digit_record. */
void draw_mixed_score_record(uint32_t record, uint32_t *p_vram_position, uint32_t *p_font_table)
{
	*p_vram_position = mem_read32(record);
	tile_ram_cursor = *p_vram_position;
	record += 4u;
	draw_mixed_digit_record(record, p_vram_position, p_font_table);
}

/* Reads a record's attribute byte and font byte and draws the string that follows them with
   draw_mixed_digit_string. */
void draw_mixed_digit_record(uint32_t record, uint32_t *p_vram_position, uint32_t *p_font_table)
{
	uint8_t font_index = 0, is_sprite = 0;

	is_sprite = mem_read8(record);
	record++;
	font_index = mem_read8(record);
	record++;
	draw_mixed_digit_string(is_sprite, font_index, record, p_vram_position, p_font_table);
}

/* Reads a tile RAM position, skips its attribute byte, reads the font byte and blanks the font string
   that follows with clear_font_string. */
void clear_score_display(uint32_t command_data)
{
	uint32_t vram_position = 0;

	vram_position = mem_read32(command_data);
	tile_ram_cursor = vram_position;
	command_data += 5u;
	ground_distance_0_7 = mem_read8(command_data);
	command_data++;
	clear_font_string(vram_position, command_data);
}

/* Draws a font string in the font that font_index chooses (its low bit: small or big) with the attribute
   bits from is_sprite: each character less the digit zero character is drawn with draw_font_glyph until
   a question mark ends it, and a slash hands the remaining records, each with its own position, to
   draw_font_string_records. */
void draw_mixed_digit_string(uint8_t is_sprite, uint16_t font_index, uint32_t data_stream, uint32_t *p_vram_position, uint32_t *p_font_table)
{
	uint8_t stream_byte = 0;

	font_index = (font_index & 1u) << 2;
	*p_font_table = font_table_0090e4[font_index / 4u];
	probe_tile_kind_0_15 = (uint8_t)(is_sprite << 5);
	for (;;)
	{
		stream_byte = mem_read8(data_stream);
		data_stream++;
		if (stream_byte == 0x3Fu)
		{
			return;
		}
		if (stream_byte == 0x2Fu)
			break;
		stream_byte -= 0x30u;
		*p_vram_position = draw_font_glyph(font_index, stream_byte, *p_vram_position, *p_font_table);
	}
	ground_distance_0_7 = font_index;
	draw_font_string_records(*p_font_table, p_vram_position, &data_stream);
}

/* Blanks the glyph cells of a font string with clear_font_glyph, one per character, until a question
   mark ends it; a slash hands the remaining records to clear_font_string_records, and the final position
   is returned. */
uint32_t clear_font_string(uint32_t vram_position, uint32_t data_stream)
{
	uint8_t clear_count = 0, string_char = 0;
	uint32_t result_vram_position = 0;

	for (;;)
	{
		string_char = mem_read8(data_stream);
		data_stream++;
		if (string_char == 0x3Fu)
			return vram_position;
		if (string_char == 0x2Fu)
			break;
		clear_count = ground_distance_0_7 & 0xFFu;
		vram_position = (vram_position & ~0xFFFFu) | (tile_ram_cursor & 0xFFFFu);
		vram_position = clear_font_glyph(clear_count, vram_position);
	}
	clear_font_string_records(&result_vram_position, &data_stream);
	return result_vram_position;
}

/* Draws the stage's text from the stage_texts_33 table, or blanks it when bit 7 of stage_index is set:
   each record gives a tile RAM position and an attribute byte, then characters drawn as tall font glyphs
   with draw_tall_font_glyph (blanked with clear_tall_font_glyph), until a question mark ends it and the
   stream's end pointer is handed back. */
void draw_stage_text_block(uint8_t stage_index, uint32_t *p_sprite_table, uint32_t *p_end_pointer)
{
	uint8_t priority = 0, text_byte = 0;
	uint16_t glyph_code = 0;
	uint32_t glyph_tile_ram_position = 0, tile_ram_position = 0;

	*p_sprite_table = draw_score_with_font_ADDRESS;
	if ((stage_index & 0x80u) != 0u)
	{
		*p_end_pointer = stage_texts_33[stage_index & 0x7Fu];
		for (;;)
		{
			glyph_tile_ram_position = mem_read32(*p_end_pointer);
			tile_ram_cursor = glyph_tile_ram_position;
			*p_end_pointer += 5u;
			for (;;)
			{
				text_byte = mem_read8(*p_end_pointer);
				(*p_end_pointer)++;
				if (text_byte == 0x3Fu)
				{
					fetch_x_offset_0_7 = text_byte;
					return;
				}
				if (text_byte == 0x2Fu)
					break;
				glyph_tile_ram_position = (glyph_tile_ram_position & ~0xFFFFu) | (tile_ram_cursor & 0xFFFFu);
				glyph_tile_ram_position = clear_tall_font_glyph(glyph_tile_ram_position);
			}
		}
	}
	*p_end_pointer = stage_texts_33[stage_index & 0x7Fu];
	for (;;)
	{
		tile_ram_position = mem_read32(*p_end_pointer);
		tile_ram_cursor = tile_ram_position;
		*p_end_pointer += 4u;
		probe_tile_kind_0_15 = (uint8_t)(mem_read8(*p_end_pointer) << 5);
		(*p_end_pointer)++;
		for (;;)
		{
			glyph_code = mem_read8(*p_end_pointer);
			(*p_end_pointer)++;
			if (glyph_code == 0x3Fu)
			{
				fetch_x_offset_0_7 = glyph_code;
				return;
			}
			if (glyph_code == 0x2Fu)
				break;
			glyph_code = (uint8_t)(glyph_code - 0x30u);
			priority = probe_tile_kind_0_15 & 0xFFu;
			tile_ram_position = (tile_ram_position & ~0xFFFFu) | (tile_ram_cursor & 0xFFFFu);
			tile_ram_position = draw_tall_font_glyph(priority, glyph_code, tile_ram_position, *p_sprite_table);
		}
	}
}

/* Draws one glyph of the tall font into tile RAM at tile_ram: two tiles wide and four tall, one table
   byte per tile with a priority byte worked out from priority and the glyph index, and moves the cursor
   on two tiles; the blank index only skips two tiles. */
uint32_t draw_tall_font_glyph(uint8_t priority, uint16_t sprite_index, uint32_t tile_ram, uint32_t tile_data)
{
	uint8_t priority_byte = 0;
	uint32_t last_tile_byte_address = 0;

	if (sprite_index == 0xFEu)
	{
		tile_ram += 4u;
		tile_ram_cursor = tile_ram;
		return tile_ram;
	}
	priority_byte = priority;
	if (sprite_index != 0x10u)
	{
		priority_byte += 0x1Eu;
		if (sprite_index <= 9u)
			priority_byte++;
	}
	sprite_index = (uint16_t)(sprite_index << 3);
	mem_write8(tile_ram + 0x180u, priority_byte);
	mem_write8(tile_ram + 0x181u, mem_read8(tile_data + 3u + sprite_index));
	mem_write8(tile_ram + 0x100u, priority_byte);
	mem_write8(tile_ram + 0x101u, mem_read8(tile_data + 2u + sprite_index));
	mem_write8(tile_ram + 0x80u, priority_byte);
	mem_write8(tile_ram + 0x81u, mem_read8(tile_data + 1u + sprite_index));
	mem_write8(tile_ram, priority_byte);
	tile_ram++;
	mem_write8(tile_ram, mem_read8(tile_data + sprite_index));
	tile_ram++;
	mem_write8(tile_ram + 0x180u, priority_byte);
	mem_write8(tile_ram + 0x181u, mem_read8(tile_data + 7u + sprite_index));
	mem_write8(tile_ram + 0x100u, priority_byte);
	mem_write8(tile_ram + 0x101u, mem_read8(tile_data + 6u + sprite_index));
	mem_write8(tile_ram + 0x80u, priority_byte);
	mem_write8(tile_ram + 0x81u, mem_read8(tile_data + 5u + sprite_index));
	mem_write8(tile_ram, priority_byte);
	tile_ram++;
	last_tile_byte_address = tile_ram;
	tile_ram++;
	tile_ram_cursor = tile_ram;
	mem_write8(last_tile_byte_address, mem_read8(tile_data + 4u + sprite_index));
	return tile_ram;
}

/* Blanks a tall font glyph cell at tile_ram, two tiles wide and four tall, and moves the text cursor
   past it. */
uint32_t clear_tall_font_glyph(uint32_t tile_ram)
{
	uint32_t last_tile_byte_address = 0;

	mem_write8(tile_ram + 0x180u, 0u);
	mem_write8(tile_ram + 0x181u, 0x10u);
	mem_write8(tile_ram + 0x100u, 0u);
	mem_write8(tile_ram + 0x101u, 0x10u);
	mem_write8(tile_ram + 0x80u, 0u);
	mem_write8(tile_ram + 0x81u, 0x10u);
	mem_write8(tile_ram, 0u);
	tile_ram++;
	mem_write8(tile_ram, 0x10u);
	tile_ram++;
	mem_write8(tile_ram + 0x180u, 0u);
	mem_write8(tile_ram + 0x181u, 0x10u);
	mem_write8(tile_ram + 0x100u, 0u);
	mem_write8(tile_ram + 0x101u, 0x10u);
	mem_write8(tile_ram + 0x80u, 0u);
	mem_write8(tile_ram + 0x81u, 0x10u);
	mem_write8(tile_ram, 0u);
	tile_ram++;
	last_tile_byte_address = tile_ram;
	tile_ram++;
	tile_ram_cursor = tile_ram;
	mem_write8(last_tile_byte_address, 0x10u);
	return tile_ram;
}

/* Unused: Draws a string of tall font glyphs with draw_tall_font_glyph, one per character, at the
   priority passed in; a slash character starts a new record with its own tile RAM position and priority
   and a question mark ends the string. */
void draw_large_glyph_text_with_priority_and_sections(uint8_t priority, uint32_t tile_ram, uint32_t text_data)
{
	uint16_t glyph_code = 0;
	uint32_t tile_data = 0;

	tile_data = draw_score_with_font_ADDRESS;
	priority = (uint8_t)(priority << 5);
	for (;;)
	{
		glyph_code = mem_read8(text_data);
		text_data++;
		if (glyph_code == 0x3Fu)
			break;
		if (glyph_code == 0x2Fu)
		{
			tile_ram = mem_read32(text_data);
			tile_ram_cursor = tile_ram;
			text_data += 4u;
			priority = (uint8_t)(mem_read8(text_data) << 5);
			text_data++;
			continue;
		}
		glyph_code = (uint8_t)(glyph_code - 0x30u);
		tile_ram = (tile_ram & ~0xFFFFu) | (tile_ram_cursor & 0xFFFFu);
		tile_ram = draw_tall_font_glyph(priority, glyph_code, tile_ram, tile_data);
	}
}

/* Unused: Blanks a string of tall font glyph cells with clear_tall_font_glyph, one per character; a
   slash character starts a new record with its own tile RAM position and a question mark ends the
   string. */
void clear_large_glyph_text_with_sections(uint32_t tile_ram, uint32_t text_data)
{
	uint8_t text_byte = 0;

	for (;;)
	{
		text_byte = mem_read8(text_data);
		text_data++;
		if (text_byte == 0x3Fu)
			break;
		if (text_byte == 0x2Fu)
		{
			tile_ram = mem_read32(text_data);
			tile_ram_cursor = tile_ram;
			text_data += 5u;
			continue;
		}
		tile_ram = (tile_ram & ~0xFFFFu) | (tile_ram_cursor & 0xFFFFu);
		tile_ram = clear_tall_font_glyph(tile_ram);
	}
}

/* Works out how far each scroll layer moved this frame: the x and y scroll positions of layer A, layer B
   and the third layer less the ones kept from the last frame, stored in the layer_a_moved, layer_b_moved
   and third_layer_moved variables. */
void compute_layer_movement(void)
{
	layer_a_moved_x = (((uint32_t)layer_a_scroll_x_high << 8u) | layer_a_scroll_x_low) - (uint16_t)(layer_a_last_x >> 16u);
	layer_a_moved_y = (uint16_t)(layer_a_scroll_y >> 16u) - (uint16_t)(layer_a_last_y >> 16u);
	layer_b_moved_x = (uint16_t)(layer_b_scroll_x >> 16u) - (uint16_t)(layer_b_last_x >> 16u);
	layer_b_moved_y = (uint16_t)(layer_b_scroll_y >> 16u) - (uint16_t)(layer_b_last_y >> 16u);
	third_layer_moved_x = (uint16_t)(third_scroll_x >> 16u) - (uint16_t)(third_layer_last_x >> 16u);
	third_layer_moved_y = (uint16_t)(third_scroll_y >> 16u) - (uint16_t)(third_layer_last_y >> 16u);
}

/* Runs one frame's hit checks between the objects: the first blocks' contacts with the players, then,
   while vblank_cleared_hold is 0, the objects' hits on the players (apply_object_hits_to_players and
   apply_late_block_hits_to_players), then the hits on the first blocks, on the main blocks and from the
   extra blocks. */
void CONSOLE_ORIGINAL(resolve_all_sprite_overlaps)(void)
{
	resolve_sprite_overlaps();
	if (vblank_cleared_hold == 0u)
	{
		apply_object_hits_to_players();
		apply_late_block_hits_to_players();
	}
	apply_hits_to_first_blocks();
	apply_hits_to_main_blocks();
	apply_hits_from_extra_blocks();
}

/* Checks each of the first four objects that has combat bit 7 against the four players in use, and when
   their boxes overlap and the player's state is not 4 hands the pair to resolve_object_player_contact. */
void resolve_sprite_overlaps(void)
{
	uint16_t abs_x_distance = 0, abs_y_distance = 0, box_height = 0, box_width = 0, box_x = 0, box_y = 0, d4 = 0, d5 = 0, d6 = 0, d7 = 0, later_x_gap = 0, later_x_overlap_limit = 0, later_y_gap = 0, later_y_overlap_limit = 0, x_gap = 0, x_overlap_limit = 0, x_reach = 0, y_gap = 0, y_overlap_limit = 0, y_reach = 0;
	uint32_t object = 0, object_2 = 0;
	uint16_t box_x_2 = 0, box_y_2 = 0, box_x_3 = 0, box_y_3 = 0, box_x_4 = 0, box_y_4 = 0, box_x_5 = 0, box_y_5 = 0;

	object = SPRITE_RAM;
	do
	{
		if ((OBJECT(object)->combat & 0x80u) != 0u)
		{
			box_x = OBJECT(object)->box_x;
			box_y = OBJECT(object)->box_y;
			box_width = OBJECT(object)->box_width;
			box_height = OBJECT(object)->box_height;
			object_2 = SPRITE_RAM + 0x1C80u;
			if ((OBJECT(SPRITE_RAM + 0x1C80u)->flags & 1u) != 0u)
			{
				x_reach = (uint16_t)(OBJECT(object_2)->box_width + box_width);
				box_x_2 = OBJECT(object_2)->box_x;
				abs_x_distance = (uint16_t)(box_x_2 - box_x);
				if (box_x_2 < box_x)
					abs_x_distance = (uint16_t)(0u - abs_x_distance);
				if (abs_x_distance <= x_reach)
				{
					y_reach = (uint16_t)(OBJECT(object_2)->box_height + box_height);
					box_y_2 = OBJECT(object_2)->box_y;
					abs_y_distance = (uint16_t)(box_y_2 - box_y);
					if (box_y_2 < box_y)
						abs_y_distance = (uint16_t)(0u - abs_y_distance);
					if (abs_y_distance <= y_reach && OBJECT(object_2)->state != 4u)
						resolve_object_player_contact(object, object_2);
				}
			}
			object_2 = SPRITE_RAM + 0x1F80u;
			if ((OBJECT(SPRITE_RAM + 0x1F80u)->flags & 1u) != 0u)
			{
				x_overlap_limit = (uint16_t)(OBJECT(object_2)->box_width + box_width);
				box_x_3 = OBJECT(object_2)->box_x;
				x_gap = (uint16_t)(box_x_3 - box_x);
				if (box_x_3 < box_x)
					x_gap = (uint16_t)(0u - x_gap);
				if (x_gap <= x_overlap_limit)
				{
					y_overlap_limit = (uint16_t)(OBJECT(object_2)->box_height + box_height);
					box_y_3 = OBJECT(object_2)->box_y;
					y_gap = (uint16_t)(box_y_3 - box_y);
					if (box_y_3 < box_y)
						y_gap = (uint16_t)(0u - y_gap);
					if (y_gap <= y_overlap_limit && OBJECT(object_2)->state != 4u)
						resolve_object_player_contact(object, object_2);
				}
			}
			object_2 = SPRITE_RAM + 0x2280u;
			if ((OBJECT(SPRITE_RAM + 0x2280u)->flags & 1u) != 0u)
			{
				later_x_overlap_limit = (uint16_t)(OBJECT(object_2)->box_width + box_width);
				box_x_4 = OBJECT(object_2)->box_x;
				later_x_gap = (uint16_t)(box_x_4 - box_x);
				if (box_x_4 < box_x)
					later_x_gap = (uint16_t)(0u - later_x_gap);
				if (later_x_gap <= later_x_overlap_limit)
				{
					later_y_overlap_limit = (uint16_t)(OBJECT(object_2)->box_height + box_height);
					box_y_4 = OBJECT(object_2)->box_y;
					later_y_gap = (uint16_t)(box_y_4 - box_y);
					if (box_y_4 < box_y)
						later_y_gap = (uint16_t)(0u - later_y_gap);
					if (later_y_gap <= later_y_overlap_limit && OBJECT(object_2)->state != 4u)
						resolve_object_player_contact(object, object_2);
				}
			}
			object_2 = SPRITE_RAM + 0x2580u;
			if ((OBJECT(SPRITE_RAM + 0x2580u)->flags & 1u) != 0u)
			{
				d6 = (uint16_t)(OBJECT(object_2)->box_width + box_width);
				box_x_5 = OBJECT(object_2)->box_x;
				d4 = (uint16_t)(box_x_5 - box_x);
				if (box_x_5 < box_x)
					d4 = (uint16_t)(0u - d4);
				if (d4 <= d6)
				{
					d7 = (uint16_t)(OBJECT(object_2)->box_height + box_height);
					box_y_5 = OBJECT(object_2)->box_y;
					d5 = (uint16_t)(box_y_5 - box_y);
					if (box_y_5 < box_y)
						d5 = (uint16_t)(0u - d5);
					if (d5 <= d7 && OBJECT(object_2)->state != 4u)
						resolve_object_player_contact(object, object_2);
				}
			}
		}
		object += 0x80u;
	} while (object != SPRITE_RAM + 0x200u);
}

/* Resolves one object touching a player: an object with attack 0 is only marked as touched by that
   player through note_player_contact; one with a nonzero attack, when the player has no hit pending,
   sets the player's hit from the object's angle and attack and sets its combat bit 0, and marks itself
   with a hit code of 10 or 11 chosen by the player's target_angle bits. */
void resolve_object_player_contact(uint32_t sprite, uint32_t related_sprite)
{
	uint8_t attack_state = 0, priority = 0;
	uint8_t attack_type = 0;

	attack_type = OBJECT(sprite)->attack & 0xFu;
	attack_state = attack_type;
	if (attack_type == 0u)
	{
		priority = 0u;
		if ((OBJECT(sprite)->combat & 1u) == 0u)
		{
			note_player_contact(priority, sprite, related_sprite);
			return;
		}
		return;
	}
	if ((OBJECT(related_sprite)->combat & 1u) != 0u || OBJECT(sprite)->hit == 0xAu)
		return;
	if (attack_state != 0xEu)
	{
		if (attack_state == 0xFu && (OBJECT(related_sprite)->target_angle & 2u) != 0u)
		{
			priority = 0xBu;
			note_player_contact(priority, sprite, related_sprite);
			OBJECT(related_sprite)->hit = ((OBJECT(sprite)->angle + 8u) & 0xF0u) | (OBJECT(sprite)->attack & 0xFu);
			OBJECT(related_sprite)->combat |= 1u;
			return;
		}
		priority = 0xAu;
		note_player_contact(priority, sprite, related_sprite);
		OBJECT(related_sprite)->hit = ((OBJECT(sprite)->angle + 8u) & 0xF0u) | (OBJECT(sprite)->attack & 0xFu);
		OBJECT(related_sprite)->combat |= 1u;
		return;
	}
	if ((OBJECT(related_sprite)->target_angle & 1u) == 0u)
	{
		priority = 0xAu;
		note_player_contact(priority, sprite, related_sprite);
	}
	else
	{
		priority = 0xBu;
		note_player_contact(priority, sprite, related_sprite);
	}
	OBJECT(related_sprite)->hit = ((OBJECT(sprite)->angle + 8u) & 0xF0u) | (OBJECT(sprite)->attack & 0xFu);
	OBJECT(related_sprite)->combat |= 1u;
}

/* Marks an object as in contact with a player: the low nibble of combat_detail becomes the player's bit
   (1, 2, 4 or 8 by which of the four player slots it is), combat is set to 1 and hit to the code passed
   in. */
void note_player_contact(uint8_t priority, uint32_t sprite, uint32_t sprite_ram)
{
	uint8_t player_bit = 0;

	player_bit = 1u;
	if (sprite_ram >= SPRITE_RAM + 0x1F80u)
	{
		player_bit = 2u;
		if (sprite_ram >= SPRITE_RAM + 0x2280u)
		{
			player_bit = 4u;
			if (sprite_ram >= SPRITE_RAM + 0x2580u)
				player_bit = 8u;
		}
	}
	OBJECT(sprite)->combat_detail = (OBJECT(sprite)->combat_detail & ~0xFu) | player_bit;
	OBJECT(sprite)->combat = 1u;
	OBJECT(sprite)->hit = priority;
}

/* For each object between the first four blocks and the players that has combat bit 7 and a box_width,
   finds the first player in order with combat bit 7, a contact_mask bit shared in bits 4 and 5, and an
   overlapping box, and gives the pair to copy_sprite_direction_to_target, so the player takes the
   object's hit. */
void apply_object_hits_to_players(void)
{
	bool first_candidate_rejected = false, second_candidate_rejected = false;
	uint16_t abs_x_distance = 0, abs_y_distance = 0, attacker_box_width = 0, box_height = 0, box_x = 0, box_y = 0, d4 = 0, d5 = 0, d6 = 0, d7 = 0, later_x_gap = 0, later_x_overlap_limit = 0, later_y_gap = 0, later_y_overlap_limit = 0, x_gap = 0, x_overlap_limit = 0, x_reach = 0, y_gap = 0, y_overlap_limit = 0, y_reach = 0;
	uint32_t object = 0, object_2 = 0;
	uint16_t box_width = 0, box_x_2 = 0, box_y_2 = 0, box_x_3 = 0, box_y_3 = 0, box_x_4 = 0, box_y_4 = 0, box_x_5 = 0, box_y_5 = 0;

	object = SPRITE_RAM + 0x200u;
	do
	{
		if ((OBJECT(object)->combat & 0x80u) != 0u)
		{
			box_x = OBJECT(object)->box_x;
			box_y = OBJECT(object)->box_y;
			box_width = OBJECT(object)->box_width;
			attacker_box_width = box_width;
			if (box_width != 0u)
			{
				box_height = OBJECT(object)->box_height;
				object_2 = SPRITE_RAM + 0x1C80u;
				first_candidate_rejected = (OBJECT(SPRITE_RAM + 0x1C80u)->combat & 0x80u) == 0u || (OBJECT(object_2)->contact_mask & 0x30u & OBJECT(object)->contact_mask) == 0u;
				if (!first_candidate_rejected)
				{
					x_reach = (uint16_t)(OBJECT(object_2)->box_width + attacker_box_width);
					box_x_2 = OBJECT(object_2)->box_x;
					abs_x_distance = (uint16_t)(box_x_2 - box_x);
					if (box_x_2 < box_x)
						abs_x_distance = (uint16_t)(0u - abs_x_distance);
					first_candidate_rejected = x_reach < abs_x_distance;
					if (!first_candidate_rejected)
					{
						y_reach = (uint16_t)(OBJECT(object_2)->box_height + box_height);
						box_y_2 = OBJECT(object_2)->box_y;
						abs_y_distance = (uint16_t)(box_y_2 - box_y);
						if (box_y_2 < box_y)
							abs_y_distance = (uint16_t)(0u - abs_y_distance);
						first_candidate_rejected = y_reach < abs_y_distance;
						if (!first_candidate_rejected)
							copy_sprite_direction_to_target(object, object_2);
					}
				}
				if (first_candidate_rejected)
				{
					object_2 = SPRITE_RAM + 0x1F80u;
					second_candidate_rejected = (OBJECT(SPRITE_RAM + 0x1F80u)->combat & 0x80u) == 0u || (OBJECT(object_2)->contact_mask & 0x30u & OBJECT(object)->contact_mask) == 0u;
					if (!second_candidate_rejected)
					{
						x_overlap_limit = (uint16_t)(OBJECT(object_2)->box_width + attacker_box_width);
						box_x_3 = OBJECT(object_2)->box_x;
						x_gap = (uint16_t)(box_x_3 - box_x);
						if (box_x_3 < box_x)
							x_gap = (uint16_t)(0u - x_gap);
						second_candidate_rejected = x_overlap_limit < x_gap;
						if (!second_candidate_rejected)
						{
							y_overlap_limit = (uint16_t)(OBJECT(object_2)->box_height + box_height);
							box_y_3 = OBJECT(object_2)->box_y;
							y_gap = (uint16_t)(box_y_3 - box_y);
							if (box_y_3 < box_y)
								y_gap = (uint16_t)(0u - y_gap);
							second_candidate_rejected = y_overlap_limit < y_gap;
							if (!second_candidate_rejected)
								copy_sprite_direction_to_target(object, object_2);
						}
					}
					if (second_candidate_rejected)
					{
						object_2 = SPRITE_RAM + 0x2280u;
						if ((OBJECT(SPRITE_RAM + 0x2280u)->combat & 0x80u) == 0u || (OBJECT(object_2)->contact_mask & 0x30u & OBJECT(object)->contact_mask) == 0u)
						{
							object_2 = SPRITE_RAM + 0x2580u;
							if ((OBJECT(SPRITE_RAM + 0x2580u)->combat & 0x80u) != 0u && (OBJECT(object_2)->contact_mask & 0x30u & OBJECT(object)->contact_mask) != 0u)
							{
								d6 = (uint16_t)(OBJECT(object_2)->box_width + attacker_box_width);
								box_x_4 = OBJECT(object_2)->box_x;
								d4 = (uint16_t)(box_x_4 - box_x);
								if (box_x_4 < box_x)
									d4 = (uint16_t)(0u - d4);
								if (d4 <= d6)
								{
									d7 = (uint16_t)(OBJECT(object_2)->box_height + box_height);
									box_y_4 = OBJECT(object_2)->box_y;
									d5 = (uint16_t)(box_y_4 - box_y);
									if (box_y_4 < box_y)
										d5 = (uint16_t)(0u - d5);
									if (d5 <= d7)
										copy_sprite_direction_to_target(object, object_2);
								}
							}
						}
						else
						{
							later_x_overlap_limit = (uint16_t)(OBJECT(object_2)->box_width + attacker_box_width);
							box_x_5 = OBJECT(object_2)->box_x;
							later_x_gap = (uint16_t)(box_x_5 - box_x);
							if (box_x_5 < box_x)
								later_x_gap = (uint16_t)(0u - later_x_gap);
							if (later_x_overlap_limit < later_x_gap)
							{
								object_2 = SPRITE_RAM + 0x2580u;
								if ((OBJECT(SPRITE_RAM + 0x2580u)->combat & 0x80u) != 0u && (OBJECT(object_2)->contact_mask & 0x30u & OBJECT(object)->contact_mask) != 0u)
								{
									d6 = (uint16_t)(OBJECT(object_2)->box_width + attacker_box_width);
									box_x_4 = OBJECT(object_2)->box_x;
									d4 = (uint16_t)(box_x_4 - box_x);
									if (box_x_4 < box_x)
										d4 = (uint16_t)(0u - d4);
									if (d4 <= d6)
									{
										d7 = (uint16_t)(OBJECT(object_2)->box_height + box_height);
										box_y_4 = OBJECT(object_2)->box_y;
										d5 = (uint16_t)(box_y_4 - box_y);
										if (box_y_4 < box_y)
											d5 = (uint16_t)(0u - d5);
										if (d5 <= d7)
											copy_sprite_direction_to_target(object, object_2);
									}
								}
							}
							else
							{
								later_y_overlap_limit = (uint16_t)(OBJECT(object_2)->box_height + box_height);
								box_y_5 = OBJECT(object_2)->box_y;
								later_y_gap = (uint16_t)(box_y_5 - box_y);
								if (box_y_5 < box_y)
									later_y_gap = (uint16_t)(0u - later_y_gap);
								if (later_y_overlap_limit < later_y_gap)
								{
									object_2 = SPRITE_RAM + 0x2580u;
									if ((OBJECT(SPRITE_RAM + 0x2580u)->combat & 0x80u) != 0u && (OBJECT(object_2)->contact_mask & 0x30u & OBJECT(object)->contact_mask) != 0u)
									{
										d6 = (uint16_t)(OBJECT(object_2)->box_width + attacker_box_width);
										box_x_4 = OBJECT(object_2)->box_x;
										d4 = (uint16_t)(box_x_4 - box_x);
										if (box_x_4 < box_x)
											d4 = (uint16_t)(0u - d4);
										if (d4 <= d6)
										{
											d7 = (uint16_t)(OBJECT(object_2)->box_height + box_height);
											box_y_4 = OBJECT(object_2)->box_y;
											d5 = (uint16_t)(box_y_4 - box_y);
											if (box_y_4 < box_y)
												d5 = (uint16_t)(0u - d5);
											if (d5 <= d7)
												copy_sprite_direction_to_target(object, object_2);
										}
									}
								}
								else
									copy_sprite_direction_to_target(object, object_2);
							}
						}
					}
				}
			}
		}
		object += 0x80u;
	} while (object != SPRITE_RAM + 0x1C80u);
}

/* Marks the target's combat bit 0 and, if it was clear, sets the target's hit from the side the source
   is on (bit 7, from comparing their box_x values) and the low nibble of the source's attack. */
void copy_sprite_direction_to_target(uint32_t source, uint32_t target)
{
	uint32_t extend = 0;
	uint16_t box_x = 0;
	uint8_t combat = 0;
	uint16_t box_x_2 = 0;

	combat = OBJECT(target)->combat;
	OBJECT(target)->combat = combat | 1u;
	if ((combat & 1u) == 0u)
	{
		box_x = OBJECT(target)->box_x;
		box_x_2 = OBJECT(source)->box_x;
		extend = box_x < box_x_2;
		OBJECT(target)->hit = (m68k_shift(M68K_ROXR, (uint8_t)(box_x - box_x_2), 1u, extend, 8) & 0x80u) | (OBJECT(source)->attack & 0xFu);
	}
}

/* For each object in the late blocks (the last fourteen run by tick_all_game_objects) that has combat
   bit 7, finds the first player in order with combat bit 6 whose box overlaps and gives the pair to
   copy_sprite_angle_to_target, so the player takes the object's hit. */
void apply_late_block_hits_to_players(void)
{
	bool first_candidate_missed = false, second_candidate_missed = false;
	uint16_t abs_x_distance = 0, abs_y_distance = 0, box_height = 0, box_width = 0, box_x = 0, box_y = 0, d4 = 0, d5 = 0, d6 = 0, d7 = 0, later_x_gap = 0, later_x_overlap_limit = 0, later_y_gap = 0, later_y_overlap_limit = 0, x_gap = 0, x_overlap_limit = 0, x_reach = 0, y_gap = 0, y_overlap_limit = 0, y_reach = 0;
	uint32_t object = 0, object_2 = 0;
	uint16_t box_x_2 = 0, box_y_2 = 0, box_x_3 = 0, box_y_3 = 0, box_x_4 = 0, box_y_4 = 0, box_x_5 = 0, box_y_5 = 0;

	object = SPRITE_RAM + 0x3880u;
	do
	{
		if ((OBJECT(object)->combat & 0x80u) != 0u)
		{
			box_x = OBJECT(object)->box_x;
			box_y = OBJECT(object)->box_y;
			box_width = OBJECT(object)->box_width;
			box_height = OBJECT(object)->box_height;
			object_2 = SPRITE_RAM + 0x1C80u;
			first_candidate_missed = (OBJECT(SPRITE_RAM + 0x1C80u)->combat & 0x40u) == 0u;
			if (!first_candidate_missed)
			{
				x_reach = (uint16_t)(OBJECT(object_2)->box_width + box_width);
				box_x_2 = OBJECT(object_2)->box_x;
				abs_x_distance = (uint16_t)(box_x_2 - box_x);
				if (box_x_2 < box_x)
					abs_x_distance = (uint16_t)(0u - abs_x_distance);
				first_candidate_missed = x_reach < abs_x_distance;
				if (!first_candidate_missed)
				{
					y_reach = (uint16_t)(OBJECT(object_2)->box_height + box_height);
					box_y_2 = OBJECT(object_2)->box_y;
					abs_y_distance = (uint16_t)(box_y_2 - box_y);
					if (box_y_2 < box_y)
						abs_y_distance = (uint16_t)(0u - abs_y_distance);
					first_candidate_missed = y_reach < abs_y_distance;
					if (!first_candidate_missed)
						copy_sprite_angle_to_target(object, object_2);
				}
			}
			if (first_candidate_missed)
			{
				object_2 = SPRITE_RAM + 0x1F80u;
				second_candidate_missed = (OBJECT(SPRITE_RAM + 0x1F80u)->combat & 0x40u) == 0u;
				if (!second_candidate_missed)
				{
					x_overlap_limit = (uint16_t)(OBJECT(object_2)->box_width + box_width);
					box_x_3 = OBJECT(object_2)->box_x;
					x_gap = (uint16_t)(box_x_3 - box_x);
					if (box_x_3 < box_x)
						x_gap = (uint16_t)(0u - x_gap);
					second_candidate_missed = x_overlap_limit < x_gap;
					if (!second_candidate_missed)
					{
						y_overlap_limit = (uint16_t)(OBJECT(object_2)->box_height + box_height);
						box_y_3 = OBJECT(object_2)->box_y;
						y_gap = (uint16_t)(box_y_3 - box_y);
						if (box_y_3 < box_y)
							y_gap = (uint16_t)(0u - y_gap);
						second_candidate_missed = y_overlap_limit < y_gap;
						if (!second_candidate_missed)
							copy_sprite_angle_to_target(object, object_2);
					}
				}
				if (second_candidate_missed)
				{
					object_2 = SPRITE_RAM + 0x2280u;
					if ((OBJECT(SPRITE_RAM + 0x2280u)->combat & 0x40u) == 0u)
					{
						object_2 = SPRITE_RAM + 0x2580u;
						if ((OBJECT(SPRITE_RAM + 0x2580u)->combat & 0x40u) != 0u)
						{
							d6 = (uint16_t)(OBJECT(object_2)->box_width + box_width);
							box_x_4 = OBJECT(object_2)->box_x;
							d4 = (uint16_t)(box_x_4 - box_x);
							if (box_x_4 < box_x)
								d4 = (uint16_t)(0u - d4);
							if (d4 <= d6)
							{
								d7 = (uint16_t)(OBJECT(object_2)->box_height + box_height);
								box_y_4 = OBJECT(object_2)->box_y;
								d5 = (uint16_t)(box_y_4 - box_y);
								if (box_y_4 < box_y)
									d5 = (uint16_t)(0u - d5);
								if (d5 <= d7)
									copy_sprite_angle_to_target(object, object_2);
							}
						}
					}
					else
					{
						later_x_overlap_limit = (uint16_t)(OBJECT(object_2)->box_width + box_width);
						box_x_5 = OBJECT(object_2)->box_x;
						later_x_gap = (uint16_t)(box_x_5 - box_x);
						if (box_x_5 < box_x)
							later_x_gap = (uint16_t)(0u - later_x_gap);
						if (later_x_overlap_limit < later_x_gap)
						{
							object_2 = SPRITE_RAM + 0x2580u;
							if ((OBJECT(SPRITE_RAM + 0x2580u)->combat & 0x40u) != 0u)
							{
								d6 = (uint16_t)(OBJECT(object_2)->box_width + box_width);
								box_x_4 = OBJECT(object_2)->box_x;
								d4 = (uint16_t)(box_x_4 - box_x);
								if (box_x_4 < box_x)
									d4 = (uint16_t)(0u - d4);
								if (d4 <= d6)
								{
									d7 = (uint16_t)(OBJECT(object_2)->box_height + box_height);
									box_y_4 = OBJECT(object_2)->box_y;
									d5 = (uint16_t)(box_y_4 - box_y);
									if (box_y_4 < box_y)
										d5 = (uint16_t)(0u - d5);
									if (d5 <= d7)
										copy_sprite_angle_to_target(object, object_2);
								}
							}
						}
						else
						{
							later_y_overlap_limit = (uint16_t)(OBJECT(object_2)->box_height + box_height);
							box_y_5 = OBJECT(object_2)->box_y;
							later_y_gap = (uint16_t)(box_y_5 - box_y);
							if (box_y_5 < box_y)
								later_y_gap = (uint16_t)(0u - later_y_gap);
							if (later_y_overlap_limit < later_y_gap)
							{
								object_2 = SPRITE_RAM + 0x2580u;
								if ((OBJECT(SPRITE_RAM + 0x2580u)->combat & 0x40u) != 0u)
								{
									d6 = (uint16_t)(OBJECT(object_2)->box_width + box_width);
									box_x_4 = OBJECT(object_2)->box_x;
									d4 = (uint16_t)(box_x_4 - box_x);
									if (box_x_4 < box_x)
										d4 = (uint16_t)(0u - d4);
									if (d4 <= d6)
									{
										d7 = (uint16_t)(OBJECT(object_2)->box_height + box_height);
										box_y_4 = OBJECT(object_2)->box_y;
										d5 = (uint16_t)(box_y_4 - box_y);
										if (box_y_4 < box_y)
											d5 = (uint16_t)(0u - d5);
										if (d5 <= d7)
											copy_sprite_angle_to_target(object, object_2);
									}
								}
							}
							else
								copy_sprite_angle_to_target(object, object_2);
						}
					}
				}
			}
		}
		object += 0x80u;
	} while (object != SPRITE_RAM + 0x3F80u);
}

/* Marks the target's combat bit 0 and, if it was clear, sets the target's hit from the source's angle
   (plus 8, high nibble kept) and the low nibble of its attack, and sets the source's combat bit 0 too. */
void copy_sprite_angle_to_target(uint32_t source, uint32_t target)
{
	uint8_t combat = 0;

	combat = OBJECT(target)->combat;
	OBJECT(target)->combat = combat | 1u;
	if ((combat & 1u) == 0u)
	{
		OBJECT(target)->hit = ((OBJECT(source)->angle + 8u) & 0xF0u) | (OBJECT(source)->attack & 0xFu);
		OBJECT(source)->combat |= 1u;
	}
}

/* For each of the first four objects with combat bit 6, finds the first object among the six blocks
   after the fourteen that follow them with combat bit 7, a contact_mask bit shared in bits 4 and 5, and
   an overlapping box, and gives the pair to copy_sprite_direction_from_target, so the first object takes
   the hit. */
void apply_hits_to_first_blocks(void)
{
	uint16_t box_height = 0, box_width = 0, box_x = 0, box_y = 0, combined_height = 0, combined_width = 0, x_distance = 0, y_distance = 0;
	uint32_t object = 0, object_2 = 0;
	uint16_t box_x_2 = 0, box_y_2 = 0;

	object = SPRITE_RAM;
	do
	{
		if ((OBJECT(object)->combat & 0x40u) != 0u)
		{
			box_x = OBJECT(object)->box_x;
			box_y = OBJECT(object)->box_y;
			box_width = OBJECT(object)->box_width;
			box_height = OBJECT(object)->box_height;
			object_2 = SPRITE_RAM + 0x900u;
			do
			{
				if ((OBJECT(object_2)->combat & 0x80u) != 0u && (OBJECT(object_2)->contact_mask & 0x30u & OBJECT(object)->contact_mask) != 0u)
				{
					combined_width = (uint16_t)(OBJECT(object_2)->box_width + box_width);
					box_x_2 = OBJECT(object_2)->box_x;
					x_distance = (uint16_t)(box_x_2 - box_x);
					if (box_x_2 < box_x)
						x_distance = (uint16_t)(0u - x_distance);
					if (x_distance <= combined_width)
					{
						combined_height = (uint16_t)(OBJECT(object_2)->box_height + box_height);
						box_y_2 = OBJECT(object_2)->box_y;
						y_distance = (uint16_t)(box_y_2 - box_y);
						if (box_y_2 < box_y)
							y_distance = (uint16_t)(0u - y_distance);
						if (y_distance <= combined_height)
						{
							copy_sprite_direction_from_target(object, object_2);
							break;
						}
					}
				}
				object_2 += 0x80u;
			} while (object_2 != SPRITE_RAM + 0xC00u);
		}
		object += 0x80u;
	} while (object != SPRITE_RAM + 0x200u);
}

/* Marks the source's combat bit 0 and, if it was clear, sets the target's combat bit 0, clears the low
   nibble of its combat_detail and sets its hit from the side the source is on (bit 7, from comparing
   their box_x values) and the low nibble of the source's attack. */
void copy_sprite_direction_from_target(uint32_t target, uint32_t source)
{
	uint32_t extend = 0;
	uint16_t box_x = 0;
	uint8_t combat = 0;
	uint16_t box_x_2 = 0;

	combat = OBJECT(source)->combat;
	OBJECT(source)->combat = combat | 1u;
	if ((combat & 1u) == 0u)
	{
		OBJECT(target)->combat |= 1u;
		OBJECT(target)->combat_detail &= ~0xFu;
		box_x = OBJECT(target)->box_x;
		box_x_2 = OBJECT(source)->box_x;
		extend = box_x < box_x_2;
		OBJECT(target)->hit = (m68k_shift(M68K_ROXR, (uint8_t)(box_x - box_x_2), 1u, extend, 8) & 0x80u) | (OBJECT(source)->attack & 0xFu);
	}
}

/* For each object of the main run of 32 blocks that has combat bit 6, finds the first object among the
   twenty blocks after the first four with combat bit 7, a contact_mask bit shared in bits 4 and 5, and
   an overlapping box, and gives the pair to sync_sprite_layer_flags, so the first object takes the hit. */
void apply_hits_to_main_blocks(void)
{
	uint16_t box_height = 0, box_width = 0, box_x = 0, box_y = 0, combined_height = 0, combined_width = 0, x_axis_distance = 0, y_axis_distance = 0;
	uint32_t object = 0, object_2 = 0;
	uint16_t box_x_2 = 0, box_y_2 = 0;

	object = SPRITE_RAM + 0xC00u;
	do
	{
		if ((OBJECT(object)->combat & 0x40u) != 0u)
		{
			box_x = OBJECT(object)->box_x;
			box_y = OBJECT(object)->box_y;
			box_width = OBJECT(object)->box_width;
			box_height = OBJECT(object)->box_height;
			object_2 = SPRITE_RAM + 0x200u;
			do
			{
				if ((OBJECT(object_2)->combat & 0x80u) != 0u && (OBJECT(object_2)->contact_mask & 0x30u & OBJECT(object)->contact_mask) != 0u)
				{
					combined_width = (uint16_t)(OBJECT(object_2)->box_width + box_width);
					box_x_2 = OBJECT(object_2)->box_x;
					x_axis_distance = (uint16_t)(box_x_2 - box_x);
					if (box_x_2 < box_x)
						x_axis_distance = (uint16_t)(0u - x_axis_distance);
					if (x_axis_distance <= combined_width)
					{
						combined_height = (uint16_t)(OBJECT(object_2)->box_height + box_height);
						box_y_2 = OBJECT(object_2)->box_y;
						y_axis_distance = (uint16_t)(box_y_2 - box_y);
						if (box_y_2 < box_y)
							y_axis_distance = (uint16_t)(0u - y_axis_distance);
						if (y_axis_distance <= combined_height)
						{
							sync_sprite_layer_flags(object, object_2);
							break;
						}
					}
				}
				object_2 += 0x80u;
			} while (object_2 != SPRITE_RAM + 0xC00u);
		}
		object += 0x80u;
	} while (object != SPRITE_RAM + 0x1C80u);
}

/* Marks the source's combat bit 0 and, if it was clear, sets the target's combat bit 0, copies the low
   nibble of the source's combat_detail into the target's and sets the target's hit from the side the
   source is on (bit 7, from comparing their box_x values) and the low nibble of the source's attack. */
void sync_sprite_layer_flags(uint32_t target_slot, uint32_t source_slot)
{
	uint32_t extend = 0;
	uint8_t source_detail_nibble = 0;
	uint16_t box_x = 0;
	uint8_t combat = 0;
	uint16_t box_x_2 = 0;

	combat = OBJECT(source_slot)->combat;
	OBJECT(source_slot)->combat = combat | 1u;
	if ((combat & 1u) == 0u)
	{
		OBJECT(target_slot)->combat |= 1u;
		source_detail_nibble = OBJECT(source_slot)->combat_detail & 0xFu;
		OBJECT(target_slot)->combat_detail &= ~0xFu;
		OBJECT(target_slot)->combat_detail |= source_detail_nibble;
		box_x = OBJECT(target_slot)->box_x;
		box_x_2 = OBJECT(source_slot)->box_x;
		extend = box_x < box_x_2;
		OBJECT(target_slot)->hit = (m68k_shift(M68K_ROXR, (uint8_t)(box_x - box_x_2), 1u, extend, 8) & 0x80u) | (OBJECT(source_slot)->attack & 0xFu);
	}
}

/* Scanning down from the last block of the main run to the first object, for each one with combat bit 6
   finds the first object among the extra blocks (the four runs of eight after the players) with combat
   bit 7 whose position is within the two boxes' size, and gives the pair to set_copy_sprite_priority, so
   the first object takes the hit. */
void apply_hits_from_extra_blocks(void)
{
	uint16_t box_height = 0, box_width = 0, box_x = 0, box_y = 0, combined_box_height = 0, combined_box_width = 0, x_overlap_distance = 0, y_overlap_distance = 0;
	uint32_t object = 0, object_2 = 0;
	uint16_t x = 0, y = 0;

	object = SPRITE_RAM + 0x1C00u;
	do
	{
		if ((OBJECT(object)->combat & 0x40u) != 0u)
		{
			box_x = OBJECT(object)->box_x;
			box_y = OBJECT(object)->box_y;
			box_width = OBJECT(object)->box_width;
			box_height = OBJECT(object)->box_height;
			object_2 = SPRITE_RAM + 0x2880u;
			do
			{
				if ((OBJECT(object_2)->combat & 0x80u) != 0u)
				{
					combined_box_width = (uint16_t)(OBJECT(object_2)->box_width + box_width);
					x = OBJECT(object_2)->x;
					x_overlap_distance = (uint16_t)(x - box_x);
					if (x < box_x)
						x_overlap_distance = (uint16_t)(0u - x_overlap_distance);
					if (x_overlap_distance <= combined_box_width)
					{
						combined_box_height = (uint16_t)(OBJECT(object_2)->box_height + box_height);
						y = OBJECT(object_2)->y;
						y_overlap_distance = (uint16_t)(y - box_y);
						if (y < box_y)
							y_overlap_distance = (uint16_t)(0u - y_overlap_distance);
						if (y_overlap_distance <= combined_box_height)
						{
							set_copy_sprite_priority(object, object_2);
							break;
						}
					}
				}
				object_2 += 0x80u;
			} while (object_2 != SPRITE_RAM + 0x3880u);
		}
		object -= 0x80u;
	} while (object != 0x17FF80u);
}

/* Marks the source's combat bit 0 and, if it was clear, gives the target, when it has no hit pending or
   cannot be hurt, a combat_detail low nibble that says which of the four runs of extra blocks the source
   is in (1, 2, 4 or 8), combat bit 0 and a hit made from the source's angle (plus 8) and attack nibble. */
void set_copy_sprite_priority(uint32_t target_slot, uint32_t source_slot)
{
	uint8_t source_run_bit = 0;
	uint8_t combat = 0;

	combat = OBJECT(source_slot)->combat;
	OBJECT(source_slot)->combat = combat | 1u;
	if ((combat & 1u) != 0u)
		return;
	source_run_bit = 1u;
	if (source_slot >= SPRITE_RAM + 0x2C80u)
	{
		source_run_bit = 2u;
		if (source_slot >= SPRITE_RAM + 0x3080u)
		{
			source_run_bit = 4u;
			if (source_slot >= SPRITE_RAM + 0x3480u)
				source_run_bit = 8u;
		}
	}
	if (OBJECT(target_slot)->health == 0xFFFFu || (OBJECT(target_slot)->combat & 1u) == 0u)
	{
		OBJECT(target_slot)->combat_detail = (OBJECT(target_slot)->combat_detail & ~0xFu) | source_run_bit;
		OBJECT(target_slot)->combat |= 1u;
		OBJECT(target_slot)->hit = ((OBJECT(source_slot)->angle + 8u) & 0xF0u) | (OBJECT(source_slot)->attack & 0xFu);
	}
}

/* Scans the twenty blocks after the first four for the first object with combat bit 5 whose box contains
   the point offset from position_object by x_offset and y_offset; when one is found it returns the high
   nibble of its attack, the point's vertical distance worked out from the box's height, the object's
   slot and the carry flag set, and with none found the carry flag is clear. */
void find_object_box_at_point(uint16_t x_offset, uint16_t y_offset, uint32_t position_object, uint32_t *p_tile_number, uint32_t *p_y_distance, uint32_t *p_found_slot, uint32_t *p_zero, uint32_t *p_negative, uint32_t *p_overflow, uint32_t *p_sprite_found, uint32_t *p_sprite_found_x)
{
	uint16_t y_distance = (uint16_t)*p_y_distance;
	uint16_t box_width = 0, box_y = 0, target_x_position = 0;
	uint16_t box_x = 0, candidate_x_position = 0, box_y_2 = 0, candidate_y_position = 0;

	target_x_position = (uint16_t)(x_offset + OBJECT(position_object)->x);
	box_y = (uint16_t)(y_offset + OBJECT(position_object)->y);
	*p_found_slot = SPRITE_RAM + 0x200u;
	for (;;)
	{
		if ((OBJECT(*p_found_slot)->combat & 0x20u) != 0u)
		{
			y_distance = box_y;
			ground_distance_0_7 = y_distance;
			box_x = OBJECT(*p_found_slot)->box_x;
			candidate_x_position = target_x_position;
			box_width = (uint16_t)(candidate_x_position - box_x);
			probe_tile_kind_0_15 = box_width;
			if (candidate_x_position < box_x)
			{
				box_width = (uint16_t)(0u - box_width);
				probe_tile_kind_0_15 = box_width;
			}
			if (box_width <= OBJECT(*p_found_slot)->box_width)
			{
				box_y_2 = OBJECT(*p_found_slot)->box_y;
				candidate_y_position = y_distance;
				y_distance = (uint16_t)(candidate_y_position - box_y_2);
				ground_distance_0_7 = y_distance;
				if (candidate_y_position < box_y_2)
				{
					y_distance = (uint16_t)(0u - y_distance);
					ground_distance_0_7 = y_distance;
				}
				if (y_distance <= OBJECT(*p_found_slot)->box_height)
				{
					probe_tile_number_8_15 = 0u;
					*p_tile_number = OBJECT(*p_found_slot)->attack;
					*p_tile_number = *p_tile_number >> 4;
					if (OBJECT(*p_found_slot)->box_y <= box_y)
					{
						y_distance = (uint16_t)(0u - (y_distance - OBJECT(*p_found_slot)->box_height));
						ground_distance_0_7 = y_distance;
					}
					else
					{
						y_distance += OBJECT(*p_found_slot)->box_height;
						ground_distance_0_7 = y_distance;
					}
					*p_sprite_found_x = 1u;
					*p_negative = 0u;
					*p_zero = 0u;
					*p_overflow = 0u;
					*p_sprite_found = 1u;
					probe_y_0_15 = box_y;
					break;
				}
			}
		}
		*p_found_slot += 0x80u;
		if (*p_found_slot == SPRITE_RAM + 0xC00u)
		{
			*p_sprite_found_x = 0u;
			*p_negative = 0u;
			*p_zero = 0u;
			*p_overflow = 0u;
			*p_sprite_found = 0u;
			probe_y_0_15 = box_y;
			break;
		}
	}
	*p_y_distance = (*p_y_distance & 0xFFFF0000u) | y_distance;
}

/* Scans backwards through the same twenty blocks as find_object_box_at_point for the first object with
   combat bit 4 whose box contains the point offset from offset_source by target_x and target_y,
   returning the high nibble of its attack, the vertical distance worked out from its box, its slot and a
   found flag. */
void find_object_box_at_point_reverse(uint16_t target_x, uint16_t target_y, uint32_t offset_source, uint32_t *p_found_flags, uint32_t *p_distance, uint32_t *p_sprite_slot, uint32_t *p_sprite_found)
{
	uint16_t distance = (uint16_t)*p_distance;
	uint16_t adjusted_target_x = 0, box_width = 0, box_y = 0;
	uint16_t box_x = 0, target_x_copy = 0, box_y_2 = 0, target_y_copy = 0;

	adjusted_target_x = (uint16_t)(target_x + OBJECT(offset_source)->x);
	box_y = (uint16_t)(target_y + OBJECT(offset_source)->y);
	*p_sprite_slot = SPRITE_RAM + 0xB80u;
	for (;;)
	{
		if ((OBJECT(*p_sprite_slot)->combat & 0x10u) != 0u)
		{
			distance = box_y;
			ground_distance_0_7 = distance;
			box_x = OBJECT(*p_sprite_slot)->box_x;
			target_x_copy = adjusted_target_x;
			box_width = (uint16_t)(target_x_copy - box_x);
			probe_tile_kind_0_15 = box_width;
			if (target_x_copy < box_x)
			{
				box_width = (uint16_t)(0u - box_width);
				probe_tile_kind_0_15 = box_width;
			}
			if (box_width <= OBJECT(*p_sprite_slot)->box_width)
			{
				box_y_2 = OBJECT(*p_sprite_slot)->box_y;
				target_y_copy = distance;
				distance = (uint16_t)(target_y_copy - box_y_2);
				ground_distance_0_7 = distance;
				if (target_y_copy < box_y_2)
				{
					distance = (uint16_t)(0u - distance);
					ground_distance_0_7 = distance;
				}
				if (distance <= OBJECT(*p_sprite_slot)->box_height)
				{
					probe_tile_number_8_15 = 0u;
					*p_found_flags = OBJECT(*p_sprite_slot)->attack;
					*p_found_flags = *p_found_flags >> 4;
					if (OBJECT(*p_sprite_slot)->box_y <= box_y)
					{
						distance = (uint16_t)(0u - (distance - OBJECT(*p_sprite_slot)->box_height));
						ground_distance_0_7 = distance;
					}
					else
					{
						distance += OBJECT(*p_sprite_slot)->box_height;
						ground_distance_0_7 = distance;
					}
					*p_sprite_found = 1u;
					probe_y_0_15 = box_y;
					break;
				}
			}
		}
		*p_sprite_slot -= 0x80u;
		if (*p_sprite_slot == SPRITE_RAM + 0x180u)
		{
			*p_sprite_found = 0u;
			probe_y_0_15 = box_y;
			break;
		}
	}
	*p_distance = (*p_distance & 0xFFFF0000u) | distance;
}

/* Scans the six blocks after the fourteen that follow the first four for the first object with combat
   bit 7, a contact_mask bit shared with the window object in bits 4 and 5, and a box overlapping the
   window's box, and hands the pair to copy_sprite_priority_and_flags, which makes the window take its
   hit. */
void find_visible_sprite_in_window(uint32_t window, uint32_t *p_y_range, uint32_t *p_x_range, uint32_t *p_y_distance, uint32_t *p_sprite_slot)
{
	uint16_t x_range = (uint16_t)*p_x_range;
	uint16_t y_distance = (uint16_t)*p_y_distance;
	uint16_t box_height = 0, box_width = 0, box_x = 0, box_y = 0, x_separation = 0, y_separation = 0;
	uint16_t box_x_2 = 0, box_y_2 = 0;

	box_x = OBJECT(window)->box_x;
	box_y = OBJECT(window)->box_y;
	box_width = OBJECT(window)->box_width;
	box_height = OBJECT(window)->box_height;
	*p_sprite_slot = SPRITE_RAM + 0x900u;
	do
	{
		if ((OBJECT(*p_sprite_slot)->combat & 0x80u) != 0u && (OBJECT(*p_sprite_slot)->contact_mask & 0x30u & OBJECT(window)->contact_mask) != 0u)
		{
			y_distance = (uint16_t)(OBJECT(*p_sprite_slot)->box_width + box_width);
			fetch_x_offset_0_7 = y_distance;
			box_x_2 = OBJECT(*p_sprite_slot)->box_x;
			x_separation = (uint16_t)(box_x_2 - box_x);
			probe_tile_kind_0_15 = x_separation;
			if (box_x_2 < box_x)
			{
				x_separation = (uint16_t)(0u - x_separation);
				probe_tile_kind_0_15 = x_separation;
			}
			if (x_separation <= y_distance)
			{
				y_separation = (uint16_t)(OBJECT(*p_sprite_slot)->box_height + box_height);
				box_y_2 = OBJECT(*p_sprite_slot)->box_y;
				x_range = (uint16_t)(box_y_2 - box_y);
				ground_distance_0_7 = x_range;
				if (box_y_2 < box_y)
				{
					x_range = (uint16_t)(0u - x_range);
					ground_distance_0_7 = x_range;
				}
				if (x_range <= y_separation)
				{
					copy_sprite_priority_and_flags(window, *p_sprite_slot);
					break;
				}
			}
		}
		*p_sprite_slot += 0x80u;
	} while (*p_sprite_slot != SPRITE_RAM + 0xC00u);
	probe_y_0_15 = box_y;
	second_probe_x_0_15 = box_width;
	probe_tile_number_8_15 = box_height;
	*p_y_range = (*p_y_range & 0xFFFF0000u) | box_height;
	*p_x_range = (*p_x_range & 0xFFFF0000u) | x_range;
	*p_y_distance = (*p_y_distance & 0xFFFF0000u) | y_distance;
}

/* Sets the low byte of the source's countdown to 255 and the destination's combat bit 0, copies the low
   nibble of the source's combat_detail into the destination's and sets the destination's hit from the
   side the source is on (bit 7, from comparing their box_x values) and the low nibble of the source's
   attack. */
void copy_sprite_priority_and_flags(uint32_t destination, uint32_t source)
{
	uint32_t extend = 0;
	uint8_t source_attack_nibble = 0, source_detail_nibble = 0;
	uint16_t box_x = 0;
	uint16_t box_x_2 = 0;

	OBJECT(source)->countdown = (OBJECT(source)->countdown & 0xFF00u) | 0xFFu;
	OBJECT(destination)->combat |= 1u;
	source_detail_nibble = OBJECT(source)->combat_detail & 0xFu;
	OBJECT(destination)->combat_detail &= ~0xFu;
	OBJECT(destination)->combat_detail |= source_detail_nibble;
	box_x = OBJECT(destination)->box_x;
	box_x_2 = OBJECT(source)->box_x;
	extend = box_x < box_x_2;
	source_attack_nibble = OBJECT(source)->attack & 0xFu;
	OBJECT(destination)->hit = (m68k_shift(M68K_ROXR, (uint8_t)(box_x - box_x_2), 1u, extend, 8) & 0x80u) | source_attack_nibble;
	fetch_x_offset_0_7 = source_attack_nibble;
}

/* Moves the object three blocks after the one given upward: adds its y_acceleration to y_speed (kept
   above a maximum upward speed), moves y by it, and when y reaches the height in the high word of its
   link sets sprite_y to that height and zeroes its y_acceleration and y_speed; does nothing if its flags
   bit 6 is set or its y_acceleration is 0. */
uint32_t rise_part_to_target_height(uint32_t scroll_value, uint32_t layer)
{
	uint32_t y_position_fixed = 0;

	if ((OBJECT(layer + 0x180u)->flags & 0x40u) != 0u || (uint16_t)OBJECT(layer + 0x180u)->y_acceleration == 0u)
		return scroll_value;
	OBJECT(layer + 0x180u)->y_speed += OBJECT(layer + 0x180u)->y_acceleration;
	if ((uint16_t)OBJECT(layer + 0x180u)->y_speed < 0xF900u)
		OBJECT(layer + 0x180u)->y_speed = -0x700;
	scroll_value = (uint32_t)OBJECT(layer + 0x180u)->y_speed << 8;
	y_position_fixed = OBJECT(layer + 0x180u)->y_fixed + scroll_value;
	OBJECT(layer + 0x180u)->y_fraction = y_position_fixed;
	OBJECT(layer + 0x180u)->y = y_position_fixed >> 16;
	OBJECT(layer + 0x180u)->sprite_y = OBJECT(layer + 0x180u)->y;
	scroll_value = (scroll_value & ~0xFFFFu) | (uint16_t)(OBJECT(layer + 0x180u)->link >> 16u);
	probe_x_8_15 = scroll_value;
	if (OBJECT(layer + 0x180u)->y <= (uint16_t)scroll_value)
	{
		OBJECT(layer + 0x180u)->sprite_y = scroll_value;
		OBJECT(layer + 0x180u)->y_acceleration = 0;
		OBJECT(layer + 0x180u)->y_speed = 0;
	}
	return scroll_value;
}

/* Clears the boss_objects table, then fills it with the address of every object in use among the
   fourteen blocks after the first four whose kind is minus 22. */
uint32_t collect_boss_objects(void)
{
	uint32_t boss_table_cursor = 0, count = 0, object = 0, table_write_pointer = 0;
	uint16_t slot_index = 0;

	table_write_pointer = boss_objects_ADDRESS;
	count = 7u;
	do
	{
		mem_write16(table_write_pointer + 2u, 0u);
		mem_write16(table_write_pointer, 0u);
		slot_index = count - 1u;
		count = slot_index;
		table_write_pointer += 4u;
	} while (slot_index != 0xFFFFu);
	boss_table_cursor = boss_objects_ADDRESS;
	object = SPRITE_RAM + 0x200u;
	do
	{
		if (OBJECT(object)->flags != 0u && OBJECT(object)->kind == 0xEAu)
		{
			mem_write32(boss_table_cursor, object);
			boss_table_cursor += 4u;
		}
		object += 0x80u;
	} while (object < SPRITE_RAM + 0x900u);
	nearby_player = boss_table_cursor;
	probe_x_8_15 = count;
	return count;
}

/* Calls the handler for the state of a kind minus 22 object: the first loads its parts, the second sets
   it back to state 1 (restart_object_at_first_state) and the third is the idle step. */
uint32_t dispatch_type_minus_22(uint32_t return_value, uint16_t sub_type, uint32_t object)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(type_minus_22_states, 0x8u + (uint32_t)(int16_t)sub_type);
	switch (jump_target)
	{
	case load_type_minus_22_parts_ADDRESS:
		return load_type_minus_22_parts(object);
	case restart_object_at_first_state_ADDRESS:
		restart_object_at_first_state(object);
		return return_value;
	case idle_object_step_ADDRESS:
		idle_object_step();
		return return_value;
	}
	unreachable();
}

/* Loads the kind minus 22 object's parts from the type_minus_22_parts table with
   load_object_data_from_table, sets its animation list, draw_order and animation, and moves it to its
   next state. */
uint32_t load_type_minus_22_parts(uint32_t object)
{
	uint32_t data_pointer = 0, ignored = 0, part_data = 0;

	OBJECT(object)->animations = hawkeye_hank_hatfield_first_animation_ADDRESS;
	data_pointer = type_minus_22_parts_ADDRESS;
	load_object_data_from_table(object, &part_data, &ignored, &data_pointer);
	OBJECT(object)->draw_order = 0x10u;
	OBJECT(object)->animation = 0xAu;
	OBJECT(object)->state++;
	return part_data;
}

/* Sets the object's state back to 1 and calls idle_object_step, which does nothing. */
void restart_object_at_first_state(uint32_t object)
{
	OBJECT(object)->state = 1u;
	idle_object_step();
}

/* Does nothing: the empty step of the kind minus 22 object's third state. */
void idle_object_step(void)
{
}

/* Starts layer A's animated tiles as the scroll reaches them: while layer_a_progress has come to the
   next entry of layer_a_animated_tile_list (the progress it is due at, x, y and the offset of its
   batch), read_animated_tile_entry reads it and start_animated_tile_batch puts the batch's blocks in the
   slots, as layer 1's. An entry still ahead ends it, and so does one with no free slot, which stays next
   in the list. */
void CONSOLE_ORIGINAL(place_layer_a_animated_tiles)(uint32_t *p_flags_or_x, uint32_t *p_delay_or_y, uint32_t *p_layer, uint32_t *p_metatile_table)
{
	uint32_t no_free_slot = 0;
	uint16_t progress_to_entry = 0;
	uint32_t batch = 0, batch_x = 0, batch_y = 0, list_cursor = 0;
	uint16_t progress = 0, entry_progress = 0;

	for (;;)
	{
		list_cursor = layer_a_animated_tile_list;
		progress = layer_a_progress;
		entry_progress = mem_read16(list_cursor);
		progress_to_entry = (uint16_t)(entry_progress - progress);
		list_cursor += 2u;
		if (progress < entry_progress)
			break;
		read_animated_tile_entry(progress_to_entry, &batch_x, &batch_y, &list_cursor, &no_free_slot);
		if (no_free_slot)
			break;
		layer_a_animated_tile_list = list_cursor;
		*p_layer = 1u;
		batch = script_arguments;
		start_animated_tile_batch(*p_layer, batch_x, batch_y, batch, p_flags_or_x, p_delay_or_y, p_metatile_table);
	}
}

/* Starts layer B's animated tiles as the scroll reaches them: place_layer_a_animated_tiles with
   layer_b_animated_tile_list and layer_b_progress, its blocks layer 2's. */
void CONSOLE_ORIGINAL(place_layer_b_animated_tiles)(uint32_t *p_flags_or_x, uint32_t *p_delay_or_y, uint32_t *p_layer, uint32_t *p_metatile_table)
{
	uint32_t no_free_slot = 0;
	uint16_t progress_to_entry = 0;
	uint32_t batch = 0, batch_x = 0, batch_y = 0, list_cursor = 0;
	uint16_t progress = 0, entry_progress = 0;

	for (;;)
	{
		list_cursor = layer_b_animated_tile_list;
		progress = (uint16_t)(layer_b_progress >> 16u);
		entry_progress = mem_read16(list_cursor);
		progress_to_entry = (uint16_t)(entry_progress - progress);
		list_cursor += 2u;
		if (progress < entry_progress)
			break;
		read_animated_tile_entry(progress_to_entry, &batch_x, &batch_y, &list_cursor, &no_free_slot);
		if (no_free_slot)
			break;
		layer_b_animated_tile_list = list_cursor;
		*p_layer = 2u;
		batch = script_arguments;
		start_animated_tile_batch(*p_layer, batch_x, batch_y, batch, p_flags_or_x, p_delay_or_y, p_metatile_table);
	}
}

/* Reads what follows the progress in an entry of a layer's list of animated tiles: its x and y, each
   moved by how far the scroll has gone past the entry when layer A moves on that axis (layer A's speeds,
   for layer B's list too), and the offset of its batch in animated_tile_batches, whose address it leaves
   in script_arguments. no_free_slot is set when animated_tile_slots has no free slot, or only the first
   one for a batch of more than one block. */
void read_animated_tile_entry(uint16_t progress_to_entry, uint32_t *p_batch_x, uint32_t *p_batch_y, uint32_t *p_entry_pointer, uint32_t *p_no_free_slot)
{
	uint16_t batch_blocks = 0, batch_x = 0, batch_y = 0, count = 0, max_slot_scan_count = 0, y_correction = 0;
	uint32_t batch = 0, slot = 0;
	uint16_t slot_count_remaining = 0, slots_remaining = 0;

	batch_x = mem_read16(*p_entry_pointer);
	y_correction = progress_to_entry;
	*p_entry_pointer += 2u;
	if ((uint16_t)(layer_a_speed_x >> 16u) != 0u)
	{
		if ((int16_t)(uint16_t)(layer_a_speed_x >> 16u) < 0)
			progress_to_entry = (uint16_t)(0u - progress_to_entry);
		batch_x += progress_to_entry;
	}
	batch_y = mem_read16(*p_entry_pointer);
	*p_entry_pointer += 2u;
	if ((uint16_t)(layer_a_speed_y >> 16u) != 0u)
	{
		if ((int16_t)(uint16_t)(layer_a_speed_y >> 16u) < 0)
			y_correction = (uint16_t)(0u - y_correction);
		batch_y += y_correction;
	}
	batch = animated_tile_batches_ADDRESS + (int16_t)mem_read16(*p_entry_pointer);
	batch_blocks = ANIMATED_TILE_BATCH(batch)->blocks_less_one;
	batch_blocks = (batch_blocks & ~0xFFu) | (uint8_t)(batch_blocks + 1u);
	slot = animated_tile_slots_ADDRESS;
	max_slot_scan_count = 0x2Du;
	*p_entry_pointer += 2u;
	if (animated_tile_slots != 0u)
	{
		slot_count_remaining = max_slot_scan_count - 1u;
		count = slot_count_remaining;
		slot += 0xCu;
		if (slot_count_remaining != 0xFFFFu)
		{
			for (;;)
			{
				*p_no_free_slot = 0u;
				if (ANIMATED_TILE_SLOT(slot)->layer == 0u)
					break;
				slots_remaining = count - 1u;
				count = slots_remaining;
				slot += 0xCu;
				if (slots_remaining == 0xFFFFu)
				{
					*p_no_free_slot = 1u;
					break;
				}
			}
			script_arguments = batch;
		}
		else
		{
			*p_no_free_slot = 1u;
			script_arguments = batch;
		}
	}
	else
	{
		*p_no_free_slot = batch_blocks == 0u;
		if (batch_blocks == 1u)
			script_arguments = batch;
		else
		{
			slot_count_remaining = max_slot_scan_count - 1u;
			count = slot_count_remaining;
			slot += 0xCu;
			if (slot_count_remaining != 0xFFFFu)
			{
				for (;;)
				{
					*p_no_free_slot = 0u;
					if (ANIMATED_TILE_SLOT(slot)->layer == 0u)
						break;
					slots_remaining = count - 1u;
					count = slots_remaining;
					slot += 0xCu;
					if (slots_remaining == 0xFFFFu)
					{
						*p_no_free_slot = 1u;
						break;
					}
				}
				script_arguments = batch;
			}
			else
			{
				*p_no_free_slot = 1u;
				script_arguments = batch;
			}
		}
	}
	*p_batch_x = (*p_batch_x & 0xFFFF0000u) | batch_x;
	*p_batch_y = (*p_batch_y & 0xFFFF0000u) | batch_y;
}

/* Puts each block of a batch of animated tiles in a free one of animated_tile_slots: the slot, cleared,
   takes the layer (1 A, 2 B), the block's x and y (the batch's plus the block's own) and its script, by
   its offset in animated_tile_scripts, and step_animated_tile_script runs the script's first step. With
   no slot free the block is left out. */
void start_animated_tile_batch(uint8_t layer, uint16_t x, uint16_t y, uint32_t batch, uint32_t *p_flags_or_x, uint32_t *p_delay_or_y, uint32_t *p_metatile_table)
{
	uint32_t table_full = 0;
	uint16_t count = 0;
	uint32_t ignored = 0, script_pointer = 0, slot = 0, stepped_slot = 0;
	uint32_t saved_y = 0, saved_x = 0, saved_layer = 0, saved_block_count = 0, saved_block = 0, saved_fetch_x_offset_16 = 0;
	uint16_t blocks_left = 0;

	saved_fetch_x_offset_16 = fetch_x_offset_16_31;
	count = ANIMATED_TILE_BATCH(batch)->blocks_less_one;
	batch += 2u;
	do
	{
		saved_block_count = count;
		saved_layer = layer;
		saved_x = x;
		saved_y = y;
		find_free_animated_tile_slot(&slot, &table_full);
		if (table_full == 0u)
		{
			*p_metatile_table = clear_animated_tile_slot(slot);
			ANIMATED_TILE_SLOT(slot)->layer = layer;
			x += ANIMATED_TILE_BLOCK(batch)->x_offset;
			batch += 2u;
			y += ANIMATED_TILE_BLOCK(batch - 0x2u)->y_offset;
			ANIMATED_TILE_SLOT(slot)->x = x;
			ANIMATED_TILE_SLOT(slot)->y = y;
			batch += 2u;
			script_pointer = animated_tile_scripts_ADDRESS + (int16_t)ANIMATED_TILE_BLOCK(batch - 0x4u)->script_offset;
			batch += 2u;
			saved_block = batch;
			ANIMATED_TILE_SLOT(slot)->script_pointer = script_pointer;
			stepped_slot = slot;
			script_arguments = batch;
			step_animated_tile_script(stepped_slot, p_flags_or_x, p_delay_or_y, &ignored, p_metatile_table);
			batch = saved_block;
		}
		layer = saved_layer;
		x = saved_x;
		y = saved_y;
		blocks_left = saved_block_count - 1u;
		count = blocks_left;
	} while (blocks_left != 0xFFFFu);
	fetch_x_offset_16_31 = saved_fetch_x_offset_16;
	script_arguments = batch;
}

/* Finds the first free one of the 46 animated_tile_slots, the one whose layer is 0, and hands back its
   address; table_full is set when there is none. */
void find_free_animated_tile_slot(uint32_t *p_slot, uint32_t *p_table_full)
{
	uint16_t count = 0;
	uint16_t slots_remaining = 0;

	*p_slot = animated_tile_slots_ADDRESS;
	count = 0x2Du;
	do
	{
		*p_table_full = 0u;
		if (ANIMATED_TILE_SLOT(*p_slot)->layer == 0u)
		{
			return;
		}
		slots_remaining = count - 1u;
		count = slots_remaining;
		*p_slot += 0xCu;
	} while (slots_remaining != 0xFFFFu);
	*p_table_full = 1u;
}

/* Zeroes the twelve bytes of an animated tile's slot and returns the address just past it. */
uint32_t clear_animated_tile_slot(uint32_t slot)
{
	uint16_t count = 0;
	uint32_t slot_cursor = 0;
	uint16_t longs_left = 0;

	slot_cursor = slot;
	count = 2u;
	do
	{
		mem_write16(slot_cursor + 2u, 0u);
		mem_write16(slot_cursor, 0u);
		longs_left = count - 1u;
		count = longs_left;
		slot_cursor += 4u;
	} while (longs_left != 0xFFFFu);
	return slot_cursor;
}

/* Last step of the stage setup sequence: counts down substep_timer (set by the previous step) and on the
   frame it runs out clears boss_encounter_state. */
void wait_then_clear_boss_encounter_state(void)
{
	uint8_t delay_frame_remaining = 0;

	delay_frame_remaining = substep_timer;
	substep_timer = delay_frame_remaining - 1u;
	if (delay_frame_remaining != 1u)
		return;
	boss_encounter_state = 0u;
}

/* Runs the step of the first object's motion sequence picked by scene_minor_step: launch_first_object,
   redirect_first_object or clear_first_object_block. Returns their busy flag, which
   advance_map_script_step waits on before it parses the next map command. */
uint32_t dispatch_first_object_motion_step(void)
{
	switch (scene_minor_step)
	{
	case 0:
		return launch_first_object();
	case 1:
		return redirect_first_object();
	case 2:
		return clear_first_object_block();
	}
	unreachable();
}

/* Step 0 of the first object's motion: when its frame_time is zero, gives it a leftward x_speed, a
   y_speed and a y_acceleration, starts subsubstep_timer at 24 frames and moves to the next
   scene_minor_step. Leaves nearby_player pointing at it and always returns busy. */
uint32_t launch_first_object(void)
{
	uint32_t object = 0;

	object = SPRITE_RAM;
	if (OBJECT(SPRITE_RAM)->frame_time == 0u)
	{
		OBJECT(object)->x_speed = -0xA8;
		OBJECT(object)->y_speed = 0xC0;
		OBJECT(object)->y_acceleration = -6;
		subsubstep_timer = 0x18u;
		scene_minor_step++;
	}
	nearby_player = object;
	return 1u;
}

/* Step 1 of the first object's motion: waits out subsubstep_timer, then points nearby_player at the
   object, gives it a stronger leftward x_speed with no y_speed and a negative y_acceleration, sets
   subsubstep_timer to 8 and moves to the next scene_minor_step. Always returns busy. */
uint32_t redirect_first_object(void)
{
	uint8_t subsubstep_remaining = 0;

	subsubstep_remaining = subsubstep_timer;
	subsubstep_timer = subsubstep_remaining - 1u;
	if (subsubstep_remaining == 1u)
	{
		nearby_player = 0x180000u;
		OBJECT(SPRITE_RAM)->x_speed = -0x180;
		OBJECT(SPRITE_RAM)->y_speed = 0;
		OBJECT(SPRITE_RAM)->y_acceleration = -0x10;
		subsubstep_timer = 8u;
		scene_minor_step++;
	}
	return 1u;
}

/* Step 2 of the first object's motion: waits out subsubstep_timer (returning busy meanwhile), then
   zeroes the first object's whole block in the sprite RAM, leaves nearby_player after it and returns not
   busy so the map script goes on. */
uint32_t clear_first_object_block(void)
{
	uint32_t carry = 0;
	uint16_t count = 0;
	uint32_t sprite_ram_address = 0;
	uint8_t subsubstep_remaining = 0;
	uint16_t longs_left = 0;

	subsubstep_remaining = subsubstep_timer;
	subsubstep_timer = subsubstep_remaining - 1u;
	if (subsubstep_remaining != 1u)
	{
		carry = 1u;
		return carry;
	}
	sprite_ram_address = SPRITE_RAM;
	count = 0x1Fu;
	do
	{
		mem_write16(sprite_ram_address + 2u, 0u);
		mem_write16(sprite_ram_address, 0u);
		longs_left = count - 1u;
		count = longs_left;
		sprite_ram_address += 4u;
	} while (longs_left != 0xFFFFu);
	carry = 0u;
	nearby_player = sprite_ram_address;
	return carry;
}
