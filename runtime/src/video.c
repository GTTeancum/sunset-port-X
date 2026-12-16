/**
 *    Name:        video.c
 *    Description: Sunset Riders' video: the K052109's three tile layers, the K053244/K053245's sprites, the
 *                 K053251's priorities and colour bases, the shadows, highlights and dimming of the palette, drawn
 *                 from the board's memories as the board shows them
 *    Version:     0.1.0
 *    Created:     07-12-2026
 *    Modified:    10-12-2026
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 *    A port's WIDE (ssriders_video_set_wide; the arcade has none) draws more columns at the sides of the board's: layers
 *    A and B and the sprites there too, the fixed layer in the board's 288 alone (set_fixed_band moves it). With none
 *    the picture is the board's, pixel for pixel, and the wider one is not kept.
 *
 *    Behavior follows MAME 0.289 pixel for pixel: konami/tmnt2.cpp's ssriders screen update and callbacks (Nicola
 *    Salmoria: tmnt2_base_state's tile callback, lgtnfght's sprite callback and screen update, ssriders' shadow mode
 *    and dimming), the K052109's, the K053244/K053245's and the K053251's (konami/k052109.cpp,
 *    konami/k053244_k053245.cpp, konami/k053251.cpp), konami_helper's layer sort, and what they use of
 *    emu/tilemap.cpp and emu/drawgfx.cpp (Aaron Giles) and of the palette (util/palette.cpp). The way to the pixels
 *    is The Simpsons' runtime/src/video.c's, whose K052109 and K053251 this file shares.
 *    tools/core/konami/reference/video/kvideo_053245.cpp builds those files into kref, whose --video-hashes these
 *    frames' hashes compare with (ports/headless --video-hashes). MAME's terms are in
 *    tools/core/konami/reference/mame/LICENSE.
 *
 *    How a frame is made, in a 384 x 264 bitmap of palette pens and one of priorities (lines 16-239 and columns
 *    16-303 shown): the background colour, then the three tile layers in the K053251's order, the one of lowest
 *    priority first, each without its pen 0 and marking the priority bitmap with 1, 2 and 4, then the sprites of the
 *    K053244's buffer, the first of each priority code from 127 down to 0: a sprite's pixel is not drawn where a
 *    sprite drawn before it was, nor over the layers its priority puts it under. A layer is a 512 x 256 map of 8 x 8
 *    tiles; the screen's pixel shows the map's pixel its scroll gives (one for the layer, or one a row, a column, or
 *    both, as the K052109's scroll control register says), all of it turned round when the screen is flipped. The
 *    K052109 keeps what each tile shows (its code, colour and flip) from when it was last marked changed, as MAME's
 *    tile maps do. A sprite is 1 to 8 x 8 cells of 16 x 16 pixels, zoomed, flipped or mirrored; its pen 15 shades
 *    what is under it when it casts a shadow, or lights it up while 1C0200's bit 4 is clear (DIMPOL: the palette's
 *    highlights, and a pen drawn later over a lit one is lit too). The pens become colours through the palette RAM
 *    (xBGR 555); a shaded pen takes 0.6 of its colour and a lit one 1 / 0.6, and the banks of 256 colours that
 *    layer A, layer B and the sprites take are dimmed by 1C0300's bits 4-6 (DIM0-DIM2) and DIMMOD, unless the
 *    K053251's register 5 is 3E.
 *
 *    The chips take the board's memories at both of the screen's VBLANK edges, as kref's reference does: the
 *    K052109 its RAM, in its order (a write marks the tiles it changes), and its scroll when VBLANK ends; the frame
 *    is drawn when VBLANK starts, from the K053244's buffer (the board model's, which the program fills through its
 *    register 6), its registers, the K053251's and the palette RAM as they are then.
 */
#include "ssriders/video.h"

#include "game/data.h"
#include "ssriders/machine.h"

#include <stdbool.h>
#include <string.h>

/* the bitmap's columns left of the raw frame's column 0 and right of its 384, for WIDE's sides */
#define BITMAP_LEFT     SSRIDERS_VIDEO_MAX_MORE
#define BITMAP_WIDTH    (BITMAP_LEFT + 384 + SSRIDERS_VIDEO_MAX_MORE)
#define BITMAP_HEIGHT   264
#define CLIP_LEFT       16
#define CLIP_RIGHT      (CLIP_LEFT + SSRIDERS_VIDEO_WIDTH - 1)
#define CLIP_TOP        SSRIDERS_VBLANK_END
#define CLIP_BOTTOM     (CLIP_TOP + SSRIDERS_VIDEO_HEIGHT - 1)
/* where the bitmap keeps the raw frame's pixel (x, y), x from -BITMAP_LEFT */
#define AT(x, y)        ((y) * BITMAP_WIDTH + BITMAP_LEFT + (x))
#define MAP_WIDTH       512
#define MAP_HEIGHT      256
#define MAP_TILES       (64 * 32)
#define COLOURS         2048            /* the palette's; the shaded ones follow them, then the highlighted */
#define COLOUR_CODES    (COLOURS / 16)  /* the colour codes of a 4-bit tile or cell */
#define TILES           (GAME_TILES_SIZE / 32)
#define SPRITE_CELLS    (GAME_SPRITES_SIZE / 128)
#define SPRITE_CODES    128             /* the K053244's priority codes (its sprites: SSRIDERS_K053245_RAM_SIZE / 8) */
#define SHADOW_FACTOR   0.6f            /* the palette's default (emu/dipalette.h) */
/* tilemap.cpp's flip sums: the visible area's x0 + x1 + 1 and y0 + y1 + 1 */
#define X_EXTENT        (CLIP_RIGHT + CLIP_LEFT + 1)
#define Y_EXTENT        (CLIP_BOTTOM + CLIP_TOP + 1)

/* the K052109's RAM: colour (attribute), then code for the fixed layer, A and B, its registers among them */
#define COLOUR_RAM      0x0000
#define CODE_RAM        0x2000
#define CODE_RAM_2      0x4000
#define TILE_RAM_END    0x1800          /* (of each 8 KB) */
#define SCROLL_Y        0x1800
#define SCROLL_X        0x1A00
#define REG_ADDRESS_MAP 0x1C00
#define REG_SCROLL      0x1C80
#define REG_BANKS_01    0x1D80
#define REG_FLIP        0x1E80
#define REG_BANKS_23    0x1F00

/* drawgfx's draw modes for a pen */
#define DRAW_NONE       0
#define DRAW_SOURCE     1
#define DRAW_SHADOW     2
#define DRAW_SHADOW_PRI 3

/* What a tile of a map shows, as the tile map last read it */
typedef struct
{
	uint16_t code;
	uint8_t colour;
	bool flip_y;
} tile_info;

typedef struct
{
	int dx;                         /* set_scrolldx (the same flipped) */
	int rows, cols;                 /* its scroll: one, a row, a column... (set_scroll_rows, set_scroll_cols) */
	int rowscroll[MAP_HEIGHT];
	int colscroll[MAP_WIDTH / 8];
	bool flipped;                   /* the tile map's flip, X and Y together */
	bool all_dirty;
	bool dirty[MAP_TILES];
	tile_info tiles[MAP_TILES];
} layer;

/* A rectangle of the bitmap, its edges included (MAME's rectangle) */
typedef struct
{
	int left, right, top, bottom;
} clip_rect;

