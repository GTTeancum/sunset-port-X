"""
Name:        game_profile.py
Description: what the shared core (tools/core, arcade-decomp) needs to know about this game: Sunset Riders
             (Konami GX064, 68000 + Z80, MAME's tmnt.cpp family), its ROM set and its paths
Version:     0.6.0
Created:     21-11-2026
Modified:    09-12-2026
Author:      Sebastian Toyos

Starts with what the ROM check and the 68000 static analysis read. Every later stage (coverage, data walk,
decompiler, scenarios) adds its part here, following TMNT's profile.
"""
from pathlib import Path

import ssriders_rom as rom

ROOT = Path(__file__).resolve().parent.parent
GAME = "Sunset Riders (arcade, Konami 1991)"     # in the generated files' headers
ROM_SET_TITLE = "Sunset Riders (ssriders, 4 Players ver EAC)"
BINARY = "ssriders"
GUARD = "SSRIDERS"                              # the generated headers' include guards: SSRIDERS_GAME_H...
CPU = "68000"
REFERENCE = "kref"                              # the reference (tools/core/konami/reference): check_scenarios.py runs
                                                # tests/controls on it
ANALYSIS = "m68000.analysis"                    # the static analysis and the disassembler of the 68000 (coverage.py
DISASSEMBLER = "m68000.disassembler"            # reads them; without them it takes the V60's)

# The 68000 exception vectors end at 0x400; the analysis takes nothing before this address as code
CODE_START = 0x400

# the data the engines read, walked from where the code hands it over (tools/data_walk.py; coverage.py counts it as
# described)
DATA_WALK = "data_walk"

# ======== the 68000 program's decompiler ========
# (tools/decompile.py: the core's m68000/decompile.py) and the board as the program's C sees it
# (runtime/include/ssriders/machine.h, runtime/src/machine.c: ssriders_read16 and ssriders_write16)
DECOMPILER = "m68000.decompile"
DECOMPILED = "29-11-2026"                       # when src/ was first written (its files' headers)
TRANSLATOR = "m68000.translate"                 # the translation scaffold (tools/recompile.py) for the 68000
OBJECT_REGISTER = "A0"                          # the object a handler runs on (012E86-012EA4: the handlers by the
                                                # signed byte at ($20,A0))
WORK_RAM_AREA = (0x104000, 0x108000)            # SSRIDERS_WORK_RAM, 16 KB; the stack's top, the reset's SSP, is 104E00
PROGRAM_AREA = (0x000000, 0x0C0000)             # SSRIDERS_PROGRAM_SIZE: the program and its data, no mirrors
# the board's devices, reached through the bus (their registers by the area's name and address): the palette, the
# K053245's sprite RAM, the inputs (1C0000-1C0006 the players, 1C0100 the coins, 1C0102 the EEPROM's lines and the
# test switch), 1C0200 and 1C0300 the board's control bytes, 1C0400 the watchdog, the 053990's RAM and its answer
# (1C0800; 1C0802 its sprites' priorities), the K053244's registers, the K053260's ports to the Z80 (5C0600-5C0603,
# 5C0604 its IRQ), the K053251's and the K052109's tile RAM
HARDWARE = [(0x140000, 0x141000, "PALETTE"), (0x180000, 0x184000, "SPRITES"), (0x1C0000, 0x1C0500, "IO"),
            (0x1C0500, 0x1C0580, "PROTECTION_RAM"), (0x1C0800, 0x1C0804, "PROTECTION"),
            (0x5A0000, 0x5A0020, "SPRITE_CONTROL"), (0x5C0600, 0x5C0606, "SOUND"), (0x5C0700, 0x5C0720, "PRIORITY"),
            (0x600000, 0x604000, "TILES")]
