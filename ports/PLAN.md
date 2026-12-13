# Sunset Riders on every platform: what it takes, and in what order

This repository is the port of the decompilation (github.com/cheviman/sunset-decomp): a clone of it with its
history, as simpsons-port is of simpsons-decomp and tmnt-port of tmntarcade-decomp. What changes the decompilation
(src/, symbols.txt, sound_symbols.txt, tools/, runtime/ and the core) is done there and merged here ("Merge
sunset-decomp: ..."); this repository adds console/, the ports, their documents and the CI.

It builds two games from the same C:

- **Sunset Riders Arcade**: the decompiled game as it is, the same frame by frame as the reference (the coins, the
  test mode, the four players, the EEPROM), on every platform.
- **Sunset Riders: Most Wanted Edition**: the console version, the game made for playing at home (console/PLAN.md).

Sebas, 10-12-2026: "quiero que le hagamos el mismo tratamiento de port que el de los simpsons", and on the base:
"Sí, base de TMNT". So:

- **The shell is tmnt-port's**: `ports/sdl` on SDL 3 (3.4.20, pinned by its tar's SHA-256), `port_sdl.h`,
  `sdl2_layer.h` for the Anbernic, the Raspberry Pi, iOS. tmnt-port is the same CPU (a 68000 whose program runs in
  tasks: `runtime/src/tasks.c` is the same file, with its aarch64, ARM32 and Apple paths) and the same board family
  (the K052109, the YM2151, four players on one board).
- **What the port offers is simpsons-port's**: the console version's features (console/PLAN.md), the packages and
  makers, the players' reports already answered there (issues 2 to 45).
- Their folders are read, never run or changed from here.

## What the decompilation gives today (a3e6d78, 10-12-2026)

- `ssriders` (ports/sdl/main.c, 480 lines): the game in a window on SDL 3, the keyboard and four game controllers,
  `--script`, the hashes; the factory EEPROM at every start (nothing is kept).
- `ssriders_game_headless` (the decompiled program) and `kref` (the reference on MAME's CPU and chips).
- The assets come from the Python tools (`data_assets.py`, `graphics_assets.py`, `sound_assets.py`,
  `sound_data_assets.py`, `eeprom_assets.py`) and the game loads the folder (`runtime/src/assets.c`,
  `assets_graphics.c`, `assets_sound.c`); `--assets-check` compares them with the ROM set. Nothing yet says that
  no executable holds a byte of the ROM set: the decomp has no `tools/rom_in_executables.py` (A1).
- `CONSOLE_ORIGINAL(name)` in `runtime/include/game/support.h` (under `SSRIDERS_CONSOLE`).
- The 22 scenarios identical in state, picture and sound; the picture is 288 x 224 (tmnt2.cpp's screen).

## A. The base

### A0. The clone
- [x] The clone, its remotes (`origin` cheviman/sunset-port, `upstream` cheviman/sunset-decomp, `local-decomp`
      D:/vs-cheviman/sunset-decomp), the core on its `ssriders` branch (b66f564), `lan` (arcade-lan ad5dfe7, as
      tmnt-port and simpsons-port), `rom/`, `assets/`, SDL 3 in `build/downloads/sdl3`, the references in
      `build/frames/scenarios` and `build/sound` (10-12-2026).
- [x] It builds and runs as in the decompilation (MSVC, `build/frames`, frame timing): the 22 scenarios identical
      in state, picture and sound (`check_scenarios.py --native-only --video --sound --jobs 8`, 10-12-2026).
- [x] `.gitignore`: `local/` (Sebas's pictures: `icon_cormano.png`, `banner_cormano.jpg`,
      `chevimanports_logo.png`), the kits when the CI makes them.
- [x] The repository on GitHub (cheviman/sunset-port), public.

### A1. What the decompilation does for the port (in sunset-decomp, merged here)
- [x] `tools/rom_in_executables.py` in sunset-decomp (10-12-2026, a660ac1): `ssriders` and
      `ssriders_game_headless` hold none of the ROM set's 255,001 stretches, and a file with 1 KB of tiles planted
      in it is caught (tiles 29, sprites 2).
- [x] The screen's edges by name (`PAST_LEFT`, `PAST_RIGHT`, `SCREEN_SPAN`, `X_BETWEEN` in support.h, with
      `screen_more_left` and `screen_more_right` for a wider screen, 0 on the board), as simpsons-decomp ce5a2e6 and
      tmntarcade-decomp 9fe8856: WIDE's base. sunset-decomp 2ca7451: 46 functions, 31 constant and 64 window
      lines; WIDE's check still finds objects taken away or put in inside the wider sides (block 2).
- [ ] The video measured by parts (`runtime/src/video.c`, timers around each layer, the sprites, the palette and the
      colours, under an `#ifdef` taken out after): a slow device's frame (the Switch, 6 to 8 times slower than a
      PC) must fit. Only then made faster, as Simpsons' issue 21 (a tile's row at a time, a layer with one scroll a
      tile at a time), with the differential test against the old video.