/* the screen, and WIDE's sides of it */
static clip_rect g_visible = { CLIP_LEFT, CLIP_RIGHT, CLIP_TOP, CLIP_BOTTOM };

/* WIDE: the columns of the frame being drawn at each side and the band of the fixed layer, as the next frame will
   have them (g_next_), and the wider picture, which its width and left side go with */
static int g_left, g_right, g_next_left, g_next_right;
static int g_band_dx, g_band_rows, g_next_band_dx, g_next_band_rows;
static uint32_t g_wide[SSRIDERS_VIDEO_MAX_WIDTH * SSRIDERS_VIDEO_HEIGHT];
static int g_wide_width = SSRIDERS_VIDEO_WIDTH, g_wide_left;

/* the K052109: its RAM as the chip has it (the board's, at the last VBLANK edge) and the registers it keeps */
static uint8_t g_tile_ram[SSRIDERS_TILE_RAM_SIZE];
static uint8_t g_address_map;
static uint8_t g_scroll_control;
static uint8_t g_tile_flip;
static uint8_t g_char_rom_bank[4];
static layer g_layers[3];

/* tmnt2.cpp's: the layers' colour bases (they last drew with), the sprites' and the layers' sorted priorities */
static int g_layer_colour_base[3];
static int g_sprite_colour_base;
static int g_layer_priority[3];

static uint16_t g_bitmap[BITMAP_HEIGHT * BITMAP_WIDTH];
static uint8_t g_priority[BITMAP_HEIGHT * BITMAP_WIDTH];
static uint32_t g_pens[3 * COLOURS];
/* the shadow table the sprites draw with: what a pen of the palette's adds to be shaded (COLOURS) or lit (2 *
   COLOURS), the palette's shadow mode */
static int g_shade;

/* The palette RAM's colours and the banks' contrasts the pens were last made from (none made yet: g_made false) */
static uint16_t g_palette_raw[COLOURS];
static float g_bank_contrast[COLOURS / 256];
static bool g_made;

#if defined(SSRIDERS_XBOX_FIXED_VIDEO) && !defined(SSRIDERS_XBOX_REFERENCE_VIDEO)
/* Sprite and tile banks are immutable after the Xbox loads the game. Cache
   unpacked 4-bit pens only (not palette, shadows, priority, or scroll state).
   Tags are code+1 so clearing them on video reset also handles replaced assets. */
typedef struct
{
	uint32_t rows[8];
	uint16_t tag;
	bool empty;
} xbox_tile_decode;

typedef struct
{
	uint64_t rows[16];
	uint16_t tag;
} xbox_cell_decode;

static xbox_tile_decode g_xbox_tile_decode[512];
static xbox_cell_decode g_xbox_cell_decode[256];
#define XBOX_RENDER_PREP
#endif


static void mark_tile(int map, int index)
{
	g_layers[map].dirty[index] = true;
}

static void mark_all(int map)
{
	g_layers[map].all_dirty = true;
}

/* k052109.cpp's tileflip_reset: the tile maps' flip (a change marks them all) */
static void flip_reset(void)
{
	const bool flipped = (g_tile_flip & 0x01) != 0;

	for (int map = 0; map < 3; map++)
		if (g_layers[map].flipped != flipped)
		{
			g_layers[map].flipped = flipped;
			mark_all(map);
		}
}

/* k052109.cpp's write, for what the drawing uses: the tiles a write changes, the address map, the scroll
   control, the ROM banks and the flips */
static void tile_chip_write(int offset, uint8_t data)
{
	g_tile_ram[offset] = data;
	if ((offset & 0x1FFF) < TILE_RAM_END)
		mark_tile((offset & 0x1800) >> 11, offset & 0x7FF);
	else if (offset == REG_ADDRESS_MAP)
		g_address_map = data;
	else if (offset == REG_SCROLL)
		g_scroll_control = data;
	else if (offset == REG_BANKS_01 || offset == REG_BANKS_23)
	{
		const int first = offset == REG_BANKS_01 ? 0 : 2;
		int dirty = 0;

		if (g_char_rom_bank[first] != (data & 0x0F))
			dirty |= 1;
		if (g_char_rom_bank[first + 1] != ((data >> 4) & 0x0F))
			dirty |= 2;
		if (dirty)
		{
			g_char_rom_bank[first] = data & 0x0F;
			g_char_rom_bank[first + 1] = (data >> 4) & 0x0F;
			/* the tiles whose colour picks a bank that changed */
			for (int index = 0; index < TILE_RAM_END; index++)
			{
				const int bank = (g_tile_ram[index] & 0x0C) >> 2;

				if ((bank == first && (dirty & 1)) || (bank == first + 1 && (dirty & 2)))
					mark_tile((index & 0x1800) >> 11, index & 0x7FF);
			}
		}
	}
	else if (offset == REG_FLIP)
	{
		if ((g_tile_flip & 0x06) != (data & 0x06))
			for (int map = 0; map < 3; map++)
				mark_all(map);
		g_tile_flip = data & 0x07;
		flip_reset();
	}
}

/* The board's tile RAM into the K052109: what the program wrote since it last took it (kref's video takes it the
   same way). The sprites, the K053244's and the K053251's registers and the palette are read from the board when
   the frame is drawn: nothing of them changes what the chips keep */
static void load_chips(void)
{
	/* (the writes in the RAM's order; a stretch nothing wrote to is passed at once) */
	_Static_assert(SSRIDERS_TILE_RAM_SIZE % 64 == 0, "chip RAM blocks");
#ifdef XBOX_RENDER_PREP
	/* Compare bytes exactly, then process reported writes in ascending order. */
	for (int base = 0; base < SSRIDERS_TILE_RAM_SIZE; base += 8)
	{
		unsigned same;
		__asm__ volatile("movq %1, %%mm0; pcmpeqb %2, %%mm0; pmovmskb %%mm0, %0"
			: "=r"(same) : "m"(*(const uint64_t *)&g_tile_ram[base]),
			  "m"(*(const uint64_t *)&ssriders_board.tile_ram[base]) : "mm0");
		unsigned changed = same ^ 255u;
		while (changed)
		{
			const int offset = base + __builtin_ctz(changed);
			tile_chip_write(offset, ssriders_board.tile_ram[offset]);
			changed &= changed - 1;
		}
	}
	__asm__ volatile("emms");
#else
	for (int stretch = 0; stretch < SSRIDERS_TILE_RAM_SIZE; stretch += 64)
		if (memcmp(&g_tile_ram[stretch], &ssriders_board.tile_ram[stretch], 64) != 0)
			for (int offset = stretch; offset < stretch + 64; offset++)
				if (g_tile_ram[offset] != ssriders_board.tile_ram[offset])
					tile_chip_write(offset, ssriders_board.tile_ram[offset]);
#endif
}

