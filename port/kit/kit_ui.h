/* The kit's stateful layer: what makes a composition interactive. Input
 * edges and key repeat, list and grid navigation, window open and close,
 * eased values, the typewriter, counting numbers, a stack of modal
 * windows and free-form focus, each built on the pure curves of
 * kit_anim.h.
 *
 * Every struct is plain data the caller owns: no allocation, no globals,
 * no ROM. Time is a tick count (1/60 s, one update of the game's UI task)
 * the caller passes in; nothing reads a clock. Every function is total: a
 * NULL pointer or an out-of-range argument is a no-op (or gives the empty
 * answer). Nothing here plays a sound: steps return the KitSound id to
 * play (KIT_UI_NO_SOUND for none) and the host plays it, with kit_ui_play
 * or its own player.
 *
 * Where a behaviour is the game's, the comment cites the decompiled source
 * (src/main); everything else is marked as the kit's own choice. */
#ifndef PORT_KIT_UI_H
#define PORT_KIT_UI_H

#include "kit_sound.h"
#include "kit_widgets.h"
#include "kit_window.h"

/* No sound. kit_sound(0) would still reach the host's player, so test
 * the returned id or play it with kit_ui_play. */
enum { KIT_UI_NO_SOUND = 0 };
/* kit_sound(SOUND) when SOUND is a sound (> 0); returns what kit_sound
 * returns, 0 for KIT_UI_NO_SOUND. */
int kit_ui_play(int sound);

/* ---- input ---- */

/* The kit's buttons, as a bitmask (the kit's own bits, not the game's).
 * In the game's pad bits: up 0x40 and down 0x80 move a list
 * (Obj_ProcessListInput.c:216, :246), 0x20 and 0x10 are the sideways
 * keys (:275-279), and its text code advances on 0x1 and cancels on 0x2
 * (ObjMessageMarker.c:56). */
enum {
    KIT_KEY_UP = 1 << 0,
    KIT_KEY_DOWN = 1 << 1,
    KIT_KEY_LEFT = 1 << 2,
    KIT_KEY_RIGHT = 1 << 3,
    KIT_KEY_CONFIRM = 1 << 4,
    KIT_KEY_CANCEL = 1 << 5,
    KIT_KEY_PAGE_PREV = 1 << 6, /* page up a list (the kit's; see kit_menu_step) */
    KIT_KEY_PAGE_NEXT = 1 << 7,
    KIT_KEY_MENU = 1 << 8,
    KIT_KEY_ALL = (1 << 9) - 1,
    /* The keys that repeat while held. The game's pad repeats only the
     * bits of its repeat mask 0xff0 (Pad.c:31, :74, :79): the direction
     * bits above repeat, 0x1 and 0x2 never do. The page keys repeat as the
     * game's paging repeats (Obj_ProcessListInput.c:170, :186 test the
     * repeat bits); menu is the kit's and does not. */
    KIT_KEY_REPEATING = KIT_KEY_UP | KIT_KEY_DOWN | KIT_KEY_LEFT | KIT_KEY_RIGHT | KIT_KEY_PAGE_PREV | KIT_KEY_PAGE_NEXT,
};

/* One frame of input. The host sets X, Y, DOWN and WHEEL (or calls
 * kit_input_pointer) and then calls kit_input_step with the held keys;
 * the step fills the edges. All zero is a valid start. */
typedef struct {
    /* set by the host each frame */
    int x, y;               /* pointer position on the canvas */
    int down;               /* pointer button or touch held */
    int wheel;              /* wheel steps this frame, positive toward the user (down a list) */
    /* filled by kit_input_step */
    unsigned int held;      /* KIT_KEY_* held this frame (after the opposite-direction rule) */
    unsigned int pressed;   /* went down this frame */
    unsigned int released;  /* went up this frame */
    unsigned int repeat;    /* acts this frame: the press, then key repeat (KIT_KEY_REPEATING keys only) */
    int pointer_pressed, pointer_released, pointer_moved;
    /* kept between steps */
    unsigned int tick;      /* the last step's tick */
    unsigned int since;     /* the tick the held set last changed */
    int started;
    int last_x, last_y, last_down;
} KitInput;

