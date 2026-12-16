/**
 *    Name:        console.h
 *    Description: what the console version (Sunset Riders Most Wanted Edition) tells the ports, and what they hand
 *                 it
 *    Version:     0.1.0
 *    Created:     10-12-2026
 *    Modified:    10-12-2026
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 *    The console version is the arcade game's program with the functions console/replaced.txt lists in the console's
 *    own versions (console/*.c): a front end of its own in the attract mode (the Konami presentation with stage 1's
 *    stampede over it, the ChevimanPorts splash, the menu over the title's picture, OPTIONS), no coins (START brings
 *    a player in) and a pause. The ports hand it each frame's controls and actions, draw its overlay on each frame,
 *    and keep its settings (ssriders.ini: console_settings_open, console_settings_save). The names are tmnt-port's
 *    console.h's, with SSRIDERS in place of TMNT.
 */
#ifndef SSRIDERS_CONSOLE_H
#define SSRIDERS_CONSOLE_H

#include "ssriders/video.h"

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#define CONSOLE_PLAYERS 4

/* Sets the console up, after game_reset and before the program runs: the splash's picture (chevimanports.bmp), in
   'folder', with its separator (NULL: the current folder). false when it is not there (the splash left black). The
   menus' letters are the game's own, from its tiles */
bool console_attach(const char *folder);

/* The menus' actions, from any player's keys and game controller: the port hands those newly pressed at each frame,
   and the menus take them on the game's next frame */
enum
{
	ACTION_UP,
	ACTION_DOWN,
	ACTION_LEFT,
	ACTION_RIGHT,
	ACTION_ACCEPT,      /* the shoot button, Enter */
	ACTION_BACK,        /* the jump button, Escape */
	ACTION_START,
	ACTIONS
};
#define ACTION_BIT(action) (1u << (action))

void console_actions(uint32_t pressed);

/* Any key, button or touch, mapped or not: it brings the menu back from the attract mode and the presentation (it
   does nothing elsewhere) */
void console_any_button(void);

/* Each frame, after the port has read its controls: each player's stick and buttons (ssriders/machine.h's
   SSRIDERS_LEFT ... SSRIDERS_BUTTON2 bits, set when pressed) and START (bit n: player n's, newly pressed). The console
   puts them on the board (its inputs for the next frame; the coin switches always open): in a game, a playing
   player's as they are, and a START of one who does not play brings him in; out of a game none, and what a player
   newly presses is a menu action (the stick's directions, shoot ACCEPT, jump BACK, START START) */
void console_controls(const uint8_t pressed[CONSOLE_PLAYERS], uint8_t starts);

/* The picture the console draws over: the frame the video drew, with WIDE's columns more at its sides ('left' and
   'right', 0 without WIDE), its rows 'stride' pixels apart, the board's column 0 of each at 'pixels' + 'left'. The
   console's x are the board's, from -left to SSRIDERS_VIDEO_WIDTH - 1 + right */
typedef struct
{
	uint32_t *pixels;
	int stride;
	int left, right;
} console_picture;

/* The console's own picture over the frame the video drew (the splash, the menus): the port calls it on each frame it
   shows or writes */
void console_overlay(console_picture *picture);

/* True while the game runs out of sight (BOSS RUSH, not yet): the port would run its frames as fast as it can */
bool console_fast_forward(void);

/* The LAN game (MULTIPLAYER, console/PLAN.md 11; console/lan.c, arcade-lan), with tmnt-port's names. When the host's
   START asks for the board's reset (console_lan_reset_wanted), the port stops the program (program_stop), calls
   game_reset and console_lan_begin, and runs it again from its start. While a game is played (console_lan_playing),
   each frame the port hands this device's player 1's controls and START newly pressed to console_lan_frame in the
   place of console_controls and console_actions: false while the other devices' have not come (the port shows the last
   picture again and calls it again, at its frames' pace). No pause: console_lan_quit leaves the game.
   console_lan_frame_number is the game's frame whose controls are on the board, for checks; the port saves no settings
   while a game is played (they are the host's) */
bool console_lan_reset_wanted(void);
void console_lan_begin(void);
bool console_lan_playing(void);
bool console_lan_frame(uint8_t pressed, bool start);
void console_lan_quit(void);
uint32_t console_lan_frame_number(void);