- [ ] The tasks on every device: `runtime/src/tasks.c` is tmnt-port's (Windows fibers, its own switch on aarch64
      and ARM32, ucontext on macOS); the scenarios under qemu-arm (ARM32).
- [x] iOS's "A task could not be created" (12-12-2026, a player's report: the game closed as it started, 1.0.0 to
      1.0.3): iOS's ucontext only fails, so iOS takes the aarch64 switch, as outrunners-port's. `tests/tasks` checks
      the tasks with no ROM set, and the CI runs it in the Simulator. Not tried on an iPhone or an iPad yet.
- [x] WIDE's stages with no end (12-12-2026, two players' reports, issues 3 and 4; `console/wide.c`). Stage 5: the rider
      ran past his place and back for ever once El Greco was down, and at 20:9 El Greco fell for ever past the train.
      Stage 6: Chief Scalpem's sister never got to him when he fell past the board's edge. Stage 8: the second Gatling
      gun came in too low, under its platform, and its gate stayed closed, always. Played by a program that follows the
      camera, every stage in the three widths; 4:3 the same frame by frame. Not tried on a Switch yet.
- [x] WIDE's animated tiles and stage 2's cacti (12-12-2026, issue 1; `console/wide.c`). The sides' blocks (water, wheels,
      falls, the campfire) go on as the board's do: they stayed still where the game's strips and WIDE's own columns wrote
      the map over them, and at 20:9 at the picture's edge and at a stage's start. Counted on stages 2, 5, 6, 7 and 8 at
      16:10, 16:9 and 20:9: each block on its 4:3 place, none still in a side. On stages 6 and 8 the falls are in
      before the camera's way gets to them. Stage 2's first cacti come in past the right side, not inside the picture.
      4:3 the same frame by frame.
- [x] WIDE, stage 6's sky: pieces of the map, 4 tiles by 2 (12-12-2026, `console/wide.c`, write_block). The program copies
      an animated block's four rows with no turn at the ring's end, so a block of layer A's at its last two rows left the
      other two in layer B's first ones. In 4:3 too, out of sight there; in WIDE they showed at 16:10, 16:9 and 20:9. And at
      20:9 stages 1, 3, 5 and 6 started with the left column of tiles wrong (the right side's next one, written ahead over
      it) till the scroll. No cell of layer B off its map on stages 5 and 6, in the three widths; 4:3 the same frame by
      frame on the eight stages, state, sound and picture.
- [x] WIDE, stage 5's sky: black at its right end as the stage starts (at 16:9 for its first 1,000 frames or so) and at
      either end on and off all along at 20:9 (12-12-2026, `runtime/src/video.c`, row_of_sprites). Not the tiles: that
      sky is one object of kind 1C (dispatch_type_21_variant_b), four sprites of 128 side by side round the board's 512
      pixels as stage 2's, but of two pictures, one with the sun, so it was not taken as a row and its copies past the
      512 were not drawn: a row is now the same size, flips, height, zoom and attributes, whatever its codes. At 16:10 too,
      in some games, a strip of up to 7 pixels at the right end. The test player's stage 5, from its start and from
      stage 4's, to its end: at 16:10, 16:9 and 20:9 no column of its sky black, but in the stage's first two pictures,
      black in 4:3 too; the games the same; WIDE's picture changed on stage 5 only; 4:3 the same frame by frame on the
      eight stages, state, sound and picture.
