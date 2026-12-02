/* Screen effects: pixel operations on the canvas for the moments between
 * and around a UI's pieces. Transitions between two finished pictures
 * (crossfade, wipe, iris, mosaic), treatments of what is already drawn
 * (blur behind a glass panel, desaturate behind a modal, vignette), and
 * dressing for single images (drop shadow, outline).
 *
 * These are the kit's own: the DS did such things with hardware (mosaic,
 * brightness, blending between layers), which the kit's canvas does not
 * have. kit_draw.h's dim and brightness and kit_anim.h's transitions are
 * the game's own effects; use those to look like the game.
 *
 * Every function is bounded by CLIP and the canvas, leaves everything
 * outside untouched, takes any rectangle (empty, negative, off the canvas)
 * and is a pure function of its arguments. Progress T runs 0..256. */
#ifndef PORT_KIT_FX_H
#define PORT_KIT_FX_H

#include "kit_draw.h"

enum { KIT_FX_ONE = 256 };

/* ---- between two pictures: DST's R becomes a mix of FROM and TO (the
 * same R of each); T 0 is FROM, 256 is TO. DST may be FROM or TO. */
void kit_fx_crossfade(Canvas *dst, UiRect clip, UiRect r, const Canvas *from, const Canvas *to, int t);
typedef enum { KIT_WIPE_RIGHT, KIT_WIPE_LEFT, KIT_WIPE_DOWN, KIT_WIPE_UP } KitWipe;
/* TO arrives across R in DIRECTION behind an edge SOFT pixels wide (0 a
 * hard line). */
void kit_fx_wipe(Canvas *dst, UiRect clip, UiRect r, const Canvas *from, const Canvas *to, KitWipe direction, int soft,
                 int t);
/* TO shows inside a circle about CX, CY that grows to cover R. */
void kit_fx_iris(Canvas *dst, UiRect clip, UiRect r, const Canvas *from, const Canvas *to, int cx, int cy, int t);
/* FROM breaks into blocks up to MAX_BLOCK pixels at the half-way point,
 * where it becomes TO, which then sharpens. */
void kit_fx_mosaic_between(Canvas *dst, UiRect clip, UiRect r, const Canvas *from, const Canvas *to, int max_block,
                           int t);

/* ---- on what is drawn */
/* Blocks of SIZE pixels (2 or more), each its top-left pixel's colour,
 * the grid anchored at R's corner. */
void kit_fx_mosaic(Canvas *c, UiRect clip, UiRect r, int size);
/* A box blur of RADIUS pixels (1-32) run PASSES times (1-3; 3 is close to
 * a Gaussian). Pixels outside R are sampled as the edge's. */
void kit_fx_blur(Canvas *c, UiRect clip, UiRect r, int radius, int passes);
/* Toward grey by AMOUNT of 256. */
void kit_fx_desaturate(Canvas *c, UiRect clip, UiRect r, int amount);
/* Toward the straight colour RGB (alpha ignored) by AMOUNT of 256, keeping
 * each pixel's coverage. */
void kit_fx_tint(Canvas *c, UiRect clip, UiRect r, unsigned int rgb, int amount);
/* Darken toward R's corners: none inside the ellipse at INNER of 256 of
 * the way out, STRENGTH of 256 at the corners. */
void kit_fx_vignette(Canvas *c, UiRect clip, UiRect r, int inner, int strength);
/* Horizontal lines: every other row darkened by STRENGTH of 256. */
void kit_fx_scanlines(Canvas *c, UiRect clip, UiRect r, int strength);

/* ---- around an image */
/* IMG's shape in COLOR (premultiplied; its alpha scales the shape's) at
 * X + DX, Y + DY, softened by BLUR pixels (0-8): draw it, then the image. */
void kit_fx_shadow(Canvas *c, UiRect clip, int x, int y, const UiImage *img, int dx, int dy, int blur,
                   unsigned int color);
/* A one-pixel outline in COLOR around IMG's shape at X, Y (the eight
 * neighbours of its opaque pixels): draw it, then the image. */
void kit_fx_outline(Canvas *c, UiRect clip, int x, int y, const UiImage *img, unsigned int color);

/* ---- motion */
/* A shake's offset at TICK: within +-STRENGTH pixels, dying away over
 * DURATION ticks from tick 0 (zero at and after DURATION and for a
 * negative TICK). The same arguments give the same offset. */
void kit_fx_shake(int tick, int duration, int strength, int *dx, int *dy);
/* A flash's brightness for kit_brightness: PEAK (-16..16) at tick 0 back
 * to 0 at DURATION. */
int kit_fx_flash(int tick, int duration, int peak);

#endif