/* COINS INSERT, but for the KONAMI CODE's games: the game is off free play, and each player's COIN (console_coin,
   once a press) puts a coin in their rider's slot */
bool console_coins_on(void);
void console_coin(int player);

/* True once the menu's EXIT was picked: the port closes the game */
bool console_quit_requested(void);

/* The pause: true while a game the menus started is played, when the port may stop it (Escape, a game controller's
   Back, or START of a playing player: console_start_pauses; another's START brings him in); its picture over the
   frame it stopped at, the line 'choice' chosen; QUIT ends the game, back to the menu; RESTART ends it and starts the
   same game again, with the same players */
enum
{
	CONSOLE_PAUSE_CONTINUE,
	CONSOLE_PAUSE_RESTART,
	CONSOLE_PAUSE_QUIT,
	CONSOLE_PAUSE_ITEMS
};

bool console_can_pause(void);
bool console_start_pauses(int player);
void console_pause_overlay(console_picture *picture, int choice);
void console_quit_game(void);
void console_restart_game(void);

/* The players' controls as they are held now, taken as the last ones (after the pause: what was held over it is no
   new press) */
void console_controls_held(const uint8_t pressed[CONSOLE_PLAYERS]);

/* ---- the settings (console/settings.c) ---- */

enum
{
	PIXELS_SHARP,       /* the board's pixels, square */
	PIXELS_SMOOTH,      /* sharp bilinear: square pixels with soft edges */
	PIXELS_BILINEAR,    /* plain bilinear, softer */
	PIXELS_CRT,         /* scanlines, a phosphor mask and a little vignette over smooth pixels */
	PIXELS_KINDS
};

/* OPTIONS > CONTROLS: each player's controls, which the port binds to keys and game controller buttons */
enum
{
	CONTROL_UP,
	CONTROL_DOWN,
	CONTROL_LEFT,
	CONTROL_RIGHT,
	CONTROL_SHOOT,
	CONTROL_JUMP,
	CONTROL_START,      /* brings its player in, pauses */
	CONTROL_COIN,       /* a coin in its player's slot (OPTIONS > COINS INSERT) */
	CONTROLS
};
#define CONTROL_PLAYERS 4

/* CONTROLS on screen: where, in the picture's pixels, the pictures of 'control''s keys and button go (their top left;
   false when the page is not shown): the first key's there, the second's and the game controller button's that many
   pixels to the right */
bool console_controls_place(int control, int *x, int *y);
#define CONSOLE_CONTROLS_SECOND_X   36     /* (room for a key two tiles wide, Enter or Space) */
#define CONSOLE_CONTROLS_BUTTON_X   76
#define CONSOLE_CONTROLS_BUTTON_STEP 20    /* (three buttons, one after the other) */
/* A line of the port's own in the menus' letters, after console_overlay: CONTROLS' bindings by name there (a port
   without pictures of keys and buttons), the frames a second */
void console_text(console_picture *picture, int x, int y, const char *text);

/* The player whose controls CONTROLS shows (0-3) */
int console_controls_player(void);

/* The control CONTROLS waits for a new key or button for, or -1: the port takes the next one pressed, binds it
   (Escape: leaves it as it was) and says so */
int console_controls_waiting(void);
void console_controls_bound(void);

/* DEFAULTS was picked on CONTROLS (true once): the port puts the shown player's keys and buttons back */
bool console_controls_defaults(void);

/* OPTIONS > VIDEO > WIDE: the picture wider than the board's SSRIDERS_VIDEO_WIDTH pixels (console/wide.c) */
enum
{
	WIDE_OFF,           /* the board's 288 columns */
	WIDE_16_9,
	WIDE_20_9,
	WIDE_16_10,
	WIDE_AUTO,          /* the one the screen's shape asks for (console_set_screen_wide): the default */
	WIDE_KINDS
};

/* WIDE AUTO's, as the port says the screen is (WIDE_OFF till it does), and the WIDE in effect: never WIDE_AUTO */
void console_set_screen_wide(int kind);
int console_wide_in_effect(void);

/* OPTIONS > COINS */
enum
{
	COINS_UNLIMITED,    /* free play: the default */
	COINS_INSERT        /* as the cabinet: ARCADE's players start and continue on coins, each in their rider's slot */
};

