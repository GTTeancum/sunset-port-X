/**
 *    Name:        wide.c
 *    Description: the console version's WIDE (OPTIONS > VIDEO): the picture wider than the board's 288 columns, the
 *                 stage's map past them, the sprites there and the game's screen edges moved out with them
 *    Version:     0.1.1
 *    Created:     10-12-2026
 *    Modified:    12-12-2026
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 *    The video draws the extra columns (ssriders_video_set_wide: layers A and B and the sprites; the fixed layer,
 *    the scores and the texts, stays 288 wide, in the middle). A layer's tile map is a ring of 512 pixels that the
 *    game fills as it scrolls, a few columns ahead of the screen: WIDE writes the ring's columns outside the board's
 *    window from the stage's own map (its grid of blocks and the blocks' tiles, as the game reads them), before each
 *    frame. A map the game loops (the rides of stages 2 and 7) has in its grid only what the game has come to, so
 *    there the sides take their blocks from the stage's pages, as the game does; where its rows scroll on their own,
 *    the whole ring is kept. The game takes its objects away, keeps them in and puts them in where the wider screen ends
 *    (screen_more_left and screen_more_right, game/support.h's PAST_LEFT and PAST_RIGHT; and the screen window boxes
 *    of its data, widened here while WIDE shows more). The stage's animated tiles (water, wheels) go on in the sides
 *    too: the program's functions for them are replaced here (console/replaced.txt).
 *
 *    WIDE shows more only in a game's play, where the screen is the stage's map: never in the attract mode's demos
 *    (they replay recorded controls, which moved edges would put out of step), a screen of its own (a stage's poster, a
 *    bounty card) or a flipped screen. The presentation and the attract's story up to its sunset are all of WIDE's
 *    columns, the layers' own (story_wide).
 *
 *    The picture is as wide as WIDE says all the play. A side goes no further than the map does: at a map's end the
 *    picture takes the columns on the other side, panning there (the left one up to WIDE_MOST_LEFT), and what neither
 *    side has (a map narrower than the picture) is black, half at each side. A map the game loops has no end, but it
 *    starts at its column 0 all the same. Stage 2's train is a thing on the ground, not a place: it holds no side to
 *    its ends, only the left one back until it comes on. A stage starts with all the extra columns on the right, and
 *    the picture stays put until the scroll has the board's screen in its middle.
 */
#include "console_internal.h"

#include "game/assets.h"
#include "ssriders/video.h"

#include <stdio.h>
#include <string.h>

#define WIDE_PAN                4       /* the columns a side moves in a frame as the picture pans */
/* The most the left side takes, as the picture moves to it at a map's end: an object's x is 0 112 columns left of the
   board's window, and the program's tests of x below 0 (their sign, no edge to move) stay out of sight */
#define WIDE_MOST_LEFT          112
#define BOARD_MAP_X             336     /* a layer's x less this: the map's pixel at the board's column 0 */
#define RING_TILES_X            64      /* a tile map's columns and rows of 8 x 8 tiles */
#define RING_TILES_Y            32
#define RING_FIRST_COLUMN       12      /* the ring's column of the map's column 0 */
#define RING_FIRST_ROW          2       /* its row of the map's row 0 */
/* The rows the sides write, from map_top(): the screen's, one above and one below. The ring's other row is left as the
   game has it: it keeps the one two above the screen's first there, written ahead (as a stage starts, or as the map
   comes down), and it does not write that row again as the scroll gets to it */
#define SIDE_ROWS               (RING_TILES_Y - 1)
#define STRIP_BACK              384     /* the game draws its strips at x, scrolling on, and x less this, back */
#define WIDE_MOST_MOVE          16      /* the pixels a layer scrolls in a frame, at the most: further is another view */
#define MAP_PLACE               0x800   /* a tile map's cells in the K052109's RAM */
#define CODE_PLACE              0x2000  /* and its codes there, past its colours */
#define FLIP_REGISTER           0x1E80
#define SCROLL_REGISTER         0x1C80  /* bits 1 and 4: layers A's and B's rows scrolled on their own */
#define PROGRAM_END             0x100000u   /* the program's addresses end here */
#define CANYON_STAGE            5u      /* (layer B's blank tile is another there, as write_blank_tile_entry) */
#define GATE_STAGE              7u      /* stage 8: the gate a Gatling gun opens, on its way up */
#define STAGE_FIRST_VIEW        16      /* the map's pixel at the board's column 0 as every stage starts */
#define TRAIN_STAGE             1u      /* stage 2: its layer B holds only the train, over the ground of layer A */
#define TRAIN_LAYER             1
#define TRAIN_GONE_VIEW         (-368)  /* its view once it has left, for the fight: 80 pixels right of the screen */
#define HAWKEYE_STAGE           1u      /* stage 2 again: its boss fights by the board's edges (board_fight) */
#define EL_GRECO_STAGE          4u      /* and stage 5's (board_fight) */
#define EL_GRECO_FROM           0xB90u  /* layer A's progress at the train's end, where its camera stays */
#define SCALPEM_FROM            0xE48u  /* stage 6's, where its camera stays for CHIEF SCALPEM (board_fight) */
#define STEP_PLACES             3u      /* scene_step of a stage whose boss is down: the riders run to their places */
#define HAWKEYE_FROM            0x7100u /* layer A's progress well short of the fight's first spawn, 0x7480 */
#define SCENE_CARD              2u      /* the game_scene a stage's end goes to, the next one's card in it */
#define SCENE_OPENING           3u      /* the stage's opening, before SCENE_STAGE */
#define OPENING_SCREEN_UP       4u      /* its scene_step from which the stage's screen is up */
#define NO_COLUMN               (-0x10000)
#define OBJECTS                 128
#define PLAYER_OBJECTS_FIRST    57      /* 181C80-18287F: the players' objects, their shots among them */
#define PLAYER_OBJECTS_END      81
#define SHOT_OBJECTS_FIRST      81      /* 182880-18387F: the players' shots, 8 a player */
#define SHOT_OBJECTS_END        113
#define BULLET_OBJECTS_FIRST    113     /* 183880-183FFF: the enemies' bullets */
#define BLANK_SPRITE            0x0000u    /* sprite codes whose cells are blank: an object that holds one draws nothing */
#define BLANK_SPRITE_TOO        0x0040u
#define PICTURE_TOP             0x10    /* the rows of the board's picture, as an object's y */
#define PICTURE_BOTTOM          0xF0
#define WIDE_LAYERS             2

/* The columns each side takes, with square pixels: 398 x 224 is 16:9, 498 20:9 and 358 16:10 */
static const int k_sides[WIDE_KINDS] = { 0, 55, 105, 35 };

/* The screen window boxes of the program's data (struct window_box: x_min, x_max, y_min, y_max), each as wide as the
   board's screen or a margin past it. 'left_only' for the box of the screen's left part, whose right edge is no edge
   of the screen */
static const struct
{
	uint32_t address;
	bool left_only;
} k_boxes[] =
{
	{ entity_group_bounds_box_ADDRESS, false },
	{ enemy_group_bounds_box_ADDRESS, false },
	{ moving_scenery_bounds_box_ADDRESS, false },
	{ spawn_group_bounds_box_ADDRESS, false },
	{ type_22_23_bounds_box_ADDRESS, false },
	{ type_24_bounds_box_ADDRESS, false },
	{ simple_part_group_bounds_box_ADDRESS, false },
	{ type_41_bounds_box_ADDRESS, false },
	{ script_group_bounds_box_ADDRESS, false },
	{ seven_segment_group_bounds_box_ADDRESS, false },
	{ scenery_part_bounds_box_ADDRESS, false },
	{ scenery_state_bounds_box_ADDRESS, false },
	{ screen_window_box_ADDRESS, false },
	{ enemy_window_box_ADDRESS, false },
	{ screen_left_window_box_ADDRESS, true },
};
#define BOXES   ((int)(sizeof(k_boxes) / sizeof(k_boxes[0])))