void ssriders_video_reset(void)
{
#ifdef XBOX_RENDER_PREP
	memset(g_xbox_tile_decode, 0, sizeof(g_xbox_tile_decode));
	memset(g_xbox_cell_decode, 0, sizeof(g_xbox_cell_decode));
#endif
	memset(g_tile_ram, 0, sizeof(g_tile_ram));
	g_address_map = g_scroll_control = g_tile_flip = 0;
	memset(g_char_rom_bank, 0, sizeof(g_char_rom_bank));
	memset(g_layers, 0, sizeof(g_layers));
	g_layers[0].dx = -96;
	g_layers[1].dx = -90;
	g_layers[2].dx = -90;
	for (int map = 0; map < 3; map++)
	{
		g_layers[map].rows = g_layers[map].cols = 1;
		g_layers[map].all_dirty = true;
	}
	memset(g_layer_colour_base, 0, sizeof(g_layer_colour_base));
	g_sprite_colour_base = 0;
	memset(g_layer_priority, 0, sizeof(g_layer_priority));
	g_shade = COLOURS;
	memset(g_palette_raw, 0, sizeof(g_palette_raw));
	g_made = false;
	g_left = g_right = g_next_left = g_next_right = 0;
	g_band_dx = g_band_rows = g_next_band_dx = g_next_band_rows = 0;
	g_visible = (clip_rect){ CLIP_LEFT, CLIP_RIGHT, CLIP_TOP, CLIP_BOTTOM };
	g_wide_width = SSRIDERS_VIDEO_WIDTH;
	g_wide_left = 0;
}

/* k052109.cpp's update_scroll, for layers A and B */
static void update_scroll(void)
{
	static const int rows_table[4] = { 1, 1, 32, 256 };

	for (int map = 0; map < 2; map++)
	{
		const int control = (g_scroll_control >> (map * 3)) & 7;
		const int rows = rows_table[control & 3];
		const int cols = (control & 4) ? 64 : 1;
		const uint8_t *scroll_y = &g_tile_ram[SCROLL_Y | (map ? 0x2000 : 0)];
		const uint8_t *scroll_x = &g_tile_ram[SCROLL_X | (map ? 0x2000 : 0)];
		layer *target = &g_layers[map + 1];

		if (rows == 1 && cols == 1)
		{
			target->rows = target->cols = 1;
			target->rowscroll[0] = scroll_x[0] + 256 * scroll_x[1];
			target->colscroll[0] = scroll_y[12];
		}
		else if (cols == 1)
		{
			const int y = scroll_y[12];
			const int mask = rows == 256 ? 0xFF : 0xF8;

			target->rows = 256;
			target->cols = 1;
			target->colscroll[0] = y;
			for (int offset = 0; offset < 256; offset++)
				target->rowscroll[(offset + y) & 0xFF] = scroll_x[2 * (offset & mask)] + 256 * scroll_x[2 * (offset & mask) + 1];
		}
		else if (rows == 1)
		{
			const int x = scroll_x[0] + 256 * scroll_x[1];

			target->rows = 1;
			target->cols = 64;
			target->rowscroll[0] = x;
			for (int offset = 0; offset < 64; offset++)
				target->colscroll[(offset + x / 8) & 0x3F] = scroll_y[offset];
		}
		else
		{
			const int step = rows == 256 ? 2 : 16;

			target->rows = rows;
			target->cols = 64;
			for (int offset = 0; offset < rows; offset++)
				target->rowscroll[offset] = scroll_x[step * offset] + 256 * scroll_x[step * offset + 1];
			for (int offset = 0; offset < 64; offset++)
				target->colscroll[offset] = scroll_y[offset];
		}
	}
}

/* k052109.cpp's get_tile_info with tmnt2.cpp's tile callback (tmnt2_base_state's): what tile 'index' of map 'map'
   shows now. The callback sets no flip X; the colour's bit 1 flips the tile in Y when the K052109's flip register
   lets it (bit 2) */
static tile_info read_tile(int map, int index)
{
	const int place = map * 0x800 + index;
	int code = g_tile_ram[CODE_RAM + place] + 256 * g_tile_ram[CODE_RAM_2 + place];
	int colour = g_tile_ram[COLOUR_RAM + place];
	int bank = g_char_rom_bank[(colour & 0x0C) >> 2];
	tile_info info;

	if (!(g_address_map & 0x40))
		colour = (colour & 0xF3) | ((bank & 0x03) << 2);
	bank >>= 2;
	info.flip_y = (colour & 0x02) && (g_tile_flip & 0x04);
	code |= ((colour & 0x03) << 8) | ((colour & 0x10) << 6) | ((colour & 0x0C) << 9) | (bank << 13);
	colour = g_layer_colour_base[map] + ((colour & 0xE0) >> 5);
	info.code = (uint16_t)(code % TILES);
	info.colour = (uint8_t)(colour % COLOUR_CODES);
	return info;
}

/* tilemap.cpp's pixmap_update: the tiles marked changed read again */
static void update_tiles(int map)
{
	layer *target = &g_layers[map];

	if (target->all_dirty)
	{
		for (int index = 0; index < MAP_TILES; index++)
			target->dirty[index] = true;
		target->all_dirty = false;
	}
	for (int index = 0; index < MAP_TILES; index++)
		if (target->dirty[index])
		{
			target->tiles[index] = read_tile(map, index);
			target->dirty[index] = false;
		}
}

/* tilemap.cpp's effective_rowscroll and effective_colscroll: where the map's pixmap starts on the screen */
static int effective_rowscroll(const layer *map, int index, bool flipped)
{
	int value;

	if (flipped)
		index = map->rows - 1 - index;
	value = flipped ? X_EXTENT - MAP_WIDTH - (map->dx - map->rowscroll[index]) : map->dx - map->rowscroll[index];
	return value < 0 ? MAP_WIDTH - (-value) % MAP_WIDTH : value % MAP_WIDTH;
}

static int effective_colscroll(const layer *map, int index, bool flipped)
{
	int value;

	if (flipped)
		index = map->cols - 1 - index;
	value = flipped ? Y_EXTENT - MAP_HEIGHT - (0 - map->colscroll[index]) : 0 - map->colscroll[index];
	return value < 0 ? MAP_HEIGHT - (-value) % MAP_HEIGHT : value % MAP_HEIGHT;
}

static int wrap(int value, int size)
{
	value %= size;
	return value < 0 ? value + size : value;
}

/* A byte of a row of 8 pixels (a plane's: its bit 7 the leftmost pixel) with each pixel's bit at the bottom of a
   nibble, column c's at bit 4c */
#define SPREAD_BIT(byte, column)    ((uint32_t)(((byte) >> (7 - (column))) & 1) << (4 * (column)))
#define SPREAD(byte)                (SPREAD_BIT(byte, 0) | SPREAD_BIT(byte, 1) | SPREAD_BIT(byte, 2) | SPREAD_BIT(byte, 3) \
	| SPREAD_BIT(byte, 4) | SPREAD_BIT(byte, 5) | SPREAD_BIT(byte, 6) | SPREAD_BIT(byte, 7))
#define SPREAD_4(byte)              SPREAD(byte), SPREAD((byte) + 1), SPREAD((byte) + 2), SPREAD((byte) + 3)
#define SPREAD_16(byte)             SPREAD_4(byte), SPREAD_4((byte) + 4), SPREAD_4((byte) + 8), SPREAD_4((byte) + 12)
#define SPREAD_64(byte)             SPREAD_16(byte), SPREAD_16((byte) + 16), SPREAD_16((byte) + 32), SPREAD_16((byte) + 48)
static const uint32_t k_spread[256] = { SPREAD_64(0), SPREAD_64(64), SPREAD_64(128), SPREAD_64(192) };

