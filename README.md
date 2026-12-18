# Sunset Riders — port

![Box art](docs/screenshots/box_art.png)

**Original Xbox developers:** use the [`xbox-port` branch](https://github.com/GTTeancum/sunset-port-X/tree/xbox-port) and its [build, testing, and handoff guide](https://github.com/GTTeancum/sunset-port-X/blob/xbox-port/ports/xbox/README.md). This default branch tracks the upstream baseline and does not contain the Xbox build.

<a href="https://recomplauncher.com"><picture><source media="(prefers-color-scheme: dark)" srcset="https://recomplauncher.com/assets/press/launcher/badge-light.svg"><img alt="Get it on RecompLauncher" src="https://recomplauncher.com/assets/press/launcher/badge-dark.svg" height="48"></picture></a>

Konami's 1991 arcade game *Sunset Riders* as a native game for computers (Windows, Linux and the Steam Deck, macOS),
the Raspberry Pi, the Nintendo Switch, Android, iPhone and iPad, and Anbernic's handhelds, built on its decompilation
(`src/`): the game's programs in C (a 68000 main board and a Z80 sound board), checked frame by frame against MAME in
state, picture and sound. Two games come out of it:

- **Sunset Riders Arcade**: the arcade game as it is: coins, the test mode, four players.
- **Sunset Riders Most Wanted Edition**: the console version, the arcade game made for playing at home.

This repository contains no game data: you bring your own ROM set (MAME's `ssriders`, 4 Players ver EAC, the file
`ssriders.zip`), and the game takes its assets out of it.

<p align="center">
  <img src="docs/screenshots/console_four_riders_wide.png" width="49%" alt="Four riders on horseback beside the train, stage 2, in 16:9">
  <img src="docs/screenshots/river_wide.png" width="49%" alt="Four riders crossing the river on horseback, stage 7, in 16:9">
  <br>
  <img src="docs/screenshots/console_title_menu.png" width="24%" alt="Sunset Riders Most Wanted Edition's menu under the title: ARCADE, BOUNTY HUNT, MULTIPLAYER, OPTIONS, EXIT">
  <img src="docs/screenshots/console_bounty_hunt.png" width="24%" alt="The BOUNTY HUNT page: FREE PLAY, BOSS RUSH, BONUS STAGES, LONE RIDER">
  <img src="docs/screenshots/choose_your_rider.png" width="24%" alt="Steve, Billy, Bob and Cormano on the rider choice">
  <img src="docs/screenshots/wanted_poster.png" width="24%" alt="Simon Greedwell's WANTED poster, $10,000">
</p>

## Playing it

Download the package for Windows, Linux or macOS from the [releases](https://github.com/cheviman/sunset-port/releases)
(on macOS each game comes in a package of its own, `ssriders-macos-universal.zip` for Sunset Riders Most Wanted
Edition and `ssriders-arcade-macos-universal.zip` for Sunset Riders Arcade; a Raspberry Pi 3 or later, with the 64-bit
Raspberry Pi OS, takes `ssriders-raspberrypi-arm64.tar.gz`). Keep `ssriders.zip` beside the game, or drop it on its
window when it asks: the first time, it takes the assets out of it. Or let [RecompLauncher](https://recomplauncher.com)
set Sunset Riders Most Wanted Edition up for you, from the `recomplauncher.json` in each computer's package: you pick
your `ssriders.zip` once, and it keeps the game, its settings and its saves in the game's folder.

Each device has a package of its own, its games without assets (Android's, when the release signs them), ready to take
them out of your `ssriders.zip` on the device, beside the tool that makes your own of them on a computer (for Windows,
macOS and Linux):

- **Nintendo Switch** (`ssriders-switch.zip`): `Sunset Riders Most Wanted Edition.nro` and `Sunset Riders Arcade.nro`
  for the Homebrew Menu, with `ssriders.zip` in `/switch/ssriders/` on the SD card; or the NSP tool makes them for the
  HOME menu.
- **Android** (`ssriders-android.zip`): the APK tool makes `Sunset Riders Most Wanted Edition.apk` and `Sunset Riders
  Arcade.apk` with the assets inside, signed with a key of yours ([ports/android/apk](ports/android/apk/README.md)); a
  release signed with the project's key also has them in `ready/`, without assets, with `ssriders.zip` in the app's
  folder. Phones, tablets, and TVs with Android TV or Google TV.
- **iPhone and iPad** (`ssriders-ios.zip`): the two games as unsigned .ipa files, for iOS and iPadOS 13 or later,
  installed by sideloading: the tool you install them with signs them for your device.
- **Anbernic's H700 handhelds** (`ssriders-anbernic.zip`, RG40XX H...): the folder for PORTS, with `ssriders.zip` in
  `PORTS/ssriders/`.

What a tool makes has the game's data in it: it is yours alone, never share it. Each package's `README.txt` says how.

The pre-release **testing**, in the releases too, has the next release's changes for the players to try before it
comes out: made again at each push to the branch `testing`, Sunset Riders Most Wanted Edition's OPTIONS showing which
(`V1.0.0-TEST1`). It may not work yet; what you find goes in the issues.

## The console version

- **ARCADE**: the arcade's game with no coins: START brings a player in at any time, up to four, each picking a rider
  (Steve, Billy, Bob or Cormano; two can be the same rider), and again at each continue. With OPTIONS > COINS INSERT,
  as the cabinet: keys 5 to 8 or a controller's Back put a player's coin in.
- **BOUNTY HUNT**: FREE PLAY (the whole game, as many continues as you like), BOSS RUSH (the wanted men one after
  another, each from his poster), BONUS STAGES (both bonus stages in a row, 1 to 4 players) and LONE RIDER (one
  player, the whole game, against what four would face).
- **MULTIPLAYER**: up to four computers on the local network in one game (below).
- **OPTIONS**: CONTROLS (each of four players' keys and buttons, AUTO SHOOT), DIFFICULTY, LIVES, CONTINUES, VIDEO
  (WINDOW, FULL SCREEN, PIXELS sharp, smooth, bilinear or CRT, INTEGER SCALE, WIDE off, 16:9, 20:9, 16:10 or AUTO by
  the screen's shape, VSYNC, FPS, SCREEN normal or upside down), SOUND (DEMO SOUND, VOLUME, OUTPUT stereo or mono,
  SOUND TEST with the songs' and effects' names), COINS (UNLIMITED or INSERT).
- **The menu's picture behind it**: the title, a WANTED poster or the first stage's scenery (`menu_screen` in
  `ssriders.ini`).
- **The pause** in a game: CONTINUE, RESTART, QUIT GAME; START skips a stage's poster.
- **The attract mode**: the arcade's own after the Konami presentation, and after a while on the menu with nothing
  pressed; any key or button opens the menu.
- And the Konami code on the menu: every stage and both bonus rounds to pick.

## Controls

- **Keyboard**: the arrows move, Z or left Ctrl shoots, X or left Alt jumps; Enter or 1 is START (players 2 to 4: 2,
  3, 4), Escape pauses (and goes back in the menus). F11 or Alt+Enter is the full screen, F3 the next kind of pixels,
  F4 the integer scale, F2 (held) the test mode. Players 2 to 4 on the keyboard: R F D G with A and S; I J K L with
  right Ctrl and right Shift; the keypad (8 2 4 6) with 0 and period. OPTIONS > CONTROLS changes each player's keys
  and buttons.
- **Game controller**: the pad or the left stick moves, A shoots, B jumps, Back puts a coin in (in Sunset Riders Most
  Wanted Edition, Start brings a player in and pauses). Each controller is a player, in the order they are plugged in.
  One the game does not know, or knows wrong, takes its line of
  [SDL_GameControllerDB](https://github.com/mdqinc/SDL_GameControllerDB)'s format in `gamecontrollerdb.txt`, beside
  the game on Windows (in `~/.local/share/Sunset Riders` on Linux, `~/Library/Application Support/Sunset Riders` on
  macOS): the game reads it when it starts, and its line goes over the game's own.
- **Sunset Riders Arcade**: 5 to 8 put a coin in each slot, 9 is the service switch.
- **Android**: a stick where your left thumb lands, SHOOT and JUMP at the right, START; a controller hides them. Back
  pauses.

## MULTIPLAYER

Up to four computers play one game on the same local network, a rider each:

1. MULTIPLAYER > NAME: your name, as the rooms show it.
2. One computer picks HOST.
3. The others pick JOIN, and the room.
4. The host's START begins the game on all of them, with the host's settings (WIDE too).

A computer that stops being heard leaves after 3 seconds, its rider standing, and the game goes on. A firewall that
asks about the game should let it reach the private network. The rooms and the game's datagrams are
[arcade-lan](https://github.com/cheviman/arcade-lan)'s, which the ports of other decompiled arcade games share.

## Building it

Python 3.10 or newer, CMake 3.20 or newer, a C11 / C++17 compiler and SDL 3 (3.4 or newer). The simplest SDL is the
releases' own: `-DSSRIDERS_STATIC_SDL=ON` builds SDL 3.4.20 from its source into the games (CMake fetches it; on Linux
it needs the headers of what SDL talks to, the list in `.github/workflows/build.yml`). Otherwise the system's
(`libsdl3-dev` where the system has it), or on Windows its development package for Visual C++ unpacked in
`build/downloads/sdl3/`, so that `build/downloads/sdl3/SDL3-3.x.y/cmake` is there. Clone it with its submodules and
build it:

```bash
git clone --recursive https://github.com/cheviman/sunset-port
```

```bash
cmake -S . -B build/cmake -DSSRIDERS_STATIC_SDL=ON
```

```bash
cmake --build build/cmake --config Release
```

The games are `Sunset Riders Arcade` (the arcade game) and `Sunset Riders Most Wanted Edition` (the console version),
in `build/bin/`: they take their assets out of `ssriders.zip` the first time (beside them, or in `rom/`), and on
Windows `cmake --build build/cmake --config Release --target ssriders_package` packs them as the releases do, in
`build/package/ssriders-windows-x64.zip`. Without SDL 3 they are not built (CMake warns: `No SDL 3`), and what is left
in `build/bin/` is the development tools: `ssriders_game_headless` and `ssriders_console_game_headless` run the game
with no window for the checks and close; `kref`, `oracle_m68k`, `oracle_m68k_step` and `ssriders_assets_check` are the
checks against the original (`-DSSRIDERS_REFERENCE_TOOLS=OFF` leaves them out: playing does not need them). Each
device's build is in `ports/PLAN.md`; the console version's plan is in `console/PLAN.md`.

## Supporting it

The games are free, and stay free. If you want to support the decompilations and the ports, there is
[Patreon](https://www.patreon.com/ChevimanPorts), where supporters also have a say in what comes next, and [GitHub
Sponsors](https://github.com/sponsors/cheviman): entirely optional, nothing is locked behind either. If anyone asks
you to pay for these games, it is not this project.

## Legal

- This project is licensed under the BSD 3-Clause License; see `LICENSE`.
- The C in `src/` is the game's programs decompiled into a new form: logic only, with names and comments written for
  this project. No ROM contents (graphics, sound, data) and no extracted assets are distributed by this project; they
  come from your own ROM set. The screenshots in `docs/screenshots/` show the game running from this code.
- `runtime/` follows the behaviour of MAME's driver of the board and of its `k052109.cpp`, `k053251.cpp`,
  `k053244_k053245.cpp`, `k053260.cpp`, `eepromser.cpp`, and of ymfm's OPM (all BSD-3-Clause; their holders in
  `docs/package/licenses/MAME.txt`).
- MULTIPLAYER's rooms and datagrams are [arcade-lan](https://github.com/cheviman/arcade-lan) (`lan/`, a submodule),
  BSD 3-Clause, whose terms are in `lan/LICENSE`.
- The game controllers' mappings are [SDL_GameControllerDB](https://github.com/mdqinc/SDL_GameControllerDB)'s
  (`ports/sdl/controllerdb`, zlib License), built into the games on the computers and Android.
- The menus write with the game's own letters; the window that asks for the ROM set and Android's touch buttons write
  with Kenney Mini, and CONTROLS shows Kenney's Input Prompts (www.kenney.nl), CC0. The window port links SDL 3 (zlib
  License); the packages carry it inside the executables, with its terms and the ones above in `licenses/`. The icon
  is Cormano behind the barrels, aiming, drawn by a friend for the port and used with their leave (every size made by
  `tools/make_icon.py`); the TV banner is the four riders.
- *Sunset Riders* is a trademark of its owner, and the arcade game is Konami's. This project is not affiliated with or
  endorsed by either, nor by Nintendo, Google, Apple or Anbernic.
