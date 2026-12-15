/* Xbox-only K052109 fast path, included by video.c. The board and its flip /
 * scroll latches are still authoritative. Keep each tile's pens until the
 * chip invalidates that tile, not a cache of final screen colours. The extra
 * 288 columns let one 8-pixel loop cross the wrap without a special edge. */
#ifndef SSRIDERS_XBOX_TILE_PLANES_H
#define SSRIDERS_XBOX_TILE_PLANES_H

#include <xmmintrin.h>
#define XBOX_PLANE_WIDTH (MAP_WIDTH + SSRIDERS_VIDEO_WIDTH)
static uint16_t g_plane[3][MAP_HEIGHT][XBOX_PLANE_WIDTH] __attribute__((aligned(64)));
static uint8_t g_plane_rank[3];
_Static_assert(SSRIDERS_VIDEO_WIDTH % 8 == 0 && XBOX_PLANE_WIDTH % 8 == 0, "8 pixel strips");

/* A non-transparent pen is tagged with the priority bit of the pass.
 * Thus signed MAX picks the nearest opaque tile and its palette id. */
static void xbox_plane_update(int map, uint8_t rank)
{
	layer *target = &g_layers[map];
	const bool reread = target->all_dirty;
	const bool all = reread || g_plane_rank[map] != rank;
	const uint16_t tag = (uint16_t)rank << 11;
	target->all_dirty = false;
	g_plane_rank[map] = rank;
	for (int index = 0; index < MAP_TILES; index++)
	{
		if (!all && !target->dirty[index]) continue;
		/* A pass change invalidates the plane, not the chip's own latch. */
		if (reread || target->dirty[index])
		{
			target->tiles[index] = read_tile(map, index);
			target->dirty[index] = false;
		}
		const tile_info info = target->tiles[index];
		const uint16_t base = tag | ((uint16_t)info.colour << 4);
		const xbox_tile_decode *tile = xbox_tile(info.code);
		const int x = (index & 63) * 8, y = (index >> 6) * 8;
		for (int r = 0; r < 8; r++)
		{
			uint16_t *dst = &g_plane[map][y + r][x];
			const uint32_t pens = tile->rows[info.flip_y ? 7 - r : r];
			for (int p = 0; p < 8; p++)
			{
				uint16_t pen = (uint16_t)((pens >> (p * 4)) & 15);
				dst[p] = pen ? (uint16_t)(base + pen) : 0;
			}
			if (x < SSRIDERS_VIDEO_WIDTH)
				__builtin_memcpy(dst + MAP_WIDTH, dst, 16);
		}
	}
}

/* Only the highest occupied priority bit matters to cell_pen: the four
 * tile masks used in draw_sprites are 0, F0, FC and FE, blocking precisely
 * priority values >= 8, 4, 2 or 1. Keeping 4 rather than 4|2|1 is therefore
 * equivalent for every tested source/shadow lookup. Sprite bits are written
 * by the original routines, after this pass. */
static bool xbox_composite_layers(const int order[3], int background)
{
	if (g_left || g_right || g_layers[0].flipped || g_layers[1].cols != 1 || g_layers[2].cols != 1)
	{
		/* The reference renderer consumes dirty marks while we are away. */
		g_plane_rank[0] = g_plane_rank[1] = g_plane_rank[2] = 0;
		return false;
	}
	for (int p = 0; p < 3; p++)
		xbox_plane_update(order[p], (uint8_t)(1 << p));

	const __m64 clear = _mm_set1_pi16((short)background);
	const __m64 pens = _mm_set1_pi16(COLOURS - 1);
	for (int y = CLIP_TOP; y <= CLIP_BOTTOM; y++)
	{
		const uint16_t *src[3];
		for (int m = 0; m < 3; m++)
		{
			const layer *l = &g_layers[m];
			const int py = (y + l->colscroll[0]) & (MAP_HEIGHT - 1);
			const int px = (CLIP_LEFT - l->dx + l->rowscroll[l->rows == 1 ? 0 : py]) & (MAP_WIDTH - 1);
			src[m] = &g_plane[m][py][px];
		}
		uint16_t *line = &g_bitmap[AT(CLIP_LEFT, y)];
		uint8_t *pri = &g_priority[AT(CLIP_LEFT, y)];
		/* nxdk clang spills every unaligned __m64 load/store through the
		 * stack. MOVQ and PMAXSW support unaligned addresses directly. */
		uintptr_t x = 0;
		__asm__ volatile(
			"1:\n\t"
			"movq     (%[m0],%[x],2), %%mm0\n\t"
			"movq    8(%[m0],%[x],2), %%mm1\n\t"
			"pmaxsw   (%[m1],%[x],2), %%mm0\n\t"
			"pmaxsw  8(%[m1],%[x],2), %%mm1\n\t"
			"pmaxsw   (%[m2],%[x],2), %%mm0\n\t"
			"pmaxsw  8(%[m2],%[x],2), %%mm1\n\t"
			"pmaxsw %[clear], %%mm0\n\t"
			"pmaxsw %[clear], %%mm1\n\t"
			"movq %%mm0, %%mm2\n\t"
			"movq %%mm1, %%mm3\n\t"
			"pand %[pens], %%mm0\n\t"
			"pand %[pens], %%mm1\n\t"
			"psrlw $11, %%mm2\n\t"
			"psrlw $11, %%mm3\n\t"
			"packuswb %%mm3, %%mm2\n\t"
			"movq %%mm0,  (%[line],%[x],2)\n\t"
			"movq %%mm1, 8(%[line],%[x],2)\n\t"
			"movq %%mm2,  (%[pri],%[x])\n\t"
			"add $8, %[x]\n\t"
			"cmp %[width], %[x]\n\t"
			"jb 1b"
			: [x] "+&r" (x)
			: [m0] "r" (src[0]), [m1] "r" (src[1]), [m2] "r" (src[2]),
			  [line] "r" (line), [pri] "r" (pri), [clear] "y" (clear),
			  [pens] "y" (pens), [width] "i" (SSRIDERS_VIDEO_WIDTH)
			: "memory", "cc", "mm0", "mm1", "mm2", "mm3");
	}
	_mm_empty();
	return true;
}
#endif