/* The decompilation's screen edges moved (runtime/include/game/support.h: the places where the game takes an object
   away, stops it or keeps it in past a side): the sides now, as the game's next frame sees them */
int screen_more_left, screen_more_right;

/* A layer's map as the game has it now */
typedef struct
{
	uint32_t grid;          /* its grid of blocks, from the first entry */
	uint32_t grid_end;      /* past its last */
	uint32_t blocks;        /* the blocks' tiles: 32 bytes a block, 4 rows of 4 tiles, colour and code */
	int position, height;   /* the layer's x and y */
	int rows;               /* the map's height, in 256 pixels */
	int pixels;             /* its width */
	int tile_map;           /* the K052109's: 1 A, 2 B */
	uint32_t pages, order;  /* a looping map's pages of blocks and the list of their numbers */
	int screens;            /* the 256 pixel screens that list covers */
	bool words, looping, drawn, paged;
} wide_map;

static int g_side;                                          /* WIDE's columns a side now, 0 without WIDE */
static int g_left, g_right;                                 /* the map's columns each side shows */
static int g_hidden_left, g_hidden_right;                   /* the picture's black ones, past those */
static bool g_menus;                                        /* this frame is a menu's (console_wide_menus) */
static bool g_presentation;                                 /* ... or the presentation's (console_wide_presentation) */
static int g_ring_column[WIDE_LAYERS][RING_TILES_X];        /* the map's column each of the ring's holds */
static int g_ring_top[WIDE_LAYERS], g_ring_height[WIDE_LAYERS], g_ring_dirty[WIDE_LAYERS];
static int g_ring_view[WIDE_LAYERS];                        /* the map's pixel at the board's column 0, last frame */
static bool g_train_gone;                                   /* the sides' columns of the train's layer are blank */
static uint8_t g_box_original[sizeof(k_boxes) / sizeof(k_boxes[0])][4];    /* x_min and x_max as the program has them */
static int g_boxes_left, g_boxes_right;                     /* what the boxes are widened by */
static bool g_boxes_taken;

static int floor_divide(int value, int by)
{
	return value >= 0 ? value / by : -((by - 1 - value) / by);
}

static int least(int a, int b)
{
	return a < b ? a : b;
}

/* The block at the map's block column 'x' and block row 'y' in its grid, 16 across when the game loops the map, or -1
   past it */
static int grid_block(const wide_map *map, int x, int y)
{
	uint32_t place;

	if (map->looping)
		x &= 15;
	if (x < 0 || y < 0 || y >= map->rows * 8)
		return -1;
	place = map->grid + (uint32_t)(y * 8 + (x & 7) + (x >> 3) * map->rows * 64) * (map->words ? 2u : 1u);
	if (place >= map->grid_end)
		return -1;
	return map->words ? (int)(mem_read16(place) & 0x1FFu) : (int)mem_read8(place);
}

/* The same from a looping map's pages, or -1 past their list. The game writes such a map's grid from them as it
   scrolls: 8 x 8 blocks a page, 'rows' pages to every 256 pixels of the map (stage 2's two, one over the other, stage
   7's one), their numbers in the list's order, the first page being 1 */
static int page_block(const wide_map *map, int x, int y)
{
	uint32_t entry;
	int page;

	if (x < 0 || (x >> 3) >= map->screens || y < 0 || y >= map->rows * 8)
		return -1;
	page = mem_read8(map->order + (uint32_t)((x >> 3) * map->rows + (y >> 3)));
	if (!page)
		return -1;
	entry = (uint32_t)((page - 1) * 64 + (y & 7) * 8 + (x & 7));
	return map->words ? (int)(mem_read16(map->pages + entry * 2u) & 0x1FFu) : (int)mem_read8(map->pages + entry);
}

/* The screens the list at 'order' covers: it ends where the next of the stage's tables starts (ram.h's
   layer_a_palette_base and layer_b_palette_base are the maps' page lists, layer_a_tile_base and layer_b_tile_base
   their pages) */
static int list_screens(uint32_t order, int rows)
{
	const uint32_t tables[4] = { layer_a_palette_base, layer_b_palette_base, layer_a_tile_base, layer_b_tile_base };
	uint32_t end = 0;

	for (int table = 0; table < 4; table++)
		if (tables[table] > order && (!end || tables[table] < end))
			end = tables[table];
	return end && end < PROGRAM_END && rows > 0 ? (int)(end - order) / rows : 0;
}

/* Whether the pages are what the game writes in the grid: most of the blocks under the board's screen */
static bool pages_are_the_map(const wide_map *map)
{
	const int view = map->position - BOARD_MAP_X;
	const int first = floor_divide(view, 32), last = floor_divide(view + SSRIDERS_VIDEO_WIDTH - 1, 32);
	int same = 0, count = 0;

	for (int x = first; x <= last; x++)
		for (int y = 0; y < map->rows * 8; y++, count++)
			same += page_block(map, x, y) == grid_block(map, x, y);
	return count && same * 8 >= count * 7;
}

static wide_map read_map(int layer)
{
	const unsigned control = layer ? (unsigned)layer_control_flags >> 4 : (unsigned)layer_control_flags;
	wide_map map;

	map.tile_map = 1 + layer;
	map.words = (control & 2u) != 0u;
	map.looping = (control & 4u) != 0u;
	map.drawn = (control & 8u) == 0u;
	if (layer == 0)
	{
		map.grid = stage_record_spare_three;
		map.grid_end = layer_a_block_table;
		map.blocks = layer_a_map_data;
		map.position = (int16_t)(layer_a_x >> 16);
		map.height = (int16_t)(layer_a_y >> 16);
		map.rows = layer_a_map_rows;
		map.pixels = layer_a_tile_setting;
	}
	else
	{
		map.grid = stage_record_spare_four;
		map.grid_end = layer_b_block_table;
		map.blocks = layer_b_map_data;
		map.position = (int16_t)(layer_b_x >> 16);
		map.height = (int16_t)(layer_b_y >> 16);
		map.rows = layer_b_map_rows >> 8;
		map.pixels = layer_b_tile_setting;
	}
	map.order = layer ? layer_b_palette_base : layer_a_palette_base;
	map.pages = layer ? layer_b_tile_base : layer_a_tile_base;
	map.screens = map.looping && map.order && map.order < PROGRAM_END && map.pages && map.pages < PROGRAM_END
		? list_screens(map.order, map.rows) : 0;
	map.paged = map.screens && pages_are_the_map(&map);
	return map;
}

/* Whether the K052109 scrolls the layer's rows on their own: stage 2's sky and far mountains */
static bool rows_scroll(int layer)
{
	return (ssriders_board.tile_ram[SCROLL_REGISTER] >> (layer * 3) & 2) != 0;
}

/* Whether the layer holds a thing that comes and goes over the ground, not a place: stage 2's train */
static bool is_train(int layer)
{
	return layer == TRAIN_LAYER && stage_number == TRAIN_STAGE;
}

/* The map's row of tiles one above the screen's first (its row 0 the map's top) */
static int map_top(const wide_map *map)
{
	return floor_divide(map->rows * 256 - map->height - 8, 8) - 1;
}

/* ---- stage 1's house ----
   Stage 1's maps end at the right edge of the boss's house, with nothing past it: a wider picture could only take its
   extra columns on the left, and the house stood off to the right. The columns past that end are the desert's from back
   before the house, so the right side goes on there as any other; and as the scroll comes to its end the picture stops
   with the house in its middle while the board goes the last 16 columns on. */
#define HOUSE_STAGE             0u      /* stage 1, */
#define HOUSE_MAP_PIXELS        3072    /* its maps' width */
#define HOUSE_MIDDLE            2912    /* the house's middle: it takes the maps' last 320 pixels */
/* How far back the columns past the end are from, in pixels (the open desert from 2496 on): there the columns before are
   the same as the maps' last ones in the sky's rows, so the sky and the mountains go on across the end */
#define DESERT_BACK             576