/* The eight pens of a row of 8 pixels in four bytes, a plane each, the last the pens' bit 3 (the K052109's and the
   K053244's layouts: planes 24, 16, 8, 0), column c's in bits 4c to 4c + 3 */
static inline uint32_t planes_row(const uint8_t *data)
{
	if (!(data[0] | data[1] | data[2] | data[3]))
		return 0;    /* (an empty row, as most of a layer over the others are) */
	return k_spread[data[0]] | k_spread[data[1]] << 1 | k_spread[data[2]] << 2 | k_spread[data[3]] << 3;
}

/* The eight pens of a row of a tile (four bytes a row) */
static inline uint32_t tile_row(int code, int row)
{
	return planes_row(&game_tiles[(size_t)code * 32u + (size_t)row * 4u]);
}

/* (whether none of a row's eight pens is 0) */
#define NO_PEN_0(pens)  ((((pens) | (pens) >> 1 | (pens) >> 2 | (pens) >> 3) & 0x11111111u) == 0x11111111u)

#ifdef XBOX_RENDER_PREP
/* Uniform scroll usually draws the whole tile. Decode its rows on the
   first use only; the mixed-scroll path still reads single rows. */
static inline const xbox_tile_decode *xbox_tile(int code)
{
	xbox_tile_decode *entry = &g_xbox_tile_decode[(code ^ (code >> 9)) & 511];

	if (entry->tag != code + 1)
	{
		uint32_t any = 0;

		for (int row = 0; row < 8; ++row)
		{
			entry->rows[row] = tile_row(code, row);
			any |= entry->rows[row];
		}
		entry->empty = !any;
		entry->tag = (uint16_t)(code + 1);
	}
	return entry;
}
#else
/* (whether a tile shows nothing: its eight rows empty) */
static inline bool tile_empty(int code)
{
	uint64_t rows[4];

	memcpy(rows, &game_tiles[(size_t)code * 32u], sizeof(rows));
	return !(rows[0] | rows[1] | rows[2] | rows[3]);
}
#endif

/* A run of a tile row's pixels over a line of the bitmap, without its pen 0, marked 'priority' in the priority
   bitmap: 'run' pixels from 'line' and 'line_priority' on, the row's columns from 'column' on (to the right, or to
   the left when flipped: a run of 8 not flipped is the whole row, from its column 0), in colour 'colour' (its first
   pen's place in the palette) */
static inline void draw_tile_run(uint16_t *line, uint8_t *line_priority, int run, uint32_t pens, int column, bool flipped,
	int colour, uint8_t priority)
{
	if (run == 8 && !flipped && NO_PEN_0(pens))
	{
		/* (a whole row with no pen 0, as most of a background's are: its eight pixels at once) */
		uint64_t under;

		for (int index = 0; index < 8; index++)
			line[index] = (uint16_t)(colour + (int)((pens >> (4 * index)) & 15));
		memcpy(&under, line_priority, sizeof(under));
		under |= priority * 0x0101010101010101ull;
		memcpy(line_priority, &under, sizeof(under));
		return;
	}
	for (int index = 0; index < run; index++, column += flipped ? -1 : 1)
	{
		const unsigned pen = (pens >> (4 * column)) & 15;

		if (pen)
		{
			line[index] = (uint16_t)(colour + (int)pen);
			line_priority[index] |= priority;
		}
	}
}

/* k052109's tilemap_draw as tmnt2.cpp calls it: the map 'map' over the bitmap without its pen 0, its pixels
   marked 'priority' in the priority bitmap. Inside 'window', whose column x shows what the screen's column x - 'shift'
   does (0 but for the fixed layer's band, WIDE) */
static void draw_layer(int map, uint8_t priority, const clip_rect *window, int shift)
{
	const layer *scroll = &g_layers[map];
	const bool flipped = scroll->flipped;
	int rowscroll[MAP_HEIGHT], colscroll[MAP_WIDTH / 8];
	bool same_rows = true, same_cols = true;
	int rows, cols;

	update_tiles(map);
	for (int index = 0; index < scroll->rows; index++)
	{
		rowscroll[index] = effective_rowscroll(scroll, index, flipped);
		same_rows = same_rows && rowscroll[index] == rowscroll[0];
	}
	for (int index = 0; index < scroll->cols; index++)
	{
		colscroll[index] = effective_colscroll(scroll, index, flipped);
		same_cols = same_cols && colscroll[index] == colscroll[0];
	}
	/* (k052109's tile_blitter takes the scroll of both rows and columns; else tilemap.cpp, which treats a
	   scroll whose rows, or columns, are all the same as one) */
	const bool mixed = scroll->rows > 1 && scroll->cols > 1;
	rows = same_rows ? 1 : scroll->rows;
	cols = same_cols ? 1 : scroll->cols;

	/* px and py are the map's pixel a screen pixel shows, before the flip turns the map round; a run is a line's
	   pixels of one tile, from px to the end of the tile or of the columns drawn */
	if (!mixed && rows == 1 && cols == 1)
	{
		/* One scroll for the whole layer, as nearly every frame has: a tile at a time, its lines one after another,
		   and a tile that shows nothing passed at once */
		const int px_first = wrap(window->left - shift - rowscroll[0], MAP_WIDTH);
		int lines, run;

		for (int y = window->top; y <= window->bottom; y += lines)
		{
			const int py = wrap(y - colscroll[0], MAP_HEIGHT);

			lines = 8 - (py & 7);    /* (to the end of the row of tiles) */
			if (lines > window->bottom - y + 1)
				lines = window->bottom - y + 1;
			for (int x = window->left, px = px_first; x <= window->right; x += run, px = (px + run) & (MAP_WIDTH - 1))
			{
				const int map_x = flipped ? MAP_WIDTH - 1 - px : px, map_y = flipped ? MAP_HEIGHT - 1 - py : py;
				const int cell = (map_y >> 3) * 64 + (map_x >> 3);
				const tile_info *info = &scroll->tiles[cell];

				run = 8 - (px & 7);
				if (run > window->right - x + 1)
					run = window->right - x + 1;
#ifdef XBOX_RENDER_PREP
				const xbox_tile_decode *decoded = xbox_tile(info->code);
				if (decoded->empty)
#else
				if (tile_empty(info->code))
#endif
					continue;
				for (int index = 0; index < lines; index++)
				{
					/* (the line's row of the tile: the map's rows go up the screen when flipped) */
					const int row = (flipped ? map_y - index : map_y + index) & 7;
#ifdef XBOX_RENDER_PREP
					const uint32_t pens = decoded->rows[info->flip_y ? 7 - row : row];
#else
					const uint32_t pens = tile_row(info->code, info->flip_y ? 7 - row : row);
#endif

					if (pens)
						draw_tile_run(&g_bitmap[AT(x, y + index)], &g_priority[AT(x, y + index)],
							run, pens, map_x & 7, flipped, info->colour * 16, priority);
				}
			}
		}
		return;
	}

	/* A scroll by rows, by columns or both: a line at a time (a line's scroll is one, and a column of the map has
	   one too) */
	for (int y = window->top; y <= window->bottom; y++)
	{
		int line_scroll = rowscroll[0], line_py = 0, start_x = 0, run;

		if (mixed)
		{
			const int band = y / (MAP_HEIGHT / scroll->rows);

			line_scroll = rowscroll[band];
			start_x = scroll->rowscroll[flipped ? scroll->rows - 1 - band : band] & ~7;
			if (!flipped)
				start_x = -start_x;
		}
		else if (cols == 1)
		{
			line_py = wrap(y - colscroll[0], MAP_HEIGHT);
			line_scroll = rowscroll[line_py / (MAP_HEIGHT / rows)];
		}
		for (int x = window->left, px = wrap(window->left - shift - line_scroll, MAP_WIDTH); x <= window->right;
			x += run, px = (px + run) & (MAP_WIDTH - 1))
		{
			int py = line_py;

			run = 8 - (px & 7);
			if (run > window->right - x + 1)
				run = window->right - x + 1;
			if (mixed)
				py = wrap(y - colscroll[((start_x + (px & ~7)) >> 3) & 0x3F], MAP_HEIGHT);
			else if (cols != 1)
				py = wrap(y - colscroll[px / (MAP_WIDTH / cols)], MAP_HEIGHT);

			const int map_x = flipped ? MAP_WIDTH - 1 - px : px, map_y = flipped ? MAP_HEIGHT - 1 - py : py;
			const int cell = (map_y >> 3) * 64 + (map_x >> 3);
			const tile_info *info = &scroll->tiles[cell];
			const uint32_t pens = tile_row(info->code, info->flip_y ? 7 - (map_y & 7) : map_y & 7);

			if (pens)
				draw_tile_run(&g_bitmap[AT(x, y)], &g_priority[AT(x, y)], run, pens, map_x & 7,
					flipped, info->colour * 16, priority);
		}
	}
}

