/* The kit on a 16:9 screen. The canvas is 640 x 360; the DS drew on two
 * 256 x 192 screens. Nothing in the kit clips to or assumes the DS screen:
 * every primitive takes canvas coordinates and works anywhere on the
 * canvas. This file is what a widescreen composition needs on top of
 * that: anchors and fitting, the DS screen as a rectangle you place,
 * backdrops that fill 16:9 from 4:3 art, slides that enter from the
 * canvas's edges instead of the DS's, and output at any 16:9 size. */
#ifndef PORT_KIT_SCREEN_H
#define PORT_KIT_SCREEN_H

#include "kit_draw.h"

enum { KIT_DS_W = 256, KIT_DS_H = 192 };

/* The canvas is 16:9 (checked at compile time in kit_screen.c). */
static inline UiRect kit_canvas(void)
{
    return (UiRect){0, 0, UI_W, UI_H};
}
/* The canvas less MARGIN on every side (a title-safe area). */
UiRect kit_safe(int margin);

enum {
    KIT_AT_LEFT = 0, KIT_AT_CENTER = 1, KIT_AT_RIGHT = 2,
    KIT_AT_TOP = 0, KIT_AT_MIDDLE = 4, KIT_AT_BOTTOM = 8,
    KIT_AT_TOP_LEFT = 0, KIT_AT_TOP_CENTER = 1, KIT_AT_TOP_RIGHT = 2,
    KIT_AT_MIDDLE_LEFT = 4, KIT_AT_CENTERED = 5, KIT_AT_MIDDLE_RIGHT = 6,
    KIT_AT_BOTTOM_LEFT = 8, KIT_AT_BOTTOM_CENTER = 9, KIT_AT_BOTTOM_RIGHT = 10,
};

/* A W x H box at ANCHOR of IN, moved by DX, DY (toward the inside for
 * right and bottom anchors: DX 8 at KIT_AT_RIGHT leaves an 8-pixel gap). */
UiRect kit_place(int w, int h, UiRect in, int anchor, int dx, int dy);

typedef enum {
    KIT_FIT_NONE,     /* 1:1 at the anchor */
    KIT_FIT_CONTAIN,  /* the largest size with the same shape inside IN */
    KIT_FIT_COVER,    /* the smallest size with the same shape covering IN */
    KIT_FIT_STRETCH,  /* IN itself */
    KIT_FIT_INTEGER,  /* the largest whole multiple inside IN (pixel art) */
} KitFit;

/* Where W x H art goes in IN. */
UiRect kit_fit(int w, int h, UiRect in, KitFit fit, int anchor);

/* The DS screen (256 x 192, 1:1) at ANCHOR of the canvas: the OX, OY to
 * give kit_layout_draw, kit_message_window's AREA, and so on, when a
 * game-shaped screen is wanted somewhere on a 16:9 one. */
UiRect kit_ds_screen(int anchor, int dx, int dy);
/* The DS's two screens side by side, centred as a pair with GAP between
 * (512 + GAP fits the canvas's 640). */
void kit_ds_pair(int gap, UiRect *main_screen, UiRect *sub_screen);

/* IN cut into COUNT equal columns (rows) GAP apart; the remainder goes to
 * the last. */
void kit_columns(UiRect in, int count, int gap, UiRect *out);
void kit_rows(UiRect in, int count, int gap, UiRect *out);
/* IN cut at SIZE from its left (KIT_AT_LEFT), right, top (KIT_AT_TOP as
 * a vertical cut needs VERTICAL) or bottom: FIRST is the SIZE part. */
void kit_split(UiRect in, int size, int from_far, int vertical, int gap, UiRect *part, UiRect *rest);

typedef enum {
    KIT_BACKDROP_CENTER,   /* 1:1 at the anchor, the rest untouched */
    KIT_BACKDROP_COVER,    /* scaled to cover AREA (4:3 art loses top and bottom on 16:9) */
    KIT_BACKDROP_CONTAIN,  /* scaled to fit inside */
    KIT_BACKDROP_STRETCH,
    KIT_BACKDROP_TILE,     /* repeated 1:1 from the anchor */
    KIT_BACKDROP_EXTEND,   /* 1:1 at the anchor, its edge rows and columns run out to AREA's edges */
    KIT_BACKDROP_MIRROR,   /* 1:1 at the anchor, mirrored copies beside it */
} KitBackdrop;

/* IMG over AREA: how 256 x 192 (or any) art fills a 16:9 area. */
void kit_backdrop(Canvas *c, UiRect clip, UiRect area, const UiImage *img, KitBackdrop mode, int anchor,
                  KitPaint paint);

/* Fill the canvas outside CONTENT (already drawn there) from CONTENT's own
 * edges, the colour averaged and darkened toward the canvas's edge: full
 * colour at CONTENT, 45% at the canvas edge (port/ui shell_kit.c:215-293).
 * Unlike KIT_BACKDROP_EXTEND, which runs an image's edge pixels out
 * unchanged, this suits a picture whose edge is busy.
 *   KIT_SOFT_SIDES (shell_extend_sides): left and right of CONTENT, every
 *     row of the canvas; each row takes the average of CONTENT's outer 16
 *     columns over a 96-row window round it (shell_kit.c:232; the header's
 *     "32 rows" is not what the code does), cut to CONTENT's rows.
 *   KIT_SOFT_AROUND (shell_extend_around): above and below CONTENT each
 *     column takes the average of its outer 2 rows over 96 columns round
 *     it; then the sides as above from the outer 2 columns, CONTENT taken
 *     as its columns' whole height (the fill just made included).
 * The kit's differences: CONTENT is first cut to the canvas, and a row
 * whose window misses CONTENT's rows (the reference paints it black,
 * shell_kit.c:225) takes CONTENT's nearest row. The result inside CLIP does
 * not depend on CLIP: it is computed for the whole canvas and only CLIP's
 * part written. Nothing is drawn when CONTENT is off the canvas. */
enum { KIT_SOFT_SIDES = 0, KIT_SOFT_AROUND = 1 };
void kit_extend_soft(Canvas *c, UiRect clip, UiRect content, int mode);

/* A window W wide that rests at REST_X and enters from the LEFT or right
 * edge of AREA at SPEED pixels a tick after DELAY ticks: its x at
 * ELAPSED. The game's message window is speed 0x18, delay 0
 * (Obj_UpdateMessageWindow.c:15-34), its list window speed 16, delay 5
 * (Obj_UpdateListWindow.c:47-139), both on the DS's 256-pixel screen;
 * these are the same motions on any area. */
int kit_slide_in(int elapsed, int rest_x, int w, int from_right, UiRect area, int speed, int delay);
/* And leaving: x at ELAPSED ticks after it starts to go. */
int kit_slide_out(int elapsed, int rest_x, int w, int to_right, UiRect area, int speed);

/* Output at any size: the largest whole scale of the canvas that fits
 * OUT_W x OUT_H and where it goes (centred; exact for 1280x720,
 * 1920x1080, 2560x1440, 3840x2160). Returns the scale, at least 1. */
int kit_output_scale(int out_w, int out_h, UiRect *dst);
/* R of the canvas as a PNG at SCALE (nearest). */
int kit_canvas_write_png_scaled(const Canvas *c, UiRect r, int scale, const char *path);

#endif
