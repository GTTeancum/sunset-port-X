/**
 *    Name:        console.c
 *    Description: the console version's heart: the ports' controls onto the board (no coins: START brings a player
 *                 in), the continues, the pause, the settings onto the game, and the functions console/replaced.txt
 *                 puts in place of the game's
 *    Version:     0.1.0
 *    Created:     10-12-2026
 *    Modified:    10-12-2026
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 *    The board runs on free play with its coin switches open. A player's button reaches the game only when he is in
 *    it (or on the screens that take a button to go on); START of one who is not puts his shoot button on the board
 *    for a moment, which on free play brings him in. The attract mode is the console's front end (presentation.c,
 *    menu.c) through dispatch_attract_step; a game's QUIT and RESTART happen inside its own frame, through
 *    dispatch_game_mode_scene.
 */
#include "console_internal.h"

#include <stdio.h>
#include <string.h>

console_state_t console = { .controls_waiting = -1, .stereo_sent = -1, .seat = { 0, 1, 2, 3 } };

#define SHOT_PRESSED    3      /* AUTO SHOOT: frames SHOOT is down in each shot's cycle */
#define SHOT_CYCLE      6      /* ... and the cycle's frames: ten shots a second at the most */
#define STARTING_MOST   120    /* frames a start may take before the menu comes back */
#define SETTLE_FRAMES   10     /* after CONTROLS takes a key: its press is no menu action */
#define ALL_PLAYERS     0x0Fu
#define PLAYER_BIT(p)   ((uint8_t)(1u << (p)))
#define SOUND_STEREO    0xFBu
#define SOUND_MONO      0xFAu

bool console_attach(const char *folder)
{
	console_open_page(PAGE_PRESENTATION);
	presentation_start();
	wide_power_on();
	return draw_load_splash(folder);
}

void console_open_page(int page)
{
	console.page = page;
	console.line = 0;
	console.frame = 0u;
	console.idle = 0u;
	console.actions = 0u;
	console.controls_waiting = -1;
}

/* ---- the attract mode's steps ---- */

void console_attract_step(unsigned step)
{
	mode_step = (uint16_t)((mode_step & 0xFF00u) | step);
	mode_timer = 0u;
	game_scene = 0u;
	scene_timer = 0u;
	scene_step = 0u;
	step_timer = 0u;
	scene_substep = 0u;
	substep_timer = 0u;
	scene_subsubstep = 0u;
	subsubstep_timer = 0u;
	scene_minor_step = 0u;
	minor_step_timer = 0u;
	scene_last_step = 0u;
}

/* As the game leaves its bonus stage for the attract mode (stop_bonus_stage), to the title's step */
void console_show_title(void)
{
	clear_all_display_ram();
	game_on = 0u;
	reset_players_and_stage_state();
	gameplay_started = 0u;
	players_playing = 0u;
	players_in_game = 0u;
	players_entering = 0u;
	players_continuing = 0u;
	players_dying = 0u;
	game_mode = GAME_MODE_ATTRACT;
	konami_game_over();
	console_attract_step(ATTRACT_TITLE);
}

bool console_title_still(void)
{
	return (uint8_t)mode_step == ATTRACT_TITLE && game_scene == TITLE_STILL_SCENE && mode_timer <= TITLE_STILL_LEFT;
}

/* ---- the settings onto the game ---- */

void console_apply_settings(void)
{
	const uint8_t flip = console_settings.flipped_screen ? 1u : 0u;

	if (!console.settings_taken)
	{
		if (console_settings.difficulty == CONSOLE_GAMES_OWN)
			console_settings.difficulty = difficulty_in_use & 7;
		if (console_settings.lives == CONSOLE_GAMES_OWN)
			console_settings.lives = lives_per_credit >= 1u && lives_per_credit <= 9u ? lives_per_credit : 3;
		console.settings_taken = true;
	}
	free_play = console_coins_on() ? 0u : 1u;
	difficulty_in_use = (uint8_t)console_settings.difficulty;
	lives_per_credit = (uint8_t)bounty_lives(console_settings.lives);
	demo_sounds = console_settings.demo_sound ? 1u : 0u;
	power_on_sound_setting = console_settings.stereo ? 1u : 0u;
	if (console.stereo_sent != (int)console_settings.stereo)
	{
		enqueue_sound_byte(console_settings.stereo ? SOUND_STEREO : SOUND_MONO);
		console.stereo_sent = console_settings.stereo;
	}
	if (flip_screen != flip)
	{
		flip_screen = flip;
		apply_screen_flip();
	}
}