static bool house_maps(void)
{
	return stage_number == HOUSE_STAGE && layer_a_tile_setting == HOUSE_MAP_PIXELS;
}

static bool past_house(int column)
{
	return house_maps() && column >= HOUSE_MAP_PIXELS / 8;
}

/* The map's column shown at 'column': past the house, layer A's desert and none of layer B, as in that desert */
static int house_column(const wide_map *map, int column)
{
	if (!past_house(column))
		return column;
	return map->tile_map == 1 ? column - DESERT_BACK / 8 : -1;
}

/* The house in the picture's middle: once the board has it left of its own middle, the right side takes what the left
   one gives up. At 20:9 the left side goes 9 columns past WIDE_MOST_LEFT, the picture's only (apply_sides) */
static void centre_house(int side, int *left, int *right)
{
	int past;

	if (!house_maps())
		return;
	past = read_map(0).position - BOARD_MAP_X - (HOUSE_MIDDLE - SSRIDERS_VIDEO_WIDTH / 2);
	if (past > 0)
	{
		*left = side + past;
		*right = side - past;
	}
}

/* What the map's cell ('column', 'row', in 8 x 8 tiles) holds: past the map, the game's blank tile (past the house's,
   the desert: house_column) */
static void map_cell(const wide_map *map, int column, int row, uint8_t *colour, uint8_t *code)
{
	const int shown = house_column(map, column);
	const int block_x = floor_divide(shown, 4), block_y = floor_divide(row, 4);
	/* (a looping map's pages first: its grid has only what the game has come to) */
	int block = map->paged ? page_block(map, block_x, block_y) : -1;

	if (block < 0)
		block = grid_block(map, block_x, block_y);
	if (block >= 0)
	{
		const uint32_t tile = map->blocks + (uint32_t)block * 32u + (uint32_t)(row & 3) * 8u + (uint32_t)(shown & 3) * 2u;

		*colour = (uint8_t)mem_read8(tile);
		*code = (uint8_t)mem_read8(tile + 1u);
		return;
	}
	*colour = map->tile_map == 2 && stage_number == CANYON_STAGE ? 0x05 : 0x00;
	*code = map->tile_map == 2 && stage_number == CANYON_STAGE ? 0x61 : 0x10;
}

/* The place in the K052109's RAM of the ring's cell that shows the map's ('column', 'row') */
static int ring_place(const wide_map *map, int column, int row)
{
	return map->tile_map * MAP_PLACE + ((row + RING_FIRST_ROW) & (RING_TILES_Y - 1)) * RING_TILES_X
		+ ((column + RING_FIRST_COLUMN) & (RING_TILES_X - 1));
}

static bool ring_shows(const wide_map *map, int column, int row)
{
	const int place = ring_place(map, column, row);
	uint8_t colour, code;

	map_cell(map, column, row, &colour, &code);
	return ssriders_board.tile_ram[place] == colour && ssriders_board.tile_ram[CODE_PLACE + place] == code;
}

/* Whether the board's own columns show the map, most of them (a poster or a card there is a screen of its own; an
   animation or a thing broken changes a few tiles). 'differ' and 'cells', when asked for, say how many do not */
static bool shows_map(const wide_map *map, int *differ, int *cells)
{
	const int view = map->position - BOARD_MAP_X;
	const int first = floor_divide(view + 7, 8) + 1, last = floor_divide(view + SSRIDERS_VIDEO_WIDTH, 8) - 2;
	const int top = map_top(map) + 2;
	int different = 0, count = 0;

	if (map->drawn)
		for (int row = top; row < top + 28; row += 4)
			for (int column = first; column <= last; column++, count++)
				different += !ring_shows(map, column, row);
	if (differ)
		*differ = different;
	if (cells)
		*cells = count;
	return different * 2 <= count;
}

static int screen_wide;    /* WIDE AUTO's, as the port says the screen is (WIDE_OFF till it does) */

void console_set_screen_wide(int kind)
{
	screen_wide = kind > WIDE_OFF && kind < WIDE_AUTO ? kind : WIDE_OFF;
}

int console_wide_in_effect(void)
{
	const int wide = console_settings.wide;

	if (wide == WIDE_AUTO)
		return console.arcade_test ? WIDE_OFF : screen_wide;    /* (the arcade's scenarios: WIDE changes the play) */
	return wide > WIDE_OFF && wide < WIDE_AUTO ? wide : WIDE_OFF;
}

/* Whether WIDE is asked for and the game is in a play, whatever its screen shows: its scenes from the stage's on, and
   the frames where the stage's screen is up in another one, which would be shown in the board's columns: its opening's
   last, and the end's first, the sides kept till the game clears the screen */
static bool in_play(void)
{
	return console_wide_in_effect() > WIDE_OFF && game_mode == GAME_MODE_PLAY
		&& (game_scene >= SCENE_STAGE || (game_scene == SCENE_OPENING && scene_step >= OPENING_SCREEN_UP)
			|| (game_scene == SCENE_CARD && g_side))
		&& !screen_building && !(ssriders_board.tile_ram[FLIP_REGISTER] & 0x01);
}

/* WIDE's columns a side now, 0 out of a play on the stage's map, and the columns of the map each side is to show:
   those, no further than the maps go, what one side cannot take going to the other */
static int sides_target(int *left, int *right)
{
	int side, scrolled, room_left = WIDE_MOST_LEFT, room_right = SSRIDERS_VIDEO_MAX_MORE;

	*left = *right = 0;
	if (!in_play())
		return 0;
	for (int layer = 0; layer < WIDE_LAYERS; layer++)
	{
		const wide_map map = read_map(layer);
		const int view = map.position - BOARD_MAP_X;

		if (!shows_map(&map, NULL, NULL))
			return 0;
		if (!map.drawn || !map.pixels)
			continue;
		if (is_train(layer))
		{
			/* (the train holds no side to its map's ends, only the left one back till it comes on: none while it
			   waits, then no further than it has come) */
			room_left = least(room_left, map.pixels > view ? map.pixels - view : 0);
			continue;
		}
		/* (a map the game loops starts at its column 0 too, black left of it, and has no end) */
		room_left = least(room_left, view < 0 ? 0 : view);
		if (!map.looping)
			room_right = least(room_right, map.pixels - view - SSRIDERS_VIDEO_WIDTH < 0 ? 0
				: map.pixels - view - SSRIDERS_VIDEO_WIDTH);
	}
	if (house_maps())
		room_right = SSRIDERS_VIDEO_MAX_MORE;    /* (the maps go on in the desert: house_column) */
	side = k_sides[console_wide_in_effect()];
	/* (a stage starts with the board's own left edge, all the extra on the right, and the picture stays put while it
	   scrolls till the board's screen is in its middle: the left side takes what layer A, the ground, has scrolled
	   since the start, and more only of what the right one cannot take) */
	scrolled = read_map(0).position - BOARD_MAP_X - STAGE_FIRST_VIEW;
	*left = least(side, least(room_left, scrolled > 0 ? scrolled : 0));
	*right = least(side, room_right);
	*right += least(2 * side - *left - *right, room_right - *right);
	*left += least(2 * side - *left - *right, room_left - *left);
	centre_house(side, left, right);
	return side;
}

static int pan_to(int now, int target)
{
	return now + (target > now ? least(WIDE_PAN, target - now) : -least(WIDE_PAN, now - target));
}

/* The sides this frame: at once as WIDE comes, goes or changes, panning while the maps' room changes in a play */
static void move_sides(void)
{
	int left, right, unmapped;
	const int side = sides_target(&left, &right);

	if (side != g_side)
	{
		g_left = left;
		g_right = right;
	}
	else
	{
		g_left = pan_to(g_left, left);
		g_right = pan_to(g_right, right);
	}
	g_side = side;
	unmapped = 2 * side > g_left + g_right ? 2 * side - g_left - g_right : 0;
	g_hidden_left = unmapped / 2;
	g_hidden_right = unmapped - unmapped / 2;
}

