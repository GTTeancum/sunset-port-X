/**
 *    Name:        lan.c
 *    Description: MULTIPLAYER, the LAN game (console/PLAN.md, 11): the menu's MULTIPLAYER and its pages, its rooms
 *                 through arcade-lan, and its game played in lockstep, every device the same frames from the same start
 *    Version:     0.1.2
 *    Created:     10-12-2026
 *    Modified:    14-12-2026
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 *    As simpsons-port's console/lan.c (tmnt-port's before it). A room's devices, up to four, each with its player: HOST
 *    makes one, JOIN finds them on the network, the host's START begins the game. Every device then starts from the same
 *    state: the board as at power-on (the port: console_lan_reset_wanted, the program stopped, game_reset,
 *    console_lan_begin, and the program run again from its start), the console as at power-on, and the host's settings
 *    that change the play (DIFFICULTY, LIVES, CONTINUES, DEMO SOUND, SCREEN, the sound's stereo, and the WIDE in effect
 *    on the host, which moves the spawns and the players' limits). A LAN game is free play: COINS INSERT does not go
 *    over the network. The title comes up, and ARCADE's choice on the game's riders screen opens for the host, the
 *    room's first device; every other device's player comes in with START and picks, as at home. Each frame on, every
 *    device gives its player's controls (stick and buttons, START newly pressed, AUTO SHOOT) and runs the frame with
 *    every slot's: the device in the room's list order is the console's player in that order (the host the first). The
 *    state's hash after each frame goes to the host, which compares them. A device that is gone leaves its rider
 *    standing, and the game goes on for the others. The game over, the host gone, a device out of step or its own
 *    Escape: the MULTIPLAYER page again, with the device's own settings. Without the library (SSRIDERS_LAN not built)
 *    the page says NO NETWORK.
 */
#ifdef SSRIDERS_LAN
#include "arcade_lan.h"    /* (before game.h: ram.h's names are macros) */
#endif
#include "console_internal.h"

#include <stdio.h>
#include <string.h>

#define LAN_GAME_VERSION    3          /* the game's datagrams and play: another version's devices are not heard (2:
                                          1.0.4's WIDE plays stages 5, 6 and 8 otherwise; 3: the host's FREE PLAY,
                                          which an older device would not take) */
#define LAN_BEACON_PORT     27800      /* (OutRunners' 27720, TMNT's 27740, SegaSonic's 27760, The Simpsons' 27780) */
#define LAN_DELAY           3          /* frames: a player's controls play 3 frames after they are given */
#define LAN_BYTES           2          /* a player's input: the stick and buttons (SSRIDERS_* bits), and these: */
#define LAN_START           0x01u      /* ... START newly pressed, */
#define LAN_AUTO_SHOOT      0x02u      /* ... the player's AUTO SHOOT, */
#define LAN_HERE            0x80u      /* ... and always: a slot's inputs without it are of a device gone (or of none) */
#define LAN_STICK           0x3Fu
#define DEFAULT_NAME        "PLAYER"
#define DEFAULT_LIVES       3

/* The host's settings that change the play, as its START sends them: by number, the list growing at its end only (a
   change of what they mean takes another LAN_GAME_VERSION). COINS is sent but not taken: a LAN game is free play */
enum { SET_DIFFICULTY, SET_LIVES, SET_CONTINUES, SET_COINS, SET_WIDE, SET_DEMO_SOUND, SET_SCREEN, SET_STEREO,
	SET_FREE_PLAY, SETTINGS_BYTES };

/* The pages' lines: MULTIPLAYER's. CONTINUES (as simpsons-port's MULTIPLAYER > CREDITS and tmnt-port's MULTIPLAYER >
   CONTINUES): OPTIONS' CONTINUES, or FREE PLAY, a START a continue as long as one likes, in the games this device hosts;
   its START sends the choice with the rest */
enum { ITEM_HOST, ITEM_JOIN, ITEM_NAME, ITEM_CONTINUES, ITEM_BACK, ITEMS };

#define HEADING_Y       40
#define LINES_Y         76
#define LINE_STEP       14
#define LINES_X         40
#define LETTER_STEP     16    /* NAME's letters, apart */