/* ---- the game ---- */

static uint8_t players_in(void)
{
	return (uint8_t)((players_playing | players_in_game | players_entering) & ALL_PLAYERS);
}

/* Whether a player who is not in the game may come into it: a new one always, one who lost his last life while he has
   continues left */
bool console_can_return(int player)
{
	const int continues = bounty_continues(console_settings.continues);

	return continues >= CONSOLE_CONTINUES_UNLIMITED || !(console.players & PLAYER_BIT(player))
		|| console.continues_used[player] < continues;
}

/* The seats of these players (a bit each), those of them who have one */
static uint8_t seats_of(uint8_t players)
{
	uint8_t seats = 0u;

	for (int player = 0; player < CONSOLE_PLAYERS; player++)
		if ((players & PLAYER_BIT(player)) && console.seat[player] >= 0)
			seats |= PLAYER_BIT(console.seat[player]);
	return seats;
}

static bool pausable_scene(void)
{
	return game_scene == SCENE_STAGE || game_scene == SCENE_BONUS;
}

/* The scenes START hurries through: a stage's set up (its WANTED poster with it), the bounty after it and the
   story, to the next stage. Not the end screen's, which waits for an answer (the continue, the initials) */
static bool skippable_scene(void)
{
	return game_mode == GAME_MODE_PLAY && (game_scene < SCENE_STAGE || game_scene == SCENE_STAGE_END
		|| game_scene == SCENE_PLAY_ENDED);
}

void console_start_game(uint8_t starters)
{
	screen_leave();    /* (a game started from the menu with its demo picture behind) */
	console_open_page(PAGE_STARTING);
	console.starters = starters;
	console.skipping = false;
	console.stage_pending = console.konami;    /* (a bonus round's black screen from here) */
	console.covered = 0;
	for (int seat = 0; seat < CONSOLE_PLAYERS; seat++)
		console.join[seat] = starters & PLAYER_BIT(seat) ? JOIN_FRAMES : 0;
}

static void game_begins(void)
{
	const uint8_t starters = console.starters;

	console_open_page(PAGE_GAME);
	console.players = 0u;
	for (int player = 0; player < CONSOLE_PLAYERS; player++)
		if (console.seat[player] >= 0 && (starters & PLAYER_BIT(console.seat[player])))
			console.players |= PLAYER_BIT(player);
	console.playing = starters;
	memset(console.change, 0, sizeof(console.change));
	memset(console.continues_used, 0, sizeof(console.continues_used));
	konami_game_begins();
	bounty_game_begins();
}

static void count_continues(void)
{
	const uint8_t now = players_in();    /* (the seats played) */
	const uint8_t returned = (uint8_t)(now & ~console.playing);

	for (int seat = 0; seat < CONSOLE_PLAYERS; seat++)
	{
		const int player = console_player_of(seat);

		if (player < 0 || !(returned & PLAYER_BIT(seat)))
			continue;
		if ((console.players & PLAYER_BIT(player)) && console.continues_used[player] < UINT8_MAX)
			console.continues_used[player]++;
		console.players |= PLAYER_BIT(player);
	}
	console.playing = now;
	/* a player with none left gets no CONTINUE countdown */
	for (int seat = 0; seat < CONSOLE_PLAYERS; seat++)
	{
		const int player = console_player_of(seat);

		if ((players_continuing & PLAYER_BIT(seat)) && player >= 0 && !console_can_return(player))
			players_continuing &= (uint8_t)~PLAYER_BIT(seat);
	}
}

/* ---- the coins ---- */

#define COIN_SOUND      0x01u   /* what the program plays for a coin (detect_new_coins) */
#define COIN_PRESSED    2       /* the frames a coin holds its slot's switch, */
#define COIN_FRAMES     5       /* ... of its turn: open after (detect_new_coins takes a press after two open) */

