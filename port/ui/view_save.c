/* Save / load, designed for one screen (docs/native/views/shell.md,
 * Save/load): the game's header bar widened over the canvas, the two slots
 * as a centred list in the game's slot art (`Data` layout 1, drawn as
 * SaveMenu_UpdateSlotRow sets it), the selected slot's summary beside the
 * list, over the menu's own gradient; prompts, progress and results as
 * modals. */
#include <stdio.h>

#include "dsl.h"
#include "input.h"
#include "ram.h"
#include "read_shell.h"
#include "shell_kit.h"
#include "strings.h"
#include "text.h"
#include "ui.h"
#include "view.h"
#include "widgets.h"

enum {
    KEY_A = 1, KEY_B = 2, KEY_UP = 0x40, KEY_DOWN = 0x80,
    L_SCREEN = 0, L_ROW = 1,
    ROW_W = 236, ROW_H = 70, ROW_GAP = 8,
    CELL_X = 12, CELL_Y = 33,       /* layout 1's origin: where a row's elements are placed from */
    MSG_LOAD_HEADER = 0xcb8d, MSG_SAVE_HEADER = 0xcb8e, MSG_NO_DATA = 0xcb8c,
    MSG_SAVE = 9029, MSG_LOAD = 9030, MSG_LEVEL = 9128,
};

/* header, list and detail, centred on the canvas above the hint bar */
static const UiRect header = {72, 77, 496, 20};
enum { LIST_X = 72, LIST_Y = 113, DETAIL_X = 324, DETAIL_W = 244 };
static const UiRect detail = {DETAIL_X, LIST_Y, DETAIL_W, 2 * ROW_H + ROW_GAP};
static const UiRect whole = {0, 0, UI_W, UI_H};

static const Dsl *art;
static SaveSnapshot snap;
static ShellWindows windows;
static UiRect rows[2];
static int target = -1, target_confirm, presses;
static UiHint hints[4];
static UiRect hint_hits[4];
static int nhints;
static int between; /* scene 8 before its window exists or after it is hidden */

static int match(const SceneState *scene)
{
    if (scene->sub != UI_SUB_SAVE || !ui_kit_ready())
        return 0;
    shell_trace_roots("save");
    between = 0;
    static const uint32_t roots[] = {
        0x0213350c, /* SaveMenu_HandleWindowMessage */
        0x020e2588, /* UiWindow_HandleMessageRequest: a prompt's host */
    };
    if (save_read(&snap) && snap.shown)
        return !shell_foreign_windows() && ui_roots_only(roots, 2, 0x0213350c) &&
            (art || dsl_open("Data", &art) == 0);
    /* scene 8 without the menu: before SaveMenu_Initialize has created its
     * window (SAVE+4 is 0 until SaveMenuRuntime.c:411; SAVE itself until
     * :367), and once the window is hidden for the exit (+0x78 bit 2
     * clear; which call clears it is not established) through
     * SaveMenu_Shutdown (:447-493) and the overlay's unload: the moment
     * between scenes, as the DS shows it */
    between = 1;
    return 1;
}

/* The menu's two gradient quads (layout 0, ids 1 and 2) over the canvas,
 * in the load modes' colours when loading
 * (SaveMenu_SetLeadingImageColorIndices, SaveMenuRuntime.c:203-228). */
static void draw_backdrop(Canvas *c)
{
    int load = snap.mode == 0 || snap.mode == 3;
    const DslElement *top = dsl_find(art, L_SCREEN, 0x01), *bottom = dsl_find(art, L_SCREEN, 0x02);
    if (!top || !bottom)
        return;
    DslElement a = *top, b = *bottom;
    int split = UI_H * top->h / 192;
    a.w = b.w = UI_W;
    a.h = split;
    b.h = UI_H - split;
    if (load) {
        a.color1 = 0x33, a.color2 = 0x34;
        b.color1 = 0x34, b.color2 = 0x35;
    }
    dsl_draw_image(c, whole, 0, 0, art, &a);
    dsl_draw_image(c, whole, 0, split, art, &b);
}

static void draw_header(Canvas *c)
{
    static const int bar[] = {0x05, 0x06, 0x07, 0x08, 0x09, 0x0a, 0x0b, 0x0c, 0x0d};
    shell_rebox(c, whole, art, L_SCREEN, bar, 9, header);
    int load = snap.mode == 0 || snap.mode == 3;
    ui_message(c, (UiRect){header.x, header.y + 2, header.w, 16}, load ? MSG_LOAD_HEADER : MSG_SAVE_HEADER, UI_CENTER, UI_INK);
}