/* Set the pointer fields for the next kit_input_step. */
void kit_input_pointer(KitInput *in, int x, int y, int down, int wheel);
/* Advance to TICK with HELD (KIT_KEY_* bits; others are dropped).
 * As the game's Pad_Update (Pad.c:37-88): up with down keeps up and left
 * with right keeps left (:53-58 drop 0x80 beside 0x40 and 0x10 beside
 * 0x20); a key repeats on the ticks
 * kit_key_repeat names (the press, then from 17 ticks every 4), counted
 * from the tick the whole held set last changed, so pressing or releasing
 * any key restarts the repeat (:64-86). A tick that skips ahead still
 * repeats if a repeat tick fell in the gap; a tick that goes back
 * restarts the count. */
void kit_input_step(KitInput *in, unsigned int held, unsigned int tick);
/* Clear KEYS from this frame's pressed and repeat edges (a layer that
 * handled them keeps the next one from seeing them). */
void kit_input_consume(KitInput *in, unsigned int keys);

/* ---- list and grid menus ---- */

/* Item ITEM is disabled (shown grey, confirm refused). */
typedef int (*KitMenuDisabledFn)(void *user, int item);
/* Item ITEM's rect on the canvas, a zero rect when it is not shown. */
typedef UiRect (*KitMenuRectFn)(void *user, int item);

typedef struct {
    int count;              /* items */
    int selected;           /* item */
    int first;              /* first row in view (a row is COLUMNS items) */
    int visible;            /* rows in view; <= 0 = every row */
    int columns;            /* items per row; <= 1 = a list */
    int wrap;               /* wrap at the ends (on a fresh press only, as the game) */
    unsigned long long disabled_bits; /* bit N: item N (< 64) is disabled */
    KitMenuDisabledFn disabled;       /* or ask this (either one disables) */
    void *user;
    /* Pointer geometry, the first one set is used: */
    KitMenuRectFn rect;     /* a rect per item */
    const UiRect *hits;     /* or HIT_COUNT rects, item-indexed: kit_list_window's KitList.hits */
    int hit_count;
    UiRect area;            /* or fixed rows: the view's row r, column c at AREA.x + c * AREA.w / COLUMNS, */
    int row_h;              /* AREA.y + r * ROW_H (both must be > 0) */
    int hover_selects;      /* the pointer moving over an item selects it (mouse; the kit's) */
    int outside_cancel;     /* a press and release outside every item cancels */
    /* pointer state, kept between steps */
    int hover;              /* item under the pointer, -1 none */
    int latch;              /* the selection changed during this press */
    int outside;            /* this press began outside every item */
} KitMenu;

typedef struct {
    int moved;              /* the selection or the view moved */
    int confirmed;          /* confirm on an enabled item */
    int cancelled;
    int refused;            /* confirm on a disabled item */
    int side;               /* -1 left, +1 right on a one-column menu (the game reports these, does not move) */
    int item;               /* the selection after the step, -1 when the menu is empty */
    int sound;              /* KitSound to play, KIT_UI_NO_SOUND none */
} KitMenuEvent;

/* A menu of COUNT items, VISIBLE rows in view, COLUMNS per row, wrapping
 * (the game's lists wrap), the first item selected. */
void kit_menu_init(KitMenu *m, int count, int visible, int columns);
/* Select ITEM (clamped) and scroll it into view. */
void kit_menu_select(KitMenu *m, int item);
/* Rows in all, and whether ITEM is disabled. */
int kit_menu_rows(const KitMenu *m);
int kit_menu_disabled(const KitMenu *m, int item);
/* The item under canvas point X, Y, or -1. */
int kit_menu_item_at(const KitMenu *m, int x, int y);