bool console_coins_on(void)
{
	return console_settings.coins == COINS_INSERT && !console.konami && !console.arcade_test;
}

bool console_credited(int player)
{
	const int seat = console.seat[player];

	return console.coins[player] != 0
		|| (seat >= 0 && (console.coin_pulse[seat] != 0 || COIN_CREDIT(COIN_CREDIT_ADDRESS(seat))->credits != 0u));
}

void console_coin(int player)
{
	if (!console_coins_on() || player < 0 || player >= CONSOLE_PLAYERS || !bounty_may_join(player))
		return;
	switch (console.page)
	{
	case PAGE_CHOICE:
		riders_coin(player);    /* (not in the choice yet: in it) */
		break;
	case PAGE_STARTING:
		break;
	case PAGE_GAME:
		if (console.seat[player] < 0 && !console.change[player])
			riders_change_open(player);    /* (no rider yet: the line to choose one) */
		break;
	default:
		console_any_button();
		return;    /* (a menu or the attract: no one's slot to go in) */
	}
	if (console.seat[player] < 0)
		enqueue_sound_byte(COIN_SOUND);    /* (it waits for a rider: heard now, and again as it goes in) */
	if (console.coins[player] < UINT8_MAX)
		console.coins[player]++;
}

/* The coins on their way: a player's into the slot of their rider, a press of its switch each (with their line open,
   once they have chosen); the switches held in this frame, a bit each */
static uint8_t coin_switches(void)
{
	uint8_t switches = 0u;

	if (!console_coins_on()
		|| (console.page != PAGE_CHOICE && console.page != PAGE_STARTING && console.page != PAGE_GAME))
		return 0u;
	for (int player = 0; player < CONSOLE_PLAYERS; player++)
	{
		const int seat = console.seat[player];

		if (console.coins[player] && seat >= 0 && !console.change[player] && !console.coin_pulse[seat])
		{
			console.coins[player]--;
			console.coin_pulse[seat] = COIN_FRAMES;
		}
	}
	for (int seat = 0; seat < CONSOLE_PLAYERS; seat++)
		if (console.coin_pulse[seat])
		{
			if (console.coin_pulse[seat] > COIN_FRAMES - COIN_PRESSED)
				switches |= (uint8_t)(SSRIDERS_COIN1 << seat);
			console.coin_pulse[seat]--;
		}
	return switches;
}

/* The button a START (or a start from the menu) puts on a seat, over what its player holds */
static uint8_t with_join(int seat, uint8_t held)
{
	const int player = console_player_of(seat);

	if (console.join[seat] == 0)
		return held;
	if (console_coins_on() && (console.coin_pulse[seat] || (player >= 0 && console.coins[player])))
		return held;    /* (its coin first: the button needs the credit) */
	console.join[seat]--;
	if (console.join[seat] == JOIN_FRAMES - 1)
		return (uint8_t)(held & ~SSRIDERS_BUTTON1);
	return (uint8_t)(held | SSRIDERS_BUTTON1);
}

/* AUTO SHOOT: the game fires on a new press, so SHOOT held goes to the board pressed and let go in turns, from a
   press on the first frame. In a stage or a bonus round only: elsewhere a button confirms (the initials) */
static uint8_t auto_shoot(int player, uint8_t held)
{
	if (!console_settings.auto_shoot[player] || !(held & SSRIDERS_BUTTON1) || !pausable_scene())
	{
		console.shooting[player] = 0u;
		return held;
	}
	if (console.shooting[player] >= SHOT_PRESSED)
		held &= (uint8_t)~SSRIDERS_BUTTON1;
	console.shooting[player] = (uint8_t)((console.shooting[player] + 1u) % SHOT_CYCLE);
	return held;
}

