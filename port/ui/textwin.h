/* The game's text windows as one native widget: a read-only reader of the
 * Obj message (kind 0), framed (kind 1) and list (kind 2) windows and their
 * TextObject rows (docs/native/views/windows.md sections 0-2 and 5), a
 * renderer that lays them out on the 640x360 grid in the game's art and
 * font, and the pointer mapping that drives them with DS input
 * (docs/superpowers/specs/2026-12-01-onescreen-ui-design.md section 2). */
#ifndef PORT_UI_TEXTWIN_H
#define PORT_UI_TEXTWIN_H

#include <stdint.h>

#include "canvas.h"

enum {
    TEXTWIN_MAX = 6,        /* windows kept per read */
    TEXTWIN_ROWS = 24,      /* rows kept per window */
    TEXTWIN_GLYPHS = 62,    /* TextObject glyph slots, +0x24 .. +0x11c */
    TEXTWIN_GRAPHICS = 4,   /* TextObject inline graphics, +0x128 */
};

/* An inline graphic (text code 11): its id and offset from the row. */
typedef struct { uint32_t id; int x, y; } TextGraphic;

/* One TextObject row. Only the revealed prefix of the text is kept: glyph
 * i is revealed when slot i's countdown is 0, and the countdowns are
 * cumulative, so the revealed glyphs are a prefix. */
typedef struct {
    int object_id;          /* TextObject +0x08 */
    int x, y;               /* DS pixels, +0x0a / +0x0c */
    int glyphs;             /* occupied slots */
    int revealed;           /* 0 while the row is hidden or delayed */
    unsigned char text[TEXTWIN_GLYPHS + 1];   /* revealed glyph bytes, 0-terminated */
    unsigned char xoff[TEXTWIN_GLYPHS];       /* glyph i's x offset from x */
    unsigned char palette[TEXTWIN_GLYPHS];    /* glyph i's palette offset (slot bits 10-14) */
    int width;              /* DS pixels of the whole row, revealed or not */
    int graphic_count;
    TextGraphic graphics[TEXTWIN_GRAPHICS];
    int column;             /* 0 primary, 1 secondary (framed +0x368, list +0x474) */
    int choice;             /* choice or list row index, -1 for plain text */
    int disabled;           /* choice flags bit 0 / list row flags bit 0 */
} TextRow;

enum { TEXTWIN_MESSAGE = 0, TEXTWIN_FRAMED = 1, TEXTWIN_LIST = 2 };

typedef struct {
    int kind, id;
    UiRect rect;            /* DS rect, base +0x10 .. +0x16 */
    int lifecycle, status;  /* +0x1a0, +0x1a4 */
    int draw_enabled;       /* +0x270 bit 2 */
    int current;            /* +0x270 bit 4: receives keys */
    int centered;           /* kind 1: +0x270 bit 7 */
    /* kinds 0/1 page state (text +0x274); -1 for lists */
    int page_state;         /* +0x14: 0 opening, 1 revealing, 2 shown, 3 next page, 4 done, 5 pause, 7 choosing, 8 outside wait */
    int advance_mode;       /* +0x10 */
    int more_pages;         /* +0x04 > 0: a page follows */
    int waits_a;            /* the shown page advances on A */
    int more_marker;        /* kind 0 draws its "more" marker */
    /* choices (kinds 0/1, state 7) or list rows (kind 2) */
    int cursor_shown;       /* the game draws the cursor (list: +0x832 and status != 1; text: state 7) */
    int choosing;           /* the cursor takes keys (current window) */
    int choice_count;
    int cursor;             /* selected choice / row */
    int first_visible;      /* list: first row in view (else 0) */
    int visible_rows;       /* list: rows in view (else choice_count) */
    /* kind 0 */
    int placement;          /* +0x35c 0 top-left, 1 top-right, 2 bottom-left, 3 bottom-right; -1 otherwise */
    int face;               /* +0x360 != 0 */
    int face_id;            /* face%03d of the shared event face texture, -1 unknown */
    int face_flipped;
    int frame_style;        /* kind 1 +0x388 (1 = no frame); -1 otherwise */
    int row_count;
    TextRow rows[TEXTWIN_ROWS];
} TextWindow;

typedef struct {
    int count;
    TextWindow w[TEXTWIN_MAX];
} TextWindows;

/* Every Obj window of kind 0-2 whose status is not closed (5), in the
 * game's list order. Returns the count. Reads RAM only. */
int textwin_read(TextWindows *out);

enum {
    TEXTWIN_MODAL,          /* centred over AREA, which is dimmed */
    TEXTWIN_DIALOGUE,       /* bottom-centre of AREA, ~448 wide, portrait beside it */
    TEXTWIN_INLINE,         /* fills AREA */
};

/* The box textwin_draw draws W in for AREA and STYLE. */
UiRect textwin_layout(const TextWindow *w, UiRect area, int style);
/* Row ROW's band (box-wide, 16 px) inside BOX; 0 when the row is not laid
 * out (a list row out of view). */
int textwin_row_band(const TextWindow *w, UiRect box, int row, UiRect *band);
/* Draw W. Nothing outside AREA is written. */
void textwin_draw(Canvas *c, const TextWindow *w, UiRect area, int style);

/* W's rows alone where the DS draws them, its screen's origin at OX, OY:
 * a frameless window's text over its picture, 1:1. */
void textwin_draw_at(Canvas *c, const TextWindow *w, int ox, int oy, UiRect clip);

/* A click at X, Y on W drawn in box DRAWN. A choice or list row starts
 * steering the cursor there and then confirms; a page waiting for A gets
 * A. Returns 1 when the click is inside DRAWN. */
int textwin_pointer(const TextWindow *w, UiRect drawn, float x, float y);
/* Once per frame with a fresh read: one press at a time toward the clicked
 * row, re-reading the cursor each frame, then A. */
void textwin_steer(const TextWindows *windows);
void textwin_steer_cancel(void);

#endif