# a pointer the code works out into one of the board's devices is the device's, reached through the bus by name
DEVICE_AREAS = [(start, end) for start, end, _ in HARDWARE]
# reading these does something: the K053244's register 6 copies the sprite RAM into the buffer it draws, registers
# C-F read the sprite ROM (and move on); a read of 1C0400 resets the watchdog. A read there stays where its value goes
# unused
EFFECT_READ_AREAS = [(0x5A0000, 0x5A0020), (0x1C0400, 0x1C0402)]
# the game's structures that lie one after another at a fixed address: the objects, 128 blocks of 0x80 bytes, the
# whole of the sprite RAM (the K053245 sees 8 words of each, the even words of its first 0x20 bytes; the game keeps
# the object in the rest). Every loop over them steps 0x80 and reads the same fields: tick_all_game_objects
# (183880-183F7F), run_sprite_ram_handlers (180000-1812FF), update_active_sprite_objects (180000-181C7F). The animated
# tiles' 46 slots (animated_tile_slots, 1061D8) are not here: the test mode keeps its settings' bytes in the fourth
# (settings_write_status, settings_write_wait and settings_changed, 106200-106202), which read by their own names
STRUCT_ARRAYS = {
    "object": (0x180000, 128),
    "tile_slot": (0x105300, 80),
    "player_record": (0x104200, 4),   # the four players' blocks, 0x40 bytes each
    "player_character": (0x1041A4, 4),   # who each player plays
    "controls_byte": (0x104058, 8),   # the controls of the four players this frame, then a frame ago
    "player_damage": (0x10585A, 4),   # the damage each player has done to the boss
    "player_share": (0x105862, 5),   # the four players' shares of it and the zero one after them
    "coin_slot": (0x104020, 4),   # the coin slots' records
    "coin_counter": (0x104034, 2),   # the two coin counters' records
    "coin_credit": (0x104044, 4),   # the credits each player's coin slot has taken, one byte every two bytes
    "job_queue_entry": (0x104540, 224),   # (the job queue, 0x1C0 bytes of words: init_game_and_run_display_loop walks it by 2)
}
# the board's memories the game uses as plain memory: the sprite RAM, its objects (board(), game/support.h)
PLAIN_HARDWARE = ("SPRITES",)
# the board's memories, as game/support.h names them (addresses the code computes into them)
REGIONS = [(0x140000, 0x141000, "PALETTE_RAM"), (0x180000, 0x184000, "SPRITE_RAM"), (0x600000, 0x604000, "TILE_RAM")]
# the main loop finds no job here: the frame (001578 "movea.l $104014.l, A0", 00157E "move.w (A0), D1", 001580 "bmi
# $1578": the queue's next word, negative while it is empty)
FRAME_WAIT = 0x00157E
# the other wait for a frame: with the test switch held at power on, the boot waits for it to be let go (00170A-001724;
# 00170E "btst #7, $1c0103.l" reads it, ssriders/frame.h), which the controls do only at a frame
OTHER_FRAME_WAITS = {0x00170E: "SSRIDERS_SWITCH_WAIT"}
# TRAP #0 and #1 (001E90 "ori.w #$600, (A7)", 001E9A "andi.w #$f8ff, (A7)", each before RTE) change the interrupt mask
# of the code that takes them: their handlers keep the status register it had and write it back, changed
TRAP_STATUS = True
# the jumps through a state's handlers by a signed index (the byte at an object's +31, "ext.w"): the table symbols.txt
# describes has entries before the address the code loads, for the negative states
SIGNED_CODE_TABLES = True
# the VBLANK handler (001EF2, IRQ4's autovector) moves its return frame from the supervisor's stack to the user's
# (001F50 "move USP, A6" ... 001F5C "move A6, USP") and goes on in user mode (001F5E "move #$0, SR"): the C has no
# stack, so that stretch is left out
INTERRUPT_STACK_SWITCH = (0x001F50, 0x001F5E)
# the code that runs in supervisor mode only: the reset (up to 001536's move to SR, which leaves it), the four TRAP
# handlers (001E90-001ED7: the interrupt mask, and the two that restart the boot), the VBLANK handler's start (up to its
# move to SR); a privileged instruction there needs no check of the mode
SUPERVISOR_CODE = ((0x001000, 0x00153A), (0x001E90, 0x001ED8), (0x001EF2, 0x001F62))
# the calls through a register the static analysis cannot follow (the handler comes from a record whose address the
# code keeps in memory, or from a table indexed below its base): where their handlers are, for tools/register_calls.py,
# which tools/decompile.py hands the analysis where it finds none. ("table", NAME, OFFSET): the
# long at OFFSET of each record of symbols.txt's table; ("refs", KIND, FIELD): the FIELD refs of the assets' pieces of
# that kind; ("names", PREFIX): the refs the assets name so
REGISTER_CALLS = {
    # the sequencer's handlers through $105906 (00C826 "move.l (A6)+, D7", 00C82C "movea.l D7, A6"), as 05C17E's
    0x00C82E: (("table", "wave_sequence_priority_flicker_steps", 2), ("table", "wave_sequence_triple_flash_steps", 2),
               ("table", "wave_sequence_double_flash_steps", 2)),
    # the second table by the same signed byte (013BF4 "lea $15608.l, A6"): the analysis has the entries from its base
    # on, and the one before it, for -1, is described on its own
    0x013C0E: (("table", "object_handlers_015608_below", 0),),
    # an object's handler by the signed byte at its +20 (012E86 "lea $14f98.l, A6", 012E94 "movea.l (A6,D7.w), A6")
    0x012EA4: (("table", "object_handlers_below", 0), ("table", "object_handlers", 0)),
    # a step's handler (013022 "movea.l (A2)+, A6"): the steps the step lists lead to
    0x013024: (("refs", "step", "handler"), ("refs", "unused step", "handler")),
    # a stream's handler, the long before its arguments (013142 "movea.l (-$4,A6), A5")
    0x013146: (("names", "frame_command_"),),
    # the handler before an object's part record (01386C "movea.l ($48,A4), A5", 013870 "movea.l (-$4,A5), A6")
    0x013874: (("table", "rider_motion_records", 0), ("table", "outlaw_motion_records", 0)),
    # the screen items' code (017D56, 0182AC "movea.l (A3), A3": the record's +6)
    0x017D58: (("table", "test_settings_screen_lines", 6),),
    0x0182AE: (("table", "test_settings_screen_lines", 6),),
    # the two pairs of handler records' $14, $18 and $1C (04F31C "movea.l ($18,A1), A2" ...)
    0x04F2D4: (("table", "scroll_layer_records", 0x14),),
    0x04F324: (("table", "scroll_layer_records", 0x18),),
    0x04F33A: (("table", "scroll_layer_records", 0x1C),),
    0x04F500: (("table", "layer_render_records", 0x14),),
    0x04F530: (("table", "layer_render_records", 0x18),),
    0x04F546: (("table", "layer_render_records", 0x1C),),
    # the colour editor's handlers (code nothing calls), each picked from the table that follows the jump by a
    # routine that leaves it in A6 (00B230 "lea $b23c.l, A6", 00B236 "bsr $b59a", 00B23A "jmp (A6)"; 00B93E
    # "lea $b94a.l, A6", 00B944 "bsr $be20", 00B948 "jmp (A6)")
    0x00B23A: (("table", "colour_editor_area_key_handlers", 0),),
    0x00B2EA: (("table", "colour_editor_palette_key_handlers", 0),),
    0x00B394: (("table", "colour_editor_entry_key_handlers", 0),),
    0x00B418: (("table", "colour_editor_red_key_handlers", 0),),
    0x00B49C: (("table", "colour_editor_green_key_handlers", 0),),
    0x00B520: (("table", "colour_editor_blue_key_handlers", 0),),
    0x00B948: (("table", "sprite_editor_index_key_handlers", 0),),
    0x00B9E2: (("table", "sprite_editor_priority_key_handlers", 0),),
    0x00BA52: (("table", "sprite_editor_attributes_key_handlers", 0),),
    0x00BACC: (("table", "sprite_editor_code_key_handlers", 0),),
    0x00BB48: (("table", "sprite_editor_colour_key_handlers", 0),),
    0x00BBB0: (("table", "sprite_editor_x_key_handlers", 0),),
    0x00BC18: (("table", "sprite_editor_y_key_handlers", 0),),
    0x00BC80: (("table", "sprite_editor_zoom_y_key_handlers", 0),),
    0x00BCE8: (("table", "sprite_editor_zoom_x_key_handlers", 0),),
    0x00BD50: (("table", "sprite_editor_effect_key_handlers", 0),),
    0x00BDB8: (("table", "sprite_editor_code_step_key_handlers", 0),),
    # the protection's records' handler at +20 (05A634 "movea.l (A6), A6" with A6 at the record's +20)
    0x05A636: (("table", "protection_records", 20),),
}
# the stacks the program keeps as hand-written code does, which the core's slots do not follow: the whole function's stack
# in RAM, at the global memory_sp (decompiler/stack.py, ASSEMBLY_STACKS). The number to digits routine 008B5A leaves
# its digits below its LINK frame, pops its own return address and goes on through "jmp (A6)"; the routines that draw
# them (008C2E, 00955E, 0095EE, 009622, 00AE96) read them through a register and move SP past them ("lea (A7), A3" ...
# "lea (A3), A7; rts"); frame_command_jump_by_part_animation drops its return address and its caller's saved registers and goes on in
# the stream loop (01383E-01384E); func_0553F6 returns without the registers it pushed when the index is past its table
# of 11 handlers (055404 "bcc $55416", the original's bug on a way its callers never take)
ASSEMBLY_STACKS = True
# the routines that work on memory by its address, whatever is there: fills, copies, clears, decompressors and walks
# of display lists, and the digits written into a buffer (build/mem_access/classes.md, group G1); each with why
MEMORY_ROUTINES = {
    'fill_work_memory_rows': 'fill of a block of work RAM, eight groups of eight longs, written downward from a pointer',
    'fill_word_table_with_zeros': 'fill of a word table with zero pairs, count entries from an address',
    'clear_display_entry_table': 'clear of the sprite RAM, 320 words from its end',
    'clear_all_sprite_ram': 'clear of the whole sprite RAM',
    'clear_palette_fade_buffer': 'clear of the sprite RAM buffer, one zero in each five-word slot',
    'clear_first_object_block': 'clear of sprite RAM entries, a countdown spreading it over frames',
    'clear_attribute_strip': 'fill of a block of tile RAM with zeros, in pages of three',
    'clear_fade_buffer_slots': 'clear of a block of palette RAM from the bank base',
    'fill_three_tile_columns': 'fill of two text blocks of work RAM with a colour and row pattern',
    'fill_scroll_rows_with_blank': 'fill of rows of tile RAM with blank entries, wrapping the address',
    'fill_tile_ram_layers': 'fill of the tile RAM planes from a stream of row commands',
    'write_tile_quad': 'fill of four pixels at two tile rows',
    'fill_sprite_row_pair': 'writes a pair of sprite cells into the sprite RAM and moves on four',
    'fill_sprite_row_from_table': 'fills the sprite RAM from row definitions in a table (by fill_sprite_row_pair)',
    'fill_palettes_with_colour': 'fill of the entries of a linked structure with a repeating mask',
    'fill_display_rows': 'fill of the display rows from a command stream',
    'test_memory_pages': 'fills the palette RAM with a cycling pattern and compares it with the colour table',
    'test_tile_layer_pages': 'fills the video planes with a pattern and reads it back',
    'clear_font_glyph': 'clear of one or two sprites at a tile RAM position',
    'clear_tall_font_glyph': 'clear of two quads of tile RAM at four layer offsets',
    'clear_text_tile_and_draw_row': 'clear of two blocks of text tile rows, then a row of font sprites',
    'copy_metatile_block': 'copy of rows of metatile data from a table into tile RAM and a work buffer',
    'copy_palettes_from_list': 'copy of display entries between two lists',
    'draw_joystick_picture': 'copy of a 16-byte tile pattern from a table into video RAM',
    'draw_text_record': 'copy of a text string table, converting each pair of bytes',
    'copy_settings_to_wave_block': 'copy of 31 longwords from a table to a buffer',
    'load_default_high_scores': 'copy of the default high-score table into the work RAM',
    'load_graphics_table': 'copy of a graphics table from the ROM into the work RAM in interleaved row blocks',
    'reset_coin_settings_to_default': "copy of four longwords from a table into the sound CPU's table",
    'load_wave_tile_data': 'decoding of compressed rows from a source into the tile data buffer',
    'load_metatile_block': 'copy of the rows of a metatile block from the command stream into tile RAM',
    'copy_scroll_tile_strips': 'copy of rows of sprite pixels from a buffer into the sprite RAM',
    'step_palette_fade': 'copy of the sprite RAM buffer into video RAM, two nybbles to a word',
    'write_sprite_table_entries': 'copy of sprite entries from a source table into a destination buffer',
    'copy_palettes_from_pointer_list_one_step_brighter': 'copy of rows of longwords from a list, adding a fixed offset to each',
    'write_indexed_text_entry_to_tile_layer': 'copy of tile data from a table into video RAM, a spacing byte after each byte',
    'load_default_settings_over_the_free_play_block': "copy of a table of longwords from the program's data into the work RAM",
    'copy_first_part_word_at_offset_to_all_parts': "copy of a source object's data block, word by word, into another",
    'copy_object_data': "copy of a source object's data block, byte by byte, into another",
    'step_colour_cycles': 'walk of a display list of 63 entries copying words into a buffer',
    'process_display_command': 'walk of a display command: fills tile RAM or dispatches',
    'execute_display_command_list': 'walk of a display command list copying tiles and loading map sections',
    'write_tile_pair_run_from_stream': 'decode of a display list into video RAM bytes',
    'read_compressed_tile_row': 'decompression of a tile row from a table into a buffer',
    'draw_text_strings': 'decompression of a tile data block into the work RAM',
    'start_palette_fade_from_records': 'decompression of palette records into palette RAM writes',
    'start_palette_fade': 'decode of palette entries from a list into the video RAM buffer',
    'erase_text_entry': 'decompression of a text entry, a spacing value between the characters',
    'expand_text_block': 'expansion of a text block, a fill byte between the entries',
    'decode_font_encoding': 'decode of a font encoding into colour/pixel pairs',
    'draw_coin_a_rate': 'write of a waveform entry into the decoded font buffer',
    'draw_coin_b_rate': 'write of a second waveform entry into the decoded font buffer',
    'draw_text_entry_chars': 'reading of hex nibble pairs from a data stream into a 32-bit value',
    'start_colour_cycles': 'fill of a ten-byte-per-slot lookup table from an entry list',
    'stop_colour_cycles': 'search of the palette lookup table, clearing the matching slot',
    'read_edited_sprite_fields': "copy of the scroll layer's data from video memory into the shadow variables",
    'write_edited_sprite_fields': "copy of the scroll layer's shadow variables into video memory",
    'convert_value_to_decimal_digits': 'conversion of a BCD value, writing both results through pointers',
    'draw_six_digit_score': 'conversion of a BCD score into a six-digit buffer in video RAM',
    'draw_hex_word': 'write of a value as three pairs of BCD nibbles',
    'write_digit_cell': 'write of a BCD digit as two bytes into the score buffer',
    'write_digits_to_vram': 'write of BCD digit pairs from a stack buffer into video RAM',
    'write_score_digit_row': 'write of a score digit row into VRAM',
    'draw_two_digit_row_with_priority': 'write of a digit and a priority into the first VRAM bytes',
    'store_initials_in_table': 'write of two BCD digits into a line of the high-score entry buffer',
    'draw_bonus_score_row': 'clear of a block of tile RAM, then five font rows from a stack table',
    'draw_high_score_value': 'unpacking of BCD digit bytes into sprite quads in tile RAM',
    'advance_next_extra_life_score_by_further_extend_amount': 'addition of a four-digit BCD value to a five-digit BCD number in memory',
    'add_score_to_display': 'BCD addition of score digits into the display buffer',
    'draw_big_font_glyph': 'write of one or two quads of sprite data into tile RAM',
    'draw_tall_font_glyph': 'write of two quads of sprite data into tile RAM at four layer offsets',
    'refresh_character_select_sprites': 'setup of the four text layers and copy of the digit font patterns',
    'step_animated_tile_script': "copy of an animated tile's metatile into tile RAM",
    # memoria round (build/names/memoria.txt): clears, copies, queues, digits, text, tile and palette writers
    'clear_object_slots': 'clears a run of memory from the address it is given',
    'clear_object_word_fields': 'clears a run of memory from the address it is given',
    'load_sprite_table': 'copies a block of memory from one address to another',
    'find_free_block_in_run': 'scans a table of slots in the work RAM by pointer',
    'blink_edited_sprite': 'copies a block of memory from one address to another',
    'read_edited_sprite_flags': 'copies a block of memory from one address to another',
    'write_edited_sprite_flags': 'copies a block of memory from one address to another',
    'draw_initials_text': 'writes text, tiles or glyph cells into the tile RAM at the cursor it is given',
    'update_animated_tiles': 'scans a table of slots in the work RAM by pointer',
    'enqueue_job_word': 'appends to or takes from a circular queue by its pointer',
    'enqueue_job_words_from_table': 'appends to or takes from a circular queue by its pointer',
    'clear_memory_bytes': 'clears a run of memory from the address it is given',
    'write_row_scroll_values': 'writes tile entries into the tile RAM by address',
    'compute_block_checksum': 'adds up a block of memory by address',
    'dequeue_sound_byte': 'appends to or takes from a circular queue by its pointer',
    'enqueue_sound_byte': 'appends to or takes from a circular queue by its pointer',
    'write_settings_to_eeprom': 'copies a block of memory from one address to another',
    'check_settings_changed': 'copies a block of memory from one address to another',
    'copy_edited_settings_to_use': 'copies a block of memory from one address to another',
    'draw_premium_start_value': 'writes text, tiles or glyph cells into the tile RAM at the cursor it is given',
    'checksum_data_block': 'adds up a block of memory by address',
    'draw_difficulty_line': 'writes text, tiles or glyph cells into the tile RAM at the cursor it is given',
    'draw_lives_per_credit_line': 'writes text, tiles or glyph cells into the tile RAM at the cursor it is given',
    'draw_text_records_until_end': 'writes text, tiles or glyph cells into the tile RAM at the cursor it is given',
    'read_settings_from_eeprom': 'copies a block of memory from one address to another',
    'write_digits_blank_leading_zeros': 'writes the digits of a packed BCD record as cells into a buffer or the tile RAM',
    'blink_edited_palette_colour_between_black_and_white': 'reads or writes palette RAM entries by address',
    'compute_scroll_offset': 'writes tile entries into the tile RAM by address',
    'compute_tile_scroll_offset': 'writes tile entries into the tile RAM by address',
    'dispatch_display_command': 'writes tile entries into the tile RAM by address',
    'load_map_block_from_record': 'writes tile entries into the tile RAM by address',
    'locate_block_attribute_row': 'writes tile entries into the tile RAM by address',
    'locate_block_tile_row': 'writes tile entries into the tile RAM by address',
    'pack_red_green_blue_editor_fields_into_palette_colour': 'reads or writes palette RAM entries by address',
    'read_tile_run_first_byte': 'writes tile entries into the tile RAM by address',
    'record_all_player_inputs': 'appends a pair to the input log through its pointer',
    'record_player_one_input': 'appends a pair to the input log through its pointer',
    'record_player_three_input': 'appends a pair to the input log through its pointer',
    'record_player_two_input': 'appends a pair to the input log through its pointer',
    'render_scroll_tile_rows': 'writes tile entries into the tile RAM by address',
    'unpack_palette_colour_into_red_green_blue_editor_fields': 'reads or writes palette RAM entries by address',
    'write_blank_tile_entry': 'writes tile entries into the tile RAM by address',
    'write_counting_tile_run': 'writes tile entries into the tile RAM by address',
    'write_tile_run_from_stream': 'writes tile entries into the tile RAM by address',
    'copy_palette_from_record': 'reads or writes palette RAM entries by address',
    'get_fade_palette_address': 'reads or writes palette RAM entries by address',
    'load_listed_palettes_into_palette_banks': 'reads or writes palette RAM entries by address',
    'read_colour_cycle_address': 'reads or writes palette RAM entries by address',
    'read_palette_record_entry': 'reads or writes palette RAM entries by address',
    'draw_five_glyph_digits': 'writes the digits of a packed BCD record as cells into a buffer or the tile RAM',
    'draw_font_string_records': 'writes text, tiles or glyph cells into the tile RAM at the cursor it is given',
    'draw_four_glyph_digits': 'writes the digits of a packed BCD record as cells into a buffer or the tile RAM',
    'draw_game_text': 'writes text, tiles or glyph cells into the tile RAM at the cursor it is given',
    'draw_record_digits_each_preceded_by_a_glyph': 'writes the digits of a packed BCD record as cells into a buffer or the tile RAM',
    'draw_record_digits_with_blanks': 'writes the digits of a packed BCD record as cells into a buffer or the tile RAM',
    'draw_score_digits_with_glyphs': 'writes the digits of a packed BCD record as cells into a buffer or the tile RAM',
    'draw_seven_glyph_digits': 'writes the digits of a packed BCD record as cells into a buffer or the tile RAM',
    'draw_six_glyph_digits': 'writes the digits of a packed BCD record as cells into a buffer or the tile RAM',
    'draw_three_glyph_digits': 'writes the digits of a packed BCD record as cells into a buffer or the tile RAM',
    'draw_two_digit_score_value_with_fill_colour': 'writes the digits of a packed BCD record as cells into a buffer or the tile RAM',
    'write_five_score_digits': 'writes the digits of a packed BCD record as cells into a buffer or the tile RAM',
    'write_four_score_digits': 'writes the digits of a packed BCD record as cells into a buffer or the tile RAM',
    'write_last_two_score_digits': 'writes the digits of a packed BCD record as cells into a buffer or the tile RAM',
    'write_record_digits_as_pairs_into_buffer_with_end_marker': 'writes the digits of a packed BCD record as cells into a buffer or the tile RAM',
    'write_score_digit_pair': 'writes the digits of a packed BCD record as cells into a buffer or the tile RAM',
    'write_score_display_pairs': 'writes text, tiles or glyph cells into the tile RAM at the cursor it is given',
    'write_three_score_digits': 'writes the digits of a packed BCD record as cells into a buffer or the tile RAM',
    'clear_font_string': 'writes text, tiles or glyph cells into the tile RAM at the cursor it is given',
    'clear_font_string_records': 'writes text, tiles or glyph cells into the tile RAM at the cursor it is given',
    'clear_large_glyph_text_with_sections': 'writes text, tiles or glyph cells into the tile RAM at the cursor it is given',
    'clear_score_display': 'writes text, tiles or glyph cells into the tile RAM at the cursor it is given',
    'clear_animated_tile_slot': 'clears a run of memory from the address it is given',
    'collect_boss_objects': 'scans a table of slots in the work RAM by pointer',
    'copy_controls_if_playing': 'copies a block of memory from one address to another',
    'read_animated_tile_entry': 'scans a table of slots in the work RAM by pointer',
    'draw_large_glyph_text_with_priority_and_sections': 'writes text, tiles or glyph cells into the tile RAM at the cursor it is given',
    'draw_mixed_digit_record': 'writes text, tiles or glyph cells into the tile RAM at the cursor it is given',
    'draw_mixed_digit_string': 'writes text, tiles or glyph cells into the tile RAM at the cursor it is given',
    'draw_mixed_score_record': 'writes text, tiles or glyph cells into the tile RAM at the cursor it is given',
    'start_animated_tile_batch': 'copies a block of memory from one address to another',
    'draw_stage_text_block': 'writes text, tiles or glyph cells into the tile RAM at the cursor it is given',
    'find_free_animated_tile_slot': 'scans a table of slots in the work RAM by pointer',
    'build_char_tiles': 'writes tile entries into the tile RAM by address',
    'draw_font_text_row': 'writes text, tiles or glyph cells into the tile RAM at the cursor it is given',
    'draw_pixel_text_blocks_until_end_marker': 'writes text, tiles or glyph cells into the tile RAM at the cursor it is given',
    'draw_text_entry': 'writes text, tiles or glyph cells into the tile RAM at the cursor it is given',
    'erase_text_record': 'writes text, tiles or glyph cells into the tile RAM at the cursor it is given',
    'pad_text_line': 'writes text, tiles or glyph cells into the tile RAM at the cursor it is given',
    'write_font_string': 'writes text, tiles or glyph cells into the tile RAM at the cursor it is given',
    'write_tile_cells': 'writes text, tiles or glyph cells into the tile RAM at the cursor it is given',
    # the stream readers: each walks a stream of the program's data (a script's arguments, a sprite sequence,
    # offsets) with a cursor and reads it a byte or a word at a time, as the original does (accepted 09-12-2026)
    'setup_boss_score_display': 'reads its arguments or data from a stream through a cursor',
    'load_sprite_sequence': 'reads its arguments or data from a stream through a cursor',
    'read_sprite_offsets': 'reads its arguments or data from a stream through a cursor',
    'set_sprite_attributes': 'reads its arguments or data from a stream through a cursor',
    'setup_player_attack_layer': 'reads its arguments or data from a stream through a cursor',
    'spawn_player_group_with_action': 'reads its arguments or data from a stream through a cursor',
    'update_horse_rider_slot': 'reads its arguments or data from a stream through a cursor',
    'load_player_sprite_data': 'reads its arguments or data from a stream through a cursor',
    'advance_object_data_pointer': 'reads its arguments or data from a stream through a cursor',
    'check_group_x_and_advance': 'reads its arguments or data from a stream through a cursor',
    'check_group_x_bounds': 'reads its arguments or data from a stream through a cursor',
    'init_object_sprite_group': 'reads its arguments or data from a stream through a cursor',
    'set_object_script_flag': 'reads its arguments or data from a stream through a cursor',
    'setup_enemy_group': 'reads its arguments or data from a stream through a cursor',
    'spawn_group_facing_player': 'reads its arguments or data from a stream through a cursor',
    'spawn_group_from_data': 'reads its arguments or data from a stream through a cursor',
    'stagger_group_spacing': 'reads its arguments or data from a stream through a cursor',
    'start_animation_from_script': 'reads its arguments or data from a stream through a cursor',
    'store_nearest_player_for_script_slot': 'reads its arguments or data from a stream through a cursor',
    'update_sprite_direction_frame': 'reads its arguments or data from a stream through a cursor',
    'init_sprite_from_data': 'reads its arguments or data from a stream through a cursor',
    'start_scripted_enemy_animation': 'reads its arguments or data from a stream through a cursor',
    'advance_wave_spawner': 'reads its arguments or data from a stream through a cursor',
    'load_object_data_from_table': 'reads its arguments or data from a stream through a cursor',
    'load_object_record': 'reads its arguments or data from a stream through a cursor',
    'enemy_init_from_data': 'reads its arguments or data from a stream through a cursor',
    'apply_offset_to_position': 'reads its arguments or data from a stream through a cursor',
    'write_sprite_entry': 'reads its arguments or data from a stream through a cursor',
    'frame_command_clear_animation_flags': 'reads its arguments or data from a stream through a cursor',
    'frame_command_move_object_by_deltas': 'reads its arguments or data from a stream through a cursor',
    'frame_command_move_sprite_by_deltas': 'reads its arguments or data from a stream through a cursor',
    'frame_command_play_boss_sound_and_skip_link': 'reads its arguments or data from a stream through a cursor',
    'frame_command_play_sound': 'reads its arguments or data from a stream through a cursor',
    'frame_command_set_animation_flags': 'reads its arguments or data from a stream through a cursor',
    'frame_command_set_draw_order': 'reads its arguments or data from a stream through a cursor',
    'frame_command_set_sprite_mirror': 'reads its arguments or data from a stream through a cursor',
    'frame_command_set_sprite_zoom': 'reads its arguments or data from a stream through a cursor',
    'initialise_wave_from_enemy': 'reads its arguments or data from a stream through a cursor',
    'parse_wave_command': 'reads its arguments or data from a stream through a cursor',
    'read_level_object_block_header': 'reads its arguments or data from a stream through a cursor',
    'execute_next_map_command': 'reads its arguments or data from a stream through a cursor',
    'parse_map_block_command': 'reads its arguments or data from a stream through a cursor',
    'update_wave_tile_display': 'reads its arguments or data from a stream through a cursor',
    'update_camera_scroll': 'reads its arguments or data from a stream through a cursor',
    'update_vertical_camera_scroll': 'reads its arguments or data from a stream through a cursor',
    'init_demo_scene': 'reads its arguments or data from a stream through a cursor',
    'update_coin_options_page': 'reads its arguments or data from a stream through a cursor',
    'draw_game_option_lines': 'reads its arguments or data from a stream through a cursor',
    'update_test_mode_display': 'reads its arguments or data from a stream through a cursor',
    'load_default_settings': 'reads its arguments or data from a stream through a cursor',
    'run_wave_command_list': 'reads its arguments or data from a stream through a cursor',
    'update_game_controls': 'reads its arguments or data from a stream through a cursor',
    'set_camera_axis_table': 'reads its arguments or data from a stream through a cursor',
    'start_camera_axis_move': 'reads its arguments or data from a stream through a cursor',
    'place_layer_a_animated_tiles': 'reads its arguments or data from a stream through a cursor',
    'place_layer_b_animated_tiles': 'reads its arguments or data from a stream through a cursor',
    'schedule_next_wave_event': 'reads its arguments or data from a stream through a cursor',
    'start_timed_spawn_script': 'reads its arguments or data from a stream through a cursor',
    'start_text_display': 'reads its arguments or data from a stream through a cursor',
    # stream readers, clears and the registers saved below the stack (09-12-2026, build/names/memoria2.txt)
    'dispatch_object_action': 'saves eight registers below the stack pointer (memory_sp - 0x20 and up) before it calls the handler of the action and takes them back after it: the frame is the original program own and the handlers it calls run in it',
    'frame_command_jump_by_part_animation': 'saves the registers it uses below the stack pointer before it calls the handler of a frame command and takes them back after it: the frame is the original program own and the handlers it calls run in it',
    'step_object_part_animation': 'saves eleven registers below the stack pointer before it calls the handler of each frame command and takes them back after it: the frame is the original program own and the handlers it calls run in it',
}
# a parameter a function passes on, as it came in, to one that takes a structure there is that structure in it too
# (tools/core decompiler/pointers.py ENTRY_BY_USE): what it reads through it reads as fields
POINTERS_BY_USE = True
# the flags the C keeps as variables, fewer (tools/core m68000/lift.py, decompiler/conditions.py): a shift passes X to
# m68k_shift_all only where it uses it, 'extend = carry' copies become what they copy, and a branch on a flag reads
# the result that set it
FLAG_SHIFT_X = True
FLAG_COPIES = True
FLAG_DIRECT_BRANCHES = True
# a flag nothing reads is 'ignored', one whose callers all name it takes that name, one handed back as it came goes
# straight on, and one that is always the same is that constant (tools/core decompiler/emit.py)
FLAG_DUMMIES = True
FLAG_CALL_NAMES = True
FLAG_FORWARD = True
FLAG_CONSTANTS = True
# a cursor a function walks as one of the program's data records is that record in it (decompiler/pointers.py)
POINTERS_BY_USE_RECORDS = True
# no cast where the value's bits are already known to fit, or where C converts the same way into a narrower
# variable or parameter (decompiler/cprint.py, emit.py)
CAST_BOUNDS = True
CAST_IMPLICIT = True
# the results a function hands back are written through their pointers where no caller can pass the same variable twice
# (decompiler/emit.py; the sound program's too)
COPY_BACK_DIRECT = True
SOUND_COPY_BACK_DIRECT = True
# a register that holds two values, one in a part: the write of the part changes it in place in the global it is carried in
CARRIED_JOINS_IN_PLACE = True
# an address made of a base and a constant is written where it is used, not bound once in a temporary
CONSTANT_ADDRESS_TEMPS = True
# a base up to 0x400 bytes inside a named piece of the data, a code line held as a value, and an address inside a table
# are printed by name
NAMED_TABLE_DISTANCE = 0x400
NAMED_CODE_LABEL_VALUES = True
NAMED_TABLE_INTERIORS = True
# the sound program's jumps through a table switch on the index the table is read with (z80/indexes.py)
SOUND_INDEXED_JUMPS = True
# jmp (A6) where the function never writes A6 is a return to the address its caller left there
LINK_JUMPS_RETURN = ("A6",)
# the structurer tries bigger tail copies before a control variable, up to 40 % growth of the function
STRUCTURE_BIGGER_COPIES = ((80, 64, 16), (200, 160, 32))
STRUCTURE_BIGGER_GROWTH = 40
# a table of states holds FFFFFFFF, as it holds zero, for a state with no handler
TABLE_UNUSED_ENTRIES = (0, 0xFFFFFFFF)
# a family of objects whose name starts with another's reads the fields that one names too
NESTED_FAMILIES = True
# the decompiler's passes, as TMNT's (tools/core: decompiler/ and m68000/; each explained in TMNT's profile)
NUMBERS_BY_FIELD = True
CONSTANT_TABLE_BASES = True
NAMED_TABLE_OFFSETS = True
RECORD_TABLES = True
ELEMENT_READS = True
PARAMS_BY_USE = True
NAMES_BY_STORES = True
PARAMS_FROM_CALLERS = True
NAMES_BY_COMPARISONS = True
LOOP_COUNTERS = True
PASSES_BY_PART = True
UNCHANGED_PARTS = True
NARROW_OUTPUTS = True
# what the registers carry from one routine to a later one, as globals (decompiler/carried.py)
CARRIED_REGISTERS = True
# a function that puts back a register whose carried part is in a global keeps a copy of the global
CARRIED_PUT_BACK = True
# the VBLANK handler keeps the interrupted code's registers again past its first part (001F42 "movem.l D0-D7/A0-A6,
# $104700.l", taken back by 001FA4 before RTR): the runtime keeps the globals they carry, so both moves are left out
INTERRUPT_SAVES = (0x001F42,)
# what the VBLANK handler reads of the code it interrupts is carried to it: D5's low byte, the font's number (009042),
# which 05ABA4 leaves there as its rows' width
CARRIED_HANDLER_READS = True
# the parts of a register that the code carries (its low byte, the byte above, its high word) in globals of their own,
# shared as the code uses them: D6's low word, put in the global that holds its high word too ("r46 = (r46 & ~0xFFFFu)
# | d6", 451 times), keeps nothing of it where the high word has a global of its own; a register whose code reads and
# writes it whole stays one global. "auto" picks for each register the cut (whole, 0-15 / 16-31, 0-7 / 8-31, the three
# parts) that leaves the C the fewest writes keeping part of a global or putting one value in two, and reads joining
# two (tools/core's m68000/decompile.py; build/decompile/carried_parts.txt has each cut's counts). True, a global for
# each part, left 1,027 reads joining D0-D7's two bytes back into a word. A register in one global keeps its number
# (r40 + the register), parts in globals of their own are r64 and up
CARRIED_PART_GLOBALS = "auto"
# a "jmp (An)" with no target the analysis or REGISTER_CALLS knows, in code nothing calls (write_indexed_text_entry_to_tile_layer's 019A2C
# and return_to_caller_by_indirect_jump, "jmp (A6)" with whatever A6 their caller would leave): invalid_jump() of the register
UNKNOWN_JUMPS_STOP = True
# the handlers of TRAP #2 and #3 (001EA4, 001EBC: "lea $104e00.l, A7", "jmp $1150.l", the game started again from 05B024
# and 05B026) take or hand back, as 001150 and 001156 do, some registers nothing carries (A5, what 05B024 and 05B026
# hand back of it): table.c runs them with 0 for each (tools/core's m68000/decompile.py)
HANDLER_WRAPPERS = True
CARRIED_CUTS = True
UNREACHABLE_ENDS = True
CHOSEN_IN_ORDER = True
NAMED_CODE_CASES = True
MASK_FILLS = True
SIGNED_OFFSETS = True
JOIN_KEPT_PARTS = True
OWN_OBJECT_POINTERS = True
ADDRESS_REFERENCES = True
# the family of the assets' pieces whose addresses name no number in the C: the bytes of code the program reads as
# data (tools/data_assets.py's code_read), which the C reaches only through the pointers that lead there (the core's
# m68000/decompile.py, piece_names)
PIECE_GROUPS_UNNAMED = ("code_read",)
# the noise meter (core/noise_report.py): a switch on code counts by its cases written as addresses; names the tools
# made of an address are a kind of their own; what counts as named after a register
CODE_SWITCH_CASES = True
ADDRESS_NAMES = True
NOISE_REGISTERS = r"(?:[da][0-7]|r\d+)"
NOTES = {
    "variables": ["/* the game's variables in work RAM (104000-107FFF) */"],
    "scoped": ["/* work RAM as one family of functions uses it */"],
    "tables": ["/* the program's data the code reads by name, which the game loads from its assets */"],
    "hardware": ["/* the board's registers (read and written through the bus) */"],
}