/* The picture behind the menu (ssriders.ini's menu_screen) */
enum
{
	MENU_SCREEN_TITLE,      /* the attract's title: the default */
	MENU_SCREEN_POSTER,     /* a WANTED poster */
	MENU_SCREEN_SCENERY     /* a stage's scenery */
};

/* OPTIONS > CONTINUES: 0 to 9 continues a player and a game, or unlimited */
#define CONSOLE_CONTINUES_UNLIMITED 10

/* Settings the game keeps in its EEPROM start as it has them there (the console takes them at its first frame) */
#define CONSOLE_GAMES_OWN (-1)

/* MULTIPLAYER > NAME: the device's name in a room (arcade-lan's LAN_NAME_LENGTH) */
#define CONSOLE_NAME_LENGTH 10

typedef struct
{
	int window_scale;      /* 1-6: the window, in times the game's picture */
	bool full_screen;
	int pixels;            /* PIXELS_* */
	int wide;              /* WIDE_* */
	bool integer_scale;    /* the picture a whole number of times its pixels, black around it */
	bool vsync;            /* each frame shown at the screen's refresh (a computer's) */
	bool fps;              /* the frames a second at the picture's top right */
	bool flipped_screen;      /* VIDEO > SCREEN: the game's own screen flip */
	int volume;            /* 0-10: 5 is the game's own */
	bool demo_sound;       /* the game's sound in its attract mode */
	bool stereo;           /* the sound board's stereo; off, mono */
	int difficulty;        /* the game's: 0-7 (1 EASIEST to 8 HARDEST), or CONSOLE_GAMES_OWN */
	int lives;             /* 1-9, or CONSOLE_GAMES_OWN */
	int continues;         /* 0-9 or CONSOLE_CONTINUES_UNLIMITED */
	bool konami_code;      /* the code has been entered: the menu has KONAMI CODE */
	bool auto_shoot[CONSOLE_PLAYERS];    /* CONTROLS > AUTO SHOOT: SHOOT held fires again and again */
	int coins;             /* OPTIONS > COINS: COINS_* */
	int menu_screen;       /* the picture behind the menu, ssriders.ini's alone: MENU_SCREEN_* */
	bool changed;          /* set by the console: the port applies the video ones and saves */
	char name[CONSOLE_NAME_LENGTH + 1];    /* MULTIPLAYER > NAME (A-Z, 0-9, '.', '-', spaces; none yet: asked for) */
} console_settings_t;

extern console_settings_t console_settings;

/* The names the settings file gives the pixels' kinds and WIDE's */
extern const char *const console_pixel_names[PIXELS_KINDS];
extern const char *const console_wide_names[WIDE_KINDS];

/* Reads ssriders.ini at 'path' (the defaults for what it does not say, or all of them when it is not there) and keeps
   the path for console_settings_save. false when there was no file */
bool console_settings_open(const char *path);

/* Writes the settings into the file of console_settings_open (nothing when it was not called), each explained */
void console_settings_save(void);

/* ---- WIDE (console/wide.c) ---- */

/* WIDE's columns more at the left and the right now (0: none; in a game only) */
void console_wide_sides(int *left, int *right);

/* The picture's first and last columns WIDE leaves black */
int console_wide_hidden_left(void);
int console_wide_hidden_right(void);

/* The port calls it before each frame: WIDE's sides onto the video */
void console_wide_frame(void);
#ifdef SSRIDERS_XBOX_FIXED_VIDEO
/* Xbox 480p displays the live stage wide, not authored or attract screens. */
bool console_wide_gameplay_output(void);
#endif

/* ---- checks ---- */

/* The arcade's own attract mode and controls (a script's coins and buttons straight onto the board), so the arcade's
   scenarios run as they are in the console's build */
void console_arcade_test(void);

/* WIDE's checks (ssriders_console_game_headless --wide-check): how many columns, objects put in sight, or objects gone
   are wrong since the last frame, described in 'text' (console/wide.c) */
int console_wide_check(char *text, size_t size);
int console_wide_spawn_check(char *text, size_t size);
int console_wide_gone_check(char *text, size_t size);

/* Where the console stands, a line of text (the page, the players, the game's scene) */
void console_describe(char *text, size_t size);

/* Xbox-only physical menu keys; strip before forwarding to arcade controls. */
enum { CONSOLE_XBOX_A = 0x40, CONSOLE_XBOX_B = 0x80 };

#ifdef __cplusplus
}
#endif

#endif
