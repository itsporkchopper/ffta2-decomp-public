/* Composed widgets: the building blocks the game's screens are made of,
 * each drawn from the game's own art at any place and size, with every
 * look-deciding value a parameter. Nothing here reads game state: the
 * caller passes what to show.
 *
 * Labels are kit markup (kit_text.h): "Buy", "{msg:24107}", "{A} Confirm". */
#ifndef PORT_KIT_WIDGETS_H
#define PORT_KIT_WIDGETS_H

#include <stddef.h>

#include "glyphs.h"
#include "kit_text.h"
#include "kit_window.h"

/* ---- message and choice windows (the game's Obj windows, composed) ---- */

typedef struct {
    int placement;          /* 0 top-left, 1 top-right, 2 bottom-left, 3 bottom-right (window +0x35c) */
    int face;               /* face id (art_face), 0 none */
    int face_flip;          /* mirror the face */
    int reveal;             /* glyphs shown, < 0 all (kit_reveal) */
    int more;               /* draw the "more" marker */
    int page;               /* page of the text */
    unsigned int tick;
    int slide;              /* ticks since it opened, for the slide-in from AREA's edge; < 0 at rest */
    int width;              /* 0 = AREA's width; never under KIT_MESSAGE_MIN_W */
} KitMessage;

/* The event message window with TEXT (encoded) on area AREA (the DS puts
 * it on a 256x192 screen; AREA is any rect of the canvas, the whole 16:9
 * canvas included). This is the game's own window: the face sits inside
 * it, in the 0x40 columns its text leaves free; kit_dialogue below is the
 * port's one-screen look instead, the face standing beside the box.
 * Frame, rows in font block 8 at the game's offsets (x + 8, or
 * + 0x40 beside a face, + 0x14 on the right; y + 7 + 16 per row,
 * Obj_BuildWindowTextPage.c:270-296), marker. The window sits at AREA's
 * top or bottom edge and the face in the 0x40 columns the text leaves
 * (the kit's placement). Returns the window's rect. */
UiRect kit_message_window(Canvas *c, UiRect clip, UiRect area, const unsigned char *text, int length,
                          const KitMessage *m);
UiRect kit_message_window_markup(Canvas *c, UiRect clip, UiRect area, const char *markup, const KitMessage *m);

/* A dialogue box with the speaker's face beside it, not inside it: the
 * one-screen DIALOGUE style of port/ui textwin.c:287-306 and :346-361.
 * (kit_message_window is the game's window, the face inside.) */
typedef struct {
    int face;               /* face id (art_face), 0 none */
    int face_right;         /* the face at the box's right, as the game's placements 1 and 3 (textwin.c:283-285) */
    int face_flip;          /* mirror the face */
    int reveal;             /* glyphs shown, < 0 all */
    int page;
    int more;               /* draw the "more" marker */
    unsigned int tick;
    int width;              /* the box's widest; 0 = 448, the reference's */
    int ink;                /* font block of the rows */
    KitFrameStyle style;
    KitFrame frame;
} KitDialogue;

/* The reference's look: ink 17 (its UI_INK) on the framed skin tinted
 * (24, 20, 28) at 24 of 31 (its UI_PANEL_DARK, 200 of 255). */
static inline KitDialogue kit_dialogue_default(void)
{
    KitDialogue d = {0, 0, 0, -1, 0, 0, 0, 0, 17, KIT_FRAME_FRAMED, {-1, 0xff1c1418u, 24, 0, 0, 0}};
    return d;
}

/* Where kit_dialogue puts the box (returned) and the face (*FACE, zero
 * without one) for TEXT in AREA, as textwin_layout's DIALOGUE: the face
 * W + 4 wide beside the box; the box min(WIDTH, AREA.w - 16 - that) wide,
 * the pair centred across AREA; 16 x lines + 16 high (at least 3 lines,
 * the game's message rows; wrapped at the box's width less 24), at most
 * AREA.h - 8; its bottom 8 above AREA's; the face's bottom on the box's,
 * 4 from its side. */
UiRect kit_dialogue_layout(UiRect area, const unsigned char *text, int length, const KitDialogue *d, UiRect *face);
/* Draw it: the frame, the face (kit_face), the rows from 12, 8 inside the
 * box clipped to the box less 4 on each side (textwin.c:388-409), the
 * marker. Nothing outside CLIP and AREA is written. Returns the box. The
 * reference's marker is a small drawn triangle; the kit draws the game's
 * (kit_more_marker_at) 16 in from the box's right. */
