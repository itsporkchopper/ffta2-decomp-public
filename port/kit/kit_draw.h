/* The kit's drawing operations: everything a primitive needs beyond
 * port/ui/canvas.h's fill, blit and nine-slice. Pure: a canvas and images
 * in, pixels out; no ROM, no game memory.
 *
 * Colours are RGBA8 0xAABBGGRR, premultiplied, as canvas.h. Every call
 * writes nothing outside its CLIP (and the canvas). */
#ifndef PORT_KIT_DRAW_H
#define PORT_KIT_DRAW_H

#include "canvas.h"

/* The whole canvas as a clip. */
#define KIT_ALL ((UiRect){0, 0, UI_W, UI_H})

enum {
    KIT_FLIP_X = 1,   /* mirror U, as a DSL image's draw-flag bit 0 */
    KIT_FLIP_Y = 2,   /* mirror V, draw-flag bit 1 */
};

/* How an image is drawn. kit_paint() is the plain one. */
typedef struct {
    unsigned int tint;   /* straight RGBA multiplied into every texel; 0xffffffff leaves it */
    int alpha;           /* 0..255 over the whole image */
    int flip;            /* KIT_FLIP_* */
} KitPaint;

static inline KitPaint kit_paint(void)
{
    return (KitPaint){0xffffffffu, 255, 0};
}

/* A premultiplied colour from straight components. */
unsigned int kit_rgba(int r, int g, int b, int a);
/* Premultiplied C scaled by ALPHA/255. */
unsigned int kit_fade(unsigned int c, int alpha);
/* Premultiplied C with its colour multiplied by straight TINT's channels
 * and its coverage by TINT's alpha. */
unsigned int kit_tint(unsigned int c, unsigned int tint);

/* SRC of IMG over DST: one texel per pixel when DST is SRC's size, else
 * nearest texel under each pixel's centre (as the game's quads sample,
 * UiImage_DrawQuad). A zero SRC width or height means the whole image. */
void kit_blit(Canvas *c, UiRect clip, UiRect dst, const UiImage *img, UiRect src, KitPaint paint);
/* The whole image, unscaled, top-left at X, Y. */
void kit_image(Canvas *c, UiRect clip, int x, int y, const UiImage *img, KitPaint paint);
/* The whole image centred in R. */
void kit_image_centered(Canvas *c, UiRect clip, UiRect r, const UiImage *img, KitPaint paint);

enum {
    KIT_NINE_TILE = 0,       /* edges and centre repeat (canvas_nine) */
    KIT_NINE_STRETCH = 1,    /* edges and centre stretch, as Obj_DrawWindowFrame's quads */
    KIT_NINE_NO_CENTER = 2,  /* leave the centre alone */
    KIT_NINE_OPEN_LEFT = 4, KIT_NINE_OPEN_RIGHT = 8, KIT_NINE_OPEN_TOP = 16, KIT_NINE_OPEN_BOTTOM = 32,
};
/* Nine-slice with BORDER-pixel corners. An open side draws no border
 * there: the centre and the two neighbouring edges run to DST's edge. */
void kit_nine(Canvas *c, UiRect clip, UiRect dst, const UiImage *img, UiRect src, int border, int mode,
              KitPaint paint);

/* Source-over fill inside CLIP. */
void kit_fill(Canvas *c, UiRect clip, UiRect r, unsigned int rgba);
/* A T-pixel outline just inside R. */
void kit_outline(Canvas *c, UiRect clip, UiRect r, int t, unsigned int rgba);
/* FROM at R's top (or left, HORIZONTAL) to TO at its bottom (right),
 * interpolated per row in the DS's 5-bit colour steps when QUANTIZE is set
 * (the look of the game's vertex-colour gradients), else in 8 bits. */
void kit_gradient(Canvas *c, UiRect clip, UiRect r, unsigned int from, unsigned int to, int horizontal,
                  int quantize);
/* A one-pixel line (Bresenham), both ends drawn. */
void kit_line(Canvas *c, UiRect clip, int x0, int y0, int x1, int y1, unsigned int rgba);
/* Multiply R's colour toward black by ALPHA/255 (canvas_dim with a clip). */
void kit_dim(Canvas *c, UiRect clip, UiRect r, int alpha);
/* DS master brightness on R: LEVEL -16..16, negative toward black,
 * positive toward white, in sixteenths of the remaining distance. */
void kit_brightness(Canvas *c, UiRect clip, UiRect r, int level);

/* SRC composited over DST inside R at ALPHA/255 (a whole layer fading). */
void kit_layer(Canvas *dst, UiRect r, const Canvas *src, int alpha);

/* An owned image. */
typedef struct {
    UiImage img;
    unsigned int *px;
} KitBitmap;

/* W x H transparent pixels; 0 on success. */
int kit_bitmap_new(KitBitmap *b, int w, int h);
void kit_bitmap_free(KitBitmap *b);
/* SRC of IMG as an owned copy (PAINT applied). */
int kit_bitmap_from(KitBitmap *b, const UiImage *img, UiRect src, KitPaint paint);
/* R of the canvas as an owned copy. */
int kit_bitmap_grab(KitBitmap *b, const Canvas *c, UiRect r);

/* Any image as an RGBA PNG (alpha un-premultiplied). 0 on success. */
int kit_write_png(const UiImage *img, const char *path);
/* R of the canvas as a PNG. */
int kit_canvas_write_png(const Canvas *c, UiRect r, const char *path);

/* The tight box of IMG's pixels with alpha > 0 inside SRC (zero rect when
 * none). */
UiRect kit_opaque_bounds(const UiImage *img, UiRect src);

static inline UiRect kit_rect(int x, int y, int w, int h)
{
    return (UiRect){x, y, w, h};
}
/* R shrunk by D on every side (grown for negative D). */
static inline UiRect kit_inset(UiRect r, int d)
{
    /* in long long, clamped to int: R's edges may sit near INT_MAX */
    long long x = (long long)r.x + d, y = (long long)r.y + d, w = r.w - 2LL * d, h = r.h - 2LL * d;
    x = x < -2147483647LL - 1 ? -2147483647LL - 1 : x > 2147483647LL ? 2147483647LL : x;
    y = y < -2147483647LL - 1 ? -2147483647LL - 1 : y > 2147483647LL ? 2147483647LL : y;
    w = w < 0 ? 0 : w > 2147483647LL ? 2147483647LL : w;
    h = h < 0 ? 0 : h > 2147483647LL ? 2147483647LL : h;
    return (UiRect){(int)x, (int)y, (int)w, (int)h};
}

/* Point X, Y lies in R: R's left and top edges in, its right and bottom
 * out, so the rects of a grid never share a point (port/ui widgets.h
 * ui_hit). The far edges are summed in long long, so R may sit anywhere
 * in the int range; a rect with no width or height holds no point. The
 * reference takes float coordinates, the kit whole pixels. */
static inline int kit_hit(UiRect r, int x, int y)
{
    return x >= r.x && y >= r.y && (long long)x < (long long)r.x + r.w && (long long)y < (long long)r.y + r.h;
}

#endif