/* A game's frame of controls: each player's onto his seat */
static void game_controls(const uint8_t pressed[CONSOLE_PLAYERS], const uint8_t fresh[CONSOLE_PLAYERS], uint8_t starts)
{
	/* the end screen's button to go on, and the initials: every player's buttons */
	const bool any_button = game_scene == SCENE_END_SCREEN && scene_step >= 3u;
	uint8_t board[CONSOLE_PLAYERS] = { 0 };
	uint8_t playing;

	count_continues();
	playing = players_in();
	if (!skippable_scene())
		console.skipping = false;
	for (int player = 0; player < CONSOLE_PLAYERS; player++)
	{
		const bool start = (starts & PLAYER_BIT(player)) != 0;
		int seat = console.seat[player];
		const bool in = seat >= 0 && (playing & PLAYER_BIT(seat));
		uint8_t held = pressed[player];

		if (console.change[player])
		{
			riders_change_frame(player, fresh[player], start);
			continue;    /* (his controls reach no seat while he chooses) */
		}
		if (start)
		{
			/* of one not in it: the line to choose his rider (where it cannot open, in on his own); of one in it, in a
			   scene (no pause there): its button, which skips what the game lets a button skip */
			if (!in && !(console_coins_on() && seat >= 0 && console_credited(player))
				&& riders_change_open(player))
				continue;    /* (COINS: with a coin in their slot they come in on that rider) */
			if (seat >= 0 && (in ? !pausable_scene() : console_can_return(player)))
				console.join[seat] = JOIN_FRAMES;
			if (in && skippable_scene())
				console.skipping = true;    /* (one START: the whole of it) */
		}
		if (!in && !any_button)
			held &= (uint8_t)~(SSRIDERS_BUTTON1 | SSRIDERS_BUTTON2);
		held = auto_shoot(player, held);
		/* (with no seat, a button of the end screen goes on one no one has) */
		for (int spare = 0; any_button && seat < 0 && spare < CONSOLE_PLAYERS; spare++)
			if (console_player_of(spare) < 0)
				seat = spare;
		if (seat >= 0)
			board[seat] |= held;
	}
	for (int seat = 0; seat < CONSOLE_PLAYERS; seat++)
		ssriders_board.players[seat] = (uint8_t)~with_join(seat, board[seat]);
}

/* ---- the controls ---- */

/* What a player newly presses out of a game, as the menus take it */
static void menu_actions(int player, uint8_t fresh, bool start)
{
	uint32_t actions = 0u;

	if (fresh & SSRIDERS_UP)
		actions |= ACTION_BIT(ACTION_UP);
	if (fresh & SSRIDERS_DOWN)
		actions |= ACTION_BIT(ACTION_DOWN);
	if (fresh & SSRIDERS_LEFT)
		actions |= ACTION_BIT(ACTION_LEFT);
	if (fresh & SSRIDERS_RIGHT)
		actions |= ACTION_BIT(ACTION_RIGHT);
	if (fresh & SSRIDERS_BUTTON1)
		actions |= ACTION_BIT(ACTION_ACCEPT);
	if (fresh & SSRIDERS_BUTTON2)
		actions |= ACTION_BIT(ACTION_BACK);
	if (start)
		actions |= ACTION_BIT(ACTION_START);
	if (actions)
		console.chooser = player;
	console.actions |= actions;
}

void console_actions(uint32_t pressed)
{
	if (console.page != PAGE_GAME && console.page != PAGE_STARTING)
		console.actions |= pressed;
}

void console_any_button(void)
{
	if (console.page == PAGE_ATTRACT || console.page == PAGE_PRESENTATION)
		console.actions |= ACTION_BIT(ACTION_ACCEPT);    /* (taken by this frame's attract step: no menu line picked) */
}