UiRect kit_dialogue(Canvas *c, UiRect clip, UiRect area, const unsigned char *text, int length, const KitDialogue *d);
UiRect kit_dialogue_markup(Canvas *c, UiRect clip, UiRect area, const char *markup, const KitDialogue *d);

typedef struct {
    KitFrameStyle style;
    KitFrame frame;
    int centered;           /* centre each row (window +0x270 bit 7) */
    int modal;              /* dim the canvas behind it */
    int reveal, page;
    unsigned int tick;
    int open;               /* ticks since it opened for the scale-in; < 0 open */
    int ink;                /* font block; 0 default */
} KitBox;

static inline KitBox kit_box_default(void)
{
    KitBox b = {KIT_FRAME_FRAMED, {-1, 0, 0, 0, 0, 0}, 0, 0, -1, 0, 0, -1, 0};
    return b;
}

/* A framed window sized to TEXT (width = text + 16, height = 16 x lines +
 * 8, MenuText_OpenMessageWindow.c:36-58) centred in AREA, rows at x + 8,
 * y + 4 (13 under a title). Returns its rect. */
UiRect kit_text_box(Canvas *c, UiRect clip, UiRect area, const unsigned char *text, int length, const KitBox *box);
UiRect kit_text_box_markup(Canvas *c, UiRect clip, UiRect area, const char *markup, const KitBox *box);
/* The same in a given rect. */
void kit_text_box_in(Canvas *c, UiRect clip, UiRect r, const unsigned char *text, int length, const KitBox *box);

/* A row of a choice or list window. */
typedef struct {
    const char *label;      /* markup */
    const char *value;      /* optional second column, right-aligned, font block 12 */
    int disabled;
    int item_icon;          /* item id for a 16x16 icon before the label; -1 none */
} KitRow;

typedef struct {
    KitFrameStyle style;    /* KIT_FRAME_LIST by default */
    KitFrame frame;
    int selected;           /* row, -1 none */
    int first;              /* first row in view */
    int visible;            /* rows in view; 0 = all that fit */
    int header;             /* 0 none, 1 the win_sys_2_1 strip, 2 the com_signal header */
    int scrollbar;          /* draw it when rows do not fit */
    int modal;
    int row_h;              /* 0 = 16 */
    UiRect *hits;           /* optional, one rect per row (zero when out of view) */
} KitList;

static inline KitList kit_list_default(void)
{
    KitList l = {KIT_FRAME_LIST, {-1, 0, 0, 0, 0, 0}, -1, 0, 0, 0, 1, 0, 0, NULL};
    return l;
}

/* A list window in R: frame, rows with the choice indicator at x 6 and
 * text after it, the selected row in font block 9 (Obj_DrawChoiceIndicators.c),
 * a scrollbar at the right when needed. */
void kit_list_window(Canvas *c, UiRect clip, UiRect r, const KitRow *rows, int count, const KitList *list);
/* The size a list window needs for these rows (VISIBLE rows tall). */
UiRect kit_list_window_size(const KitRow *rows, int count, int visible, KitFrameStyle style);

/* ---- bars and gauges ---- */

/* A flat selection bar with the kit's one-pixel shade under it. */
void kit_select_bar(Canvas *c, UiRect clip, UiRect r, unsigned int rgba);
/* A flat gauge: TRACK under VALUE / MAX of FILL. */
void kit_gauge(Canvas *c, UiRect clip, UiRect r, long value, long max, unsigned int fill, unsigned int track);
/* The game's crop bar (UiImage_SetWidthPercent; Hensei_4bit: frame rects
 * 3, 4, 3 mirrored in palette bank 3, fill rect 5 in bank 4, 62x6 inside)
 * at X, Y, W wide (0 = its own 70). The fill is cropped from the left at
 * PERCENT, at least a pixel above 0. */
void kit_gauge_art(Canvas *c, UiRect clip, int x, int y, int w, int percent);
/* The battle forecast bar (bt_win_gauge rect 7, bank 5, 64x21;
 * UiWindow_SetPercentAndValue.c:19-96). */
void kit_forecast_bar(Canvas *c, UiRect clip, int x, int y, int percent);
/* The battle face window's vertical gauge (bt_win_gauge rect 2, 17x42,
 * filling from the bottom; UiWindowUnitFaceText.c:256-280) over its
 * backing (rect 3). */
void kit_vertical_gauge(Canvas *c, UiRect clip, int x, int y, int percent, int palette);