static void forget_ring(int layer)
{
	for (int column = 0; column < RING_TILES_X; column++)
		g_ring_column[layer][column] = NO_COLUMN;
}

/* Whether a strip of the game's may have put another column of the map where the ring has 'column': its strips are
   4 columns from x / 32 on, and from (x - 384) / 32 back, and columns 64 apart share the ring's */
static bool strip_over(int position, int column)
{
	const int strips[2] = { floor_divide(position, 32) * 4, floor_divide(position - STRIP_BACK, 32) * 4 };

	for (int strip = 0; strip < 2; strip++)
		if (((column - strips[strip]) & (RING_TILES_X - 1)) < 4 && (column < strips[strip] || column >= strips[strip] + 4))
			return true;
	return false;
}

/* The ring's columns outside the board's window, from the map: those not written yet (the others keep what the game
   changes in them: an animation, a thing broken) */
static void fill_sides(int layer)
{
	const wide_map map = read_map(layer);
	const int view = map.position - BOARD_MAP_X;
	/* (the next frame is drawn with the scroll the game leaves in this one: the columns it comes to are written too,
	   as far on as it moved in the last one, within the ring's 64) */
	const int moved = view - g_ring_view[layer] > WIDE_MOST_MOVE || g_ring_view[layer] - view > WIDE_MOST_MOVE ? 0
		: view - g_ring_view[layer];
	int first = floor_divide(view - g_left - g_hidden_left + least(moved, 0), 8);
	int last = floor_divide(view + SSRIDERS_VIDEO_WIDTH + g_right + g_hidden_right - 1 + (moved > 0 ? moved : 0), 8);
	const int top = map_top(&map);
	/* (gone for the fight, the train stands right of the board's screen: no side shows it) */
	const bool gone = is_train(layer) && view <= TRAIN_GONE_VIEW;

	g_ring_view[layer] = view;
	if (!map.drawn)
		return;
	if (layer == TRAIN_LAYER && gone != g_train_gone)
	{
		g_train_gone = gone;
		g_ring_dirty[layer] = 3;
	}
	/* (rows that scroll on their own read the ring anywhere: all its columns, then. Behind the screen the ones the
	   game left there, ahead of it where the map has nothing behind yet, as a stage starts) */
	if (map.looping && rows_scroll(layer))
	{
		first = last >= RING_TILES_X ? last - (RING_TILES_X - 1) : least(first, 0);
		last = first + RING_TILES_X - 1;
	}
	if (last - first >= RING_TILES_X)
	{
		if (moved > 0)
			first = last - RING_TILES_X + 1;
		else
			last = first + RING_TILES_X - 1;
	}
	/* (a map that scrolls up or down has its rows written anew, a whole ring of 64 columns at a time, by the game:
	   the sides' are written again while it does) */
	if (map.height != g_ring_height[layer] || top != g_ring_top[layer])
		g_ring_dirty[layer] = 3;
	g_ring_height[layer] = map.height;
	g_ring_top[layer] = top;
	if (g_ring_dirty[layer])
	{
		g_ring_dirty[layer]--;
		forget_ring(layer);
	}
	for (int column = first; column <= last; column++)
	{
		const int slot = (column + RING_FIRST_COLUMN) & (RING_TILES_X - 1);

		if (column * 8 + 8 > view && column * 8 < view + SSRIDERS_VIDEO_WIDTH)
		{
			g_ring_column[layer][slot] = column;    /* (the board's: the game's own) */
			continue;
		}
		/* (past the house the game's own strips are blank, written as the scroll comes: the desert again each frame) */
		if (g_ring_column[layer][slot] == column && !strip_over(map.position, column) && !past_house(column))
			continue;
		for (int row = top; row < top + SIDE_ROWS; row++)
		{
			const int place = ring_place(&map, column, row);
			uint8_t colour, code;

			map_cell(&map, gone ? -1 : column, row, &colour, &code);    /* (left of the map: blank) */
			ssriders_board.tile_ram[place] = colour;
			ssriders_board.tile_ram[CODE_PLACE + place] = code;
		}
		g_ring_column[layer][slot] = column;
	}
}

/* A word of the program's data, big endian, where the assets keep it */
static void put_word(uint32_t address, int value)
{
	uint8_t *high = (uint8_t *)assets_data_at(address), *low = (uint8_t *)assets_data_at(address + 1u);

	if (high && low)
	{
		*high = (uint8_t)(value >> 8);
		*low = (uint8_t)value;
	}
}

/* The screen window boxes as wide as the picture: the program's own with no sides */
static void widen_boxes(int left, int right)
{
	if (left == g_boxes_left && right == g_boxes_right)
		return;
	for (int box = 0; box < BOXES; box++)
	{
		const uint32_t address = k_boxes[box].address;
		int x_min, x_max, wider;

		if (!g_boxes_taken)
			for (int byte = 0; byte < 4; byte++)
			{
				const uint8_t *data = assets_data_at(address + (uint32_t)byte);

				g_box_original[box][byte] = data ? *data : 0;
			}
		x_min = (int16_t)(g_box_original[box][0] << 8 | g_box_original[box][1]);
		x_max = (int16_t)(g_box_original[box][2] << 8 | g_box_original[box][3]);
		/* (an edge the program has at 0 or more stays so: some are compared with no sign) */
		wider = x_min - left;
		put_word(address, x_min >= 0 && wider < 0 ? 0 : wider);
		put_word(address + 2u, k_boxes[box].left_only ? x_max : x_max + right);
	}
	g_boxes_taken = true;
	g_boxes_left = left;
	g_boxes_right = right;
}

/* The sides onto the video and the game */
static void apply_sides(void)
{
	const int left = g_left + g_hidden_left, right = g_right + g_hidden_right;

	/* the game's edges where the picture shows the map to, the left one no further than WIDE_MOST_LEFT (the house's
	   picture goes past it at 20:9) */
	screen_more_left = least(g_left, WIDE_MOST_LEFT);
	screen_more_right = g_right;
	widen_boxes(screen_more_left, g_right);
	ssriders_video_set_wide(left, right);
	/* the scores and the texts in the picture's middle: the whole fixed layer moved there */
	ssriders_video_set_fixed_band((right - left) / 2, SSRIDERS_VIDEO_HEIGHT);
}

/* ---- a fight by the board's edges ------------------------------------------------------------------------------- */

static int g_edges_left, g_edges_right;     /* the game's edges past the board's, last frame */

/* HAWKEYE HANK HATFIELD's fight, from well before it to his fall. With WIDE he was seen to stop calling his men and
   never jump to the right-hand crate, and a fight is not to change with the picture. EL GRECO's too, on the train's
   last screen: at 20:9 he jumped past the locomotive's nose, where there is no floor, and shot there he fell for ever
   and the stage had no end. And CHIEF SCALPEM's: his sister runs in from the board's edge to where he fell, and when
   that was past it she ran the other way, never got to him and that stage had no end either */
static bool board_fight(void)
{
	if (game_scene != SCENE_STAGE || boss_defeated)
		return false;
	return (stage_number == HAWKEYE_STAGE && layer_a_progress >= HAWKEYE_FROM)
		|| (stage_number == EL_GRECO_STAGE && layer_a_progress >= EL_GRECO_FROM)
		|| (stage_number == CANYON_STAGE && layer_a_progress >= SCALPEM_FROM);
}

/* The boss down and gone, each rider runs by himself to his place on the board's screen (horse_x_tables) and has to
   stop within 2 pixels of it for the stage to end. At the board's edges he is held, and comes down there; past them
   he jumped over his place and back for ever (stage 5, after El Greco: a player's report, issue 3) */
static bool riders_to_places(void)
{
	return game_scene == SCENE_STAGE && scene_step >= STEP_PLACES;
}

/* The game's edges after apply_sides has given it the picture's: in a board_fight, and while the riders run to their
   places, the board's own instead, the program's window boxes with them, panned there so that nobody is snapped in.
   The picture stays as wide */