/* The fixed layer: the screen's columns, its band's rows moved with WIDE (set_fixed_band) */
static void draw_fixed_layer(uint8_t priority)
{
	const clip_rect band = { CLIP_LEFT + g_band_dx, CLIP_RIGHT + g_band_dx, CLIP_TOP, CLIP_TOP + g_band_rows - 1 };
	const clip_rect rest = { CLIP_LEFT, CLIP_RIGHT, CLIP_TOP + g_band_rows, CLIP_BOTTOM };

	if (band.top <= band.bottom)
		draw_layer(0, priority, &band, g_band_dx);
	if (rest.top <= rest.bottom)
		draw_layer(0, priority, &rest, 0);
}

/* The sixteen pens of a row of a 16 x 16 sprite cell (the K053244's sprite layout: 128 bytes a cell, rows 0-7 of
   its left half four bytes each from byte 0 and of its right half from byte 32, rows 8-15 from bytes 64 and 96),
   column c's in bits 4c to 4c + 3 */
static uint64_t cell_row(int code, int y)
{
	const uint8_t *data = &game_sprites[(size_t)code * 128u + ((y & 8) ? 64u : 0u) + (size_t)(y & 7) * 4u];

	return (uint64_t)planes_row(data) | (uint64_t)planes_row(data + 32) << 32;
}

#ifdef XBOX_RENDER_PREP
static inline const xbox_cell_decode *xbox_cell(int code)
{
	xbox_cell_decode *entry = &g_xbox_cell_decode[(code ^ (code >> 8)) & 255];

	if (entry->tag != code + 1)
	{
		for (int row = 0; row < 16; ++row)
			entry->rows[row] = cell_row(code, row);
		entry->tag = (uint16_t)(code + 1);
	}
	return entry;
}
#endif

/* drawgfx's PIXEL_OP_REBASE_TRANSTABLE16_PRIORITY: a pixel of a cell over the bitmap, by the pen's draw mode
   (never pen 0, which draws nothing), unless the priority bitmap says something nearer is there; the shadow table
   is the palette's shadow mode's (g_shade) */
static inline void cell_pen(uint16_t *destination, uint8_t *priority, int pen, int colour, uint32_t mask,
	const uint8_t *modes)
{
	const int mode = modes[pen];
	const uint8_t under = *priority;

	if (mode == DRAW_SOURCE)
	{
		if (((1u << (under & 0x1F)) & mask) == 0)
		{
			const int value = colour + pen;

			if ((under & 0xC0) == (DRAW_SHADOW_PRI << 6))
				*destination = (uint16_t)((uint16_t)value < COLOURS ? value + g_shade : value);
			else
				*destination = (uint16_t)value;
		}
		*priority = 31;
	}
	else if ((under & 0x80) == 0 && ((1u << (under & 0x1F)) & mask) == 0)
	{
		/* (the shadow table: a pen of the palette to its shaded or lit one, the others kept) */
		if (*destination < COLOURS)
			*destination = (uint16_t)(*destination + g_shade);
		*priority = (uint8_t)(under | (mode << 6));
	}
}

/* drawgfx's prio_transtable: a cell at its size, inside 'clip' */
static void draw_cell(int code, int colour, bool flip_x, bool flip_y, int left, int top, uint32_t mask, const uint8_t *modes,
	const clip_rect *clip)
{
	int right = left + 15, bottom = top + 15, source_x = 0, source_y = 0;

	if (clip->left > clip->right || clip->top > clip->bottom)
		return;
	if (left > clip->right || right < clip->left || top > clip->bottom || bottom < clip->top)
		return;
	if (left < clip->left)
	{
		source_x = clip->left - left;
		left = clip->left;
	}
	if (right > clip->right)
		right = clip->right;
	if (top < clip->top)
	{
		source_y = clip->top - top;
		top = clip->top;
	}
	if (bottom > clip->bottom)
		bottom = clip->bottom;
	if (flip_x)
		source_x = 15 - source_x;
	if (flip_y)
		source_y = 15 - source_y;
	mask |= 1u << 31;
	colour = 16 * (colour % COLOUR_CODES);
	code %= SPRITE_CELLS;
#ifdef XBOX_RENDER_PREP
	const xbox_cell_decode *decoded = xbox_cell(code);
#endif
	for (int y = top; y <= bottom; y++, source_y += flip_y ? -1 : 1)
	{
#ifdef XBOX_RENDER_PREP
		const uint64_t pens = decoded->rows[source_y];
#else
		const uint64_t pens = cell_row(code, source_y);
#endif
		uint16_t *line = &g_bitmap[AT(left, y)];
		uint8_t *line_priority = &g_priority[AT(left, y)];

		if (!pens)
			continue;
		for (int x = 0, sx = source_x; x <= right - left; x++, sx += flip_x ? -1 : 1)
		{
			const int pen = (int)(pens >> (4 * sx)) & 15;

			if (pen)
				cell_pen(&line[x], &line_priority[x], pen, colour, mask, modes);
		}
	}
}

