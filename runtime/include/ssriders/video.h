/**
 *    Name:        video.h
 *    Description: Sunset Riders' video: the K052109's three tile layers, the K053244/K053245's sprites, the
 *                 K053251's priorities and colour bases, the shadows, highlights and dimming of the palette, drawn
 *                 from the board's memories as the board shows them
 *    Version:     0.1.0
 *    Created:     07-12-2026
 *    Modified:    10-12-2026
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 *    The calls are the ones kref takes from a game's own video (its KB(video_...) and KB(frame)), so that a kref
 *    built with K_GAME_VIDEO can compare it with the reference's (tools/core/konami/reference/video/
 *    kvideo_053245.cpp) frame by frame; ports/headless writes its picture hashes as kref --video-hashes does.
 */
#ifndef SSRIDERS_VIDEO_H
#define SSRIDERS_VIDEO_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* tmnt2.cpp's screen: 288 x 224 of the raw 384 x 264, from column 16 and line 16 */
#define SSRIDERS_VIDEO_WIDTH    288
#define SSRIDERS_VIDEO_HEIGHT   224

/* WIDE (the console version's; the arcade has none): up to this many columns more at the two sides of the board's 288
   together, any share of them on one side. The widest picture is then 512, as wide as a layer's map */
#define SSRIDERS_VIDEO_MAX_MORE     224
#define SSRIDERS_VIDEO_MAX_WIDTH    (SSRIDERS_VIDEO_WIDTH + SSRIDERS_VIDEO_MAX_MORE)

typedef struct ssriders_frame
{
	uint32_t pixels[SSRIDERS_VIDEO_WIDTH * SSRIDERS_VIDEO_HEIGHT];  /* 0x00RRGGBB */
} ssriders_frame;

/* the chips as their reset leaves them */
void ssriders_video_reset(void);

/* VBLANK ends (line 16): the chips take the board's memories, and the K052109 its scroll */
void ssriders_video_vblank_end(void);

/* VBLANK begins (line 240), before the board's events: the chips take the board's memories and the frame is drawn
   into 'frame' (none when NULL), as MAME draws Sunset Riders' when its VBLANK starts */
void ssriders_video_vblank_start(ssriders_frame *frame);

/* FNV-1a over the frame's pixels, red, green and blue (kref's video hashes) */
uint64_t ssriders_video_hash(const ssriders_frame *frame);

/* A wider picture, for a port's WIDE: 'left' and 'right' columns more at each side of the board's 288 (their sum up
   to SSRIDERS_VIDEO_MAX_MORE), layers A and B and the sprites drawn there too, from the next frame drawn on. A and B
   show there what their tile maps hold past the screen (the console writes it: console/wide.c); the fixed layer, the
   scores and the texts, keeps to 288 columns. The frame above stays the board's 288 columns, which
   ssriders_video_wide_frame gives with the sides, and the picture's width (288 + left + right): its rows are
   SSRIDERS_VIDEO_MAX_WIDTH apart, and it is drawn only when the width is more than SSRIDERS_VIDEO_WIDTH (else the
   frame is the picture) */
void ssriders_video_set_wide(int left, int right);

/* WIDE's band of the fixed layer: its first 'rows' rows on the screen drawn 'dx' columns further right than the
   board's, kept in the middle of a picture whose sides differ (all of them when 'rows' is SSRIDERS_VIDEO_HEIGHT); from
   the next frame drawn on, and only with a wider picture */
void ssriders_video_set_fixed_band(int dx, int rows);

const uint32_t *ssriders_video_wide_frame(int *width);
#ifdef SSRIDERS_XBOX_FIXED_VIDEO
/* May be overlaid once the board picture is complete. The next vblank
   rewrites the whole active area; keep the raw source for repeated draws. */
uint32_t *ssriders_video_wide_frame_for_present(int *width);
#endif
int ssriders_video_wide_left(void);    /* (the columns of that frame left of the board's column 0) */

#ifdef __cplusplus
}
#endif

#endif