void console_controls(const uint8_t pressed[CONSOLE_PLAYERS], uint8_t starts)
{
	uint8_t fresh[CONSOLE_PLAYERS], own[CONSOLE_PLAYERS];

	if (console.arcade_test)
		return;
	for (int player = 0; player < CONSOLE_PLAYERS; player++)
	{
		fresh[player] = (uint8_t)(pressed[player] & ~console.held[player]);
		console.held[player] = pressed[player];
	}
	/* (active low: every coin and service switch open, but for a coin going in) */
	ssriders_board.coins = (uint8_t)~coin_switches();
	if (console.page == PAGE_STARTING && game_mode == GAME_MODE_PLAY)
		game_begins();
	memcpy(own, pressed, sizeof(own));
#ifdef SSRIDERS_XBOX_FIXED_VIDEO
	for (int player = 0; player < CONSOLE_PLAYERS; player++)
	{
		const uint8_t raw = fresh[player];
		own[player] &= ~(CONSOLE_XBOX_A | CONSOLE_XBOX_B);
		fresh[player] &= ~(CONSOLE_XBOX_A | CONSOLE_XBOX_B);
		if (console.page != PAGE_GAME)
		{
			/* In gameplay, A keeps its original jump binding. */
			if (raw & CONSOLE_XBOX_A)
				fresh[player] = (fresh[player] & ~SSRIDERS_BUTTON2) | SSRIDERS_BUTTON1;
			if (raw & CONSOLE_XBOX_B)
				fresh[player] |= SSRIDERS_BUTTON2;
		}
	}
#endif
	if (console.page == PAGE_GAME || console.page == PAGE_CHOICE)
		bounty_filter_inputs(own, fresh, &starts);
	if (console.page == PAGE_GAME)
	{
		game_controls(own, fresh, starts);
		bounty_controls();
		return;
	}
	if (console.page == PAGE_CHOICE)
	{
		memset(ssriders_board.players, 0xFF, sizeof(ssriders_board.players));
		riders_input(fresh, starts);
		return;
	}
	for (int player = 0; player < CONSOLE_PLAYERS; player++)
	{
		if (console.page == PAGE_STARTING)
			ssriders_board.players[player] = (uint8_t)~with_join(player, 0u);
		else
		{
			ssriders_board.players[player] = 0xFF;
			menu_actions(player, fresh[player], (starts & PLAYER_BIT(player)) != 0);
		}
	}
}

void console_controls_held(const uint8_t pressed[CONSOLE_PLAYERS])
{
	memcpy(console.held, pressed, sizeof(console.held));
}

/* ---- the pause ---- */

bool console_can_pause(void)
{
	return console.page == PAGE_GAME && !console.quitting && game_mode == GAME_MODE_PLAY && pausable_scene()
		&& !console_lan_playing();    /* (a LAN game has no pause) */
}

bool console_start_pauses(int player)
{
	return player >= 0 && player < CONSOLE_PLAYERS && console_can_pause() && console.seat[player] >= 0
		&& !console.change[player] && (players_in() & PLAYER_BIT(console.seat[player])) != 0u;
}

void console_pause_overlay(console_picture *picture, int choice)
{
	menu_pause_overlay(picture, choice);
}

void console_quit_game(void)
{
	console.quitting = true;
}

void console_restart_game(void)
{
	console.quitting = true;
	console.restarting = true;
}

/* ---- the game's functions the console puts its own in place of (console/replaced.txt) ---- */

/* The attract mode: the console's presentation, its menu over the title, the game's own attract left alone */
void dispatch_attract_step(uint32_t input_byte, uint32_t input_word, uint32_t input_word_high, uint32_t input_word_mid,
	uint32_t input_word_low)
{
	bool run = true;

	if (console.arcade_test)
	{
		original_dispatch_attract_step(input_byte, input_word, input_word_high, input_word_mid, input_word_low);
		return;
	}
	console_apply_settings();
	console_lan_attract();    /* (MULTIPLAYER's game: its choice after the reset, its end back to its page) */
	if (console.page == PAGE_GAME)
	{
		if (console.hunt != HUNT_NONE)
		{
			screen_open();    /* a mode's game is over: BOUNTY HUNT's page */
			bounty_to_page();
			return;
		}
		console_open_page(PAGE_ATTRACT);    /* the game is over: its own attract goes on, any button the menu */
		konami_game_over();
	}
	console.frame++;
	switch (console.page)
	{
	case PAGE_PRESENTATION:
		switch (presentation_frame(console.actions))
		{
		case PRESENTATION_HOLD:
			run = false;
			break;
		case PRESENTATION_OVER:    /* (left alone: the attract mode goes on, any button the menu) */
			console_open_page(PAGE_ATTRACT);
			console_attract_step(ATTRACT_AFTER_LOGO);
			break;
		case PRESENTATION_SKIPPED:
			console_open_page(PAGE_MENU);
			screen_open();
			run = false;
			break;
		default:
			break;
		}
		break;
	case PAGE_STARTING:
		if (console.frame > STARTING_MOST)
		{
			console.hunt = HUNT_NONE;
			console_open_page(PAGE_MENU);
		}
		break;
	case PAGE_CHOICE:
		riders_frame(console.actions);
		run = console.page != PAGE_MENU && console.page != PAGE_BOUNTY;    /* (left: the title is set up first) */
		break;
	case PAGE_ATTRACT:
		if (console.actions)
		{
			console_open_page(PAGE_MENU);
			screen_open();
			run = false;
		}
		else if ((uint8_t)mode_step == ATTRACT_CREDITED)
			free_play = 0u;    /* (its PRESS START is the arcade's: the attract goes on to its intro, with its music) */
		break;
	default:
		menu_frame(console.actions);
		run = console.page == PAGE_STARTING || console.page == PAGE_ATTRACT || screen_frame();
		break;
	}
	console.actions = 0u;
	if (run)
		original_dispatch_attract_step(input_byte, input_word, input_word_high, input_word_mid, input_word_low);
}

