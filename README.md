# Sunset Riders — decompilation

A reconstruction of Konami's 1991 arcade game *Sunset Riders* (a 68000 main board with a Z80 sound board) into
platform-agnostic C, not an emulator, following the method of
[segasonic-decomp](https://github.com/cheviman/segasonic-decomp) and the sister projects on Konami's boards (TMNT,
The Simpsons): the game's programs decompiled one function at a time into readable C, and checked frame by frame
against MAME in state, picture and sound.

**This repository contains no game data.** As with [n64decomp/sm64](https://github.com/n64decomp/sm64), you bring
your own ROM set (MAME's `ssriders`, 4 Players ver EAC) into `rom/`; the tools verify it and read it from there.

## The board

Konami GX064, in MAME's `konami/tmnt2.cpp` (`ssriders_state`):

| Part | Chip | Shared with |
|---|---|---|
| Main CPU | 68000 at 16 MHz | TMNT (the 68000 frontend, its static analysis and the reference) |
| Tile layers | K052109 | TMNT, The Simpsons |
| Sprites | K053245 / K053244 | — |
| Priorities | K053251 | The Simpsons |
| Sound | Z80, YM2151, K053260 | The Simpsons |
| Settings | ER5911 EEPROM | The Simpsons |
| Protection | 053990 (collision and sprite priorities) | TMNT2 |

## Status

As of 09-12-2026:

- [x] ROM set verification by CRC32 and SHA-1 of every file (`tools/verify_rom.py`)
- [x] A first static analysis of the 68000 program, without traces: 705 functions (`tools/disassemble.py`)
- [x] The board model in C (`runtime/src/machine.c`): memory map, inputs, the EEPROM, the 053990 protection, the
      K052109's interrupt; checked against values worked out from MAME's driver
- [x] The reference, `kref`: the original program on MAME's 68000 core against the board model. It boots through
      its ROM, RAM and EEPROM checks and runs its frames on the VBLANK interrupt
- [x] The sound board in the reference (tools/core's ksound_053260: MAME's Z80 at 8 MHz, its K053260 and ymfm's
      YM2151 at 3.579545 MHz) on the board model's Z80 map (`runtime/src/sound.c`), with the game's own K053260 and
      YM2151 (`runtime/src/k053260.c`, `ym2151.c`, from The Simpsons) for `kref --sound-check`. The boot's sound
      check is the Z80's own answer; `kref --sound-wav` writes the stereo mix
- [x] The video reference: MAME's K052109, K053244/K053245 and K053251 drawing the board model's frames as
      tmnt2.cpp draws ssriders' (`tools/core/konami/reference/video/kvideo_053245.cpp`: 288 x 224, the
      K053251's priorities, the shadows or highlights and the palette's dimming), a picture hash per frame
      (`kref --video-hashes`) and the frames as BMP (`--video-dump`). The board model keeps the K053244's
      buffer, the sprites the chip draws, which the program fills through its register 6
- [x] The assets, each extractor with its `--check` (extract, rebuild, the ROM's bytes again): the K053260's samples
      as WAV files (`py tools/sound_assets.py`, then `--check`: 92 WAVs and `samples.txt` in `assets/sounds`); the
      sound program's data as text (`py tools/sound_data_assets.py`, then `--check`: its 967 pieces by name in
      `assets/sound_data`, the effects' tracks a command a line, the records a field a line, and the music, the songs'
      headers and tracks, as 25 Standard MIDI Files in `assets/sound_data/music` (`tools/sound_music.py`: the driver's
      model plays each song to where it comes back, its notes as Note On/Off at the driver's ticks and its commands as
      FF 7F events; `--check` plays them back into every byte of the music)); the tiles and sprite cells as
      PNG sheets by subject and in their colours (`py tools/graphics_assets.py`, then `--check`: 24 sheets in
      `assets/tiles`, 24 in `assets/sprites`; see the assets below); the 68000 program's
      data as text (`py tools/data_assets.py`, then `--check`: its 11808 pieces by name in 16 files by theme in
      `assets/data`, every byte that is not code and the 26 bytes of code it reads as data,
      addresses as refs, 23 kinds of records a field a line (their fields by
      the code that reads them: byte_N, word_N, long_N, ref_N by offset where they have no name yet), 17 kinds of streams
      and lists a command a line (`tools/data_shapes.py`: the animations' streams, the poses, the objects', players',
      spawns' and children's scripts, the sprite and picture scripts, the colour cycles, the fades, the steps...), the
      texts as text and the palettes as rgb colours, the 35 tile maps uncompressed, their cells a row a line (`--check`
      packs them again by the game's packer's rule), the areas' maps and map chunks as rows along the scroll (stored
      in chunks of 8 by 8), the metatiles and the pictures' tiles 16 words a line, the fonts a character a line, the
      poses' arrays by their slot's size, the chunk lists a row of chunks a line).
      The program reads 26 bytes of its code as data: when an object starts a script of objects whose first step has a
      wait of 1, 013D4E takes that step at once, and 013DA8 reads the wait of the step after it, which is code where
      the script ends right before code. Those bytes, and no other code, are in `assets/data/code_read.txt`, a piece
      each, by what reads them (`data_assets.py --check` fails when one is missing or a piece holds any other byte of
      code). 17 of the calls run in the reference's scenarios with the start that reads past, and an 18th with a
      start the assembly shows; the other 8 (stage 8's destructible objects, stage 3's door, the last boss and the
      ending) are shown in the assembly. Not added: 0205C7, which nothing found reaches, and 024355, whose step no
      list names. The reference's reads of the 22 scenarios (`kref --rom-reads` into `build/scenarios`, then
      `py tools/data_walk.py rom --reads build/scenarios`): 18 bytes of code read as data, all of them among the 26
- [x] Control scripts that play the game through (`tests/controls/`, `tools/make_scenarios.py`): the attract mode,
      the EEPROM's reset, the test mode's eight pages (the MASK ROM CHECK's five ROMs OK, the sound board's sum
      included), games of one and four players, a continue, a second player joining, and a four-player game in
      each of the eight stages to its boss's end (the stage poked at 104300, the lives kept up at 104200; stage 8's
      boss taken as fallen by pokes of what its code sets) and the ending; 22 scenarios, 284,102 frames on the
      reference (`py tools/check_scenarios.py --reference-only`)
- [x] The 68000's static analysis against the scenarios: all the code they run (37,178 places, 76% of the 48,960
      instructions it finds) found without traces