static void board_fight_edges(void)
{
	if (!board_fight() && !riders_to_places())
	{
		g_edges_left = screen_more_left;
		g_edges_right = screen_more_right;
		return;
	}
	g_edges_left = pan_to(g_edges_left, 0);
	g_edges_right = pan_to(g_edges_right, 0);
	screen_more_left = g_edges_left;
	screen_more_right = g_edges_right;
	widen_boxes(g_edges_left, g_edges_right);
}

static void wide_off(void)
{
	g_side = g_left = g_right = g_hidden_left = g_hidden_right = 0;
	g_edges_left = g_edges_right = 0;     /* (nothing to pan from when WIDE comes back) */
	for (int layer = 0; layer < WIDE_LAYERS; layer++)
		forget_ring(layer);
	apply_sides();
}

/* The attract's story up to its sunset (the ride into town, the outlaw, the duel, the riders one by one): its scenes
   are pictures wider than the board's, or black past them. From the sunset on, the 4:3 board's: its black bands are
   the fixed layer's 288 columns, and its riders wait past the board's sides */
static bool story_wide(void)
{
	return console.page == PAGE_ATTRACT && (uint8_t)mode_step == ATTRACT_STORY && scene_subsubstep < STORY_SUNSET;
}

void console_wide_frame(void)
{
	const bool menus = g_menus, presentation = g_presentation || story_wide();

	g_menus = g_presentation = false;
	if (presentation)
	{
		/* (all of WIDE's columns, the layers' own: no map's ring to fill, the game's edges and boxes the board's) */
		wide_off();
		ssriders_video_set_wide(k_sides[console_wide_in_effect()], k_sides[console_wide_in_effect()]);
		return;
	}
	if (!menus)
		move_sides();
	if (menus || !g_side)
	{
		wide_off();
		return;
	}
	for (int layer = 0; layer < WIDE_LAYERS; layer++)
	{
		/* (the opening writes the stage's screen over the ring: the sides anew, and in the stage's first frames) */
		if (game_scene == SCENE_OPENING)
			g_ring_dirty[layer] = 3;
		fill_sides(layer);
	}
	apply_sides();
	board_fight_edges();
}

/* The picture's columns past the board's at each side, the black ones among them */
void console_wide_sides(int *left, int *right)
{
	*left = g_left + g_hidden_left;
	*right = g_right + g_hidden_right;
}

/* The picture's columns no map reaches, at its ends: the console paints them black over the frame */
int console_wide_hidden_left(void)
{
	return g_hidden_left;
}

int console_wide_hidden_right(void)
{
	return g_hidden_right;
}

/* The menus and the presentation are the board's 288 columns: said at each of their frames, before the port's call
   to console_wide_frame */
void console_wide_menus(void)
{
	g_menus = true;
	wide_off();
}

/* The presentation is all of WIDE's columns, whatever the game's scene: the logo's step leaves the layers' sides blank,
   and the cattle cross them. Said at each of its frames, before the port's call to console_wide_frame; the columns a
   side */
int console_wide_presentation(void)
{
	g_presentation = true;
	return k_sides[console_wide_in_effect()];
}

void wide_power_on(void)
{
	memset(g_ring_top, 0, sizeof(g_ring_top));
	memset(g_ring_height, 0, sizeof(g_ring_height));
	memset(g_ring_dirty, 0, sizeof(g_ring_dirty));
	memset(g_ring_view, 0, sizeof(g_ring_view));
	wide_off();
}

/* ---- the stage's animated tiles ----
   The water of stage 7, the wheels of stage 2's train and of stage 5's, the falls: blocks of 4 columns that the
   program places as the scroll comes to them (a list a layer, into sprite_pair_slots), writes into the ring every few
   frames and drops once past the board's screen. The four functions of theirs that console/replaced.txt lists keep
   them, write them and place them as far as the sides show; with no sides they are the program's own. */

/* A block's x at the board's column 0, as an object's x */
#define SLOT_BOARD_X            0x70
/* The program keeps a block from this x on and, one of a layer that moves right, up to this much past it */
#define SLOT_KEPT_FROM          0x60
#define SLOT_KEPT_SPAN          0x160
#define SLOT_PIXELS             32          /* a block's width: its columns of the ring, on a multiple of 4 */
#define SLOT_ENTERS_RIGHT       0x1A0       /* a list entry's x from this on comes in at the right edge */
#define SLOT_ENTERS_LEFT        0x60        /* and up to this, at the left one */
#define SLOT_NOT_WRITTEN        0x200u      /* from this x on the program writes no tile */
#define SCROLL_ENTRY_BYTES      0x14u       /* struct scroll_layer_entry, one a layer */
#define RING_PIXELS             (RING_TILES_X * 8)

uint32_t check_camera_x_bounds(uint32_t camera_record)
{
	const uint32_t kept = original_check_camera_x_bounds(camera_record);
	const int past = (int16_t)(uint16_t)(SPRITE_PAIR_SLOT(camera_record)->x - SLOT_KEPT_FROM);

	if (kept)
		return kept;
	/* (dropped at the board's edge: kept while that side shows any of it) */
	if (past < 0)
		return g_left && past >= -(g_left + SLOT_KEPT_FROM - SLOT_BOARD_X + SLOT_PIXELS);
	return past < SLOT_KEPT_SPAN + g_right;
}

/* The x a block is written with: its own, but where the sides show it and the program would write nothing (an x from
   0x200 on, the negative ones among them), the same place of the ring (only an x's low 9 bits place it); and nothing
   where the ring's columns it would take are the ones the picture shows at its other side */
static uint16_t slot_written_x(uint8_t layer, uint16_t x)
{
	const uint32_t entry = scroll_layer_entries_ADDRESS + (layer != 1u ? SCROLL_ENTRY_BYTES : 0u);
	const int layer_x = (int)mem_read16(SCROLL_LAYER_ENTRY(entry)->x_position_place);
	/* its first pixel on the screen: the ring's block starts at or left of its x */
	const int at = (int16_t)x - SLOT_BOARD_X - ((x + layer_x - 0x160) & (SLOT_PIXELS - 1));
	const int from = -g_left, to = SSRIDERS_VIDEO_WIDTH + g_right;

	if (at + SLOT_PIXELS > 0 && at < SSRIDERS_VIDEO_WIDTH)
		return x;       /* (on the board's screen) */
	if (at + SLOT_PIXELS > from + RING_PIXELS || at < to - RING_PIXELS)
		return SLOT_NOT_WRITTEN;
	if (at + SLOT_PIXELS > from && at < to)
		return (uint16_t)(x & (RING_PIXELS - 1));
	return x;
}

void advance_text_layer_row(uint32_t layer_state, uint32_t *p_colour_a, uint32_t *p_colour_b, uint32_t *p_row_offset, uint32_t *p_source_table)
{
	const uint16_t x = SPRITE_PAIR_SLOT(layer_state)->x;

	SPRITE_PAIR_SLOT(layer_state)->x = slot_written_x(SPRITE_PAIR_SLOT(layer_state)->layer, x);
	original_advance_text_layer_row(layer_state, p_colour_a, p_colour_b, p_row_offset, p_source_table);
	SPRITE_PAIR_SLOT(layer_state)->x = x;
}

/* ---- the camera's way up ---------------------------------------------------------------------------------------- */

/* A layer's path is a list of keys: the progress each is for and the layer's speeds across and up from there on. For
   each column of progress the layer goes one across, one up or down, or both, by those speeds' signs */
#define PATH_KEY_BYTES          14u         /* its progress (2 bytes), its speeds (4 and 4) and commands (4) */
#define PATH_END                0xFFFFu

/* Stages 6 and 8 climb, zigzag and turn back: what WIDE puts in early there is not just that much further across */
static bool climbing_stage(void)
{
	return stage_number == CANYON_STAGE || stage_number == GATE_STAGE;
}