/* ---- numbers from digit art ---- */

typedef enum {
    KIT_DIGITS_LARGE,   /* com_figure rects 0-9, 8x10 */
    KIT_DIGITS_MEDIUM,  /* com_figure rects 12-21, 8x8 */
    KIT_DIGITS_SMALL,   /* com_figure rects 24-33, 6x8 */
    KIT_DIGITS_PARTY,   /* Hensei_4bit rects 13-22, 8x8 */
    KIT_DIGITS_BATTLE,  /* bt_battle_status rects 3-12, 10x12 */
    KIT_DIGITS_SAVE,    /* Save_Load rects 33-42 */
    KIT_DIGITS_COUNT,
} KitDigits;

typedef struct {
    int min_digits;     /* pad to this many places */
    int zero_pad;       /* with zeros, else blanks (UiNumber's flag bit 4) */
    int align;          /* KIT_LEFT: X is the left edge; KIT_RIGHT: the right edge; KIT_CENTER */
    int spacing;        /* added between digits */
    int palette;        /* texture palette bank */
    KitPaint paint;     /* zero = plain */
} KitNumber;

/* VALUE in digit images, digit d = rect base + d (UiElementRuntime.c:66).
 * Returns the width drawn. C NULL measures. */
int kit_number(Canvas *c, UiRect clip, int x, int y, KitDigits family, long value, const KitNumber *n);

/* ---- pictures ---- */

enum { KIT_FACE_BOTTOM = 0, KIT_FACE_CENTER = 1 };
/* Face FACE_ID in R, clipped to it: its draw point on R's bottom centre
 * (KIT_FACE_BOTTOM), or the picture centred. FLIP mirrors it, as the game
 * mirrors the speaker on the right. 0 on success. */
int kit_face(Canvas *c, UiRect clip, UiRect r, int face_id, int flip, int mode, KitPaint paint);
/* Faces are drawn from their bottom edge and hats and crests grow them
 * upward, so the eyes sit about this far above the bottom whatever the
 * height (port/ui view_party.c:180-184, over all 283 faces). */
enum { KIT_FACE_EYE_ABOVE_BOTTOM = 50 };
/* A W x H window of face FACE_ID with its top-left at X, Y
 * (view_party.c:186-200): centred across the picture; from row TOP when
 * TOP >= 0, else with the eye line two fifths down the window. A picture
 * narrower than W is drawn whole, centred in the window; a window running
 * past the picture's top or bottom is cut there. PAINT's flip mirrors the
 * picture. 0 when the face loads (nothing is drawn for W or H <= 0). */
int kit_face_crop(Canvas *c, UiRect clip, int x, int y, int face_id, int w, int h, int top, KitPaint paint);
/* The 32x40 menu unit picture of atl entry ENTRY at X, Y, on its
 * {0, 1, 0, 2} cycle at TICK. */
int kit_unit_picture(Canvas *c, UiRect clip, int x, int y, int entry, unsigned int tick, KitPaint paint);
/* Item ITEM_ID's 16x16 icon. */
int kit_item_icon(Canvas *c, UiRect clip, int x, int y, int item_id, KitPaint paint);
/* Icon and name (message 11000 + item) in R; returns the text's width. */
int kit_item_row(Canvas *c, UiRect clip, UiRect r, int item_id, const KitTextStyle *style);
/* Rect INDEX (0-21) of the status_icon texture, 16x16. */
int kit_status_icon(Canvas *c, UiRect clip, int x, int y, int index, KitPaint paint);
/* Any rect of any UI texture, unscaled, with its top-left at X, Y. */
int kit_sprite(Canvas *c, UiRect clip, int x, int y, const char *texture, int rect, int palette, KitPaint paint);
/* The same stretched over DST. */
int kit_sprite_fit(Canvas *c, UiRect clip, UiRect dst, const char *texture, int rect, int palette, KitPaint paint);
/* A rect as a three-slice across R (left LEFT pixels and right RIGHT
 * pixels kept, the middle stretched), or top to bottom with VERTICAL. */
int kit_three_slice(Canvas *c, UiRect clip, UiRect r, const char *texture, int rect, int palette, int left, int right,
                    int vertical, KitPaint paint);

/* ---- cursors and marks ---- */

/* The sword cursor (com_swordcursor rect 0) pointing at TIP_X, TIP_Y from
 * above, bobbing as the map cursor does (MapCursor_DrawTexture.c:25-53). */