- [x] WIDE, stage 5's sky gone from El Greco's train on to the stage's end (12-12-2026, `console/wide.c`,
      allocate_level_objects): in one game of 24 at 16:10. A boss that finds no room in its run of object slots (Dark
      Horse, El Greco, Chief Scalpem, Sir Richard Rose) empties the run to get in, the sky with it, and WIDE has more in
      its slots than 4:3, where the train finds room beside the sky. In WIDE the run is now emptied first as the program
      would, but for the sky (kinds 1B and 1C), and the program finds its room beside it. The test player's stage 5 in
      8 games at each of 16:10, 16:9 and 20:9: no column of the sky black. In that game the sound is the same frame by
      frame, and the state from the stage's end on (between, the sky's slots and El Greco's). The eight stages at the
      three widths, 144 games, and 4:3 the same as before.
- [x] INVINCIBLE (the Konami code): the rider stayed throwing for ever when the dynamite went off in his hand, in 4:3
      too (12-12-2026, `console/konami.c`, update_player_state). The program holds the rider for the blast to kill him,
      and INVINCIBLE took that hit away: a rider who holds a dynamite that has gone off now takes the program's own way
      of letting go and playing on. Stages 3 and 8 with INVINCIBLE: before, 8 games of 40 held the rider for ever; now
      none of 80 at 4:3 and 16:9, and none of 32 at 16:10 and 20:9. Without INVINCIBLE the same frame by frame (32
      games, one with the dynamite killing the rider who held it).
- [x] The animated tiles' system by its names in the decompilation (12-12-2026, issue 1's last point): sunset-decomp's
      106 names (the blocks, their slots, records and scripts, where they read as sprites, text and the camera) in
      `src/`, `symbols.txt` and the tools, and the port's `console/` with them. The 22 scenarios identical, picture and
      sound; the console the same frame by frame on the eight stages.