static int32_t path_progress(uint8_t layer)
{
	return layer == 1u ? (int32_t)AT32(layer_a_progress, -2) : (int32_t)layer_b_progress;
}

static int sign_of(int32_t speed)
{
	return (speed > 0) - (speed < 0);
}

/* How far a layer goes across and up in its next 'length' of progress, all three in 16.16. False when it stops on
   that way: a gate or a fight keeps it there, and where it goes on from it is not in the keys */
static bool path_ahead(uint8_t layer, int32_t length, int32_t *across, int32_t *up)
{
	uint32_t key = layer == 1u ? layer_a_camera_keys : layer_b_camera_keys;
	int32_t speed_x = (int32_t)(layer == 1u ? layer_a_rate_x : layer_b_rate_x);
	int32_t speed_y = (int32_t)(layer == 1u ? layer_a_rate_y : layer_b_rate_y);
	int32_t at = path_progress(layer);
	const int32_t end = at + length;

	*across = *up = 0;
	while (at < end)
	{
		const uint16_t key_at = (uint16_t)mem_read16(key);
		int32_t next = end;

		if (key_at != PATH_END && (int32_t)((uint32_t)key_at << 16) <= at)
		{
			speed_x = (int32_t)mem_read32(key + 2u);
			speed_y = (int32_t)mem_read32(key + 6u);
			key += PATH_KEY_BYTES;
			continue;
		}
		if (key_at != PATH_END && (int32_t)((uint32_t)key_at << 16) < end)
			next = (int32_t)((uint32_t)key_at << 16);
		if (!speed_x && !speed_y)
			return false;
		*across += sign_of(speed_x) * (next - at);
		*up += sign_of(speed_y) * (next - at);
		at = next;
	}
	return true;
}

/* Which side a list's entry comes in at as its layer scrolls: 1 the right one, -1 the left one, 0 neither (a screen's
   worth placed where it is). By its x, and by its batch's blocks, all of them from there on out */
static int entry_side(uint32_t entry)
{
	const int x = (int16_t)mem_read16(entry + 2u);
	const int side = x >= SLOT_ENTERS_RIGHT ? 1 : x <= SLOT_ENTERS_LEFT ? -1 : 0;
	const uint32_t batch = layer_b_sprite_pair_templates_ADDRESS + (uint32_t)(int16_t)mem_read16(entry + 6u);
	const int blocks = SPRITE_PAIR_BATCH(batch)->entries_less_one + 1;

	/* (a block is three words: its x from the entry's, its y from it and its script) */
	for (int block = 0; side && block < blocks; block++)
		if ((int16_t)SPRITE_PAIR_BATCH(batch + 2u + 6u * (uint32_t)block)->entries_less_one * side < 0)
			return 0;
	return side;
}

/* Places a layer's entries still ahead that the sides already show: each as the program places it when its progress
   gets there, that much further out */
static void place_ahead(uint8_t layer, uint32_t *p_colour_a, uint32_t *p_colour_b, uint32_t *p_flags, uint32_t *p_source_table)
{
	const uint32_t scrolled_y = layer == 1u ? (uint32_t)layer_a_speed_y : layer_b_speed_y;

	/* (a layer that scrolls up or down: its progress may not be across) */
	if ((scrolled_y >> 16u) != 0u)
		return;
	for (;;)
	{
		const uint32_t entry = layer == 1u ? layer_a_object_list : layer_b_object_list;
		const uint16_t progress = layer == 1u ? layer_a_progress : (uint16_t)(layer_b_progress >> 16u);
		const uint16_t position = (uint16_t)mem_read16(entry);
		const int ahead = position - progress;
		uint32_t cursor = entry + 2u, x = 0, y = 0, no_free_slot = 0;
		int side;

		if (position == 0xFFFFu || ahead <= 0 || !(g_left || g_right))
			return;
		side = entry_side(entry);
		if (!side || ahead > (side > 0 ? g_right : g_left))
			return;
		/* (and one whose way there is not all across) */
		if (climbing_stage())
		{
			int32_t across, up;

			if (!path_ahead(layer, ahead * 0x10000, &across, &up) || up || across != side * ahead * 0x10000)
				return;
		}
		/* (no scroll past its place to correct for: x and y as the list has them) */
		decode_sprite_pair_entry(0, &x, &y, &cursor, &no_free_slot);
		if (no_free_slot)
			return;
		if (layer == 1u)
			layer_a_object_list = cursor;
		else
			layer_b_object_list = cursor;
		*p_flags = layer;
		draw_sprite_batch(layer, (uint16_t)((int)x + side * ahead), (uint16_t)y, script_arguments, p_colour_a, p_colour_b,
			p_source_table);
	}
}

void place_layer_a_objects(uint32_t *p_colour_a, uint32_t *p_colour_b, uint32_t *p_flags, uint32_t *p_source_table)
{
	original_place_layer_a_objects(p_colour_a, p_colour_b, p_flags, p_source_table);
	place_ahead(1u, p_colour_a, p_colour_b, p_flags, p_source_table);
}

void place_layer_b_objects(uint32_t *p_colour_a, uint32_t *p_colour_b, uint32_t *p_flags, uint32_t *p_source_table)
{
	original_place_layer_b_objects(p_colour_a, p_colour_b, p_flags, p_source_table);
	place_ahead(2u, p_colour_a, p_colour_b, p_flags, p_source_table);
}

/* ---- the waves from the left ------------------------------------------------------------------------------------ */

/* A spawn list's entry is put in a slot just past the right edge (game/support.h's PAST_RIGHT), and a wave whose
   script says it comes in from the left is then taken 0x160 back, to just past the left one. With WIDE's sides that
   place is as far inside the board's picture as the right side is wide: stage 2's smoke before its locomotive has come,
   a wagon's front railing off to the right of it, enemies and barrels ahead of the green wagon, riders put in at the
   board's left edge. */
#define WAVE_SLOTS              0x105A10u   /* the program's spawn slots, as fill_spawn_slots_from_lists has them */
#define WAVE_SLOT_BYTES         0x20u
#define WAVE_SLOT_COUNT         16
#define WAVE_ACTIVE             1u          /* in a slot's flags: the program steps it */
#define WAVE_LOADING            2u          /* there: its wave not read yet */
#define WAVE_WAITED             0x10u       /* there, WIDE's own (a bit the program leaves alone): kept out of a frame */
#define WAVE_FROM_LEFT          8u          /* in a wave script's first byte */
#define WAVE_ON_PATH            8u          /* in a slot's flags while its wave is not read, WIDE's own: path_wave's */
#define WAVE_ENTRY_X            (SCREEN_RIGHT + 0x20)   /* the x the board puts a spawn list's entry at */
#define WAVE_WITH_TRAIN         0x20u       /* there and in a slot's flags: it moves with layer B, the others with layer A */
#define WAVE_STILL_X            0x40u       /* the same: its x does not move */
#define WAVE_STILL_Y            0x80u       /* the same: its y does not move */
#define WAVE_KEPT_IN            8           /* WIDE's own: how far inside x 0 a wave from the left off the train is left */
#define WAVE_BACK_LIST          0x40u       /* allocate_wave_entry's object_type for layer B's list, kept in spawn_flags */
#define WAVE_TAKEN_BACK         0x160       /* what the program then takes from such a slot's x */
#define WAVE_BOARD_X            0x50        /* the x such a slot is then left at on the board */
#define OBJECT_BYTES            0x80u

/* A wave's script: its flags, object type, spawns (2 bytes) and first delay, then each spawn: the run of object slots
   it goes to, its kind, a byte, and its x past the slot's (2 bytes) */
static uint32_t wave_script(int number)
{
	return TABLE32(wave_scripts, (uint32_t)(number * 4));
}

/* A spawn's x past its slot's, as allocate_level_objects reads it */
static int spawn_x(uint32_t data)
{
	const unsigned word = (unsigned)LEVEL_SCRIPT_BYTE(data + 3u) << 8 | LEVEL_SCRIPT_BYTE(data + 4u);

	return (int16_t)((uint16_t)((int8_t)(word >> 6) * 2) & 0xFFFCu);
}