/* One slot as the game's row: its frame, then (occupied) the slot number,
 * level, name, play time, members, quests and badges. */
static void draw_row(Canvas *c, int i, int x, int y)
{
    const SaveSlot *s = &snap.slots[i];
    int ox = x - CELL_X, oy = y - CELL_Y, selected = i == snap.selected;
    UiRect clip = {x - 12, y - 8, ROW_W + 24, ROW_H + 16};
    if (!snap.rows_enabled)
        return;
    if (!s->present) {
        shell_draw_group(c, clip, ox, oy, art, L_ROW, selected ? 0x38 : 0x2c);
        const DslElement *t = dsl_find(art, L_ROW, 0x5b);
        if (t)
            ui_message(c, (UiRect){ox + t->x, oy + t->y, t->w, 16}, MSG_NO_DATA, UI_CENTER, UI_INK);
        shell_draw_number(c, clip, ox, oy, art, L_ROW, 0x44, i + 1);
        return;
    }
    shell_draw_group(c, clip, ox, oy, art, L_ROW, selected ? 0x16 : 0x00);
    if (s->complete)
        shell_draw_group(c, clip, ox, oy, art, L_ROW, 0x78);
    if (s->difficulty == 0 || s->difficulty == 1)
        shell_draw_element(c, clip, ox, oy, art, L_ROW, s->difficulty ? 0x7b : 0x7a);
    shell_draw_number(c, clip, ox, oy, art, L_ROW, 0x44, i + 1);
    shell_draw_number(c, clip, ox, oy, art, L_ROW, 0x46, s->level);
    shell_draw_number(c, clip, ox, oy, art, L_ROW, 0x49, s->hours);
    shell_draw_number(c, clip, ox, oy, art, L_ROW, 0x4d, s->minutes);
    shell_draw_number(c, clip, ox, oy, art, L_ROW, 0x50, s->seconds);
    shell_draw_number(c, clip, ox, oy, art, L_ROW, 0x53, s->units);
    shell_draw_number(c, clip, ox, oy, art, L_ROW, 0x56, s->quests);
    const DslElement *t = dsl_find(art, L_ROW, 0x5a);
    if (t)
        ui_text(c, (UiRect){ox + t->x, oy + t->y, t->w, 16}, s->name, 20, UI_LEFT, UI_INK);
}

/* The selected slot's summary: the empty-slot frame widened to the panel,
 * the slot tab, then the name, level, time, members, quests and badges
 * each on its own line in the game's labels. */
static void draw_detail(Canvas *c)
{
    static const int frame[] = {0x2d, 0x2e, 0x2f, 0x30, 0x32, 0x33, 0x34, 0x35};
    shell_rebox(c, whole, art, L_ROW, frame, 8, detail);
    int ox = detail.x - CELL_X, oy = detail.y - CELL_Y;
    const SaveSlot *s = &snap.slots[snap.selected];
    shell_draw_element(c, whole, ox, oy, art, L_ROW, 0x31);   /* the tab */
    shell_draw_element(c, whole, ox, oy, art, L_ROW, 0x36);   /* "SLOT" */
    shell_draw_number(c, whole, ox, oy, art, L_ROW, 0x44, snap.selected + 1);
    int x = detail.x + 16, y = detail.y + 22, w = detail.w - 32;
    if (!s->present) {
        ui_message(c, (UiRect){detail.x, detail.y + detail.h / 2 - 8, detail.w, 16}, MSG_NO_DATA, UI_CENTER, UI_INK);
        return;
    }
    ui_text(c, (UiRect){x, y, w, 16}, s->name, 20, UI_LEFT, UI_INK);
    if (s->difficulty == 0 || s->difficulty == 1) {
        const DslElement *badge = dsl_find(art, L_ROW, s->difficulty ? 0x7b : 0x7a);
        if (badge)
            dsl_draw_image(c, whole, x + w - badge->w, y + 3, art, badge);
    }
    y += 22;
    ui_message(c, (UiRect){x, y, w, 16}, MSG_LEVEL, UI_LEFT, UI_INK_HEADER);
    ui_number(c, (UiRect){x, y, w, 16}, s->level, UI_RIGHT, UI_INK);
    y += 18;
    const DslElement *clock = dsl_find(art, L_ROW, 0x6e);
    if (clock)
        dsl_draw_image(c, whole, x, y, art, clock);
    char time[24];
    snprintf(time, sizeof time, "%d:%02d:%02d", s->hours, s->minutes, s->seconds);
    ui_ascii(c, (UiRect){x, y, w, 16}, time, UI_RIGHT, UI_INK);
    y += 18;
    const DslElement *members = dsl_find(art, L_ROW, 0x6c), *quests = dsl_find(art, L_ROW, 0x6d);
    if (members)
        dsl_draw_image(c, whole, x - 2, y, art, members);
    ui_number(c, (UiRect){x, y, w, 16}, s->units, UI_RIGHT, UI_INK);
    y += 18;
    if (quests)
        dsl_draw_image(c, whole, x - 2, y, art, quests);
    ui_number(c, (UiRect){x, y, w, 16}, s->quests, UI_RIGHT, UI_INK);
    if (s->complete) {
        const DslElement *badge = dsl_find(art, L_ROW, 0x79);
        if (badge)
            dsl_draw_image(c, whole, detail.x + detail.w - badge->w - 10, detail.y + 2, art, badge);
    }
}