/* A game's frame: QUIT and RESTART end it here, inside it as its own scenes do */
void dispatch_game_mode_scene(uint32_t input_byte, uint32_t input_word, uint32_t input_word_high, uint32_t input_word_mid,
	uint32_t input_word_low)
{
	if (console.quitting)
	{
		const bool again = console.restarting;

		console.quitting = false;
		console.restarting = false;
		queue_or_play_sound(0u, 0u);    /* (the stage's music stopped, as a game's start does) */
		if (again)
		{
			console_show_title();
			console_start_game(seats_of(console.players));
		}
		else if (console.hunt != HUNT_NONE)
		{
			screen_open();
			bounty_to_page();
		}
		else
		{
			screen_open();
			console_open_page(console_lan_back_to_page() ? PAGE_LAN : PAGE_MENU);
		}
		return;
	}
	if (console.page == PAGE_GAME)
	{
		konami_game_frame();
		if (bounty_game_frame())
			return;    /* (a mode over: the game ends at its next frame) */
	}
	original_dispatch_game_mode_scene(input_byte, input_word, input_word_high, input_word_mid, input_word_low);
}

/* The box of a player who may come in: PRESS and START in turn where JOIN NOW stands, nothing for one with no
   continues left */
void draw_join_now_text(uint8_t string_index)
{
	const int seat = string_index & 3;
	const int player = console_player_of(seat);    /* (-1: no one's) */
	const char *word;
	uint32_t position;
	uint32_t cursor, offset;

	original_draw_join_now_text(string_index);
	if (console.arcade_test)
		return;
	if (console_coins_on() && !bounty_box_blank(seat)
		&& !(console.page == PAGE_GAME && player >= 0 && !console_can_return(player)))
		return;    /* (COINS: the cabinet's own words) */
	/* ('@' is the font's blank; eight cells, JOIN NOW's) */
	if (bounty_box_blank(seat) || (console.page == PAGE_GAME && player >= 0 && !console_can_return(player)))
		word = "@@@@@@@@";
	else
		word = (vblank_count & 0x20u) != 0u ? "@PRESS@@" : "@START@@";
	cursor = tile_ram_cursor;
	offset = fetch_x_offset_0_7;
	position = player_join_text_tile_addresses[seat];
	tile_ram_cursor = position;
	probe_tile_kind_0_15 = 0xA0u;    /* (the text's priority bits, as draw_mixed_digit_string sets them) */
	for (int at = 0; word[at]; at++)
		position = draw_font_glyph(0u, (uint8_t)(word[at] - '0'), position, font_table_0090e4[0]);
	tile_ram_cursor = cursor;
	fetch_x_offset_0_7 = offset;
}

/* ---- the picture over the board's ---- */

