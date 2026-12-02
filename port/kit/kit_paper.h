/* Paper from a picture: a parchment ground synthesised from the grain of
 * a source picture, and a picture blended in with a feathered edge, as the
 * one-screen clan view does it (port/ui view_clan.c:125-209). The reference
 * lifts its source from the live frame (the DS wallpaper); the kit takes any
 * UiImage the caller supplies (a ROM texture, a scene, a picture it drew)
 * and reads nothing else. Pure: images in, pixels out, nothing kept. */
#ifndef PORT_KIT_PAPER_H
#define PORT_KIT_PAPER_H

#include "kit_draw.h"

/* The opaque mean colour of the pixels of R (cut to IMG) that lie within
 * RING of R's edge: the reference's paper tone, the emblem crop's outer 6
 * pixels (view_clan.c:137-150). Black when there are none. */
unsigned int kit_ring_mean(const UiImage *img, UiRect r, int ring);

/* The parchment over AREA (only CLIP's part written, opaque): TONE (its
 * colour channels) darkened toward AREA's edges, 100% at the centre and 62%
 * in the corners, plus the fine grain of PATCH of SRC: each texel less the
 * mean of its 5 x 5 neighbourhood (cut to PATCH), tiled from AREA's
 * top-left in mirrored copies so the grain keeps the paper's texture
 * without its folds repeating (view_clan.c:125-181, which covers the whole
 * canvas; with AREA the canvas the result is the same). PATCH is cut to
 * SRC and to 256 x 256 (the reference's is 16 x 160). 0 on success; -1
 * when SRC or PATCH is empty. */
int kit_parchment(Canvas *c, UiRect clip, UiRect area, const UiImage *src, UiRect patch, unsigned int tone);

/* SRC of IMG (all of it when SRC has no width or height; nothing when it
 * runs off IMG) blended 1:1 over the canvas with its top-left at X, Y, its
 * edges faded in over FEATHER pixels: a pixel E from SRC's nearest edge
 * takes 256 E / FEATHER of 256 (view_clan.c:183-209, FEATHER 28 there;
 * FEATHER <= 0 is a hard edge). For an opaque picture over an opaque ground
 * this is the reference's mix; a translucent pixel is mixed as
 * premultiplied colour, its own alpha scaled by the feather. */
void kit_feather(Canvas *c, UiRect clip, int x, int y, const UiImage *img, UiRect src, int feather);

#endif