/* One step of the menu on this frame's input. One action a step, in the
 * game's order (Obj_ProcessListInput.c:58-279; UiList_HandleInput.c:21-49):
 *   pointer: pressing or dragging over an item selects it; releasing over
 *     the selected item confirms unless the selection changed during this
 *     press; a press and release outside every item cancels when
 *     OUTSIDE_CANCEL is set (UiList_UpdateNavigation.c:69-121);
 *   confirm (pressed): confirmed, or refused on a disabled item; nothing on
 *     an empty menu (Obj_ProcessListInput.c:101-114, UiList_HandleInput.c:30-44);
 *   cancel (pressed) (Obj_ProcessListInput.c:115-121);
 *   page keys (repeat): a page of rows, keeping the row within the view;
 *     at the first page to the first row, then (a fresh press, WRAP) to the
 *     last page (Obj_ProcessListInput.c:165-215, UiList_UpdateNavigation.c:192-235;
 *     the game pages with key 0x400 held plus up or down, the kit with its
 *     own page keys);
 *   up, down (repeat): a row; at an end, a fresh press with WRAP wraps
 *     (Obj_ProcessListInput.c:216-274, UiList_UpdateNavigation.c:244-278);
 *     in a grid, down in a column with no cell below acts as the bottom
 *     (the kit's: the game scrolls the view there when it can,
 *     UiList_UpdateNavigation.c:258-271);
 *   left, right (repeat): a column in a grid, wrapping on a fresh press
 *     within the row (UiList_UpdateNavigation.c:288-328); right past the
 *     end of a short row goes to its first column, as the game's
 *     :329-333, but only with WRAP (the game's does it always); SIDE on a
 *     list (Obj_ProcessListInput.c:275-279);
 *   wheel (the kit's): a row a step, never wrapping.
 * The game scrolls a list row over 4 ticks (4 pixels a tick, :281-293)
 * and pages from its scrollbar by touch (:123-161); the kit does neither:
 * FIRST changes at once, and the scrollbar is not a pointer target. A
 * one-item list makes no move sound (the game's plays one, :232-234).
 * Disabled items are not skipped: the cursor lands on them and confirm is
 * refused (Obj_ProcessListInput.c:103-107). Sounds: move, confirm, cancel,
 * error (Obj_ProcessListInput.c:79, :106, :111, :119). The view scrolls
 * just enough to keep the selection in it. IN NULL is no input. */
KitMenuEvent kit_menu_step(KitMenu *m, const KitInput *in);

/* LIST's selected, first and visible from a one-column menu, so
 * kit_list_window draws it (FIRST is an item index there). The drawing
 * agrees when the menu's VISIBLE is what fits in the list's rect
 * (kit_list_window shows min(visible, fit) rows). kit_list_window draws
 * one column; a grid needs its own drawing. */
void kit_menu_fill_list(const KitMenu *m, KitList *list);
/* ROWS[i].disabled from the menu, for the first COUNT rows. */
void kit_menu_fill_rows(const KitMenu *m, KitRow *rows, int count);

/* ---- window open and close ---- */

typedef enum {
    KIT_WINDOW_CLOSED,
    KIT_WINDOW_OPENING,
    KIT_WINDOW_OPEN,
    KIT_WINDOW_CLOSING,
} KitWindowPhase;

typedef struct {
    int phase;              /* KitWindowPhase; all zero is closed */
    unsigned int start;     /* tick the curve is counted from */
} KitWindowState;

/* The game can hold a window a few ticks before its scale moves
 * (transitionDelayTicks, Obj_UpdateFramedWindow.c:18-19, :46-47); the kit
 * starts the curve at once (delay a call to open or close for that).
 * Start opening at TICK. Returns KIT_SOUND_WINDOW_OPEN (Obj_RequestOpen.c:8),
 * or no sound when it is already open or opening. Opening a closing
 * window continues from its present scale. */
int kit_window_state_open(KitWindowState *w, unsigned int tick);
/* Start closing at TICK. Returns KIT_SOUND_WINDOW_CLOSE (Obj_RequestClose.c:8),
 * or no sound when it is closed or already closing (Obj_RequestClose.c:6).
 * Closing an opening window continues from the first step of the closing
 * curve at or under its present scale (the kit's: kit_window_scale closes
 * from 0x1000 only). */
int kit_window_state_close(KitWindowState *w, unsigned int tick);
/* Advance to TICK: opening becomes open once the scale reaches 0x1000,
 * closing becomes closed once it reaches 0 (Obj_UpdateFramedWindow.c:27-33,
 * :56-62). Returns 1 on the step the phase changes. */