static void steer(void)
{
    if (target < 0 || ui_input_pending())
        return;
    if (!snap.slot_select || windows.count || snap.busy || presses > 4) {
        target = -1;
        return;
    }
    if (snap.selected != target) {
        ui_inject_buttons(KEY_DOWN, 1); /* two slots: the cursor wraps */
        presses++;
        return;
    }
    if (target_confirm)
        ui_inject_buttons(KEY_A, 1);
    target = -1;
}

static void build(const SceneState *scene, Canvas *c, ViewFrame *frame)
{
    if (between) {
        nhints = 0;
        shell_transition(c, frame, 1 - scene->top_engine);
        /* a message the game opens meanwhile, as a modal */
        if (shell_windows_draw(c, &windows, (UiRect){0, 0, UI_W, UI_H - 16}) && (windows.waits_a || windows.choosing)) {
            hints[nhints++] = (UiHint){UI_GLYPH_A, KEY_A, 0, ui_string(S_OK)};
            ui_hint_bar(c, hints, nhints, hint_hits);
        }
        return;
    }
    frame->backdrop = UI_RGBA(24, 16, 12, 255);
    draw_backdrop(c);
    draw_header(c);
    for (int i = 0; i < 2; i++) {
        rows[i] = (UiRect){LIST_X, LIST_Y + i * (ROW_H + ROW_GAP), ROW_W, ROW_H};
        draw_row(c, i, rows[i].x, rows[i].y);
    }
    if (snap.rows_enabled)
        draw_detail(c);
    int open = shell_windows_draw(c, &windows, (UiRect){0, 0, UI_W, UI_H - 16});
    steer();
    nhints = 0;
    int load = snap.mode == 0 || snap.mode == 3;
    if (open) {
        if (windows.choosing)
            hints[nhints++] = (UiHint){UI_GLYPH_DPAD_UP, KEY_UP, 0, ui_string(S_CHOOSE)};
        if (windows.choosing || windows.waits_a)
            hints[nhints++] = (UiHint){UI_GLYPH_A, KEY_A, 0, ui_string(S_OK)};
    } else if (snap.slot_select && !snap.busy) {
        hints[nhints++] = (UiHint){UI_GLYPH_DPAD_UP, KEY_UP, 0, ui_string(S_CHOOSE)};
        hints[nhints++] = (UiHint){UI_GLYPH_A, KEY_A, load ? MSG_LOAD : MSG_SAVE, NULL};
        hints[nhints++] = (UiHint){UI_GLYPH_B, KEY_B, M_CANCEL, NULL};
    }
    if (nhints)
        ui_hint_bar(c, hints, nhints, hint_hits);
}

static int input(const SceneState *scene, const UiEvent *e)
{
    (void)scene;
    if (e->kind != UI_POINTER_DOWN)
        return 0;
    if (ui_input_pending())
        return 1;
    for (int i = 0; i < nhints; i++)
        if (ui_hit(hint_hits[i], e->x, e->y)) {
            ui_inject_buttons(hints[i].keys, 1);
            return 1;
        }
    if (windows.count)
        return shell_windows_pointer(&windows, e);
    if (between || !snap.slot_select || snap.busy)
        return 0;
    for (int i = 0; i < 2; i++)
        if (ui_hit(rows[i], e->x, e->y) || (i == snap.selected && ui_hit(detail, e->x, e->y))) {
            /* the first click selects, a click on the selected slot confirms */
            target = i;
            target_confirm = i == snap.selected;
            presses = 0;
            steer();
            return 1;
        }
    return 0;
}

const View view_save = {"save", match, build, input};
