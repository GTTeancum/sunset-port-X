Sunset Riders Arcade and Sunset Riders Most Wanted Edition
======================================

Konami's Sunset Riders (1991), the arcade game for four players, as a native game: decompiled to C and
checked frame by frame against MAME, github.com/cheviman/sunset-port. Nothing of the game comes in this
package: it takes the game's graphics and sounds out of your own ROM set.

Two games come in it, the same program:
- Sunset Riders Arcade, the arcade game as it is: coins, the test mode, the four players.
- Sunset Riders Most Wanted Edition, the console version: the game made for playing at home, with menus
  of its own and no coins (START brings a player in).

What you need
-------------
ssriders.zip, MAME's ROM set of Sunset Riders (ssriders, 4 Players ver EAC), as MAME has it (an
ssriders.7z works too). Keep it beside the games, or drop it on the game's window when it asks for it; a
folder rom beside the games with the set's files (or ssriders.zip) in it works too. Keep the games'
pictures (font.bmp, input_prompts.bmp, chevimanports.bmp) beside them.

The first time a game starts it takes its assets out of the ROM set (a few seconds) and keeps them in
ssriders.assets: beside the games on Windows, in ~/.local/share/Sunset Riders on Linux and a Raspberry Pi,
in ~/Library/Application Support/Sunset Riders on macOS. The assets come from your ROM set, so they are
yours alone: never share them.

The arcade's settings are kept there too, in ssriders.nv, with the controls in controls.ini
and the console version's options in ssriders.ini. The last runs' logs are ssriders-arcade.log and
ssriders.log: send them with a report of a problem.

macOS: the .apps are not signed with a certificate. The first time, open one with a right click and Open (on
macOS 15 and later: System Settings, Privacy & Security, Open Anyway). Each comes in a package of its own:
ssriders-macos-universal.zip has Sunset Riders Most Wanted Edition, ssriders-arcade-macos.zip Sunset Riders
Arcade. They need macOS 11 or later.

Linux and the Steam Deck (ssriders-linux-x64.tar.gz): start "./Sunset Riders Most Wanted Edition" or "./Sunset
Riders Arcade" from the folder; the games need the usual libraries of a desktop (X11 or Wayland, ALSA,
PulseAudio or PipeWire), which they load themselves, and glibc 2.34 or later (Debian 12, Ubuntu 22.04 and what
came after them). ./install.sh (the Steam Deck's desktop mode: double click it) copies the folder to ~/Games, puts
the games in the applications menu and adds them to Steam; ./uninstall.sh takes them out.

Raspberry Pi (ssriders-raspberrypi-arm64.tar.gz): a Raspberry Pi 3 or later (3, Zero 2 W, 4, 400, 5, 500)
with the 64-bit Raspberry Pi OS, Debian 12 "Bookworm" or later. Start the games as on Linux: in a terminal of
the desktop, or with no desktop at all (Raspberry Pi OS Lite), where the game takes the whole screen.

Playing
-------
  Move (player 1)            the arrow keys
  Shoot, jump                Z or left Ctrl; X or left Alt
  Coins 1-4 (Arcade)         5, 6, 7, 8
  Service (Arcade)           9
  The test switch            F2 (held: the test mode)
  START (Most Wanted)        Enter or 1 (players 2 to 4: 2, 3, 4)
  Full screen                F11 or Alt+Enter
  Smooth or sharp pixels     F3
  Integer scale              F4
  Quit, or pause             Escape

Players 2 to 4 on the keyboard: R F D G with A and S; I J K L with right Ctrl and right Shift; the keypad
(8 2 4 6) with 0 and period.

Game controllers are players 1 to 4 in the order they are plugged in: the pad or the left stick moves, A
shoots, B jumps, Back puts a coin in (in Sunset Riders Most Wanted Edition, Start brings a player in and
pauses). A controller the games do not know, or know wrong, takes its line (SDL_GameControllerDB's format) in
gamecontrollerdb.txt beside the games.

In Sunset Riders Most Wanted Edition, the menu opens after the Konami presentation: ARCADE, BOUNTY HUNT,
MULTIPLAYER, OPTIONS (the cabinet's switches, the controls of each player, the picture: size, pixels, INTEGER
SCALE, WIDE, VSYNC; the volume and a sound test) and EXIT.

From a command line, Sunset Riders Arcade with --service starts the game in its test mode, as the
cabinet's switch does.

Licenses
--------
LICENSE.txt is the project's (BSD-3-Clause). licenses/ holds MAME's and ymfm's (the board's video and sound
follow their behavior and tables), SDL's (zlib: the window, the sound and the controls, inside the games),
SDL_GameControllerDB's (zlib: the game controllers' mappings, inside the games) and Kenney's (CC0: the letters
of the window that asks for the ROM set and of Android's touch buttons, and the pictures of the keys and
buttons on the CONTROLS page).

The games are free, and stay free.

Sunset Riders is a trademark of its owner, and the arcade game is Konami's. This project is not
affiliated with or endorsed by either.