static const char name_letters[] = " ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789.-";
static char name_edit[CONSOLE_NAME_LENGTH + 1];    /* NAME: the name being written */
static int name_at;
static int name_then = -1;    /* (HOST or JOIN, asked with no name yet: what NAME goes on to once kept; -1 none) */
static uint32_t blink;

static const char *own_name(void)
{
	return console_settings.name[0] ? console_settings.name : DEFAULT_NAME;
}

/* ---- the network ---- */

#ifdef SSRIDERS_LAN

static struct
{
	lan_device *device;
	const char *problem;       /* what went wrong last, shown on the pages until a line is moved to */
	bool reset_wanted;         /* the game started: the board to be reset for it */
	bool playing;              /* its game, from the reset */
	bool frame_given;          /* a frame's inputs on the board: its state's hash after it */
	bool back_to_page;         /* the game over for this device: the MULTIPLAYER page again */
	bool title_shown;          /* the reset's boot over: the title set up, the choice once its picture is whole */
	uint32_t frame;
	uint8_t settings[LAN_SETTINGS_MOST];
	size_t settings_size;
	int first_slot;
	uint8_t here;              /* the slots whose devices have been heard in the game's inputs, a bit each */
	console_settings_t own;    /* this device's settings, back after the game */
	char waiting[LAN_NAME_LENGTH + 1];
} net;

/* The device, opened when first wanted (its name the settings' NAME) */
static lan_device *device_of(void)
{
	static const lan_config config = { { 'S', 'S', 'R', 'D' }, LAN_GAME_VERSION, LAN_BEACON_PORT, LAN_BYTES,
		LAN_DELAY, 0, LAN_LOCKSTEP, 0 };

	if (!net.device)
	{
		net.device = lan_open(&config, own_name(), 1);
		if (!net.device)
			net.problem = "NO NETWORK";
	}
	return net.device;
}

static void take_problem(void)
{
	const char *problem = net.device ? lan_problem(net.device) : NULL;

	if (problem)
		net.problem = problem;
}

static bool net_host(void)
{
	net.problem = NULL;
	return device_of() && lan_host(net.device);
}

static void net_search(void)
{
	net.problem = NULL;
	if (device_of())
		lan_search(net.device);
	take_problem();
}

static void net_leave(void)
{
	if (net.device)
		lan_leave(net.device);
}

/* NAME changed: the device opened again with it, when in no room */
static void net_name_changed(void)
{
	if (net.device && lan_role_of(net.device) == LAN_OFF)
	{
		lan_close(net.device);
		net.device = NULL;
	}
}

static bool net_searching(void)
{
	return net.device && lan_role_of(net.device) == LAN_SEARCHING;
}

static bool net_in_room(void)
{
	return net.device && (lan_role_of(net.device) == LAN_IN_ROOM || lan_role_of(net.device) == LAN_JOINING);
}

static bool net_joining(void)
{
	return net.device && lan_role_of(net.device) == LAN_JOINING;
}

static bool net_hosting(void)
{
	return net.device && lan_hosting(net.device);
}

static int net_room_count(void)
{
	lan_room rooms[LAN_ROOMS];

	return net.device ? lan_rooms(net.device, rooms) : 0;
}

/* A room found, as JOIN lists it: its host's name, its players, PLAYING when its game goes on */
static void net_room_text(int index, char *text, size_t size)
{
	lan_room rooms[LAN_ROOMS];
	const int count = net.device ? lan_rooms(net.device, rooms) : 0;

	if (index < 0 || index >= count)
	{
		snprintf(text, size, "?");
		return;
	}
	snprintf(text, size, "%-10s %d OF %d%s", rooms[index].name, rooms[index].players, LAN_PLAYERS,
		rooms[index].playing ? " PLAYING" : "");
}

static bool net_join(int index)
{
	lan_room rooms[LAN_ROOMS];
	const int count = net.device ? lan_rooms(net.device, rooms) : 0;

	if (index < 0 || index >= count || rooms[index].playing || rooms[index].players >= LAN_PLAYERS)
		return false;
	net.problem = NULL;
	return lan_join(net.device, &rooms[index]);
}