void console_overlay(console_picture *picture)
{
	if (console.arcade_test)
		return;
	switch (console.page)
	{
	case PAGE_PRESENTATION:
		presentation_overlay(picture);
		break;
	case PAGE_ATTRACT:
		break;
	case PAGE_CHOICE:
		riders_overlay(picture);
		bounty_overlay(picture);
		break;
	case PAGE_STARTING:
		konami_overlay(picture);
		bounty_overlay(picture);
		break;
	case PAGE_GAME:
		konami_overlay(picture);
		bounty_overlay(picture);
#ifdef SSRIDERS_XBOX_FIXED_VIDEO
		if (picture->left || picture->right)
#endif
		{
			if (console_wide_hidden_left())
				draw_fill(picture, -picture->left, 0, console_wide_hidden_left(), SSRIDERS_VIDEO_HEIGHT, 0x000000u);
			if (console_wide_hidden_right())
				draw_fill(picture, SSRIDERS_VIDEO_WIDTH + picture->right - console_wide_hidden_right(), 0,
					console_wide_hidden_right(), SSRIDERS_VIDEO_HEIGHT, 0x000000u);
		}
		riders_change_overlay(picture);
		break;
	default:
		menu_overlay(picture);
		break;
	}
	console_lan_overlay(picture);    /* (a LAN game's black while it boots, and WAITING FOR) */
}

/* ---- the rest of the ports' API ---- */

bool console_quit_requested(void)
{
	return console.quit;
}

/* (the window shows a frame in eight and plays no sound: the way to a KONAMI CODE bonus round, through a scene START
   skips, and through the black behind the menu while the demo draws its picture) */
bool console_fast_forward(void)
{
	return konami_covering() || bounty_covering()
		|| (console.page == PAGE_GAME && console.skipping && skippable_scene())
		|| (console.page == PAGE_MENU && screen_demo_building());
}

int console_controls_player(void)
{
	return console.controls_player;
}

int console_controls_waiting(void)
{
	return console.page == PAGE_CONTROLS ? console.controls_waiting : -1;
}

void console_controls_bound(void)
{
	console.controls_waiting = -1;
	console.controls_settle = SETTLE_FRAMES;
}

bool console_controls_defaults(void)
{
	const bool wanted = console.controls_defaults;

	console.controls_defaults = false;
	return wanted;
}

void console_arcade_test(void)
{
	console.arcade_test = true;
}

void console_describe(char *text, size_t size)
{
	static const char *const pages[PAGE_COUNT] = { "presentation", "attract", "menu", "bounty hunt", "options",
		"controls", "video", "sound", "konami code", "sound test", "rider choice", "starting", "game", "multiplayer",
		"multiplayer name", "multiplayer join", "multiplayer room" };

	snprintf(text, size, "page %s, line %d, mode %u step %u scene %u, players %X playing %X, lives %u %u %u %u, "
		"difficulty %u, continues used %u %u %u %u%s", pages[console.page], console.line, (unsigned)game_mode,
		(unsigned)(uint8_t)mode_step, (unsigned)game_scene, (unsigned)console.players, (unsigned)players_in(),
		(unsigned)PLAYER_RECORD(PLAYER_RECORD_ADDRESS(0))->lives,
		(unsigned)PLAYER_RECORD(PLAYER_RECORD_ADDRESS(1))->lives,
		(unsigned)PLAYER_RECORD(PLAYER_RECORD_ADDRESS(2))->lives,
		(unsigned)PLAYER_RECORD(PLAYER_RECORD_ADDRESS(3))->lives, (unsigned)difficulty_in_use,
		console.continues_used[0], console.continues_used[1], console.continues_used[2], console.continues_used[3],
		console.quit ? ", quit" : "");
	if (console_fast_forward())
	{
		const size_t length = strlen(text);

		snprintf(text + length, size - length, ", hurrying");
	}
	if (console.konami)
	{
		const size_t length = strlen(text);

		snprintf(text + length, size - length,
			", konami stage %s lives %d invincible %d one shot %d rider %d scene %u stage %u%s",
			konami_stage_label(console.konami_stage), (int)console.infinite_lives, (int)console.invincible,
			(int)console.one_shot,
			console.same_rider, (unsigned)game_scene, (unsigned)stage_number, console.stage_pending ? ", on its way" : "");
	}
	if (console.hunt != HUNT_NONE)
	{
		const size_t length = strlen(text);

		bounty_describe(text + length, size - length);
	}
}