/* What stages 6 and 8 have due past the board's edge, and WIDE takes from the list that much earlier: the progress the
   board puts it in at and its y there, by slot */
static struct
{
	int32_t due;        /* 16.16, as the next */
	int32_t y;
} g_path_waves[WAVE_SLOT_COUNT];

static void keep_path_wave(struct wave_slot *wave, int slot)
{
	const int32_t early = (int32_t)wave->x_fixed - (int32_t)FIXED_X(WAVE_ENTRY_X);

	if (early <= 0)
		return;     /* (due on the board too: where it has it) */
	g_path_waves[slot].due = path_progress(1u) + early;
	g_path_waves[slot].y = (int32_t)wave->y_fixed;
	wave->flags = (uint8_t)((wave->flags | WAVE_ON_PATH) & ~WAVE_ACTIVE);
}

/* Puts such a wave in as soon as the camera's way to its place is known and comes to it from its own side: where that
   way takes it, across and up, to the board's place when its progress is there. Otherwise (the camera goes straight up,
   turns back or stops first) it waits for the board's moment. It went in at the board's height and the side's width
   further out whatever the way: stage 8's second Gatling gun ended below its platform, out of reach, its gate closed
   for good (a player's report, issue 4), and stage 6's rocks and men up to 96 rows off */
static void path_wave(struct wave_slot *wave, int slot)
{
	const int32_t early = g_path_waves[slot].due - path_progress(1u);
	int32_t across = early, up = 0;     /* (past its moment, as far in as the board has it) */

	if (early > 0)
	{
		const uint32_t script = wave_script((int16_t)wave->wave_number);
		const bool from_left = (LEVEL_SCRIPT_BYTE(script) & WAVE_FROM_LEFT) != 0u;

		if (!path_ahead(1u, early, &across, &up) || (from_left ? across >= 0 : across <= 0))
			return;
		/* (never under x 0, as allocate_wave_entry says) */
		if (from_left && WAVE_BOARD_X + across / 0x10000 + (LEVEL_SCRIPT_BYTE(script + 6u) ? spawn_x(script + 5u) : 0)
			< WAVE_KEPT_IN)
			return;
	}
	wave->x_fixed = (uint32_t)((int32_t)FIXED_X(WAVE_ENTRY_X) + across);
	wave->y_fixed = (uint32_t)(g_path_waves[slot].y + up);
	wave->flags = (uint8_t)((wave->flags & ~WAVE_ON_PATH) | WAVE_ACTIVE);
}

void allocate_wave_entry(uint8_t object_type, uint8_t shift_amount, uint32_t available_space, uint32_t *p_count,
	uint32_t *p_remaining_value, uint32_t *p_wave_flags, uint32_t *p_entry_table, uint32_t *p_wave_data)
{
	/* (stage 2's back list is the train's: its progress is how far the train has come, and what it puts in rides on it.
	   So a wave from the left is due by what the left side shows, and goes back by that same: it is then on its wagon
	   where 4:3 has it) */
	const bool train = stage_number == TRAIN_STAGE && object_type == WAVE_BACK_LIST;
	const int left = train ? least(screen_more_left, WAVE_BOARD_X) : screen_more_left;
	const int sides = left + screen_more_right;
	uint32_t was_free = 0;

	if (train && (LEVEL_SCRIPT_BYTE(wave_script((int16_t)SPAWN_TRIGGER(*p_wave_data)->wave >> 6)) & WAVE_FROM_LEFT))
		available_space += (uint32_t)(left - screen_more_right) << 16;
	for (int slot = 0; slot < WAVE_SLOT_COUNT; slot++)
		if (!WAVE_SLOT(WAVE_SLOTS + (uint32_t)slot * WAVE_SLOT_BYTES)->flags)
			was_free |= 1u << slot;
	original_allocate_wave_entry(object_type, shift_amount, available_space, p_count, p_remaining_value, p_wave_flags,
		p_entry_table, p_wave_data);
	for (int slot = 0; sides && slot < WAVE_SLOT_COUNT; slot++)
	{
		struct wave_slot *const wave = WAVE_SLOT(WAVE_SLOTS + (uint32_t)slot * WAVE_SLOT_BYTES);

		if (!(was_free >> slot & 1u) || !wave->flags)
			continue;
		if (climbing_stage() && object_type != WAVE_BACK_LIST)
		{
			keep_path_wave(wave, slot);
			continue;
		}
		const uint32_t script = wave_script((int16_t)wave->wave_number);

		if (!(LEVEL_SCRIPT_BYTE(script) & WAVE_FROM_LEFT))
			continue;
		/* (both sides further back, past the left side's edge, but never under x 0. The boxes the objects live in stop at
		   x 0 however wide the sides: off the train, what the board puts in at WAVE_KEPT_IN or more goes back no
		   further than that, as the ground may run a few columns before it is in: stage 2's kind 37, which falls from
		   the top and is put in 48 columns behind its slot, was taken away as it came. On the train a piece is left where
		   its wagon has it) */
		const int first = LEVEL_SCRIPT_BYTE(script + 6u) ? spawn_x(script + 5u) : 0;
		int room = (int16_t)wave->x - WAVE_TAKEN_BACK;

		if (!train && first < WAVE_KEPT_IN && WAVE_BOARD_X + first >= WAVE_KEPT_IN)
			room -= WAVE_KEPT_IN - first;
		wave->x = (uint16_t)(wave->x - least(sides, room > 0 ? room : 0));
	}
}

/* Whether a spawn finds room: as many object slots free in a row, in the run its data names, as its kind has parts
   (the program drops one that finds none). The slots found are then taken, for the spawns after it in this frame */
static bool spawn_takes_room(uint32_t data, uint64_t *taken)
{
	const unsigned run = LEVEL_SCRIPT_BYTE(data) & 0x0Fu;
	const uint8_t kind = LEVEL_SCRIPT_BYTE(data + 1u);
	int in_a_row = 0;

	/* (kind 0 is a command; these four empty their run to get in) */
	if (!kind || kind == 0x1Du || kind == 0x2Cu || kind == 0xB5u || kind == 0xBFu)
		return true;
	const int parts = PART_COUNT(object_part_counts_ADDRESS + (int8_t)kind);

	for (uint32_t at = object_slot_run_starts[run * 2u]; at < object_slot_run_ends[run * 2u]; at += OBJECT_BYTES)
	{
		const unsigned slot = (at - OBJECT_ADDRESS(0u)) / OBJECT_BYTES;  /* the runs are in the first 64 */

		in_a_row = (OBJECT(at)->flags & 1u) || (*taken >> slot & 1u) ? 0 : in_a_row + 1;
		if (in_a_row >= parts)
		{
			*taken |= ((UINT64_C(1) << parts) - 1u) << (slot + 1u - (unsigned)parts);
			return true;
		}
	}
	return false;
}

/* A wave of one spawn: a piece of the train, a barrel, something falling. One of several is left as the board has it: a spawn of
   its that finds no room is dropped, and the wave goes on */
static bool wave_comes_once(uint32_t script)
{
	return !LEVEL_SCRIPT_BYTE(script + 2u) && LEVEL_SCRIPT_BYTE(script + 3u) == 1u;
}

/* A slot kept out of a frame still goes with the train if the program would take it along (flags: the slot's, or its
   script's while it is not read yet). One that goes with the ground stays where it is on the screen: the ground runs by
   at 4 columns a frame, and what such a wave puts in is not tied to it */
static void wave_carry(struct wave_slot *wave, uint8_t flags)
{
	if (!(flags & WAVE_WITH_TRAIN))
		return;
	if (!(flags & WAVE_STILL_X))
		wave->x = (uint16_t)(wave->x - layer_b_moved_x);
	if (!(flags & WAVE_STILL_Y))
		wave->y = (uint16_t)(wave->y + layer_b_moved_y);
}