int kit_window_state_step(KitWindowState *w, unsigned int tick);
/* The fx12 scale at TICK (kit_window_scale): 0 closed, 0x1000 open. */
int kit_window_state_scale(const KitWindowState *w, unsigned int tick);
/* Whether to draw the frame at all at TICK (scale above 0). KitFrame's
 * scale 0 means full size, so a zero scale must not be drawn. */
int kit_window_state_drawn(const KitWindowState *w, unsigned int tick);
/* Whether to draw the content: only while open, as the game shows a
 * window's text when the scale-in ends and hides it when closing starts
 * (Obj_UpdateFramedWindow.c:24, :33, :48). The game steps a window's text
 * and choices only while it is open (:37-43), so input goes to it only
 * then. */
int kit_window_state_content(const KitWindowState *w);
/* F->scale for TICK; returns kit_window_state_drawn. */
int kit_window_state_frame(const KitWindowState *w, unsigned int tick, KitFrame *f);

/* ---- eased values ---- */

typedef enum {
    KIT_EASE_LINEAR,
    KIT_EASE_IN,            /* quadratic */
    KIT_EASE_OUT,
    KIT_EASE_IN_OUT,
    KIT_EASE_BACK,          /* out, overshooting by about 10% before settling */
    KIT_EASE_GAME_OUT,      /* the game's ease-out arrival: sine (UiSequence op 1 flag 1, kit_sequence_tween) */
    KIT_EASE_GAME_IN,       /* the game's ease-in departure: 1 - cosine (flag 2) */
    KIT_EASE_COUNT,
} KitEase;

/* Progress 0..4096 (fx12) K of D ticks into EASE (KIT_EASE_BACK goes past
 * 4096 on the way). K is clamped to 0..D; D <= 0 is done. An unknown EASE
 * is linear. */
int kit_ease(int ease, int k, int d);

typedef struct {
    int from, to;
    unsigned int start;
    int duration;           /* ticks; <= 0 is at TO at once */
    int ease;               /* KitEase */
} KitTween;

void kit_tween_start(KitTween *t, int from, int to, unsigned int tick, int duration, int ease);
/* From its value at TICK toward TO, over the same duration and ease. */
void kit_tween_retarget(KitTween *t, int to, unsigned int tick);
int kit_tween_value(const KitTween *t, unsigned int tick);
int kit_tween_done(const KitTween *t, unsigned int tick);

/* ---- typewriter ---- */

enum {
    KIT_TYPEWRITER_GAP,     /* between pages, nothing shown */
    KIT_TYPEWRITER_REVEAL,  /* glyphs appearing */
    KIT_TYPEWRITER_WAIT,    /* the page shown, waiting to go on */
    KIT_TYPEWRITER_DONE,    /* past the last page */
};

typedef struct {
    const int *units;       /* glyphs and icons on each page (caller's; kit_typewriter_measure) */
    int pages;
    /* options (kit_typewriter_init sets the game's) */
    int delay;              /* 1: 2 ticks a glyph, the game's text delay; 0: a page at once (kit_reveal) */
    int fast;               /* reveal ticks a tick while confirm is held (the kit's; <= 0 = 4) */
    int page_gap;           /* ticks with nothing shown before the next page: the game's 10
                               (ObjMessageMarker.c:150-151, :59-65) */
    int auto_ticks;         /* > 0: the next page by itself after this many ticks shown (the game's
                               60, ObjMessageMarker.c:104-105, :125-131); <= 0 waits for confirm */
    int cancel_advances;    /* cancel acts as confirm (ObjMessageMarker.c:56) */
    int glyph_sound;        /* return KIT_SOUND_GLYPH when glyphs appear (TextEncodingAndInlineGraphics.c:665-669) */
    /* state */
    int page, state, clock, wait;
    int heard;              /* glyphs of the page already given a sound */
    unsigned int tick;      /* the last step's tick */
} KitTypewriter;

typedef struct {
    int revealed;           /* the page became fully shown this step */
    int advanced;           /* went to the next page */
    int finished;           /* went past the last page */
    int sound;
} KitTypewriterEvent;

/* The game's options and the first page starting at TICK. UNITS is
 * PAGES ints the caller keeps. */
