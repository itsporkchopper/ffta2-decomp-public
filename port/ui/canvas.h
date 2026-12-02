/* The one-screen UI canvas: 640x360 logical pixels, one DS pixel each,
 * drawn on the CPU and presented at an integer scale
 * (docs/superpowers/specs/2026-12-01-onescreen-ui-design.md). */
#ifndef PORT_UI_CANVAS_H
#define PORT_UI_CANVAS_H

enum { UI_W = 640, UI_H = 360 };

typedef struct { int x, y, w, h; } UiRect;

/* RGBA8 as 0xAABBGGRR (little-endian bytes R, G, B, A), premultiplied. */
typedef struct { unsigned int px[UI_H][UI_W]; } Canvas;

/* RGBA8, same packing, premultiplied. */
typedef struct { int w, h; const unsigned int *px; } UiImage;

#define UI_RGBA(r, g, b, a) ((unsigned int)(r) | (unsigned int)(g) << 8 | (unsigned int)(b) << 16 | (unsigned int)(a) << 24)

void canvas_clear(Canvas *c, unsigned int rgba);
/* Source-over with a premultiplied colour. */
void canvas_fill(Canvas *c, UiRect r, unsigned int rgba);
/* Draw IMG's SRC rectangle with its top-left at X, Y; nothing outside CLIP
 * or the canvas is written. */
void canvas_blit(Canvas *c, UiRect clip, int x, int y, const UiImage *img, UiRect src);
/* Nine-slice: SRC's corners (BORDER pixels square) are kept, its edges and
 * centre are tiled, never stretched, to fill DST. */
void canvas_nine(Canvas *c, UiRect dst, const UiImage *img, UiRect src, int border);
/* Darken R toward black by ALPHA/255. */
void canvas_dim(Canvas *c, UiRect r, int alpha);
/* Fading a drawing in: canvas_save keeps R (clipped to the canvas) in
 * SAVED (UI_W * UI_H entries at most) before the drawing; canvas_mix_saved
 * afterwards leaves the drawing at ALPHA/255 over what was saved. */
void canvas_save(const Canvas *c, UiRect r, unsigned int *saved);
void canvas_mix_saved(Canvas *c, UiRect r, const unsigned int *saved, int alpha);
int canvas_write_png(const Canvas *c, const char *path);
/* A DS colour (BGR555) as opaque RGBA8, channels expanded as the DS's
 * 6-bit output is in gpu2d_screens_rgb. */
unsigned int ui_rgb555(unsigned int bgr555);

UiRect ui_rect_intersect(UiRect a, UiRect b);

#endif