void kit_sword_cursor(Canvas *c, UiRect clip, int tip_x, int tip_y, unsigned int tick);
/* The same with the menu grid's softer bob (ov007). */
void kit_grid_cursor(Canvas *c, UiRect clip, int tip_x, int tip_y, unsigned int tick);
/* The scroll arrow (com_figure rect 0x26), pointing up, or down. */
void kit_scroll_arrow(Canvas *c, UiRect clip, int x, int y, int down);
/* The L/R page arrow (com_signal rect 0), pointing right, or left. */
void kit_page_arrow(Canvas *c, UiRect clip, int x, int y, int left);

/* ---- button glyphs, hints, strips ---- */

/* The glyph for DS button GLYPH on DEVICE / PAD (glyphs.h): the game's
 * com_key art, a keycap, or a pad shape. Returns its width. C NULL
 * measures. */
int kit_button(Canvas *c, UiRect clip, int x, int y, UiGlyph glyph, UiDevice device, UiPadLayout pad);
/* The colours of a pad shape button (a face button the game has no art
 * for): the lightest and darkest opaque texels of the game's own lettered
 * button, com_key's A cell, by luma 3R + 6G + B (port/ui widgets.c:196-221).
 * 0 when sampled from the art; -1 when the art is unavailable, and then
 * the kit's fixed white 248 and black 24. Either pointer may be NULL. */
int kit_button_colors(unsigned int *light, unsigned int *dark);
/* A keycap with LABEL (ASCII), at least 16 wide. */
int kit_keycap(Canvas *c, UiRect clip, int x, int y, const char *label);

typedef struct {
    UiGlyph glyph;
    const char *label;      /* markup */
} KitHint;

typedef struct {
    UiDevice device;
    UiPadLayout pad;
    unsigned int band;      /* band colour; 0 = the kit's dark band */
    int ink;
    int align;              /* KIT_RIGHT (the default look) or KIT_LEFT */
} KitHints;

/* Hints in BAND (16 high), HITS getting each one's rect. A label's inline
 * graphics (code 11, "{A}") are left out, drawn and measured (KitTextStyle
 * no_inline): the hint's glyph is already the button. */
void kit_hint_bar(Canvas *c, UiRect clip, UiRect band, const KitHint *hints, int count, const KitHints *options,
                  UiRect *hits);
/* A dark band with a hairline, the status strip's ground. */
void kit_band(Canvas *c, UiRect clip, UiRect band, unsigned int rgba, int line_below);

/* What a status strip shows. */
typedef struct {
    int title_message;      /* the title as a game message (> 0), else */
    const char *title;      /* the title as markup; NULL none */
    long gil;               /* the money at the right, after the game's "Gil" (message 18014); < 0 not shown */
    int title_ink;          /* the title and "Gil" (port/ui's header ink 15) */
    int value_ink;          /* the number (port/ui's ink 17) */
} KitStatus;

static inline KitStatus kit_status_default(void)
{
    KitStatus s = {0, NULL, -1, 15, 17};
    return s;
}

/* The status strip in BAND (16 high at the canvas's top in port/ui): the
 * band in (12, 10, 14) at 200 and a warm hairline on the row just below
 * it, the title 8 in from the left, the money right-aligned 8 in from the
 * right with "Gil" after it (port/ui widgets.c:324-339, which draws it at
 * 0, 0, 640 wide). The title gets BAND's width less 16 (less 124 when the
 * money shows, its 100-wide box 8 in from the right), where the reference gives it a fixed 300. S NULL draws the
 * band alone. */
void kit_status_strip(Canvas *c, UiRect clip, UiRect band, const KitStatus *s);

/* ---- small pieces ---- */

/* LABEL at R's left and VALUE (markup) at its right. */
void kit_label_value(Canvas *c, UiRect clip, UiRect r, const char *label, const char *value, int label_ink,
                     int value_ink);
/* A one-pixel rule. */
void kit_divider(Canvas *c, UiRect clip, int x, int y, int w, unsigned int rgba);
/* Text tabs across R: LABELS (markup), the selected one in SELECTED_INK
 * over a bar. HITS optional. Returns the width used. */
int kit_text_tabs(Canvas *c, UiRect clip, UiRect r, const char *const *labels, int count, int selected, UiRect *hits);
/* "n/m". */
void kit_page_count(Canvas *c, UiRect clip, UiRect r, int page, int pages, int ink);

/* The kit's selection colour at ALPHA 0..255. */
unsigned int kit_select_color(int alpha);

#endif