/* drawgfx's prio_zoom_transtable: a cell scaled (16.16 scales), at its size when they are 1, inside 'clip' */
static void draw_cell_zoomed(int code, int colour, bool flip_x, bool flip_y, int left, int top, uint32_t scale_x,
	uint32_t scale_y, uint32_t mask, const uint8_t *modes, const clip_rect *clip)
{
	if (scale_x == 0x10000 && scale_y == 0x10000)
	{
		draw_cell(code, colour, flip_x, flip_y, left, top, mask, modes, clip);
		return;
	}
	if (clip->left > clip->right || clip->top > clip->bottom)
		return;
	mask |= 1u << 31;
	colour = 16 * (colour % COLOUR_CODES);
	code %= SPRITE_CELLS;

	const uint32_t width = (scale_x * 16 + 0x8000) >> 16;
	const uint32_t height = (scale_y * 16 + 0x8000) >> 16;
	int32_t dx, dy, right, bottom, source_x = 0, source_y = 0;

	if (width < 1 || height < 1)
		return;
	dx = (16 << 16) / (int32_t)width;
	dy = (16 << 16) / (int32_t)height;
	right = left + (int32_t)width - 1;
	if (left > clip->right || right < clip->left)
		return;
	if (left < clip->left)
	{
		source_x = (clip->left - left) * dx;
		left = clip->left;
	}
	if (right > clip->right)
		right = clip->right;
	bottom = top + (int32_t)height - 1;
	if (top > clip->bottom || bottom < clip->top)
		return;
	if (top < clip->top)
	{
		source_y = (clip->top - top) * dy;
		top = clip->top;
	}
	if (bottom > clip->bottom)
		bottom = clip->bottom;
	if (flip_x)
	{
		source_x = (int32_t)(width - 1) * dx - source_x;
		dx = -dx;
	}
	if (flip_y)
	{
		source_y = (int32_t)(height - 1) * dy - source_y;
		dy = -dy;
	}
#ifdef XBOX_RENDER_PREP
	const xbox_cell_decode *decoded = xbox_cell(code);
#endif
	for (int y = top; y <= bottom; y++, source_y += dy)
	{
#ifdef XBOX_RENDER_PREP
		const uint64_t pens = decoded->rows[source_y >> 16];
#else
		const uint64_t pens = cell_row(code, source_y >> 16);
#endif
		uint16_t *line = &g_bitmap[AT(left, y)];
		uint8_t *line_priority = &g_priority[AT(left, y)];
		int32_t sx = source_x;

		if (!pens)
			continue;
		for (int x = 0; x <= right - left; x++, sx += dx)
		{
			const int pen = (int)(pens >> (4 * (sx >> 16))) & 15;

			if (pen)
				cell_pen(&line[x], &line_priority[x], pen, colour, mask, modes);
		}
	}
}

/* Whether the sprite is one of a row of the same sprite, side by side at its own width, that goes all round the 512
   pixels the board's layers repeat in: the sky behind stage 2's ride, four of 128. Past those 512 pixels, where
   WIDE's sides may reach, the row goes on */
static bool row_of_sprites(const uint16_t *buffer, const int *sorted, const uint16_t *sprite)
{
	const int width = 16 << ((sprite[0] >> 8) & 3);
	unsigned places = 0;

	if (width < 64 || sprite[4] != 0x40 || (!(sprite[0] & 0x4000) && sprite[5] != 0x40))
		return false;
	for (int priority_code = 0; priority_code < SPRITE_CODES; priority_code++)
	{
		const uint16_t *other = &buffer[sorted[priority_code] < 0 ? 0 : sorted[priority_code]];
		const int away = (other[3] - sprite[3]) & 511;

		/* (the same size and flips, code, height, zoom and attributes) */
		if (sorted[priority_code] >= 0 && (other[0] & 0x7F00) == (sprite[0] & 0x7F00) && other[1] == sprite[1]
			&& other[2] == sprite[2] && other[4] == sprite[4] && other[6] == sprite[6] && away % width == 0)
			places |= 1u << (away / width);
	}
	return places == (1u << (512 / width)) - 1u;
}

/* k053244_device::sprites_draw, with tmnt2.cpp's sprite callback (lgtnfght's), its Z rejection (0: a sprite other
   than the first whose priority code is 0 is not drawn) and no offsets: the sprites of the K053244's buffer, the
   first of each priority code, from code 127 down to 0 */
static void draw_sprites(bool highlights)
{
	const uint16_t *buffer = ssriders_board.k053245_buffer;
	const uint8_t *registers = ssriders_board.k053244;
	const bool flip_screen_x = (registers[5] & 0x01) != 0;
	const bool flip_screen_y = (registers[5] & 0x02) != 0;
	const int offset_x = (registers[0] << 8) | registers[1];
	const int offset_y = (registers[2] << 8) | registers[3];
	/* (the high priority shadows: tmnt2.cpp's ssriders lights up with them, never shades) */
	const uint8_t shadow_mode = highlights ? DRAW_SHADOW_PRI : DRAW_SHADOW;
	int sorted[SPRITE_CODES];
	uint8_t modes[16];

	memset(modes, DRAW_SOURCE, sizeof(modes));
	modes[0] = DRAW_NONE;
	for (int code = 0; code < SPRITE_CODES; code++)
		sorted[code] = -1;
	for (int offset = 0; offset < SSRIDERS_K053245_RAM_SIZE; offset += 8)
	{
		const int code = buffer[offset];

		if (!(code & 0x8000) || (offset && (code & 0x7F) == 0))
			continue;
		if (sorted[code & 0x7F] == -1)
			sorted[code & 0x7F] = offset;
	}

	for (int priority_code = SPRITE_CODES - 1; priority_code >= 0; priority_code--)
	{
		const int offset = sorted[priority_code];

		if (offset == -1)
			continue;

		const uint16_t *sprite = &buffer[offset];
		/* (the code's bits 1-4 put the cells of the chip's order into rows of 8) */
		const int raw = sprite[1];
		const int code = (raw & 0xFFE1) + ((raw & 0x0010) >> 2) + ((raw & 0x0008) << 1) + ((raw & 0x0004) >> 1)
			+ ((raw & 0x0002) << 2);
		const int attributes = sprite[6] & 0x00FF;
		/* the sprite callback: the priority among the layers and the colour */
		const int priority = 0x20 | ((attributes & 0x60) >> 2);
		const int colour = g_sprite_colour_base + (attributes & 0x1F);
		uint32_t mask;

		if (priority <= g_layer_priority[2])
			mask = 0;
		else if (priority <= g_layer_priority[1])
			mask = 0xF0;
		else if (priority <= g_layer_priority[0])
			mask = 0xF0 | 0xCC;
		else
			mask = 0xF0 | 0xCC | 0xAA;

		const int size = (sprite[0] & 0x0F00) >> 8;
		const int width = 1 << (size & 0x03), height = 1 << ((size >> 2) & 0x03);
		/* the zooms: 0x40 the cell's size, less bigger, more smaller (a 16.16 step of 0x10000 at 0x40) */
		int zoom_y = sprite[4], zoom_x;

		if (zoom_y > 0x2000)
			continue;
		zoom_y = zoom_y ? (0x400000 + zoom_y / 2) / zoom_y : 2 * 0x400000;
		if ((sprite[0] & 0x4000) == 0)
		{
			zoom_x = sprite[5];
			if (zoom_x > 0x2000)
				continue;
			zoom_x = zoom_x ? (0x400000 + zoom_x / 2) / zoom_x : 2 * 0x400000;
		}
		else
			zoom_x = zoom_y;

		int ox = sprite[3] + offset_x - 96, oy = sprite[2];
		bool flip_x = (sprite[0] & 0x1000) != 0, flip_y = (sprite[0] & 0x2000) != 0;
		const bool mirror_x = (sprite[6] & 0x0100) != 0, mirror_y = (sprite[6] & 0x0200) != 0;
		const bool shadow = (sprite[6] & 0x0080) != 0;

		if (mirror_x)
			flip_x = false;
		if (flip_screen_x)
		{
			ox = 320 - ox;
			if (!mirror_x)
				flip_x = !flip_x;
		}
		if (flip_screen_y)
		{
			oy = -oy;
			if (!mirror_y)
				flip_y = !flip_y;
		}
		ox = (ox + 0x5D) & 0x3FF;
		if (ox >= 768)
			ox -= 1024;
		oy = (-(oy + offset_y + 0x07)) & 0x3FF;
		if (oy >= 640)
			oy -= 1024;

		/* (WIDE: a row of the same sprite round the board's 512 pixels goes on past them: its copies show in the
		   sides only) */
		const int reach = (g_left || g_right) && row_of_sprites(buffer, sorted, sprite) ? 512 : 0;

		/* at most 1024 x 512 around the sprite's place */
		clip_rect clip = { ox - 0x200 - reach, ox + 0x1FF + reach, oy - 0x100, oy + 0xFF };

		if (clip.left < g_visible.left)
			clip.left = g_visible.left;
		if (clip.right > g_visible.right)
			clip.right = g_visible.right;
		if (clip.top < g_visible.top)
			clip.top = g_visible.top;
		if (clip.bottom > g_visible.bottom)
			clip.bottom = g_visible.bottom;

		/* the coordinates are the sprite's centre */
		ox -= (zoom_x * width) >> 13;
		oy -= (zoom_y * height) >> 13;
		modes[15] = shadow ? shadow_mode : DRAW_SOURCE;

		for (int y = 0; y < height; y++)
		{
			const int sy = oy + ((zoom_y * y + (1 << 11)) >> 12);
			const int zh = (oy + ((zoom_y * (y + 1) + (1 << 11)) >> 12)) - sy;

			for (int x = 0; x < width; x++)
			{
				const int sx = ox + ((zoom_x * x + (1 << 11)) >> 12);
				const int zw = (ox + ((zoom_x * (x + 1) + (1 << 11)) >> 12)) - sx;
				int cell = code;
				bool fx, fy;

				if (mirror_x)
				{
					/* (mirror left and right) */
					if ((!flip_x) ^ (2 * x < width))
					{
						cell += width - x - 1;
						fx = true;
					}
					else
					{
						cell += x;
						fx = false;
					}
				}
				else
				{
					cell += flip_x ? width - 1 - x : x;
					fx = flip_x;
				}
				if (mirror_y)
				{
					/* (mirror top and bottom) */
					if ((!flip_y) ^ (2 * y >= height))
					{
						cell += 8 * (height - y - 1);
						fy = true;
					}
					else
					{
						cell += 8 * y;
						fy = false;
					}
				}
				else
				{
					cell += 8 * (flip_y ? height - 1 - y : y);
					fy = flip_y;
				}
				/* the cells stay in a window of 64, wrapping at its edges (the end of the saloon's stage needs it) */
				cell = (cell & 0x3F) | (code & ~0x3F);

				for (int across = -reach; across <= reach; across += 512)
					if (zoom_x == 0x10000 && zoom_y == 0x10000)
						draw_cell(cell, colour, fx, fy, sx + across, sy, mask, modes, &clip);
					else
						draw_cell_zoomed(cell, colour, fx, fy, sx + across, sy, (uint32_t)zw << 12, (uint32_t)zh << 12, mask,
							modes, &clip);
			}
		}
	}
}

