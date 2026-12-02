/* The shell scenes' state for the one-screen views (title, name entry,
 * save/load, credits), read from game memory only
 * (docs/native/views/shell.md). Nothing here calls a game function. */
#ifndef PORT_UI_READ_SHELL_H
#define PORT_UI_READ_SHELL_H

#include <stdint.h>

#include "canvas.h"

/* ---- title (scene 9, overlay 10) ---- */

enum { TITLE_ROWS = 5, TITLE_BINARY = 2, TITLE_LANGUAGES = 4 };

typedef struct {
    uint32_t base;                  /* gTitle */
    int image_visible, menu_visible, binary_visible, language_visible, strip_visible;
    int image_opacity, menu_opacity;          /* +0x104, +0x108: 0..31 */
    int cursor, binary_cursor, language_cursor; /* +0xec, +0xf0, +0xf4 */
    int available[TITLE_ROWS];                /* rows 1-3 from +0xfc/+0xf8/+0x100 */
} TitleSnapshot;

/* 0 unless the title overlay is loaded with its windows in place. */
int title_read(TitleSnapshot *t);
/* The logo and intro effects of scene 9 (the title's effect sequences, or
 * scene 9 before the title is ready): overlay 10 loaded, the image group
 * window hidden. */
int title_effects(void);

/* ---- name entry (overlay 12) ---- */

enum { NAME_SLOTS = 9, NAME_ROWS_MAX = 6, NAME_COLS_MAX = 10, NAME_LAYOUTS = 3, NAME_HITS = 16 };

typedef struct {
    uint32_t base;                  /* gNameEntryWindow */
    int state;                      /* +0x84: 2 input, 3 confirm prompt */
    int mode;                       /* +0x85: 0 character, 1 clan */
    int layout, variant;            /* +0x86, +0x87 */
    int focus;                      /* +0x88: 0 keyboard, 1 layouts, 2 actions, 3 slots */
    int can_delete, can_commit;     /* +0x8c bits 0 and 1 */
    int rows, cols;                 /* keyboard +0x87, +0x88 */
    int focus_row, focus_col;       /* keyboard +0x8c, +0x90 (-1 unfocused) */
    int message_base;               /* keyboard cell 0's message id */
    int kb_x0, kb_y0, kb_x1, kb_y1; /* keyboard +0xa4..+0xb0, DS touch pixels */
    int cell_w, cell_h;             /* the keyboard list's cell size */
    int selector_selected, selector_focus; /* layout selector +0x85, +0x88 */
    int action_focus;               /* actions +0x88: 0 Delete, 1 Done, -1 */
    int action_alternate;           /* actions +0x8c: bit per action, its alternate art */
    int actions_blocked;            /* actions +0x90 bit 0 */
    int slot_count, cursor, slot_focus;  /* text slots +0x85, +0x87, +0x88 */
    unsigned char slots[NAME_SLOTS];     /* glyph per slot, 1 = blank */
    int hit_count;
    UiRect hits[NAME_HITS];         /* +0x98 HitRectSet: 0-2 layouts, 3 Delete, 4 Done, 5-13 slots */
} NameSnapshot;

int name_read(NameSnapshot *n);
/* Overlay 12's name entry while it loads (NAME+0x84 == 0, its child
 * windows not made yet, so name_read declines): 1 + NAME+0x85 (1 the
 * character, 2 the clan), else 0. */
int name_loading(void);

/* ---- save / load (scene 8, overlay 9) ---- */

typedef struct {
    int present;
    int units, quests;
    unsigned char name[20];         /* sanitised as the row drawer does */
    int difficulty, complete;       /* h20 low byte, bit 15 */
    int level;
    int hours, minutes, seconds;
} SaveSlot;

typedef struct {
    uint32_t base;                  /* gSaveMenu */
    int mode;                       /* gSaveMenuMode: 0 load, 1 save, 2 Game Complete save, 3 load (title row 3) */
    int rows_enabled;               /* +0x1c */
    int selected;                   /* +0x20 */
    int busy;                       /* +0x2c */
    int slot_select;                /* slot rects registered: the slot list takes input */
    SaveSlot slots[2];
    UiRect hits[2];                 /* the slot rows' DS touch rects */
    int shown;                      /* the window is visible (+0x78 bit 2): 0 once hidden for the exit */
} SaveSnapshot;

int save_read(SaveSnapshot *s);

/* ---- credits (scene 10, overlay 15) ---- */

typedef struct {
    int phase, alpha, page, last;   /* window +0x91, +0x90, +0x92, +0x93 */
    char back[32], page_name[32];   /* UI texture names */
} CreditsSnapshot;

int credits_read(CreditsSnapshot *c);

/* ---- shared ---- */

/* Open Obj windows (not closed) of kinds textwin does not draw. */
int shell_foreign_windows(void);
/* Open Obj windows of kinds 0-2. */
int shell_text_windows(void);
/* FFTA2_SHELL_TRACE: log the visible root UiObj handlers when they change. */
void shell_trace_roots(const char *tag);

#endif