# The Z80 sound program (064e01.e4, 64 KB: 0000-EFFF the program and its data, its RAM at F000): the reset (IM 1),
# the interrupt (0038, NOPs into 003F) and the NMI (0066, NOPs into 006D), and the jumps through registers followed by
# what the registers hold
SOUND_ENTRIES = {0x0000: "func", 0x0038: "func", 0x0066: "func"}
SOUND_CODE_END = 0xF000
SOUND_FOLLOW_VALUES = True
SOUND_DATA_WALK = "sound_data_walk"             # the music and effects the driver reads, walked (tools/sound_data_walk.py)
# The decompiled sound program (tools/decompile_sound.py): the Z80's own RAM (F000-F7FF) holds its 13 channel records
# and its variables, the program ROM (0000-EFFF) its tables, which the game loads by name from its assets; the board's
# chips are registers on the Z80's bus (runtime/src/sound.c, MAME's ssriders_audio_map): the YM2151 (F800-F801), the
# K053260 (FA00-FA2F, its first four the ports with the 68000: FA00-FA01 the 68000's command and argument, FA02-FA03
# the answers) and FC00 (a write arms the NMI)
SOUND_RAM_AREA = (0xF000, 0xF800)
SOUND_ROM_AREA = (0x0000, 0xF000)
SOUND_HARDWARE = [(0xF800, 0xF802, "FM"), (0xFA00, 0xFA30, "PCM"), (0xFC00, 0xFC01, "NMI_ARM")]
SOUND_NOTES = {
    "variables": ["/* the sound program's variables and channel records, in the Z80's RAM (F000-F7FF) */"],
    "scoped": ["/* RAM as one family of functions uses it */"],
    "tables": ["/* data in the program ROM the code reads, which the game loads from its assets */"],
    "hardware": ["/* the board's registers on the Z80's bus: the YM2151, the K053260 with the ports between the two",
                 "   CPUs, and FC00 (the NMI's arming) */"],
}
SOUND_CREATED = "29-11-2026"                    # when src/sound/ was first written (its files' headers)
SOUND_BLOCK_FETCHES = False                     # no LD A,R: the refresh register is never read
# the main loop lets the 68000's command in for two windows of NOPs only (07C7-07D0 and 07D1-07D7, EI ... DI)
SOUND_INTERRUPT_WINDOWS = True
# the registers the whole program keeps (global variables in C): the other bank of HL and DE holds the YM2151's ports
# (the interrupt's 0B51-0B57 "ld hl,$F801; ld de,$F800; exx"), which the FM routines reach by EXX; A' the self test's
# answer (0077-00C8, to FA02), then the command sound_command keeps (0B5E "ld c,a; ex af,af'")
SOUND_CONTEXT = ("a_alt", "bc_alt", "de_alt", "hl_alt")
SOUND_LOADED_TABLES = True                     # the tables the C reads by name, which the board sets (src/sound/tables.c)
SOUND_TABLES_USED_ONLY = True                   # only the ones the C reads: a count or a pitch names none
SOUND_COUNTED_FROM_ONE = True                   # tables read from an element before them: pcm_pitches from note 1
SOUND_NAMES_BEFORE_TABLES = 2                   # the base of a table indexed from past its start: 41F0 "ld hl,$460D"
SOUND_TABLE_REGISTERS = True                    # a table read through HL ("ld hl,TABLE; add hl,de; ld e,(hl)"), by its name
# The 13 channel records (sound_symbols.txt's array line) are structures at a fixed address too: an access by the
# address of a field of one reads that field, by the name of its chip's channel (sound_main_loop 0860-0920 runs each
# with its own: "ld ix,$F000 ... call $127D" up to "ld ix,$F380"; "ld ix,$F400 ... call $40BB" up to F580; F600 the
# PCM sound record, "call $4D1E")
SOUND_INSTANCES = True
SOUND_NAMED_BASES = {0xF000: "FM_0", 0xF080: "FM_1", 0xF100: "FM_2", 0xF180: "FM_3", 0xF200: "FM_4", 0xF280: "FM_5",
                     0xF300: "FM_6", 0xF380: "FM_7", 0xF400: "PCM_0", 0xF480: "PCM_1", 0xF500: "PCM_2",
                     0xF580: "PCM_3", 0xF600: "PCM_SOUND_CHANNEL"}
# every channel routine runs on its record in IX
SOUND_FAMILY_STRUCT = "channel"
SOUND_OBJECT_REGISTER = "ix"
# what a record holds past its header is the music's of an FM channel (sound_symbols.txt's field lines), or an FM
# effect's, a PCM voice's music or the PCM sound player's (the scoped lines' families fm_effect, pcm and pcm_sound, by
# the functions' names): pcm_sound's view takes pcm's fields where it names none of its own
SOUND_NESTED_FAMILIES = True
# the Z80 writes a record's words a byte at a time: two constant bytes stored at a field and the next are the field's
# word, and a word moved in HL a byte at a time is the word (z80/pairs.py)
SOUND_JOIN_CONSTANT_STORES = True
SOUND_WORDS_IN_MEMORY = True
# the names of what the code does with a value (decompiler/emit.py): the record a routine runs on is its channel, a
# value stored into one field only is what that field holds, a loop's DJNZ counts its count
SOUND_PARAMS_BY_USE = True
SOUND_NAMES_BY_STORES = True
SOUND_PARAMS_FROM_CALLERS = True
SOUND_NAMES_BY_COMPARISONS = True
SOUND_LOOP_COUNTERS = True
SOUND_NAMES_PAST_STORES = True