static int net_member_count(void)
{
	lan_member members[LAN_DEVICES];

	return net.device ? lan_members(net.device, members) : 0;
}

/* A device of the room, as the room's page lists it: its player's number, its name, HOST, YOU, WAITING when unheard */
static void net_member_text(int index, char *text, size_t size)
{
	lan_member members[LAN_DEVICES];
	const int count = net.device ? lan_members(net.device, members) : 0;

	if (index < 0 || index >= count)
	{
		snprintf(text, size, "?");
		return;
	}
	snprintf(text, size, "%dP %-10s%s%s%s", members[index].first_slot + 1, members[index].name,
		index == 0 ? " HOST" : "", members[index].own ? " YOU" : "", members[index].heard ? "" : " WAITING");
}

static bool net_can_start(void)
{
	return net_hosting() && lan_role_of(net.device) == LAN_IN_ROOM && net_member_count() > 1;
}

/* The host's START: its settings that change the play, sent to every device */
static void net_start(void)
{
	uint8_t settings[SETTINGS_BYTES];

	settings[SET_DIFFICULTY] = (uint8_t)console_settings.difficulty;    /* (the game's own taken by now) */
	settings[SET_LIVES] = (uint8_t)console_settings.lives;
	settings[SET_CONTINUES] = (uint8_t)console_settings.continues;
	settings[SET_COINS] = (uint8_t)console_settings.coins;
	settings[SET_WIDE] = (uint8_t)console_wide_in_effect();    /* (AUTO as the host's screen has it) */
	settings[SET_DEMO_SOUND] = console_settings.demo_sound ? 1u : 0u;
	settings[SET_SCREEN] = console_settings.flipped_screen ? 1u : 0u;
	settings[SET_STEREO] = console_settings.stereo ? 1u : 0u;
	settings[SET_FREE_PLAY] = console_settings.lan_free_play ? 1u : 0u;    /* (MULTIPLAYER > CONTINUES) */
	if (net_can_start())
		lan_start(net.device, settings, sizeof(settings));
}

static const char *net_problem(void)
{
	take_problem();
	return net.problem;
}

static void net_problem_seen(void)
{
	net.problem = NULL;
}

/* Each frame on the MULTIPLAYER pages: the datagrams, and the game's start */
static void net_update(void)
{
	if (!net.device)
		return;
	lan_update(net.device);
	take_problem();
	if (lan_game_started(net.device, net.settings, &net.settings_size, &net.first_slot))
		net.reset_wanted = true;
}

static bool net_reset_wanted(void)
{
	return net.reset_wanted;
}

/* ---- the game ---- */

bool console_lan_reset_wanted(void)
{
	return net.reset_wanted;
}

bool console_lan_playing(void)
{
	return net.playing;
}

/* After the board's reset: the console as at power-on, the host's settings over this device's */
void console_lan_begin(void)
{
	const console_state_t fresh = { .controls_waiting = -1, .stereo_sent = -1, .seat = { 0, 1, 2, 3 } };
	console_settings_t *const settings = &console_settings;

	net.reset_wanted = false;
	net.playing = true;
	net.frame_given = false;
	net.back_to_page = false;
	net.title_shown = false;
	net.here = 0u;
	net.waiting[0] = '\0';
	net.own = *settings;
	if (net.settings_size >= SETTINGS_BYTES)
	{
		settings->difficulty = net.settings[SET_DIFFICULTY] & 7;
		settings->lives = net.settings[SET_LIVES] >= 1u && net.settings[SET_LIVES] <= 9u ? net.settings[SET_LIVES]
			: DEFAULT_LIVES;
		settings->continues = net.settings[SET_CONTINUES] <= CONSOLE_CONTINUES_UNLIMITED ? net.settings[SET_CONTINUES]
			: CONSOLE_CONTINUES_UNLIMITED;
		settings->wide = net.settings[SET_WIDE] < WIDE_AUTO ? net.settings[SET_WIDE] : WIDE_OFF;
		settings->demo_sound = net.settings[SET_DEMO_SOUND] != 0u;
		settings->flipped_screen = net.settings[SET_SCREEN] != 0u;
		settings->stereo = net.settings[SET_STEREO] != 0u;
		if (net.settings[SET_FREE_PLAY] != 0u)
			settings->continues = CONSOLE_CONTINUES_UNLIMITED;    /* (the host's FREE PLAY) */
	}
	settings->coins = COINS_UNLIMITED;    /* (no device's coins go over the network) */
	settings->menu_screen = MENU_SCREEN_TITLE;    /* (a device's demo picture behind the menu, up while the board
	                                                 boots, would run the game apart from the others) */
	settings->changed = true;    /* (the window as WIDE has it: the port applies them, and saves none in the game) */
	konami_game_over();          /* (the program's riders their own) */
	console = fresh;
	console.page = PAGE_MENU;    /* (under black till the choice, console_lan_overlay) */
	console.lan_start_due = true;
	wide_power_on();
	fprintf(stderr, "MULTIPLAYER: the game starts, player %d, continues %s\n", net.first_slot + 1,
		settings->continues >= CONSOLE_CONTINUES_UNLIMITED ? "unlimited" : settings->continues == 0 ? "none" : "a few");
}