/* The palette RAM's colours (2048, xBGR 555, big endian), and their shaded and highlighted pens */
static uint8_t pal5bit(int value)
{
	value &= 0x1F;
	return (uint8_t)((value << 3) | (value >> 2));
}

/* palette_t's adjust_palette_entry: a component times the contrast, its brightness 0 and its gamma 1 */
static uint8_t adjust(uint8_t component, float contrast)
{
	const int value = (int)((float)component * contrast + 0.0f);

	return (uint8_t)(value < 0 ? 0 : value > 255 ? 255 : value);
}

/* A palette colour's pen, its shaded one and its highlighted one, into 'pens' (g_pens' layout), with its own
   contrast (the dimming's: palette_t's entry contrast, times each group's) */
static void put_pens(uint32_t *pens, int entry, int raw, float contrast)
{
	const float highlight = 1.0f / SHADOW_FACTOR;
	const float normal = 1.0f * contrast, shaded = SHADOW_FACTOR * contrast, lit = highlight * contrast;
	const uint8_t red = pal5bit(raw), green = pal5bit(raw >> 5), blue = pal5bit(raw >> 10);

	pens[entry] = (uint32_t)adjust(red, normal) << 16 | (uint32_t)adjust(green, normal) << 8 | adjust(blue, normal);
	pens[COLOURS + entry] = (uint32_t)adjust(red, shaded) << 16 | (uint32_t)adjust(green, shaded) << 8
		| adjust(blue, shaded);
	pens[2 * COLOURS + entry] = (uint32_t)adjust(red, lit) << 16 | (uint32_t)adjust(green, lit) << 8 | adjust(blue, lit);
}

static uint16_t palette_colour(int entry)
{
	return (uint16_t)(ssriders_board.palette[entry * 2] << 8 | ssriders_board.palette[entry * 2 + 1]);
}

/* The pens of the palette RAM's colours that changed since they were last made, and of the banks whose contrast
   changed (g_pens is a function of the RAM's colour and its bank's contrast alone) */
static void load_palette(const float *contrasts)
{
	for (int bank = 0; bank < COLOURS / 256; bank++)
	{
		const bool remake = !g_made || contrasts[bank] != g_bank_contrast[bank];

		for (int entry = bank * 256; entry < (bank + 1) * 256; entry++)
		{
			const uint16_t raw = palette_colour(entry);

			if (remake || raw != g_palette_raw[entry])
			{
				g_palette_raw[entry] = raw;
				put_pens(g_pens, entry, raw, contrasts[bank]);
			}
		}
		g_bank_contrast[bank] = contrasts[bank];
	}
	g_made = true;
}

/* tmnt2.cpp's ssriders dimming: the contrast of each bank of 256 colours, from the banks that layer A (CI4), and
   unless the K053251's register 5's bit 4 says otherwise the sprites (CI1, two banks) and layer B (CI3) take, by
   1C0300's DIM0-DIM2 and 1C0200's DIMMOD (none while register 5 is 3E) */
static void dimming(float *contrasts)
{
	const int dim_c = ssriders_board.dim_c, dim_v = ssriders_board.dim_v;
	const int enable = ssriders_board.k053251[5] & 0x3F;
	int dimmed = 0;

	if (enable != 0x3E)
	{
		dimmed |= 1 << ((g_layer_colour_base[1] >> 4) & 7);
		if (!((enable >> 4) & 1))
		{
			for (int half = 0; half < 2; half++)
				dimmed |= 1 << (((g_sprite_colour_base >> 4) | half) & 7);
			dimmed |= 1 << ((g_layer_colour_base[2] >> 4) & 7);
		}
	}

	/* (in double, as tmnt2.cpp: the palette keeps it as a float) */
	const int factor = dim_v | ((~dim_c & 0x10) >> 1);
	const double brightness = 1.0 - (1.0 - (double)SHADOW_FACTOR) * factor / 8;

	for (int bank = 0; bank < COLOURS / 256; bank++)
		contrasts[bank] = (float)(((dimmed >> bank) & 1) ? brightness : 1.0);
}

