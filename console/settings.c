/**
 *    Name:        settings.c
 *    Description: the console's settings (OPTIONS), kept in ssriders.ini
 *    Version:     0.1.1
 *    Created:     10-12-2026
 *    Modified:    14-12-2026
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 */

#include "console.h"

#include <stdio.h>
#include <string.h>

/* ---- the settings ---- */

console_settings_t console_settings =
{
	.window_scale = 3, .full_screen = false, .pixels = PIXELS_SHARP, .wide = WIDE_AUTO, .integer_scale = false,
	.vsync = true, .fps = false, .flipped_screen = false, .volume = 5, .demo_sound = true, .stereo = true,
	.difficulty = CONSOLE_GAMES_OWN, .lives = CONSOLE_GAMES_OWN, .continues = CONSOLE_CONTINUES_UNLIMITED,
	.coins = COINS_UNLIMITED, .menu_screen = MENU_SCREEN_TITLE, .changed = false
};

const char *const console_pixel_names[PIXELS_KINDS] =
{
	"sharp",
	"smooth",
	"bilinear",
	"crt"
};

const char *const console_wide_names[WIDE_KINDS] =
{
	"off",
	"16:9",
	"20:9",
	"16:10",
	"auto"
};

/* ---- reading and writing ssriders.ini ---- */

static char settings_path[1100];

bool console_settings_open(const char *path)
{
	console_settings_t *settings = &console_settings;
	char line[128], text[32];
	int number;
	FILE *input;

	snprintf(settings_path, sizeof(settings_path), "%s", path ? path : "");
	input = path ? fopen(path, "r") : NULL;
	if (!input)
		return false;
	while (fgets(line, sizeof(line), input))
	{
		line[strcspn(line, "\r\n")] = '\0';
		/* (a comment or an empty line: skip it) */
		if (line[0] == '#' || line[0] == ';' || line[0] == '\0')
			continue;
		if (sscanf(line, "window_scale=%d", &number) == 1 && number >= 1 && number <= 6)
			settings->window_scale = number;
		else if (sscanf(line, "full_screen=%d", &number) == 1)
			settings->full_screen = number != 0;
		else if (sscanf(line, "volume=%d", &number) == 1 && number >= 0 && number <= 10)
			settings->volume = number;
		else if (sscanf(line, "fps=%d", &number) == 1)
			settings->fps = number != 0;
		else if (sscanf(line, "vsync=%d", &number) == 1)
			settings->vsync = number != 0;
		else if (sscanf(line, "integer_scale=%d", &number) == 1)
			settings->integer_scale = number != 0;
		else if (sscanf(line, "demo_sound=%d", &number) == 1)
			settings->demo_sound = number != 0;
		else if (sscanf(line, "coins=%31s", text) == 1)
			settings->coins = strcmp(text, "insert") == 0 ? COINS_INSERT : COINS_UNLIMITED;
		else if (sscanf(line, "menu_screen=%31s", text) == 1)
			settings->menu_screen = strcmp(text, "poster") == 0 ? MENU_SCREEN_POSTER
				: strcmp(text, "scenery") == 0 ? MENU_SCREEN_SCENERY : MENU_SCREEN_TITLE;
		else if (sscanf(line, "konami_code=%d", &number) == 1)
			settings->konami_code = number != 0;
		else if (sscanf(line, "auto_shoot=%31s", text) == 1)
		{
			for (int player = 0; player < CONSOLE_PLAYERS; player++)
				settings->auto_shoot[player] = strchr(text, '1' + player) != NULL;
		}
		else if (sscanf(line, "pixels=%31s", text) == 1)
		{
			for (int kind = 0; kind < PIXELS_KINDS; kind++)
				if (strcmp(text, console_pixel_names[kind]) == 0)
					settings->pixels = kind;
		}
		else if (sscanf(line, "wide=%31s", text) == 1)
		{
			for (int kind = 0; kind < WIDE_KINDS; kind++)
				if (strcmp(text, console_wide_names[kind]) == 0)
					settings->wide = kind;
		}
		else if (strncmp(line, "screen=", 7) == 0)
		{
			if (strcmp(line + 7, "normal") == 0)
				settings->flipped_screen = false;
			else if (strcmp(line + 7, "flipped") == 0)
				settings->flipped_screen = true;
		}
		else if (strncmp(line, "sound=", 6) == 0)
		{
			if (strcmp(line + 6, "stereo") == 0)
				settings->stereo = true;
			else if (strcmp(line + 6, "mono") == 0)
				settings->stereo = false;
		}
		else if (sscanf(line, "difficulty=%31s", text) == 1)
		{
			if (strcmp(text, "game") == 0)
				settings->difficulty = CONSOLE_GAMES_OWN;
			else if (sscanf(text, "%d", &number) == 1 && number >= 1 && number <= 8)
				settings->difficulty = number - 1;
		}
		else if (sscanf(line, "lives=%31s", text) == 1)
		{
			if (strcmp(text, "game") == 0)
				settings->lives = CONSOLE_GAMES_OWN;
			else if (sscanf(text, "%d", &number) == 1 && number >= 1 && number <= 9)
				settings->lives = number;
		}
		else if (sscanf(line, "continues=%31s", text) == 1)
		{
			if (strcmp(text, "unlimited") == 0)
				settings->continues = CONSOLE_CONTINUES_UNLIMITED;
			else if (sscanf(text, "%d", &number) == 1 && number >= 0 && number <= 9)
				settings->continues = number;
		}
		else if (sscanf(line, "lan_continues=%31s", text) == 1)
			settings->lan_free_play = strcmp(text, "free_play") == 0;
		else if (strncmp(line, "name=", 5) == 0)
			snprintf(settings->name, sizeof(settings->name), "%.*s", CONSOLE_NAME_LENGTH, line + 5);    /* (MULTIPLAYER's) */
		/* (unknown keys: ignored) */
	}
	fclose(input);
	return true;
}