/* The game ended for this device: its own settings back, the MULTIPLAYER page to come */
static void game_end(const char *problem)
{
	console_settings_t *const settings = &console_settings;

	if (!net.playing)
		return;
	if (net.device)
		lan_leave(net.device);
	net.playing = false;
	net.frame_given = false;
	net.back_to_page = true;
	net.waiting[0] = '\0';
	console.lan_start_due = false;    /* (it may end while the board still boots) */
	settings->difficulty = net.own.difficulty;
	settings->lives = net.own.lives;
	settings->continues = net.own.continues;
	settings->coins = net.own.coins;
	settings->wide = net.own.wide;
	settings->demo_sound = net.own.demo_sound;
	settings->flipped_screen = net.own.flipped_screen;
	settings->stereo = net.own.stereo;
	memcpy(settings->auto_shoot, net.own.auto_shoot, sizeof(settings->auto_shoot));
	settings->menu_screen = net.own.menu_screen;
	settings->changed = true;
	if (console.page == PAGE_GAME || console.page == PAGE_STARTING)
		console_quit_game();    /* (at the game's next frame) */
	if (problem)
		net.problem = problem;
	fprintf(stderr, "MULTIPLAYER: the game is over%s%s\n", problem ? ": " : "", problem ? problem : "");
}

void console_lan_quit(void)
{
	game_end(NULL);
}

bool console_lan_back_to_page(void)
{
	const bool back = net.back_to_page;

	net.back_to_page = false;
	return back;
}

/* The attract mode's frames of a LAN game: its start, its end, and the way back to the MULTIPLAYER page */
void console_lan_attract(void)
{
	if (net.playing && console.lan_start_due)
	{
		/* (the boot over: the title first, then the choice as the menu's ARCADE opens it, the host's player in it) */
		console.actions = 0u;
		if (!net.title_shown)
		{
			console_show_title();
			net.title_shown = true;
		}
		else if (console_title_still())
		{
			console.lan_start_due = false;
			riders_open(0);
		}
		return;
	}
	if (net.playing && (console.page == PAGE_GAME || console.page == PAGE_MENU || console.page == PAGE_ATTRACT))
		game_end(NULL);    /* (the game over: the attract mode again) */
	/* (a start's buttons already on the board: the game they open is quit in it, dispatch_game_mode_scene) */
	if (net.back_to_page && console.page != PAGE_STARTING)
	{
		net.back_to_page = false;
		console.quitting = false;
		screen_open();    /* (the menu's picture, this device's own again) */
		console_open_page(PAGE_LAN);
	}
}

/* A device gone: out of the choice if it had not picked, its line in the game closed. Every device sees it at the same
   frame, in the inputs */
static void slot_gone(int slot)
{
	if (console.page == PAGE_CHOICE && !console.picked[slot])
		console.cursor[slot] = -1;
	console.change[slot] = 0;
}