/* A stretch of a line of the bitmap as colours */
static void line_colours(uint32_t *colours, const uint16_t *pixels, int count)
{
	for (int x = 0; x < count; x++)
#ifdef XBOX_RENDER_PREP
		/* Background and both producers use pens below COLOURS. Shadow and
		   highlight only add a bank to a pen still below COLOURS. */
		colours[x] = g_pens[pixels[x]];
#else
		colours[x] = g_pens[pixels[x] % (3 * COLOURS)];
#endif
}

#ifdef XBOX_RENDER_PREP
#include "xbox_tile_planes.h"
#endif

/* tmnt2.cpp's ssriders_state::screen_update: the shadow mode, lgtnfght's screen update (the layers and the
   sprites), the dimming */
static void draw(ssriders_frame *frame)
{
	/* the palette's shadow mode: 1C0200's bit 4 (DIMPOL) clear, the sprites' shadows light up */
	const bool highlights = ((~ssriders_board.dim_c >> 4) & 1) != 0;
	/* the K053251's colour bases (registers 9 and 10) and its priorities of the layers: the fixed layer CI2, layer A
	   CI4, layer B CI3 */
	const uint8_t *k053251 = ssriders_board.k053251;
	const int index_bases = k053251[9] & 0x3F, layer_bases = k053251[10] & 0x3F;
	const int background = 32 * (index_bases & 0x03);
	const int colour_bases[3] = { 32 * ((index_bases >> 4) & 0x03), 16 * ((layer_bases >> 3) & 0x07), 16 * (layer_bases & 0x07) };
	const int priorities[3] = { k053251[2] & 0x3F, k053251[4] & 0x3F, k053251[3] & 0x3F };
	int order[3] = { 0, 1, 2 };
	float contrasts[COLOURS / 256];

	g_shade = highlights ? 2 * COLOURS : COLOURS;
	g_sprite_colour_base = 32 * ((index_bases >> 2) & 0x03);
	for (int map = 0; map < 3; map++)
	{
		if (g_layer_colour_base[map] != colour_bases[map])
			mark_all(map);
		g_layer_colour_base[map] = colour_bases[map];
		g_layer_priority[map] = priorities[map];
	}
	/* konami_sortlayers3: the lowest priority (the biggest number) first */
	static const int pairs[3][2] = { { 0, 1 }, { 0, 2 }, { 1, 2 } };
	for (int pair = 0; pair < 3; pair++)
	{
		const int a = pairs[pair][0], b = pairs[pair][1];

		if (g_layer_priority[a] < g_layer_priority[b])
		{
			int swap = g_layer_priority[a];
			g_layer_priority[a] = g_layer_priority[b];
			g_layer_priority[b] = swap;
			swap = order[a];
			order[a] = order[b];
			order[b] = swap;
		}
	}

	const int width = g_visible.right - g_visible.left + 1;
	const bool wide = width > SSRIDERS_VIDEO_WIDTH;

#ifdef XBOX_RENDER_PREP
	if (!xbox_composite_layers(order, 16 * background))
#endif
	{
		for (int y = CLIP_TOP; y <= CLIP_BOTTOM; y++)
		{
			uint16_t *line = &g_bitmap[AT(g_visible.left, y)];

			for (int x = 0; x < width; x++)
				line[x] = (uint16_t)(16 * background);
			memset(&g_priority[AT(g_visible.left, y)], 0, (size_t)width);
		}
		for (int pass = 0; pass < 3; pass++)
			if (order[pass] == 0)
				draw_fixed_layer((uint8_t)(1 << pass));
			else
				draw_layer(order[pass], (uint8_t)(1 << pass), &g_visible, 0);
	}
	draw_sprites(highlights);

	dimming(contrasts);
	load_palette(contrasts);
	/* the pens into colours, a line at a time: the board's picture, or WIDE's with its sides and the board's 288
	   columns out of it */
	g_wide_width = width;
	g_wide_left = g_left;
	for (int y = 0; y < SSRIDERS_VIDEO_HEIGHT; y++)
	{
		uint32_t *board = &frame->pixels[y * SSRIDERS_VIDEO_WIDTH];
		uint32_t *colours = wide ? &g_wide[y * SSRIDERS_VIDEO_MAX_WIDTH] : board;

		line_colours(colours, &g_bitmap[AT(g_visible.left, CLIP_TOP + y)], width);
		if (wide)
		{
#ifdef XBOX_RENDER_PREP
			/* Keep the raw 288 board columns without an nxdk byte-copy loop. */
			for (int x = 0; x < SSRIDERS_VIDEO_WIDTH; x += 4)
				_mm_storeu_ps((float *)(board + x), _mm_loadu_ps((const float *)(colours + g_left + x)));
#else
			memcpy(board, colours + g_left, SSRIDERS_VIDEO_WIDTH * sizeof(uint32_t));
#endif
		}
	}
}

void ssriders_video_vblank_end(void)
{
	load_chips();
	update_scroll();
}

void ssriders_video_vblank_start(ssriders_frame *frame)
{
	load_chips();
	g_left = g_next_left;
	g_right = g_next_right;
	g_visible.left = CLIP_LEFT - g_left;
	g_visible.right = CLIP_RIGHT + g_right;
	/* (the band only with a wider picture, and inside it) */
	g_band_dx = g_next_band_dx < -g_left ? -g_left : g_next_band_dx > g_right ? g_right : g_next_band_dx;
	g_band_rows = g_left || g_right ? g_next_band_rows : 0;
	if (frame)
		draw(frame);
}

void ssriders_video_set_wide(int left, int right)
{
	g_next_left = left < 0 ? 0 : (left > SSRIDERS_VIDEO_MAX_MORE ? SSRIDERS_VIDEO_MAX_MORE : left);
	g_next_right = right < 0 ? 0 : (right > SSRIDERS_VIDEO_MAX_MORE - g_next_left ? SSRIDERS_VIDEO_MAX_MORE - g_next_left : right);
}

void ssriders_video_set_fixed_band(int dx, int rows)
{
	g_next_band_dx = dx;
	g_next_band_rows = rows < 0 ? 0 : (rows > SSRIDERS_VIDEO_HEIGHT ? SSRIDERS_VIDEO_HEIGHT : rows);
}

const uint32_t *ssriders_video_wide_frame(int *width)
{
	*width = g_wide_width;
	return g_wide;
}

#ifdef SSRIDERS_XBOX_FIXED_VIDEO
uint32_t *ssriders_video_wide_frame_for_present(int *width)
{
	*width = g_wide_width;
	return g_wide;
}
#endif

int ssriders_video_wide_left(void)
{
	return g_wide_width > SSRIDERS_VIDEO_WIDTH ? g_wide_left : 0;
}

uint64_t ssriders_video_hash(const ssriders_frame *frame)
{
	uint64_t hash = 0xcbf29ce484222325ull;

	for (int index = 0; index < SSRIDERS_VIDEO_WIDTH * SSRIDERS_VIDEO_HEIGHT; index++)
		for (int shift = 16; shift >= 0; shift -= 8)
			hash = (hash ^ ((frame->pixels[index] >> shift) & 0xFFu)) * 0x100000001b3ull;
	return hash;
}