### A1b. The first run in C (the port's runtime, as simpsons-port's: the generic way)
Sebas, 10-12-2026: "no habiamos hecho un generico para generar los assets?". simpsons-port's is: no converter of
the Python tools is written again in C (tmnt-port's `extract.c` writes every PNG again, byte for byte). The loader
says which stretches of each region the assets give (`game_assets_loaded_spans` in `runtime/src/assets.c`: the
tiles, the sprites, the samples, the EEPROM, the programs' data pieces by their places), `ssriders_assets_check
--write-layout` writes them as `runtime/src/assets_layout.c` (places and lengths, no byte of the ROM), the pack
(`ssriders.assets`, `runtime/src/assets_pack.c`) holds those spans' bytes, and the first run takes the same spans
from the player's ROM set (`game_assets_rom_set_load_into`) and writes the pack. Sunset's loader already compares
what it loads with the ROM set (`assets_compare`, `--assets-check`), so it knows its spans.
Sebas, the same day: "entonces hay que unificar eso para los 3 de konami". The game-agnostic part (the pack's
format, its spans, its load, the layout's writer, the ROM set's load into regions) lives once in arcade-decomp
(`tools/core/runtime/assets/`, new files only, so it merges into the tmnt, simpsons and ssriders branches with no
conflict); each game keeps its regions, its loader's spans and its pack's name.
- [x] The shared module in the core (`assets-pack` 9c2a360 from `origin/main`; on `ssriders` as 1c356bf).
- [x] `game_assets_loaded_spans`, `assets_layout.c` and its `--write-layout`, the ROM set's load,
      `ssriders_assets_check` (the pack written, read back and made from the ROM set: the same bytes); the 22
      scenarios from the folder and from the pack (`SSRIDERS_ASSETS`): 22 of 22 each; the pack 4,932,188 bytes.
- [ ] simpsons-port on the shared module (the same pack, byte for byte). After Sunset (Sebas, 10-12-2026: "no
      estamos haciendo el tmnt, estamos con el sunset").
- [ ] tmnt-port on it: its `extract.c`, `extract_*.c`, `deflate.c` and `tools/extract_layout.py` go; the first run
      writes the pack, not the PNG folder (the folder stays for who runs the Python tools).

### A2. The port's shell, from tmnt-port (`TMNT_` -> `SSRIDERS_`)
- [x] `ports/sdl/main.c` around Sunset's `game.h` and board (`ssriders/machine.h`), the decomp's window replaced.
- [x] Controls (`ports/sdl/controls.c`, `controls.ini`), the mappings built in (`ports/sdl/controllerdb`,
      `embed.cmake`), a game controller before a TV's remote.
- [x] The window's first run (`ports/sdl/first_run.c`, `letters.c`, the font), `.zip` and `.7z` (simpsons-port's
      `rom_set_7z.c` and the LZMA SDK). With `join.txt` the window's 7,001 frames are the headless's in state,
      picture and sound. The console's window (`ssriders_console`) on Sunset's console API (block 2): its 7,001 frames
      of `join.txt` are its headless's.
- [ ] The EEPROM kept (`ssriders.nv`): the arcade's settings between sessions.
- [ ] The icons from Sebas's pictures (`local/icon_cormano.png`, 256 x 256; the Android TV banner from
      `local/banner_cormano.jpg`, 473 x 300).
- [ ] The Recomp Standards simpsons-port has: the logs of the last three runs, `portable.txt`, the ini explained,
      high-DPI on Windows, `--game` and `--prepare`, `recomplauncher.json`, the arcade's quit with Back and Start.
      Done: the logs, the ini, high-DPI, and RecompLauncher's (`--game`, `--game=`, `--prepare`, all the game writes in
      `RECOMPLAUNCHER_DATA`, `docs/package/recomplauncher.json` in the computers' packages). Left: `portable.txt`,
      Back and Start, the full screen in RecompLauncher's Big Picture (`RECOMPLAUNCHER_MODE`).
- [ ] CMake: Release by default, `ssriders` (Sunset Riders Arcade), `ssriders_console`, `ssriders_package`,
      `SSRIDERS_STATIC_SDL`, the version and `SSRIDERS_VERSION_SUFFIX`.
- [ ] The headless for the port: `--actions`, `--script`, `--video-dump`, `--wide`, `--wide-check`,
      `--wide-hashes`, `--arcade-start`.
- [ ] The documents: the port's `README.md` (the player first), `docs/port.md`, `docs/package/README.txt`,
      `licenses/`.
- [ ] No frames left out on a slow device (Sebas on tmnt-port, 20-11-2026: "acordate, nada de frameskip"): the
      pace as tmnt-port's, not simpsons-port's `late_skip`.

### A3. The Windows package
- [ ] `ssriders_package` and the CI's build job (`.github/workflows/build.yml`).

## B. The console version on Windows, complete (console/PLAN.md)

## C. The computers
- [ ] Linux (WSL), its package; the Steam Deck through `ports/linux` (`install.sh`, `uninstall.sh`,
      `steam_shortcuts.py`, as the other ports).
- [ ] macOS: both games as universal `.app`s, the arcade's in a package of its own.
- [ ] Raspberry Pi 3 and later (arm64, Debian 12): `ports/raspberrypi` from tmnt-port.
- [ ] The CI: the three computers and the Pi, the release on a tag `v*`, the testing pre-release.
- [x] The packages as a player gets them (12-12-2026, a Mac player's report on RecompLauncher: "missing setup file").
      Its shop picks each computer's file by the name, and gave the Mac the arcade's package and Windows the Anbernic's:
      the devices' packages now say their processor and the arcade's Mac one has no "universal" (the shop's rule is in
      `ports/check_packages.py`). The arcade's Mac package has a `recomplauncher.json` of its own, and Linux's is built on
      Debian 12 as the Pi's (glibc 2.34, not 2.38). The CI unpacks and starts each computer's package, and checks the
      nine before a release. Not run on the CI yet.

## D. The devices
- [ ] Every device: the feature macros (`SSRIDERS_HANDHELD`, `SSRIDERS_TOUCH`, `SSRIDERS_SYSTEM_EXIT`,
      `SSRIDERS_SCREEN_WIDE`, `SSRIDERS_DEVICE_CONTROLS`), `device_folder`, `device_assets`.
- [ ] Nintendo Switch: `ports/switch/switch.cmake` (devkitPro, SDL 3's switch-sdl-3.4 branch), the `.nro`s and the
      NSP maker, CONTROLS with the Switch's letters, the 1280 x 720 window, never full screen.
- [ ] Android: `ports/android/android.cmake` (no Gradle), arm64 and armeabi-v7a, the APK maker, the touch controls
      by DPI, WIDE by the screen's shape, Android TV (LEANBACK_LAUNCHER, the banner, the remote), CONTROLS.
- [ ] iOS and iPadOS: `ports/ios`, two unsigned `.ipa`s, the Documents folder, the safe area.
- [ ] Anbernic H700: `ports/anbernic` (Zig, `sdl2_layer.h`, the stub, `check_sdl.py`), the PORTS folder and maker.

## E. The release
- [ ] A package for each computer and one for each device (`ports/pack_devices.py`), nothing of the ROM in any.
- [ ] The release's notes (`docs/releases/`): what each change answers, and what was not tried on a device.

## At the end (Sebas, 10-12-2026)
- [ ] Android asks for the ROM set inside the game: the APK is installed as it is, and the first time it opens it
      asks for the set on the phone (SDL 3's file dialog, the set read through its content URI), takes the assets
      out of it (the shared pack, `game_assets_rom_set_load_into`) and keeps the pack in the app's own folder. So the
      APK makers for Windows, macOS and Linux go (Sebas: "asi sacamos la generacion de apk en windows, mac y
      linux"). For the three Konami ports.
- [ ] The high scores kept between sessions, in a file of the port's own. The arcade keeps none: its ten come from
      the ROM at every start, and its EEPROM holds only the settings (104380-1043FF; the table starts at 104400).
      Until then, as the arcade.

## What was done

- 10-12-2026: the inventory of simpsons-port (its plans, CI, CMake, window, console and release notes), the base
  chosen (tmnt-port's shell, simpsons-port's features), the clone and this plan.
- 10-12-2026, block 1 (one test for all of it, Sebas: "hace bloques GROSEROS para probar"): the screen's edges
  by name (sunset-decomp 2ca7451), the assets pack shared by the Konami ports (tools/core 1c356bf) with Sunset on it,
  tmnt-port's window on SDL 3, WIDE's port side and the console's base. Built with MSVC: the 22 scenarios identical
  from the assets folder and from the pack, the static analysis 36,708 of 36,708, the window's 7,001 frames of
  `join.txt` the headless's, the console with nothing of its own the arcade's, and no executable with a stretch of
  the ROM set.
- 10-12-2026, block 2: the decomp's object names (symbols.txt, tools/game_profile.py; sunset-decomp's src regenerated,
  the same as this one's but for `CONSOLE_ORIGINAL`), WIDE's checks against block 1 (stage 1's objects taken away
  in the wider sides: 16:10 129, 16:9 200, 20:9 220, from 2,659, 3,110 and 3,622) and the console: the Konami code,
  the settings, CONTROLS with Kenney's prompts, the ChevimanPorts splash at half size (WIDE does not stretch it), the
  attract left alone going on to the game's intro with its music. The 22 scenarios identical, the static analysis
  36,708 of 36,708, the pack 4,932,188 bytes, both windows their headless's, the console with `--arcade-start` the
  arcade.
- 10-12-2026, block 3 (Sebas: "te pido que traigas cosas de los otros que nos funcionaron y las omitis"): who plays
  whom as simpsons-port's characters.c (`console/riders.c`: the four riders on the game's own screen, LEFT and RIGHT
  among the free ones, the "3P < STEVE >" line in a game, SAME RIDER), SOUND TEST as tmnt-port's (MUSIC, EFFECT,
  STOP, by number: the assets name no song), the menus' move sound (`MOVE_SOUND`, effect 25, none on SOUND TEST),
  WIDE AUTO by the screen's shape (the default; a script keeps it off, as the headless has no screen), EXIT under
  `SSRIDERS_SYSTEM_EXIT`, and COINS UNLIMITED or INSERT (ARCADE as the cabinet: a coin, CONTROL_COIN, in the slot of
  the player's rider).