bool console_lan_frame(uint8_t pressed, bool start)
{
	uint8_t own[LAN_BYTES], all[LAN_PLAYERS * LAN_BYTES], players[CONSOLE_PLAYERS], starts = 0u;
	const char *problem;

	if (!net.playing)
		return true;
	if (net.frame_given)
	{
		lan_frame_hash(net.device, net.frame, ssriders_state_hash());
		net.frame_given = false;
	}
	lan_update(net.device);
	problem = lan_problem(net.device);
	if (lan_role_of(net.device) != LAN_PLAYING || (problem && strcmp(problem, "OUT OF STEP") == 0))
	{
		/* (the host gone, or a device out of step: the game ended where it is, for this device) */
		game_end(problem ? problem : "HOST GONE");
		return true;
	}
	own[0] = (uint8_t)(pressed & LAN_STICK);
	own[1] = (uint8_t)(LAN_HERE | (start ? LAN_START : 0u) | (net.own.auto_shoot[0] ? LAN_AUTO_SHOOT : 0u));
	lan_give_inputs(net.device, own);
	if (!lan_next_frame(net.device, all))
	{
		if (!lan_waiting(net.device, net.waiting))
			net.waiting[0] = '\0';
		return false;
	}
	net.waiting[0] = '\0';
	net.frame = lan_frame_number(net.device) - 1u;
	net.frame_given = true;
	for (int slot = 0; slot < CONSOLE_PLAYERS; slot++)
	{
		const uint8_t flags = all[slot * LAN_BYTES + 1];
		const uint8_t bit = (uint8_t)(1u << slot);

		players[slot] = all[slot * LAN_BYTES];
		if (flags & LAN_START)
			starts |= bit;
		console_settings.auto_shoot[slot] = (flags & LAN_AUTO_SHOOT) != 0;
		if (flags & LAN_HERE)
			net.here |= bit;
		else if (net.here & bit)
		{
			net.here &= (uint8_t)~bit;
			slot_gone(slot);
		}
	}
	console_controls(players, starts);
	return true;
}

uint32_t console_lan_frame_number(void)
{
	return net.frame;
}

/* Over every picture of a LAN game: black while it boots, and the device it holds for */
void console_lan_overlay(console_picture *picture)
{
	char text[40];

	if (!net.playing)
		return;
	if (console.lan_start_due)
		draw_fill(picture, -picture->left, 0, picture->left + SSRIDERS_VIDEO_WIDTH + picture->right,
			SSRIDERS_VIDEO_HEIGHT, 0x000000u);
	if (net.waiting[0])
	{
		snprintf(text, sizeof(text), "WAITING FOR %s", net.waiting);
		draw_text_centred(picture, SSRIDERS_VIDEO_HEIGHT / 2, 1, INK_GOLD, text);
	}
}

#else

/* (no LAN in this build: the pages say so) */
static bool net_host(void) { return false; }
static void net_search(void) { }
static void net_leave(void) { }
static void net_name_changed(void) { }
static bool net_searching(void) { return false; }
static bool net_in_room(void) { return false; }
static bool net_joining(void) { return false; }
static bool net_hosting(void) { return false; }
static int net_room_count(void) { return 0; }
static void net_room_text(int index, char *text, size_t size) { (void)index; snprintf(text, size, "?"); }
static bool net_join(int index) { (void)index; return false; }
static int net_member_count(void) { return 0; }
static void net_member_text(int index, char *text, size_t size) { (void)index; snprintf(text, size, "?"); }
static bool net_can_start(void) { return false; }
static void net_start(void) { }
static const char *net_problem(void) { return "NO NETWORK"; }
static void net_problem_seen(void) { }
static void net_update(void) { }
static bool net_reset_wanted(void) { return false; }
bool console_lan_reset_wanted(void) { return false; }
bool console_lan_playing(void) { return false; }
void console_lan_begin(void) { }
void console_lan_quit(void) { }
bool console_lan_back_to_page(void) { return false; }
void console_lan_attract(void) { }
bool console_lan_frame(uint8_t pressed, bool start) { (void)pressed; (void)start; return true; }
uint32_t console_lan_frame_number(void) { return 0u; }
void console_lan_overlay(console_picture *picture) { (void)picture; }