- [x] Coverage: every byte of the 68000 program classified, none unknown (`py tools/coverage.py --reads
      build/scenarios`): 198,268 bytes of code (25.2 %), 412,830 of data described with its layout (52.5 %), 18,872
      of data the code points at that no table describes yet (2.4 %), 156,462 of fill (19.9 %); of the 108,431 bytes
      the reference read as data in the 22 scenarios, none outside a described table. The sound program's 61,440 the
      same (`py tools/sound_coverage.py --trace build/scenarios --reads build/scenarios`): 20.0 % code, 68.0 %
      described data, 12.0 % fill, none unknown, and the Z80 addresses the scenarios run all found without
      traces. Of the 48,960 instructions of the 68000 program, the scenarios run 37,178 (75.9 %); the 11,782 they do
      not, in 1,110 stretches, each in a group with its reason (`py tools/code_coverage.py`,
      `build/listing/code_coverage.txt`): stage 8's boss, Sir Richard Rose, whose fight the scenario skips by pokes
      (1,364); states of the enemies no scenario brings one to (1,972); kinds of object no scenario makes (502); jobs
      of the main loop's queue no scenario queues (522); the 053990's answers the scenarios never get (209); the
      boot's error pages for a bad board and its flipped screen (84); code nothing that runs reaches (1,654); the test
      mode's keys the scripts do not press (297); and the branches (2,587), the table entries (1,798) and the code of
      a single stage (716) or of every scenario (77) that the play never takes. Of the Z80 program's 6,213
      instructions, the scenarios run with the sound board (`py tools/check_scenarios.py --reference-only --sound`,
      which writes each one's `sound_executed.txt`) run 4,666 (75.1 %); the 1,547 they do not, in 103 stretches, each
      in a group with its reason (`py tools/sound_code_coverage.py`, `build/listing/sound_code_coverage.txt`): the
      track bytes D0-FF no song or effect has (622); the kinds of command no effect has (146); the NMI, which nothing
      arms (18: the main loop writes FC00 only when F69C is not 0, and nothing sets it); the samples' forms with a
      loop point no sample has (56); code nothing reaches (45); and the branches of the driver the scenarios' songs and
      effects never take (604 in the routines every scenario runs, 53 more, 3 in a single stage's)
- [x] The data with names (`py tools/data_assets.py` counts them): of the 11,773 pieces of the 68000 program's data
      that are not fill, 7,944 have a name (6 before) and 3,829 keep their kind and place (`KIND_XXXXXX`). symbols.txt
      names the roots, each with the code that says what it is: the players' records (Steve, Billy, Bob and Cormano,
      by the player's block each points at), the 58 animation tables and 74 part records the object types' code
      loads, by the type whose handler loads them (`type_6_animations`, `type_minus_71_animations`) and the bosses'
      by their names (the handler that ends its stage and runs only in its stage's scenario:
      `simon_greedwell_animations` ... `sir_richard_rose_parts_difficulty`), the texts by what they say, the areas',
      spawns', demos' and step lists' tables. The pieces they hold take their names from them
      (`tools/data_assets.py`'s derive_names: `steve_animations_12_...`, `area_records_3_map_0`,
      `step_lists_35_step_2`). By theme: players 1,502 of 1,537, poses 4,250 of 4,585, animations 1,416 of 1,491,
      spawns 220 of 225, texts 171 of 188, areas 104 of 168, objects 219 of 611; the palettes (1,072), the pictures
      (938) and the tables of handlers and data the code points at (848) are still by place. Of the records' 130
      fields, 71 have a name (39 before), each from the instruction that reads it (the demos' stage and lives, the
      high scores' initials and score, the players' animations and scripts, the pictures' tiles, columns and rows...);
      the rest keep their offset
- [x] The decompiler's first round (`py tools/decompile.py`: the 68000 program as C in `src/`, one C function per
      original function, 4,029 of them). `tools/game_profile.py`'s 68000 block tells the core the board as the C
      sees it: the work RAM (104000-107FFF), the program (000000-0BFFFF), the devices reached through the bus by name
      (the palette, the K053245's sprite RAM, the inputs and control bytes at 1C0000-1C0400, the 053990, the K053244,
      the K053260's ports, the K053251, the K052109), the reads that do something (the K053244's registers, the
      watchdog), the main loop's idle point (00157E), the VBLANK handler (001EF2) and the stretch where it moves its
      return frame to the user stack (001F50-001F5E, left out), and the code that runs in supervisor mode. The C
      builds on `runtime/include/game/support.h` and `runtime/include/m68000/` (the work RAM as plain variables, the
      data by name from the assets, the bus) as the `ssriders_game` library. Thirty-one calls and jumps through a register take
      their handler from a record whose address the code keeps in memory (an object's handler by the signed byte at
      +20, a step list, a stream, the screen items, the handler records, the 053990's records) or from a table another
      routine reads (the colour editor's, code nothing calls): `tools/register_calls.py`
      gives their targets from symbols.txt's tables and the assets' data (`REGISTER_CALLS`), every target the reference
      saw among them. Another, 013C0E, adds one entry to those the analysis finds. Where the states' handlers are
      read with a signed index, the table symbols.txt describes starts before the address the code loads: 96 jumps,
      whose `switch` is on the address read and has the whole table (`SIGNED_CODE_TABLES`; the reference's scenarios
      took targets that 51 of the program's jumps did not have in the C before).
      Seven places keep the stack as hand-written code does, which the core's stack slots do not
      follow (the number-to-digits routine 008B5A leaves its digits below its LINK frame for five drawing routines,
      008C2E, 00955E, 0095EE, 009622 and 00AE96; the stream handler 01382E leaves its caller's loop; 0553F6 returns
      without the registers it pushed, the original's bug on a way never taken): those functions keep their whole
      stack in RAM, at the global `memory_sp` (`ASSEMBLY_STACKS`, tools/core's stack model). What the registers carry
      from one routine to a later one that no call links is in globals (`CARRIED_REGISTERS`, `src/game.h`), cut by
      register where the code uses its parts apart (`CARRIED_PART_GLOBALS = "auto"`: each register's cut, whole,
      0-15 / 16-31, 0-7 / 8-31 or the three parts, is the one of the fewest writes keeping part of a global and reads
      joining two, `build/decompile/carried_parts.txt`): D0, D3 and D6 in three, D1, D2 and D4 by words, D5 its low
      byte and the rest, A1 and A2 whole; D7's high word and A3's and A4's low words are all the code carries of them.
      A function that puts back such a register, where what it runs changes its global, keeps a copy of the global
      (`CARRIED_PUT_BACK`: 24 copies in 13 functions, `build/decompile/carried_put_back.txt`). The VBLANK
      handler keeps the interrupted code's registers a second time, past its first part (001F42 "movem.l D0-D7/A0-A6,
      $104700.l", taken back by 001FA4): both moves are left out (`INTERRUPT_SAVES`), and what the handler reads of
      the code it interrupts gets to its global (`CARRIED_HANDLER_READS`): D5's low byte, the font 009042 draws the
      attract mode's texts with, which job 05ABA4 leaves in `r79` as its rows' width. Two `jmp (A6)` in code nothing
      calls (019A2C, 019A50) have no target: `invalid_jump()` (`UNKNOWN_JUMPS_STOP`). The handlers of TRAP #2 and #3,
      which start the game again at 001150, hand back A5, which nothing carries: `src/table.c` runs them with 0 for
      each register (`HANDLER_WRAPPERS`). The C is written (34 files and `table.c`, no goto) and builds with MSVC
      without errors. The noise (`tools/noise_baseline.txt`, the sound program's C with it): 1,494 of 4,102 functions
      clean (36.4 %; 184 before the names), 2,314 faithful (56.4 %), 2,847 names taken from a register (20,579 before
      the names), 59 functions named after their address and 65 without a comment, 7,032 uses of the carried
      registers' globals still named after the register (8,027 with a global for each register), 2,234 partial writes
      of a variable (3,184), 4,706 `unk_` variables, 1,697 locals that hold a flag. The
      functions' names are symbols.txt's last section: a name for each of the 3,883 the C named after its address,
      the 14,068 parameters and results it named after a register (`param` lines) and a sentence on what each of the
      4,029 functions does (`comment` lines), drafted from the C by a local model a wave at a time from the functions
      that call nothing up (so each caller's draft had its callees' names), every answer checked against the round's
      rules (no register, address or `unk_` in them, a name of its own, `Unused:` for what nothing calls) and the
      clashes drafted again. They read the C with its memory still named `unk_` and its objects untyped: a review of
      40 functions picked at random, by a model of another family, found 6 of them with a wrong name or comment (about
      one in seven), drafted again from its findings (00BC6C, 018304 and 054A28 renamed, three comments), so the
      comments' round has to check the rest. With them the 22 scenarios are the same as the reference in every frame;
      5 more results written back before an early return, the C of update_boss_state written in another order. A `ref` of the assets to a function symbols.txt names keeps its address at the end of
      the name (`tools/data_assets.py` 0.5.1), as `runtime/src/assets.c` finds it. The runtime around it, TMNT's the model (`runtime/src/game_program.c`, in the
      `ssriders_game` library): the frames where the main loop waits (00157E) and the boot's wait for the test
      switch to be let go (00170E: `OTHER_FRAME_WAITS`, `ssriders/frame.h`), IRQ4 with the mask, RTE and the VBLANK
      handler's way back by RTR, `game_context` put back after a handler, the 260 tables copied from the assets by
      name, and what stops the program with an address. `runtime/src/assets.c` reads `assets/data` as
      `tools/core/data_text.py` does, the tile maps and the areas' maps packed again; a `ref` to the code is the
      address its name ends in. The program's code is not in the game, but for those 26 bytes: while the boot's ROM
      test (001C30) runs, its bytes read as what makes the two sums of 000000-07FFFF good (the two of
      080000-0BFFFF are all data). TRAP #0 and #1 change the interrupt mask of the code that takes them: their
      handlers keep its status register and write it back, changed (`TRAP_STATUS`). TRAP #2 and #3, the main
      loop's jobs 1F and 20 (the test mode's two ways out), start the game again: `frame_wait()` sees the job, drops
      every call of the program (`longjmp`) and runs the TRAP's handler, so the host's stack does not grow. With
      frame timing the board's time stands still between two frames, so an access that a wait repeats costs some
      when it does: the EEPROM's lines and READY, and the Z80's answers (`ssriders/machine.h`); at `--timing cycles`
      it never does. The state hash leaves out the registers the handler saves (104700-10473B), the two stacks
      (104A00-104DFF) and the K053244's registers 6 and 7, so its values are not the ones of before.
      `ports/headless` runs the game with a script and writes the hashes kref does (`ssriders_game_headless`). The 22
      scenarios (284,080 frames) run to their end against `kref --timing frames`, and **the 22 are the same in every
      frame** (the state's hash; the picture in the next line, the sound board below): the 8 stages, `attract`,
      `one_player`, `four_players`, `join`, `continue`, `eeprom_reset` and the test mode's 8.
- [x] The game's own video (`runtime/src/video.c`, `ssriders/video.h`, in `ssriders_runtime`), drawn from the board
      model as tmnt2.cpp draws ssriders' on MAME's chips, the way to the pixels The Simpsons' (`runtime/src/video.c`
      there): 288 x 224 from column 16 and line 16; the K052109's three layers (its tile cache, marked as MAME's tile
      maps are; scroll by layer, row, column or both; the flip) with tmnt2.cpp's tile callback; the K053244/K053245's
      sprites from the board's buffer (the first of each priority code from 127 down, Z rejection 0, zoom, mirror, a
      1024 x 512 clip around each) with lgtnfght's sprite callback, their priority among the layers; the K053251's
      colour bases and priorities; the shadows, or the highlights while 1C0200's bit 4 (DIMPOL) is clear; and the
      dimming of the 256-colour banks layer A, layer B and the sprites take (1C0300's DIM0-DIM2 and DIMMOD, the
      K053251's register 5), in the palette's float maths. The scroll is taken when VBLANK ends and the frame drawn
      when it starts. `ssriders_game_headless --video-hashes` writes a picture hash a frame as `kref --video-hashes`
      does, and against it **the 22 scenarios are the same in picture as in state, in every frame** (284,102 frames,
      on the 68000's C of dd03ade; MSVC, no warnings in video.c)
- [x] The game on its assets alone (`game/assets.h`, `runtime/src/game.c`): no byte of the ROM set is read. The
      68000's data (`assets.c`), the tiles and sprite cells from their PNG sheets by `tiles.txt` and `sprites.txt`
      (`assets_graphics.c`, `png.c` on `inflate.c`), the EEPROM's first contents (`eeprom.txt`, `tools/eeprom_assets.py`),
      the samples from their WAVs (`assets_sound.c`, The Simpsons' reader), the Z80 program's data from its text
      (`tools/core/sound_data_text.py`'s format: little endian, 2-byte refs) and its music from the songs' MIDI
      files (`music.c`, the way back of `tools/sound_music.py`, drafted by a model from the Python and checked byte
      for byte against the set's 26,520 bytes of music). The programs' code is the C, so their regions hold their
      data only: the sound board reads the Z80's through `ssriders_sound_data`, and a read of its code stops the
      game. The Z80's reset adds up its 60 KB, code and all: the board has its own reset (`sound_reset`,
      `runtime/sound_replaced.txt`), which takes the time good chips take and gives their sum, EA4E (beside MAME's
      Z80 at `--timing cycles`, `kref --sound-board-check`, the 22 scenarios still have 0 frames that differ).
      A malformed asset (a PNG, a WAV, a MIDI file, a line of text) stops the game with a message that says where.
      `--assets-check` gives every region the same as the set's (the 68000's data 587,564 bytes, the Z80's 55,538,
      the tiles 1 MB, the sprites 2 MB, the samples 1 MB, the EEPROM 128 bytes), and **the 22 scenarios are the same
      as the reference in state, picture and sound, every frame** (`check_scenarios.py --video --sound`, with no
      `rom/` read by the game)
- [x] The game in a window (`ports/sdl/main.c`, SDL 3, 08-12-2026; The Simpsons' window the model): the picture,
      the stereo sound at the chips' rate and the keyboard and game controllers of the four players. With a script
      it writes the headless game's hashes: `join.txt`'s 7,000 frames are the same in state, picture and sound
- [x] The C in files by subject (08-12-2026), as the original's programmers would have kept it, not cut by
      address: symbols.txt's `file` lines (a section of their own, "the C's files") put the 68000's 4,029 functions
      in 47 files in eight folders, `system/` (boot, the frame, inputs, the test mode, the sound commands and their
      editor), `video/`, `engine/`, `player/`, `enemies/`, `bosses/`, `objects/`, `stage/` and `scenes/`, from 190
      stretches of consecutive functions; the sound program's 70 in five, `src/sound/main.c`, `commands.c`,
      `chips.c`, `music.c` and `pcm.c` (sound_symbols.txt's `file` lines). Each file's header says what it holds.
      The sound program's functions all have a name and a comment (sound_symbols.txt's `func` and `comment` lines,
      63 of them new): no `sound_XXXX` is left
- [x] The memory, the objects and the locals by name (09-12-2026). symbols.txt names the work RAM's variables (523
      `var` lines), what the registers carry from one routine to the next (12 `register` lines: `probe_x`,
      `nearby_player`, `script_arguments`...), the flags functions hand back (49 `flag` lines), the places the
      control variables lead to (23 `label` lines, a kind of line of their own: a place inside a function, no
      function of its own) and the 3,127 locals the C named after a register or a number (`local` lines, by the
      instruction that writes them: `decompile.py --variables` lists them). The 128 objects (blocks of 0x80 bytes in
      the sprite RAM, 180000-183FFF) are `struct object`, with 106 fields: the board's memory, so the runtime keeps
      the sprite RAM the other way round as the work RAM (`ssriders_sprite_ram_at`), one copy, with the K053245's 8
      words of each block a view of it (`ssriders_k053245_word`); the C reads `OBJECT(player)->step` where it read
      `io_read8(player + 0x73u)`, and 2,733 parameters and 41 locals hold an object. The noise
      (`tools/noise_baseline.txt`): 2,739 of 4,102 functions clean (66.8 %), 3,162 faithful (77.1 %), 93.9 % of the
      lines faithful; reads and writes of the board through the bus 20,634 -> 1,186, names taken from a register
      2,847 -> 741, values named by a number 2,074 -> 372, `unk_` variables 4,706 -> 243, uses of the carried
      registers' globals named after the register 7,032 -> 0, locals that hold a flag 1,697 -> 1,275. Up: 8 reads of
      the program's data through an address (the objects' `animations` pointers, typed now, were 8 computed
      accesses) and 269 casts (most `(int8_t)OBJECT(x)->step`: the game widens the step's sign to index its table
      of jumps). 375 of the locals' names end in a number, most of them the cursors of the fill routines the original
      unrolled (`allocate_level_objects`, 65 in a row). The 22 scenarios are the same as the reference in state,
      picture and sound in every frame, and the window's `join.txt` too
- [x] Nothing named after its address, and the names read again against the C (09-12-2026). The sound program's
      channel record is a structure with every field named (`sound_symbols.txt`, 1,125 `->unk_XX` -> 0; its 71
      functions, `fm_effect_run` cut out of `run_fm_channel`). The work RAM's and the Z80's last `unk_` variables,
      the ROM's `rom_` tables, the tools' names by address (`animations_02D8A6`, `unreached_0046A2`, the frame
      commands that were `stream_handler_`) and 166 of the 169 ROM addresses printed as numbers have names (the 3
      left are numbers: a fill pattern, a scroll limit, a counter's start). Every function's name and comment was read
      again against the C as it is now (with its memory and objects named): 2,619 comments written again, 935
      functions renamed. The locals and parameters still named after a register or a number have names, the 68000's
      and the Z80's. The core: a parameter a function hands on as it came, to one that takes an object there, is an
      object in it too (`POINTERS_BY_USE`), 73 routines that work on memory by its address are counted as such
      (`MEMORY_ROUTINES`), and three settings leave fewer flags in variables (`FLAG_SHIFT_X`, `FLAG_COPIES`,
      `FLAG_DIRECT_BRANCHES`). The noise: 2,882 of 4,103 functions clean (70.2 %), 3,426 faithful (83.5 %), 96.8 %
      of the lines faithful (93.9 % before); `unk_` variables, `rom_` tables, `unk_` fields and names by address 0;
      names taken from a register 741 -> 287, values named by a number 372 -> 19, locals that hold a flag 1,275 ->
      1,084, memory through a computed address 2,999 -> 2,822, casts 9,622 -> 9,572. The structure test
      (`tools/check_structure.py`: every function's graph and the C's tree run on the same made-up outcomes, the code
      no scenario reaches too) finds 0 problems in the 68000's 23,759 structurings and the Z80's 809. The 22
      scenarios are the same as the reference in state, picture and sound in every frame, and the window's too
- [x] The leftovers of the CPU, taken away where the core can say it better and counted with their reason where it
      cannot (09-12-2026). The core (`tools/core`, the `ssriders` branch) writes a result back through the pointer it
      came in by, not again before each early return (`COPY_BACK_DIRECT`: 228 -> 26, and the Z80's 23 -> 0); says the
      join of a register's parts in place, once per block (`CARRIED_JOINS_IN_PLACE`: the partial writes that put a
      part of one value into another, 502 -> 17); keeps fewer flags in variables (`FLAG_SHIFT_X`, `FLAG_COPIES`,
      `FLAG_DIRECT_BRANCHES`, `FLAG_DUMMIES`, `FLAG_CALL_NAMES`, `FLAG_FORWARD`, `FLAG_CONSTANTS`, with 26 more `flag`
      lines in symbols.txt, 75 now: 1,084 -> 119 locals that hold a flag); drops a cast where the value's bits already
      fit (`CAST_BOUNDS`, `CAST_IMPLICIT`: 9,572 -> 5,866); names a table where the code reaches a place inside it or
      its code label's value (`NAMED_TABLE_INTERIORS`, `NAMED_TABLE_DISTANCE`, `NAMED_CODE_LABEL_VALUES`: data read
      through an address 141 -> 33, ROM addresses printed as numbers 16 -> 0); writes an address made of a base and a
      constant where it is used (`CONSTANT_ADDRESS_TEMPS`); takes `jmp (A6)` in a routine that never writes A6 as its
      return (`LINK_JUMPS_RETURN`: `invalid_jump` 3 -> 0); tries bigger tail copies before it keeps a control variable
      (`STRUCTURE_BIGGER_COPIES`); and switches the Z80's jumps through a table on the index it is read with, where the
      code reads one (`SOUND_INDEXED_JUMPS`). The profile says more of the board's memory as arrays of structures
      (`STRUCT_ARRAYS`: the four players' records and characters, the coin slots, counters and credits, the controls,
      the damage and shares of the boss fight, the job queue's 224 entries) and counts 225 routines that work on memory
      by the address they are given as such (`MEMORY_ROUTINES`, 73 before), each with its reason (see "Reading the C").
      Memory through a computed address 2,822 -> 1,647 (1,412 of it in those 225 routines), results written back
      again before an early return 228 -> 26, mixed partial writes 502 -> 17, flags in variables 1,084 -> 119, casts
      9,572 -> 5,866, data read through an address 141 -> 33, ROM addresses printed as numbers 16 -> 0, `invalid_jump`
      3 -> 0, names taken from a register 287 -> 98, stack slots named after their offset
      44 -> 0, lines of C 125,895 -> 121,711. Up: several fields or a table read
      at another width in one access, 344 -> 372 (see "Reading the C"). The
      noise (`tools/noise_baseline.txt`): 3,006 of 4,103 functions clean (73.3 %; 70.2 % before), 3,982 faithful
      (97.1 %; 83.5 %), 99.5 % of the lines faithful (96.8 %), 94.9 % of the lines in clean functions. The analysis and
      the data flow are kept between runs (`ARCADE_ANALYSIS_CACHE`, see Building): a regeneration that only changes
      names takes 4.4 minutes, from nothing 35. The 22 scenarios are the same as the reference in state, picture and sound in every frame, the window's
      join.txt too, the static analysis finds 36,708 of 36,708 executed addresses, and the structure test finds
      0 problems in the 68000's 25,091 structurings and the Z80's 809. Two names of the round read the wrong
      memory, and the runtime now stops where either could happen again: a structure of the work RAM's at an
      address outside it (`ram()`: the bosses' spawn countdown is a byte of an object, so it is
      `struct boss_spawn_counter 1 board`), and an object outside the sprite RAM (`board()`: `featured_object` is
      0 at times, where the program reads the ROM at 0 + 2, so two functions keep it untyped);
      `SSRIDERS_RAM_SURVEY=1` lists every such place and goes on, and the 22 scenarios reach none. A record of the
      program's data read in part may start where there is no data (the wave spawner reads the delay byte of the
      next record, which starts on code): `data_record` stops only on a record with no byte of data
- [x] The sound program's C (`py tools/decompile_sound.py`, `src/sound/`, the profile's `SOUND_` settings): a first
      round with 70 functions and no goto, which compiles with MSVC (the `ssriders_sound_program` object library).
      `sound_command` returns, for the command kinds 5 and 9 (which no effect has), to an address it pushed itself, a
      channel's record in the RAM (0EFF-0F0B, 0F85-0F8F: "push hl ... ret c"): the C says it as
      `sound_invalid_jump()` of that address. The board it runs on is written, as The Simpsons' (`runtime/src/sound_cpu.c`,
      `sound_board.c`, `ssriders/sound_board.h`; the `ssriders_sound` library; it builds with MSVC and boots to the self test's answer, 80): the Z80's
      timing model (a block's cycles where it starts, the 68000's IRQ taken in the main loop's two windows, the
      K053260's NMI where a write of FC00 armed it, the program run from its reset up to the main loop's top, 07C1,
      past the board's time), the Z80's bus (the program's 60 KB at 0000-EFFF with no bank, the RAM, the YM2151 at
      F800, the K053260 at FA00 with the 68000's ports, FC00), the two chips' samples and timers on their 3.579545
      MHz beside the Z80's 8 MHz, the frame's hashes and the stereo mix (the YM2151's two outputs left and right, the
      K053260's at 0.7). The reset's ROM test adds up the whole program, code and all, so the board has its own reset
      (`sound_reset`, which gives the sum, EA4E) and the game reads none of the code. `ssriders_sound_run` plays it alone on the commands `kref --sound-commands` wrote, into a WAV. Command
      FC's handler (the K053260's ROM sum) goes to sound_main when the 68000 writes FF to FA00 before the sum is
      done ("JP Z,$026D"), which starts the Z80's stack over: the board has its own sound_main
      (`runtime/sound_replaced.txt`), which runs the original up to the main loop's top and goes on with its loop
      from there (a `longjmp`, as The Simpsons' board does with its reset), not back into the pass the interrupt
      came in. Frame by frame against the reference (`kref --sound-timing --sound-board-check`, a kref configured
      with `-DSSRIDERS_SOUND_BOARD_CHECK=ON`), **the 22 scenarios pass with 0 frames that differ** (284,102 frames
      at `--timing cycles`: the chips' samples and the Z80's RAM; `test_rom`'s 320 frames apart came from that
      return). No scenario arms the NMI, so nothing checks it

## Building

Windows, Visual Studio 2026 (Build Tools) and CMake (the one in `C:\Program Files\CMake`, not MSYS's):

```
git submodule update --init
cmake -S . -B build/msvc -G "Visual Studio 18 2026" -A x64
cmake --build build/msvc --config Release --target kref
build/bin/kref --timing cycles --frames 3600 --rom rom --hashes build/reference/hashes.txt
build/bin/kref --timing cycles --frames 3600 --rom rom --video-hashes build/reference/video_hashes.txt --video-dump 900 3450 --video-dir build/reference
```

The game against the reference, frame by frame: `ssriders_game_headless` runs the decompiled program with frame
timing (`ssriders/frame.h`: instructions take no time, and the frames come where the main loop waits), and a kref
built with `-DSSRIDERS_FRAME_TIMING=ON` does too, unless `--timing cycles` says otherwise. Both go in a build of
their own, so that `build/bin/kref` stays at the board's pace, which the coverage and the graphics are measured at.
The game reads `assets/` alone, never the ROM set: the tools write them from it once, and
`ssriders_game_headless --assets-check` reads the set (`--rom`, or `rom/`) and compares every byte the assets
give with it, region by region, and runs nothing:

```
py tools/data_assets.py
py tools/graphics_assets.py
py tools/sound_assets.py
py tools/sound_data_assets.py
py tools/eeprom_assets.py
cmake -S . -B build/frames -G "Visual Studio 18 2026" -A x64 -DSSRIDERS_FRAME_TIMING=ON "-DSSRIDERS_BIN_DIR=build/frames/bin"
cmake --build build/frames --config Release --target ssriders_game_headless kref
build/frames/bin/ssriders_game_headless --assets-check
build/frames/bin/ssriders_game_headless --frames 600 --hashes build/frames/game_hashes.txt
build/frames/bin/kref --timing frames --frames 600 --rom rom --hashes build/frames/hashes.txt
py tools/check_scenarios.py attract --bin build/frames/bin --out build/frames/scenarios
py tools/check_scenarios.py --video --sound --bin build/frames/bin --out build/frames/scenarios
```

The two hash files are the same where the two runs are, a frame a line; `--dump FRAME --dump-dir DIR` writes the
board's memories in both. `--video-hashes FILE` writes the picture's hash a frame in both (the game draws with
its own video, `runtime/src/video.c`; kref with MAME's chips), and `--video-dump FRAME ... --video-dir DIR` those
frames as BMP (`frame_N.bmp`, 288 x 224), to look at a picture that differs; `check_scenarios.py --video` compares
the pictures too ("the picture differs from frame N"). Give kref `--video-hashes` with `--video-dump`: alone, it
draws only the frames it dumps, and what the K052109 keeps of its tiles can then differ from the game's, which
draws every frame. `--sound-hashes FILE` puts the game's sound board on (kref: `--sound-timing
build/sound/timing.txt --sound-hashes FILE`); without it, as in a kref with no sound option, the Z80's answers are
the board model's, so either both runs have it or neither does. With the sound board, the boot's wait for the
Z80's self test moves the board's time on and the next frame takes it back: the Z80 is that far ahead, and runs no
command until the frames catch up with it. With `SSRIDERS_WATCH=ADDRESS` (and `SSRIDERS_WATCH_FRAME=N`) in the
environment, the game stops at the first write on the bus there.

The Python tools need Python 3.10 or later: `py tools/verify_rom.py`, `py tools/disassemble.py`.

The scenarios: `py tools/make_scenarios.py` writes the control scripts of `tests/controls/` (a script is a frame
and an input a line: `press`, `hold`, `release`, `poke`, `end`, in `runtime/include/ssriders/script.h`; the
inputs are MAME's for this set, four coin slots and no start buttons, a player's shoot button starts the game),
`build/bin/kref --script tests/controls/stage1.txt` runs one, and `py tools/check_scenarios.py --reference-only`
runs them all on the reference and checks that the static analysis finds all the code they run (results in
`build/scenarios/`).

The coverage, after the scenarios: `py tools/coverage.py --reads build/scenarios` classifies every byte of the
68000 program (code, data described, data the code points at, fill) with the bytes the reference read as data,
`py tools/sound_coverage.py --trace build/scenarios --reads build/scenarios` the Z80's, and `py
tools/code_coverage.py` cuts the instructions no scenario runs in stretches, each with its ways in (the branch not
taken, the table entry never picked) and its group's reason (`build/listing/coverage.txt`, `sound_coverage.txt`,
`code_coverage.txt`; the analysis it reads is kept in `build/cache/`); `py tools/sound_code_coverage.py` does the
same for the Z80 program after `py tools/check_scenarios.py --reference-only --sound`
(`build/listing/sound_code_coverage.txt`).

The sound program's C: `py tools/decompile_sound.py` writes `src/sound/` (and `build/sound/timing.txt`), and the
object library `ssriders_sound_program` compiles it (`cmake --build build/msvc --config Release --target
ssriders_sound_program`). The board around it is the `ssriders_sound` library, and `ssriders_sound_run` runs it
alone: `build/bin/kref --timing cycles --frames 3600 --rom rom --sound-commands build/reference/sound_commands.txt`
writes the commands the 68000 gave, and `build/bin/ssriders_sound_run --rom rom --frames 3600 --commands
build/reference/sound_commands.txt --wav build/reference/sound_board.wav` plays them (`--hashes FILE` for a frame's
hashes; beside `kref --sound-wav` by ear, not sample for sample: kref's Z80 runs cycle by cycle). Sample for
sample: `cmake -S . -B build/msvc -DSSRIDERS_SOUND_BOARD_CHECK=ON`, the
kref target again, and `build/bin/kref --timing cycles --script tests/controls/one_player.txt --rom rom
--sound-timing build/sound/timing.txt --sound-board-check build/reference/sound_board_check.txt` runs the game's
sound board beside MAME's under the same timing model and prints how many frames differ (the samples' and the
Z80's RAM's hashes, a frame a line in the file).

## The tiles and sprites

`py tools/graphics_assets.py` writes the K052109's tiles and the K053245's sprite cells as 8-bit indexed PNG sheets,
`assets/tiles/NAME.png` (8 x 8 tiles, 32 a row) and `assets/sprites/NAME.png` (16 x 16 cells, 16 a row), and
`--check` gives the ROM set's 1 MB of tiles and 2 MB of sprites back from them, byte for byte. A pixel is its pen
plus 16 times its palette's slot in the sheet: slot 0 is grey (17 times the pen), slots 1 to 15 the colours of the
palettes the sheet's codes show with in the game, and pen 0 is see-through, so the pens come back whatever the
colours. Edit a sheet in any editor that keeps the indices. `assets/tiles/tiles.txt` and
`assets/sprites/sprites.txt` list each sheet's codes in its order, which is what the game
(`runtime/src/assets_graphics.c`) and `--check` read the sheets by.

Which sheet a code is in and its colours come from `graphics_subjects.txt` (in the repository: codes, palettes and
the program's addresses of their colours, no bytes of the ROM set), which `py tools/graphics_subjects.py --run`
writes from the scenarios: `kref --graphics-uses FILE` (built with `K_GRAPHICS_KEY` in `CMakeLists.txt`) runs a
script with the reference's chips drawing every frame and writes each tile and sprite cell a frame shows for the
first time with a palette (a tile the K052109's tilemaps fetch inside the visible area, a cell of a sprite of the
K053244's buffer whose place touches it; blank ones aside), the palettes' colours when they settle or a fade peaks,
and the scene then (104001 the mode, 104003 the attract mode's step, 104005 the game's scene, 104300 the stage). A code goes to
the first scene that shows it by the game's order (boot, story, title, select, each stage's poster, play and tally,
continue, high_scores, outlaws, ending, test_mode); the character set (tiles 0000-05FF, and any tile the fixed
layer shows) is `text_and_hud`, and the sprite cells four stages or more show in play are `every_stage` (the riders,
their shots, the outlaws of every stage). A subject whose codes show with more than 15 palettes is in sheets of 15
palettes each (`_0`, `_1`). A palette's colours in a sheet are the ones it settled or peaked at in its scenes (the
end of a fade, the brightest of one that never stands still), by the program's address of those 16 words: 339 of
the 347 palettes of the sheets are there as they are or nearly (a cycled palette's first state), and 8 (the test
mode's colour bars, a few cycles) are written as words.

Of the 32,768 tiles, the 22 scenarios show 23,440 in their colours; 6,865 stay grey because no scenario shows
them, 288 because they only show as a flash's fill (the story's silhouettes, white or black), and 2,175 are blank
(all their pens 0). Of the 16,384 sprite cells, 10,865 show in their colours, 3,965 stay grey because no scenario
shows them, 228 show only as a fill, and 1,326 are blank. A code no scenario shows goes with its neighbours in the ROM (between two codes of
one sheet, to it; between two sheets, cut at its most aligned code).

The decompiler, after the static analysis and with the data's assets in `assets/data` (`py tools/data_assets.py`):
`python3.14t -u tools/decompile.py --threads 16` writes `src/` (35 minutes on a free-threaded Python 3.14, 4.4 where
the analysis cache below has what it needs,
the build without the GIL: the passes over what each function reads and the writing of the functions run in
threads, `tools/core/decompiler/threads.py`, and give the same C as one thread; a Python with the GIL runs them one
at a time, three hours or more; the log says how long each stage took), `cmake --build build/msvc --config Release
--target ssriders_game` builds it, and `py tools/noise_report.py` counts what is left in it, then lists the calls
`tools/register_calls.py` gives the core.

The analysis cache. The two slow parts of a regeneration are the 68000's static analysis (the walk of the program from
its entry points: 538 s in the log) and the data flow's solves (seven in a run, 1,305 s together), and both give the
same result as long as their inputs do not change, so the core keeps them in `build/cache/` (`analysis_KEY.pkl` and
`flow_KEY.pkl`, a `.json` beside each with what it took to make: `tools/core/m68000/analysis_cache.py` and
`flow_cache.py`). A run that finds them loads the analysis in half a second and spends 5-9 s on each solve working out
its key, and writes `src/` at 262 s instead of 2,116. An entry is used only where everything it was made from is the
same: the program's bytes, the profile (`tools/game_profile.py`), symbols.txt's `func`, `code` and `data` lines (their
address, kind, layout, `calls=` and whether the name starts `unreached_`, but not their names), and the SHA-256 of every
file of the core and of the game's tools that the run which made it ran (a change to `lift.py`, `emit.py` or the
decompiler's later passes, which neither runs, keeps them). For the flow the key is made from the inputs themselves: the
functions' IR without their names, the interrupt handlers, the carried registers, the `result` lines and the seeds of
the `register` lines. So a round of names finds every entry (a function's, table's or data's name; `comment`, `var`,
`local`, `param`, `flag`, `label`, `struct`, `field`, `file` and the other lines read after the flow), and a function,
table or cut that moves, a profile setting or a change in the core's code that the analysis or the flow runs makes its
entry again by itself; the three newest analysis entries and the 24 newest flow entries are kept, and deleting the
folder invalidates everything. The environment variable `ARCADE_ANALYSIS_CACHE` picks the way: not set or `on` reads
and writes; `off` does neither (the analysis and every solve run as they always did); `refresh` does not read and
writes again. Each run says what it did (`analysis cache: KEY: entry used`, `flow cache: solve KEY found`, `no entry`,
`entry made`). The run that made the entries and the one that used them wrote the same `src/`, file by file
(`git diff --no-index` of the two outputs); `tools/core/check_analysis_cache.py` and `check_flow_cache.py` check the
rules (a hit where the inputs are the same, a miss for each thing an entry depends on, the same key in every process)
on made-up programs.

```powershell
$env:ARCADE_ANALYSIS_CACHE = 'refresh'     # make the entries again (after a change the keys cannot see)
python3.14t -u tools/decompile.py --threads 16 --out build/src_try
Remove-Item Env:ARCADE_ANALYSIS_CACHE      # back to on
```

## Reading the C

`src/` is the program's behaviour written as C a person can read, and that is not always the original's source, so
what is left of the CPU in it is counted (`py tools/noise_report.py`; each kind of leftover is a count in
`tools/noise_baseline.txt`, and a count that goes up makes the report fail). Two measures say how much is clean,
function by function and line by line: with none of the leftovers (clean) and with none but the ones the C has to keep
to do what the original does (faithful): the registers it keeps as globals, several fields or a table read in one
access, a part of a value changed in place, and the memory the routines of `MEMORY_ROUTINES` work on by address.
Today 3,006 of the 4,103 functions are clean (73.3 %; 76,817 of 80,916 lines of code, 94.9 %) and 3,982 faithful
(97.1 %; 80,518 lines, 99.5 %). Nothing is named after its address, a stack slot or a register's number but 98
parameters and locals and one value (below), there is no `goto`, no flag helper, no `unknown_code`, no `invalid_jump` and no ROM
address printed as a number. What stays, and why, kind by kind:

| Kind | Now | What it is, and why it stays |
|---|---:|---|
| Memory through a computed address (`mem_read`/`mem_write`) | 1,647 | 1,412 are in the 225 routines of `MEMORY_ROUTINES`, below, and are faithful. 235 are in 79 other functions (`parse_stage_object_frame` 43, `update_initials_entry` 14, `update_or_spawn_player_rider` 10...): cursors that read a stream of the program's data a byte or a word at a time, an address read from another pointer in the same expression, a parameter nothing says what it points to. They are counted unclean: each is a name or a type to give, or a routine to list with its reason |
| Several fields or a table in one access (`AS`/`AT`, `TABLE`) | 372 | 276 are a table read at another width than the one its entries are declared at (`TABLE8`, `TABLE16`, `TABLE32`; 255 in the 68000, 21 in the Z80), 96 are one access of the original to several fields at once (`AS8`, `AT16`, `AT32`; 65 in the Z80's channel records, 31 in the 68000). The original does it in one access and so does the C. Up from 344 (+28, in 16 functions, none went down), and it is the ROM reads that fell (141 -> 33) showing up here: 26 reads through an address became reads of a named table at the width the code reads it (`DATA8(0x15228u + x)` is `TABLE8(object_type_bytes_0151a8, 0x80u + x)` in `queue_score_for_hit`, `SOUND_ROM16(table_cursor)` is `TABLE16(pcm_shapes_60, table_offset)` in `pcm_sound_set_pitch_shape`; 21 in the Z80's `pcm_voice_update`, `run_fm_channel`, `sound_command`, `pcm_load_sample` and the shape and voice loaders, 5 in the 68000's wave spawners, `queue_score_for_hit` and `dispatch_object_step`), and 4 `AT32` in the 68000 are the controls history (`read_and_shift_inputs`, `init_game_and_run_display_loop`): the original moves the four players' controls as one long word, and the controls are an array of structures now. Two wide accesses in the Z80's `fm_effect_run` went the other way, into table reads |
| Partial writes (`(x & ~0xFFu) \| ...`) | 2,122 | A byte or a halfword instruction on a wider value, which keeps the rest of it. All but the 17 of the next row change a part of a value in place and keep the rest of that same value, which is what the instruction does; they are faithful |
| Partial writes that put one value into another | 17 | `(y & ~0xFFu) \| x`, where the result is not the variable that supplied the rest. 7 in the 68000: `OBJECT(object)->hit = (OBJECT(object)->angle & ~0xFu) \| 1u` (3, a nibble set into another field's byte), a table index made of a byte read into the low byte of another register (2: `horse_spawn_wave_rider`, `show_bounty_results_screen`), `read_level_object_block_header` (a word made of a result's high bytes and its own low byte) and `copy_metatile_block` (a pointer whose low word comes from another cursor). 10 in the Z80: a `move` into the half of a register pair whose result is a new variable. Each is one instruction of the original; they stay counted until the two variables are one |
| Results written back before an early return | 26 | In 7 functions, a run of `*p_x = x;` before a `return;`, where the function keeps the result in a variable it reads and assigns all through and the original leaves it in the register at each way out: 16 in `resolve_rider_action_landing` (`tile_number` and `y_position` are working variables that hold a part of a register for real), 4 in `load_sprite_sequence`, 2 in `allocate_level_objects` and 1 each in `check_object_below_collision`, `allocate_wave_entry`, `fill_row_strip_attributes` and `fill_column_strip_attributes`. A result that a function only passes on or uses a little goes through its pointer from the start (`COPY_BACK_DIRECT`); these are the ones where the variable is a part of a register the function itself works on, so the copy back cannot go |
| Locals that hold a flag of the CPU | 119 | The flags the C keeps as variables are the ones a function sets itself, from a comparison or a call, and a later branch or a caller reads: a routine that answers in the carry or the zero flag (`carry = find_nearby_sprite_slot(object); if (carry == 0u)`) where its callees do not agree on a name for it or have none (75 `flag` lines name the rest), or a flag worked out by an expression and used further on. The rest were taken away: a flag nothing reads is `ignored`, one handed back as it came goes straight through, one that is always the same is a constant, a branch on a flag reads the result that set it |
| Data read through an address (`DATA8/16/32`, `SOUND_ROM8`) | 33 | A cursor that walks the program's data and is read through its address where no table is named at that place: the offset tables of the bosses' sprites (`apply_position_offset_table`, `update_boss_sprite_and_movement`) and of the objects, the action and script tables the horse riders pick from, the text streams. 26 in the 68000; the other 7 are the Z80's reads through `hl` |
| Casts | 5,866 | Most are `(int8_t)OBJECT(x)->step`: the game widens the step's sign to index its jumps, and the sign the original gives a byte is part of what it does |
| `bool` control variables | 10 | Where a function enters or leaves a loop at two places, or its states jump across each other, no copy of the tail within `STRUCTURE_BIGGER_GROWTH` (40 % of the function) takes the jump away, and a variable tells where to go: `calculate_camera_scroll_bounds`, `update_boss_scroll_layer`, `boss_spawn_rider_group`, `resolve_motion_collision`, `process_wave_spawn_slots`, `apply_object_hits_to_players`, `apply_late_block_hits_to_players`, `draw_player_status`, and in the Z80 `note_is_tied` and `note_byte_reached` |
| Switches on a code address | 3 | The Z80's two `switch (hl)` in `music.c` and its `switch (jump_target)` in `pcm.c`: they still switch on the address a table of code gave, not on the index it was read with (`sound_command`'s switch is on `command_kind` now: `SOUND_INDEXED_JUMPS`) |
| Names after a register or a number | 98 + 1 | Registers a function reuses for unrelated values, each write a variable of its own and none of them the function's input or output (most in the Z80's `fm_effect_begin` and `fm_effect_run`, whose `a`, `b` and `hl` are reused for dozens of writes each): a role name would be true of one of them only. The rounds of names list each with why; what is still to name is work left |
| Reads and writes of a device of the board through the bus | 1,189 | The program's own accesses to the palette, the K053245's sprite buffer, the inputs, the 053990, the K053244, the K053260's ports, the K053251 and the K052109. They are what the program does |

`MEMORY_ROUTINES` (`tools/game_profile.py`) lists the 225 routines that work on memory by the address they are given,
whatever is there: the memory is the routine's subject, not a thing the C could give a name or a type. Each has its
reason, and the noise report takes the memory it reaches by address as the original's. By what the reason says:

| Routines | What they do with the memory |
|---:|---|
| 60 | Read their arguments or their data from a stream through a cursor, a byte or a word at a time: the scripts' arguments, sprite sequences and offsets, the waves' and the map's commands, the frame commands (`load_sprite_sequence`, `parse_wave_command`, `execute_next_map_command`, `frame_command_play_sound`...) |
| 39 | Write text, tiles or glyph cells into the tile RAM at the cursor they are given: the font's strings and records, the big and tall glyphs, the character select's sprites (`draw_game_text`, `write_font_string`, `clear_font_string`, `draw_big_font_glyph`...) |
| 29 | Write tile entries, display lists and compressed rows into the tile RAM, the video RAM and the work buffers by address, or decode them from a stream: the scroll's rows, metatiles, the display command lists (`write_tile_run_from_stream`, `render_scroll_tile_rows`, `execute_display_command_list`, `read_compressed_tile_row`...) |
| 28 | Work with digits: a packed BCD record or score written as cells into a buffer or the tile RAM, converted to decimal, added to (`draw_six_digit_score`, `add_score_to_display`, `write_three_score_digits`, `convert_value_to_decimal_digits`...) |
| 22 | Read or write the palette RAM and the colour cycles by address: the fades, the colour editor's fields, the listed palettes (`start_palette_fade`, `step_colour_cycles`, `pack_red_green_blue_editor_fields_into_palette_colour`...) |
| 19 | Copy a block of memory from one address to another: the default settings and high scores, the graphics table, an object's data block, the EEPROM's settings (`load_default_high_scores`, `copy_object_data`, `read_settings_from_eeprom`...) |
| 10 | Fill or clear a run of memory from the address they are given: the sprite RAM, work RAM blocks, an object's slots (`clear_all_sprite_ram`, `fill_work_memory_rows`, `clear_memory_bytes`...) |
| 8 | Append to or take from a queue by its pointer: the job queue, the sound byte queue, the input log (`enqueue_job_word`, `dequeue_sound_byte`, `record_player_one_input`...) |
| 7 | Scan a table of slots by pointer, or add up a block (`find_free_block_in_run`, `find_next_sprite_slot`, `compute_block_checksum`...) |
| 3 | Save registers below the stack pointer before calling the handler of an action or a frame command and take them back after it: the frame is the original program's own and the handlers it calls run in it (`dispatch_object_action`, `step_object_part_animation`, `frame_command_jump_by_part_animation`) |

## Changing the decompilation

Everything in `src/` is written by `tools/decompile.py` (the 68000) and `tools/decompile_sound.py` (the Z80) from the
ROM's analysis, `tools/game_profile.py`, `symbols.txt` and `sound_symbols.txt`, and is never edited by hand: a change
goes in one of those, and the C is written again. What it takes depends on what changed:

- **A name or a comment** (`func`, `var`, `local`, `param`, `flag`, `label`, `register`, `struct`, `field`, `file` and
  `comment` lines in symbols.txt; the Z80's in sound_symbols.txt): the analysis and the solves are found in the cache,
  and the regeneration takes 4.4 minutes. Write it to another folder, measure it, and look at the diff before it
  replaces `src/`:

  ```powershell
  python3.14t -u tools/decompile.py --threads 16 --out build/src_try
  py tools/noise_report.py --src build/src_try
  git diff --no-index --stat src build/src_try
  ```

  `decompile.py --variables` lists the locals the C still names after a register or a number, with the instruction
  that writes each, which is where a `local` line goes.
- **A function, table or data line that moves what the program is** (an address, a kind, a layout, `calls=`, a new
  function or table), **a `result` line, a `register` line with a seed, or a setting of the profile** (an option
  below): the analysis or the flow entry is made again, 35 minutes. The key says so by itself; nothing is deleted
  by hand.
- **A side of the screen** (`constant` and `window` lines, in symbols.txt's section of the screen's edges): the
  places where the code puts an object in, takes it away, stops it, keeps it in or turns it back at a side are written
  by the edge and how far past it they are (`PAST_RIGHT(0x10)`, `X_BETWEEN(x, PAST_LEFT(0x70), PAST_LEFT(0))`, in
  `runtime/include/game/support.h`). On the board they are the original's numbers; a build with `SSRIDERS_CONSOLE`
  adds the extra width at each side, `screen_more_left` and `screen_more_right`, which the port defines and sets
  every frame, and the edges move with it.
- **A routine that works on memory by its address**: a line in `MEMORY_ROUTINES` with its reason. It changes only how
  `py tools/noise_report.py` counts, not the C, so nothing is regenerated.
- **An option of the core**: the profile's switches (`COPY_BACK_DIRECT`, `CARRIED_JOINS_IN_PLACE`,
  `POINTERS_BY_USE`, `FLAG_*`, `CAST_BOUNDS`, `CAST_IMPLICIT`, `NAMED_TABLE_INTERIORS`, `CONSTANT_ADDRESS_TEMPS`,
  `LINK_JUMPS_RETURN`, `STRUCTURE_BIGGER_COPIES`; the Z80's `SOUND_*`) are all off in a game that does not set them,
  and each is explained in the profile at its line. A change to the core's code goes in `tools/core` (a submodule), with
  the check of its own: `tools/core/check_copy_back.py`, `check_carried_joins.py`, `check_bigger_copies.py`,
  `check_link_jumps.py`, `check_indexed_jumps.py`, `check_pointers_by_use.py`, `check_records_by_use.py`,
  `check_casts.py`, `check_named_far.py`, `check_named_values.py`, `check_address_temps.py`,
  `check_analysis_cache.py` and `check_flow_cache.py`, run from `tools/core` (`python -B check_copy_back.py`): each
  runs the pass on made-up programs, no ROM and no game, with the option off (the text is the one before it) and on
  (the programs, compiled and run, give the same values), and exits with 0 when everything holds; those with a
  `--broken` switch show they fail on a wrong version.
- **After any of them**, the proof is the same: build the C (`cmake --build build/frames --config Release`), `py tools/check_scenarios.py --video --sound --bin build/frames/bin --out build/frames/scenarios`
  (the 22 scenarios the same as the reference in state, picture and sound, every frame),
  `py -u tools/check_structure.py build/structure_out` (0 problems in the 68000's structurings) and
  `py -u tools/check_structure.py build/structure_sound_out --sound` (the Z80's), which write the C into those folders
  and not into `src/`, and the report; when a round took something away, `py tools/noise_report.py --save` writes the
  new baseline, and a count that went up makes the report fail until it is saved on purpose.

The cache can be made again whenever it is in doubt: `$env:ARCADE_ANALYSIS_CACHE = 'refresh'` for one run, or delete
`build/cache/`.

## Playing

`ssriders` is the game in a window (`ports/sdl/main.c`, SDL 3): the same game and board the headless runs check,
with the picture, the stereo sound and the controls. It needs SDL 3: from the system, or on Windows the
development package for Visual C++ (`SDL3-devel-3.4.x-VC.zip`) unpacked in `build/downloads/sdl3/`, whose library
the build copies beside the executable. It opens no ROM set: it reads `assets/` (`--assets FOLDER`, or the folder
beside the executable or up to three folders above it).

```
cmake --build build/frames --config Release --target ssriders
build/frames/bin/ssriders
```

The cabinet has four players, each with a joystick, shoot and jump, a coin slot and a service button, and no
start buttons (a coin and the shoot button bring a player in). The keyboard plays player 1: the arrows move, Z or
left Ctrl shoots, X or left Alt jumps; 5, 6, 7 and 8 are the coins of players 1 to 4, F2 the test switch, F11 or
Alt+Enter full screen, F3 smooth or sharp pixels, Escape quits. Game controllers are players 1 to 4 in the order
they are plugged in: the pad or the left stick moves, A shoots, B jumps, Back is the coin.

`--script FILE` plays a control script instead (`--fast` without waiting for the frames' time), and `--hashes`,
`--video-hashes` and `--sound-hashes` write the headless game's hashes: `ssriders --script
tests/controls/join.txt --fast` gives the same 7,000 frames as `ssriders_game_headless` in state, picture and
sound.

## Layout

- `src/` — the decompiled C, generated (never edited by hand): the 68000 program in `system/`, `video/`,
  `engine/`, `player/`, `enemies/`, `bosses/`, `objects/`, `stage/` and `scenes/`, cut by symbols.txt's `file`
  lines, with `game.h` and `table.c` (the code the board runs by address and the tables loaded by name); the Z80
  sound program in `sound/`, cut by sound_symbols.txt's, with its tables in `tables.c`
- `runtime/` — the board as the program sees it (`include/ssriders/`, `src/machine.c`), what the 68000's C runs on
  (`include/game/`, `src/game_program.c`), the assets' readers (`src/assets.c`, `assets_graphics.c`,
  `assets_sound.c`, `music.c`, `png.c`), the control scripts and the ROM set's reader (only the development tools,
  kref and `--assets-check`, open the ROM)
- `ports/` — the programs that run the game: `headless`, with no screen, a script's controls and a hash a frame,
  and `sdl`, the game in a window with SDL 3
- `tools/` — this game's profile and ROM set (`game_profile.py`, `ssriders_rom.py`) and the shims that run the
  shared core's tools
- `tools/core/` — [arcade-decomp](https://github.com/cheviman/arcade-decomp), the core shared with the other
  games (a git submodule): the decompiler, the 68000 and Z80 frontends, and the reference on MAME's cores

## License

The code of this repository is BSD-3-Clause (`LICENSE`). The behavior of the board model follows MAME
(BSD-3-Clause; its terms are in `tools/core/konami/reference/mame/LICENSE`). *Sunset Riders* is © Konami; none of
its data is here.