/* WIDE has more on screen at once, and for longer: the enemies come in past the wider edges and the barrels roll
   further, so a spawn can find its run of object slots full where 4:3 finds room, and the program drops it for good:
   stage 2's front railing and its kind 37 never came. On the train's stage a wave of one spawn waits in
   its slot until there is room */
void process_wave_spawn_slots(uint32_t *p_count, uint32_t *p_object_index, uint32_t *p_spawn_flags,
	uint32_t *p_object_type, uint32_t *p_wave_flags, uint32_t *p_scroll_offset, uint32_t *p_position_offset,
	uint32_t *p_data_pointer)
{
	const bool wide = stage_number == TRAIN_STAGE && (screen_more_left || screen_more_right);
	uint64_t taken = 0;     /* the object slots this frame's spawns fill */
	uint32_t held = 0;

	for (int slot = 0; slot < WAVE_SLOT_COUNT; slot++)
	{
		struct wave_slot *const wave = WAVE_SLOT(WAVE_SLOTS + (uint32_t)slot * WAVE_SLOT_BYTES);
		const bool loading = (wave->flags & WAVE_LOADING) != 0u, waited = (wave->flags & WAVE_WAITED) != 0u;
		uint32_t data = 0;      /* the spawn it may make this frame */
		bool hold = false;

		if (loading && (wave->flags & WAVE_ON_PATH))
			path_wave(wave, slot);
		if (!(wave->flags & WAVE_ACTIVE))
			continue;
		const uint32_t script = wave_script((int16_t)wave->wave_number);

		if (wide && loading)
		{
			/* (a first delay of 0 spawns as the wave is read, any other on a later frame) */
			if (!LEVEL_SCRIPT_BYTE(script + 4u))
				data = script + 5u;
		}
		else if (wide && wave->countdown == 1u)
			data = wave->data_pointer;
		if (data && !spawn_takes_room(data, &taken))
			hold = wave_comes_once(script);
		/* (a slot not read yet is not moved on its first frame, as the program does not; a read one the program moves
		   itself on the frames it steps) */
		if (hold ? !loading || waited : loading && waited)
			wave_carry(wave, loading ? LEVEL_SCRIPT_BYTE(script) : wave->flags);
		if (hold)
		{
			wave->flags = (uint8_t)((wave->flags | WAVE_WAITED) & ~WAVE_ACTIVE);
			held |= 1u << slot;
		}
		else if (waited)
			wave->flags &= (uint8_t)~WAVE_WAITED;
	}
	original_process_wave_spawn_slots(p_count, p_object_index, p_spawn_flags, p_object_type, p_wave_flags,
		p_scroll_offset, p_position_offset, p_data_pointer);
	for (int slot = 0; slot < WAVE_SLOT_COUNT; slot++)
		if (held >> slot & 1u)
			WAVE_SLOT(WAVE_SLOTS + (uint32_t)slot * WAVE_SLOT_BYTES)->flags |= WAVE_ACTIVE;
}

/* ---- checks (ssriders_console_game_headless --wide-check) ---- */

/* The columns of WIDE's sides whose tiles on the screen are not their map's (an animation's tiles count too). In a
   play where WIDE shows no more because the board's screen is not the stage's map, 1 */
int console_wide_check(char *text, size_t size)
{
	int columns[WIDE_LAYERS] = { 0, 0 };

	if (size)
		text[0] = '\0';
	if (!g_side)
	{
		for (int layer = 0; layer < WIDE_LAYERS && in_play() && game_scene == SCENE_STAGE; layer++)
		{
			const wide_map map = read_map(layer);
			int differ, cells;

			if (!shows_map(&map, &differ, &cells))
			{
				snprintf(text, size, "WIDE off in stage %d's play: %d of %d tiles of layer %c on the screen are not its map's",
					stage_number + 1, differ, cells, 'A' + layer);
				return 1;
			}
		}
		return 0;
	}
	for (int layer = 0; layer < WIDE_LAYERS; layer++)
	{
		const wide_map map = read_map(layer);
		const int view = map.position - BOARD_MAP_X;
		const int first = floor_divide(view - g_left, 8), last = floor_divide(view + SSRIDERS_VIDEO_WIDTH + g_right - 1, 8);
		const int top = map_top(&map) + 1;

		for (int column = first; column <= last && map.drawn; column++)
		{
			if (column * 8 + 8 > view && column * 8 < view + SSRIDERS_VIDEO_WIDTH)
				continue;
			for (int row = top; row < top + 29; row++)
				if (!ring_shows(&map, column, row))
				{
					columns[layer]++;
					break;
				}
		}
	}
	if (columns[0] + columns[1])
		snprintf(text, size, "WIDE %d+%d: columns of the sides that are not the map's: %d of layer A, %d of B", g_left,
			g_right, columns[0], columns[1]);
	return columns[0] + columns[1];
}

/* What the check saw at its last call */
typedef struct
{
	uint8_t life[OBJECTS];      /* 0 free, 1 in use and not drawn yet, 2 in use and drawn once */
	uint16_t code[OBJECTS];     /* the sprite code it was last drawn with */
	int left, right;            /* the sides */
} watched;

/* The objects but the players' that are drawn (flags bits 0 and 7) for the first time since they are in use
   ('appeared'), or are freed after being drawn (one that blinks does neither), on the picture's rows and in WIDE's
   sides, then and now as they pan. Those with a blank sprite are not counted. The players' shots and the enemies'
   bullets come at a gun, where its holder stands, so only their going counts. A hit's burst or a thing broken ending
   there counts too: the text says which to look at */
static int count_in_sides(watched *seen, bool appeared, const char *what, char *text, size_t size)
{
	const int left = least(g_left, seen->left), right = least(g_right, seen->right);
	int count = 0;
	size_t length = 0;

	if (size)
		text[0] = '\0';
	seen->left = g_left;
	seen->right = g_right;
	for (int index = 0; index < OBJECTS; index++)
	{
		const struct object *object = OBJECT(OBJECT_ADDRESS((uint32_t)index));
		const bool in_use = (object->flags & 1u) != 0u;
		const bool shown = (object->flags & 0x81u) == 0x81u;
		const uint8_t life = seen->life[index];
		const bool changed = appeared ? shown && life != 2u : !in_use && life == 2u;
		/* (an object taken away keeps where it was: the program's removals clear its flags) */
		const int x = (int16_t)object->x, y = (int16_t)object->y;

		seen->life[index] = (uint8_t)(shown || (in_use && life == 2u) ? 2 : in_use);
		if (shown)
			seen->code[index] = object->sprite_code;    /* (a freed object's is cleared) */
		if (!changed || (index >= PLAYER_OBJECTS_FIRST && index < PLAYER_OBJECTS_END)
			|| (appeared && ((index >= SHOT_OBJECTS_FIRST && index < SHOT_OBJECTS_END) || index >= BULLET_OBJECTS_FIRST))
			|| seen->code[index] == BLANK_SPRITE || seen->code[index] == BLANK_SPRITE_TOO
			|| y < PICTURE_TOP || y >= PICTURE_BOTTOM)
			continue;
		if ((x < SCREEN_LEFT && x >= SCREEN_LEFT - left) || (x >= SCREEN_RIGHT && x < SCREEN_RIGHT + right))
		{
			if (length < size)
				length += (size_t)snprintf(text + length, size - length,
					"%s object %d (kind %02X, sprite %04X) %s at x %04X y %04X; ", count ? "" : "WIDE:", index,
					(unsigned)object->kind, (unsigned)seen->code[index], what, (unsigned)x & 0xFFFFu, (unsigned)y & 0xFFFFu);
			count++;
		}
	}
	return count;
}

int console_wide_spawn_check(char *text, size_t size)
{
	static watched seen;

	return count_in_sides(&seen, true, "put in sight", text, size);
}

int console_wide_gone_check(char *text, size_t size)
{
	static watched seen;

	return count_in_sides(&seen, false, "gone in sight", text, size);
}