#endif

/* ---- the pages ---- */

static void open_line(int page, int line)
{
	console_open_page(page);
	console.line = line;
}

/* UP and DOWN round a page's 'lines' */
static void move_line(uint32_t actions, int lines)
{
	if (actions & ACTION_BIT(ACTION_UP))
		console.line = (console.line + lines - 1) % lines;
	if (actions & ACTION_BIT(ACTION_DOWN))
		console.line = (console.line + 1) % lines;
}

/* HOST: a room of its own; JOIN: the rooms looked for */
static void host_or_join(int item)
{
	if (item == ITEM_HOST)
	{
		const bool hosting = net_host();

		open_line(hosting ? PAGE_LAN_ROOM : PAGE_LAN, 0);
		return;
	}
	net_search();
	open_line(net_searching() ? PAGE_LAN_ROOMS : PAGE_LAN, net_searching() ? 0 : ITEM_JOIN);
}

/* NAME, its letters the name kept (blank when none yet), 'then' ITEM_HOST or ITEM_JOIN once kept (-1: the page) */
static void open_name(int then)
{
	snprintf(name_edit, sizeof(name_edit), "%-*s", CONSOLE_NAME_LENGTH, console_settings.name);
	name_at = 0;
	name_then = then;
	open_line(PAGE_LAN_NAME, 0);
}

static void main_page(uint32_t actions, bool picked)
{
	if (actions & (ACTION_BIT(ACTION_UP) | ACTION_BIT(ACTION_DOWN) | ACTION_BIT(ACTION_ACCEPT)
		| ACTION_BIT(ACTION_START)))
		net_problem_seen();
	if ((actions & ACTION_BIT(ACTION_BACK)) || (picked && console.line == ITEM_BACK))
	{
		net_leave();
		open_line(PAGE_MENU, MENU_LINE_MULTIPLAYER);
		return;
	}
	move_line(actions, ITEMS);
	if (console.line == ITEM_CONTINUES
		&& (picked || (actions & (ACTION_BIT(ACTION_LEFT) | ACTION_BIT(ACTION_RIGHT)))))
	{
		console_settings.lan_free_play = !console_settings.lan_free_play;
		console_settings.changed = true;    /* (the port keeps it: ssriders.ini's lan_continues) */
		return;
	}
	if (!picked)
		return;
	switch (console.line)
	{
	case ITEM_HOST:
	case ITEM_JOIN:
		if (!console_settings.name[0])
			open_name(console.line);    /* (the player's name first, the one the room shows) */
		else
			host_or_join(console.line);
		break;
	case ITEM_NAME:
		open_name(-1);
		break;
	default:
		break;
	}
}

static int letter_of(char letter)
{
	for (int index = 0; name_letters[index]; index++)
		if (name_letters[index] == letter)
			return index;
	return 0;
}

/* NAME: UP and DOWN change the letter, LEFT and RIGHT go to the one beside it, ACCEPT keeps the name, BACK leaves it as
   it was */
static void name_page(uint32_t actions, bool picked)
{
	const int letters = (int)sizeof(name_letters) - 1;
	const int by = (actions & ACTION_BIT(ACTION_LEFT)) ? -1 : (actions & ACTION_BIT(ACTION_RIGHT)) ? 1 : 0;

	if (actions & ACTION_BIT(ACTION_BACK))
	{
		open_line(PAGE_LAN, name_then >= 0 ? name_then : ITEM_NAME);
		name_then = -1;
		return;
	}
	if (picked)
	{
		const int then = name_then;
		int length = CONSOLE_NAME_LENGTH;

		while (length > 0 && name_edit[length - 1] == ' ')
			length--;
		if (length > 0 || !console_settings.name[0])
		{
			/* (none written: PLAYER, not asked again) */
			snprintf(console_settings.name, sizeof(console_settings.name), "%.*s",
				length ? length : (int)strlen(DEFAULT_NAME), length ? name_edit : DEFAULT_NAME);
			console_settings.changed = true;    /* (the port keeps it) */
			net_name_changed();
		}
		name_then = -1;
		if (then >= 0)
			host_or_join(then);
		else
			open_line(PAGE_LAN, ITEM_NAME);
		return;
	}
	if (actions & (ACTION_BIT(ACTION_UP) | ACTION_BIT(ACTION_DOWN)))
	{
		const int move = (actions & ACTION_BIT(ACTION_UP)) ? 1 : letters - 1;

		name_edit[name_at] = name_letters[(letter_of(name_edit[name_at]) + move) % letters];
		enqueue_sound_byte(MOVE_SOUND);
	}
	if (by)
	{
		name_at = (name_at + by + CONSOLE_NAME_LENGTH) % CONSOLE_NAME_LENGTH;
		enqueue_sound_byte(MOVE_SOUND);
	}
}