void kit_typewriter_init(KitTypewriter *t, const int *units, int pages, unsigned int tick);
/* One step at TICK. A fresh confirm (or a pointer press, as the game takes
 * a touch for A, ObjMessageMarker.c:51-56) while glyphs appear shows the
 * whole page (:101); holding confirm reveals FAST times as quick (the
 * kit's); once the page is shown the next fresh confirm goes on (:132-141),
 * so the press that finished a page never also turns it. */
KitTypewriterEvent kit_typewriter_step(KitTypewriter *t, const KitInput *in, unsigned int tick);
/* What kit_message_window shows: reveal (glyphs, -1 all, 0 in the gap),
 * more (the marker while waiting for confirm), page, tick. */
int kit_typewriter_reveal(const KitTypewriter *t);
void kit_typewriter_fill_message(const KitTypewriter *t, KitMessage *m);
/* UNITS[p] for each page of encoded TEXT (kit_text_measure; needs the
 * font, so a ROM). Returns the pages, at most MAX; 0 on failure. */
int kit_typewriter_measure(const unsigned char *text, int length, int *units, int max);

/* ---- counting numbers ---- */

/* Values are clamped to +-KIT_COUNTER_LIMIT so the step arithmetic cannot
 * overflow. */
#define KIT_COUNTER_LIMIT (__LONG_MAX__ / 64)

typedef struct {
    long from, to;
    unsigned int start;
    int counting;
} KitCounter;

/* Show VALUE at once. */
void kit_counter_set(KitCounter *c, long value);
/* Count to TARGET from the value shown at TICK, min(|delta|, 20) linear
 * steps (kit_count_step); a count under way restarts from what it shows,
 * as the game's (UiWindowResourceLoadRuntime.c:307-308, :317-323). */
void kit_counter_to(KitCounter *c, long target, unsigned int tick);
long kit_counter_value(const KitCounter *c, unsigned int tick);
int kit_counter_done(const KitCounter *c, unsigned int tick);
/* Returns KIT_SOUND_COUNT_DONE on the step a count lands, as the game
 * plays it when the steps run out (UiWindowResourceLoadRuntime.c:268). */
int kit_counter_step(KitCounter *c, unsigned int tick);

/* ---- a stack of modal windows ---- */

enum { KIT_STACK_MAX = 8 };

typedef struct {
    KitWindowState window;
    void *user;
    int popped;             /* closing, to be removed when closed */
} KitStackEntry;

typedef struct {
    KitStackEntry entry[KIT_STACK_MAX]; /* bottom first; draw in this order */
    int count;
} KitStack;

/* Push a window holding USER, opening at TICK. Returns its index, -1 when
 * full. *SOUND (optional) gets the opening sound. */
int kit_stack_push(KitStack *s, void *user, unsigned int tick, int *sound);
/* Close the topmost entry not already closing. Returns the closing sound,
 * no sound when there is none. The entry stays (and draws) until it is
 * closed. */
int kit_stack_pop(KitStack *s, unsigned int tick);
/* Step every window to TICK and remove the popped ones that have closed.
 * Returns how many were removed. */
int kit_stack_step(KitStack *s, unsigned int tick);
/* The top entry (open, opening or closing), NULL when empty. */
KitStackEntry *kit_stack_top(KitStack *s);
/* The index of the entry that takes input: the top one, only when it is
 * open and not popped (the kit's: nothing takes input while the top
 * window animates); -1 otherwise. */
int kit_stack_input(const KitStack *s);

/* ---- free-form focus ---- */

/* The rect nearest to CURRENT in the direction of KEY (one of
 * KIT_KEY_UP/DOWN/LEFT/RIGHT): centres strictly that way, scored by the
 * distance along the direction plus twice the distance across it, ties
 * to the lower index; rects with no area are skipped. CURRENT when none
 * qualifies. (The kit's own rule.) */
int kit_focus_neighbor(const UiRect *rects, int count, int current, int key);

typedef struct {
    const UiRect *rects;    /* the focusable rects on the canvas */
    int count;
    int current;
    int latch;              /* as KitMenu */
} KitFocus;

/* Directions (repeat) move to kit_focus_neighbor; confirm and cancel as a
 * menu; a pointer press on a rect focuses it and releasing on the focused
 * rect confirms unless the focus changed during the press. */
KitMenuEvent kit_focus_step(KitFocus *f, const KitInput *in);

#endif