void console_settings_save(void)
{
	const console_settings_t *settings = &console_settings;
	char difficulty[12], lives[12], continues[12], shooters[CONSOLE_PLAYERS + 1] = "";
	FILE *output;

	if (!settings_path[0] || (output = fopen(settings_path, "w")) == NULL)
		return;
	for (int player = 0, length = 0; player < CONSOLE_PLAYERS; player++)
		if (settings->auto_shoot[player])
			shooters[length++] = (char)('1' + player);
	if (settings->difficulty == CONSOLE_GAMES_OWN)
		strcpy(difficulty, "game");
	else
		sprintf(difficulty, "%d", settings->difficulty + 1);
	if (settings->lives == CONSOLE_GAMES_OWN)
		strcpy(lives, "game");
	else
		sprintf(lives, "%d", settings->lives);
	if (settings->continues == CONSOLE_CONTINUES_UNLIMITED)
		strcpy(continues, "unlimited");
	else
		sprintf(continues, "%d", settings->continues);
	fprintf(output,
		"# The window, in times the game's picture (1 to 6)\n"
		"window_scale=%d\n"
		"# Full screen (0 or 1)\n"
		"full_screen=%d\n"
		"# The picture's pixels: sharp, smooth, bilinear, crt\n"
		"pixels=%s\n"
		"# The picture a whole number of times its pixels, black around it (0 or 1)\n"
		"integer_scale=%d\n"
		"# The picture wider than the board: off, 16:9, 20:9, 16:10\n"
		"wide=%s\n"
		"# Each frame shown at the screen's refresh (0 or 1)\n"
		"vsync=%d\n"
		"# The frames a second at the picture's top right (0 or 1)\n"
		"fps=%d\n"
		"# The game's own screen: normal or flipped\n"
		"screen=%s\n"
		"# The sound's volume (0 to 10, 5 is the game's own)\n"
		"volume=%d\n"
		"# The game's sound in its attract mode (0 or 1)\n"
		"demo_sound=%d\n"
		"# The sound board's stereo: stereo or mono\n"
		"sound=%s\n"
		"# The game's difficulty (1 EASIEST to 8 HARDEST, or 'game' for its own)\n"
		"difficulty=%s\n"
		"# The lives a player starts with (1 to 9, or 'game' for its own)\n"
		"lives=%s\n"
		"# The continues a player and a game get (0 to 9, or 'unlimited')\n"
		"continues=%s\n"
		"# The continues of the MULTIPLAYER games this device hosts: options (OPTIONS' CONTINUES) or free_play\n"
		"lan_continues=%s\n"
		"# The Konami code has been entered: the menu has KONAMI CODE (0 or 1)\n"
		"konami_code=%d\n"
		"# The players whose SHOOT held keeps firing: their numbers, as 13, or none\n"
		"auto_shoot=%s\n"
		"# The coins: unlimited (free play), or insert (each player's COIN, as at the cabinet)\n"
		"coins=%s\n"
		"# The picture behind the menu: title, poster (a WANTED poster) or scenery (a stage's)\n"
		"menu_screen=%s\n",
		settings->window_scale,
		settings->full_screen ? 1 : 0,
		console_pixel_names[settings->pixels],
		settings->integer_scale ? 1 : 0,
		console_wide_names[settings->wide],
		settings->vsync ? 1 : 0,
		settings->fps ? 1 : 0,
		settings->flipped_screen ? "flipped" : "normal",
		settings->volume,
		settings->demo_sound ? 1 : 0,
		settings->stereo ? "stereo" : "mono",
		difficulty,
		lives,
		continues,
		settings->lan_free_play ? "free_play" : "options",
		settings->konami_code ? 1 : 0,
		shooters[0] ? shooters : "none",
		settings->coins == COINS_INSERT ? "insert" : "unlimited",
		settings->menu_screen == MENU_SCREEN_POSTER ? "poster"
			: settings->menu_screen == MENU_SCREEN_SCENERY ? "scenery" : "title"
	);
	if (settings->name[0])
		fprintf(output, "# This device's name in MULTIPLAYER's rooms\nname=%s\n", settings->name);
	fclose(output);
}