/* JOIN: the rooms found, one picked, and BACK */
static void rooms_page(uint32_t actions, bool picked)
{
	const int rooms = net_room_count();

	if (!net_searching())
	{
		open_line(PAGE_LAN, ITEM_JOIN);
		return;
	}
	if (console.line > rooms)
		console.line = rooms;    /* (a room forgotten: BACK where it was) */
	move_line(actions, rooms + 1);
	if ((actions & ACTION_BIT(ACTION_BACK)) || (picked && console.line >= rooms))
	{
		net_leave();
		open_line(PAGE_LAN, ITEM_JOIN);
		return;
	}
	if (picked && net_join(console.line))
		open_line(PAGE_LAN_ROOM, 0);
}

/* The room: its devices, the host's START (two devices or more) and LEAVE */
static void room_page(uint32_t actions, bool picked)
{
	const bool host = net_hosting();

	if (net_reset_wanted())
		return;    /* (its game started: the board reset at this frame's end) */
	if (!net_in_room())
	{
		open_line(PAGE_LAN, 0);
		return;
	}
	move_line(actions, host ? 2 : 1);
	if (console.line >= (host ? 2 : 1))
		console.line = 0;
	if ((actions & ACTION_BIT(ACTION_BACK)) || (picked && console.line == (host ? 1 : 0)))
	{
		net_leave();
		open_line(PAGE_LAN, 0);
		return;
	}
	if (picked && host && console.line == 0 && net_can_start())
		net_start();
}

void console_lan_page_open(void)
{
	console_open_page(PAGE_LAN);
}

void console_lan_page_frame(uint32_t actions)
{
	const bool picked = (actions & (ACTION_BIT(ACTION_ACCEPT) | ACTION_BIT(ACTION_START))) != 0u;

	blink++;
	net_update();
	switch (console.page)
	{
	case PAGE_LAN:
		main_page(actions, picked);
		break;
	case PAGE_LAN_NAME:
		name_page(actions, picked);
		break;
	case PAGE_LAN_ROOMS:
		rooms_page(actions, picked);
		break;
	default:
		room_page(actions, picked);
		break;
	}
}

/* ---- the pages' picture ---- */

static void page_line(console_picture *picture, int row, bool chosen, const char *text)
{
	draw_text(picture, LINES_X, LINES_Y + row * LINE_STEP, 1, chosen ? INK_GOLD : INK_WHITE, text);
}

static void heading(console_picture *picture, const char *text)
{
	draw_text_centred(picture, HEADING_Y, 2, INK_HEADING, text);
}

/* MULTIPLAYER > CONTINUES' value: FREE PLAY, or OPTIONS' CONTINUES as they are */
static const char *continues_value(void)
{
	static char text[12];

	if (console_settings.lan_free_play || console_settings.continues >= CONSOLE_CONTINUES_UNLIMITED)
		return console_settings.lan_free_play ? "FREE PLAY" : "UNLIMITED";
	snprintf(text, sizeof(text), "%d", console_settings.continues);
	return text;
}

static void main_overlay(console_picture *picture)
{
	const char *problem = net_problem();

	heading(picture, "MULTIPLAYER");
	page_line(picture, ITEM_HOST, console.line == ITEM_HOST, "HOST");
	page_line(picture, ITEM_JOIN, console.line == ITEM_JOIN, "JOIN");
	page_line(picture, ITEM_NAME, console.line == ITEM_NAME, "NAME");
	draw_text(picture, SSRIDERS_VIDEO_WIDTH - LINES_X - draw_text_width(own_name(), 1),
		LINES_Y + ITEM_NAME * LINE_STEP, 1, INK_BLUE, own_name());
	page_line(picture, ITEM_CONTINUES, console.line == ITEM_CONTINUES, "CONTINUES");
	draw_text(picture, SSRIDERS_VIDEO_WIDTH - LINES_X - draw_text_width(continues_value(), 1),
		LINES_Y + ITEM_CONTINUES * LINE_STEP, 1, INK_BLUE, continues_value());
	page_line(picture, ITEM_BACK + 1, console.line == ITEM_BACK, "BACK");
	if (problem)
		draw_text_centred(picture, LINES_Y + (ITEMS + 2) * LINE_STEP, 1, INK_GOLD, problem);
}

static void name_overlay(console_picture *picture)
{
	const int y = LINES_Y + LINE_STEP;
	int x = (SSRIDERS_VIDEO_WIDTH - CONSOLE_NAME_LENGTH * LETTER_STEP) / 2;
	char shown[2] = { 0, 0 };

	heading(picture, name_then >= 0 ? "YOUR NAME" : "NAME");
	for (int at = 0; at < CONSOLE_NAME_LENGTH; at++, x += LETTER_STEP)
	{
		shown[0] = name_edit[at];
		draw_text(picture, x + 4, y, 1, at == name_at ? INK_GOLD : INK_WHITE, shown);
		draw_fill(picture, x + 2, y + 11, LETTER_STEP - 4, 2, at == name_at ? 0xFFD840u : 0x8080A0u);
	}
	draw_text_centred(picture, y + 3 * LINE_STEP, 1, INK_BLUE, "UP DOWN: LETTER  ACCEPT: OK");
}

static void rooms_overlay(console_picture *picture)
{
	const int rooms = net_room_count();
	char text[40];

	heading(picture, "JOIN");
	for (int room = 0; room < rooms; room++)
	{
		net_room_text(room, text, sizeof(text));
		page_line(picture, room, room == console.line, text);
	}
	page_line(picture, rooms, console.line == rooms, "BACK");
	if (rooms == 0 && (blink & 32u) == 0u)
		draw_text_centred(picture, LINES_Y + 3 * LINE_STEP, 1, INK_BLUE, "LOOKING FOR ROOMS");
}

static void room_overlay(console_picture *picture)
{
	const bool host = net_hosting();
	const int members = net_member_count();
	const char *problem = net_problem();
	char text[40];

	heading(picture, net_joining() ? "JOINING" : "ROOM");
	for (int index = 0; index < members; index++)
	{
		net_member_text(index, text, sizeof(text));
		page_line(picture, index, false, text);
	}
	if (host)
	{
		page_line(picture, 5, console.line == 0, net_can_start() ? "START" : "START: 2 OR MORE");
		page_line(picture, 6, console.line == 1, "LEAVE");
	}
	else
	{
		if ((blink & 32u) == 0u)
			draw_text_centred(picture, LINES_Y + 5 * LINE_STEP, 1, INK_BLUE, "THE HOST STARTS");
		page_line(picture, 6, true, "LEAVE");
	}
	if (problem)
		draw_text_centred(picture, LINES_Y + 8 * LINE_STEP, 1, INK_GOLD, problem);
}

void console_lan_page_overlay(console_picture *picture)
{
	draw_shade(picture, -picture->left, 0, picture->left + SSRIDERS_VIDEO_WIDTH + picture->right,
		SSRIDERS_VIDEO_HEIGHT, 64);
	switch (console.page)
	{
	case PAGE_LAN:
		main_overlay(picture);
		break;
	case PAGE_LAN_NAME:
		name_overlay(picture);
		break;
	case PAGE_LAN_ROOMS:
		rooms_overlay(picture);
		break;
	default:
		room_overlay(picture);
		break;
	}
}
