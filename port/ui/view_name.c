/* Name entry, designed for one screen (docs/native/views/shell.md, Name
 * entry): one centred panel in the game's `name` art with the prompt
 * line, the nine name slots, the three character-set tabs, the 6 x 10
 * keyboard and the Delete / Done buttons, all redrawn from the window
 * records; the confirmation as a modal. Clicks tap the game's own touch
 * rectangles (read from RAM), so the game handles them as a stylus tap. */
#include <stdio.h>

#include "dsl.h"
#include "input.h"
#include "ram.h"
#include "read_shell.h"
#include "shell_kit.h"
#include "strings.h"
#include "ui.h"
#include "view.h"
#include "widgets.h"

enum {
    KEY_A = 1, KEY_B = 2, KEY_R = 0x100, KEY_L = 0x200, KEY_X = 0x400,
    L_PANEL = 0x0, L_MODE = 0x9, L_FRAME = 0xa, L_CELL = 0xc, L_TABS = 0xd, L_ACTIONS = 0xe, L_SLOTS = 0xf, L_SLOT = 0x10,
    PITCH = 20,                 /* keyboard cell pitch (the cell art is 18 x 18) */
    MSG_TITLE = 9125,           /* "Name your character." / 9126 "Name your clan." */
};

static const UiRect panel = {96, 24, 448, 300};
static const UiRect keys_box = {172, 132, 224, 148};
static const UiRect actions_box = {404, 132, 64, 148};
enum { GRID_X = 184, GRID_Y = 146, SLOTS_Y = 64, TABS_Y = 100, ACT_X = 413, DELETE_Y = 162, DONE_Y = 206 };

static const Dsl *art;
static NameSnapshot snap;
static ShellWindows windows;

/* Tab k (layout 13; gNameEntryFirst..ThirdLayoutSelectorVisualElementIds):
 * selected / other, each plain or focused. */
static const int tab_selected[NAME_LAYOUTS][2] = {{0x02, 0x0a}, {0x05, 0x0c}, {0x08, 0x0e}};
static const int tab_other[NAME_LAYOUTS][2] = {{0x01, 0x09}, {0x04, 0x0b}, {0x07, 0x0d}};
/* Delete and Done (layout 14; gNameEntryFirstActionVisualVariantCount):
 * plain, focused, then the alternate pair. */
static const int action_ids[2][4] = {{0x0d, 0x0e, 0x0f, 0x16}, {0x11, 0x12, 0x13, 0x17}};

static UiRect cell_hits[NAME_ROWS_MAX * NAME_COLS_MAX], tab_hits[NAME_LAYOUTS], action_hits[2], slot_hits[NAME_SLOTS];
static int ncells;
static UiHint hints[5];
static UiRect hint_hits[5];
static int nhints;
static int loading; /* state 0: the window loads its art, nothing of it is drawn yet */

static int match(const SceneState *scene)
{
    if (scene->sub != UI_SUB_NAME || !ui_kit_ready())
        return 0;
    shell_trace_roots("name");
    loading = 0;
    if (name_loading() && !shell_foreign_windows()) {
        /* the frames while the window loads: what is behind the panel */
        loading = 1;
        return 1;
    }
    if (!name_read(&snap) || snap.state < 1 || snap.state > 4 || shell_foreign_windows())
        return 0;
    static const uint32_t roots[] = {
        0x02136e48, /* NameEntry_HandleWindowMessage */
        0x021341d8, /* NameEntry_HandleLayout0WindowMessage */
        0x02134368, /* NameEntry_HandleModeTextWindowMessage */
        0x02134924, /* NameEntry_HandleKeyboardWindowMessage */
        0x02134da4, /* NameEntry_HandleLayout10WindowMessage */
        0x02135218, /* NameEntry_HandleLayoutSelectorMessage */
        0x02135828, /* NameEntry_HandleActionWindowMessage */
        0x02135f6c, /* NameEntry_HandleTextSlotsMessage */
        0x020e2588, /* UiWindow_HandleMessageRequest: the confirmation's host */
    };
    if (!ui_roots_only(roots, sizeof roots / sizeof *roots, 0x02136e48))
        return 0;
    if (!art && dsl_open("name", &art) != 0)
        return 0;
    return 1;
}

static void draw_element_at(Canvas *c, int layout, int id, int x, int y)
{
    const DslElement *e = dsl_find(art, layout, id);
    if (e)
        dsl_draw_image(c, panel, x, y, art, e);
}

static void draw_panel(Canvas *c)
{
    /* the outer panel (layout 0): sides, body and bottom from the game; its
     * top is the bottom's pieces mirrored, as the DS panel runs off the
     * screen's top */
    static const int sides[] = {0x03, 0x04, 0x05, 0x06, 0x07, 0x08};
    shell_rebox(c, (UiRect){0, 0, UI_W, UI_H}, art, L_PANEL, sides, 6, panel);
    static const int bottom[] = {0x06, 0x07, 0x08};
    for (int i = 0; i < 3; i++) {
        const DslElement *e = dsl_find(art, L_PANEL, bottom[i]);
        if (!e)
            continue;
        DslElement top = *e;
        top.draw_flags ^= 2;
        int x = i == 0 ? panel.x : i == 2 ? panel.x + panel.w - e->w : panel.x + 8;
        top.w = i == 1 ? panel.w - 16 : e->w;
        dsl_draw_image(c, (UiRect){0, 0, UI_W, UI_H}, x, panel.y, art, &top);
    }
    /* the prompt on the game's title band, the mode's crest top-right */
    const DslElement *band = dsl_find(art, L_PANEL, 0x0a);
    if (band) {
        DslElement wide = *band;
        wide.w = 320;
        dsl_draw_image(c, panel, (UI_W - 320) / 2, panel.y + 18, art, &wide);
    }
    const DslElement *crest = dsl_find(art, L_MODE, snap.mode ? 0x04 : 0x02);
    if (crest)
        dsl_draw_image(c, panel, panel.x + panel.w - crest->w - 6, panel.y + 6, art, crest);
    ui_message(c, (UiRect){panel.x, panel.y + 14, panel.w, 16}, MSG_TITLE + snap.mode, UI_CENTER, UI_INK);
}

static void draw_slots(Canvas *c)
{
    /* layout 15 frame and boxes, layout 16 per slot: the cursor arrow over
     * the slot being written, its highlight when the slots have focus
     * (NameEntry_PrepareTextSlotRow, NameEntryInputRuntime.c:254-278) */
    const DslElement *g = dsl_find(art, L_SLOTS, 0x00);
    if (!g)
        return;
    int ox = UI_W / 2 - (43 + 197) / 2, oy = SLOTS_Y - 164;
    shell_draw_group(c, panel, ox, oy, art, L_SLOTS, 0x00);
    int blocked = snap.state != 2;
    for (int i = 0; i < NAME_SLOTS; i++) {
        int x = ox + 56 + 14 * i, y = oy + 168;
        slot_hits[i] = (UiRect){x, y - 2, 14, 20};
        if (!blocked && i == snap.cursor) {
            if (snap.slot_focus == snap.cursor)
                draw_element_at(c, L_SLOT, 0x02, x - 1, y - 1);
            draw_element_at(c, L_SLOT, 0x01, x - 1, y - 9);
        }
        if (i < snap.slot_count && snap.slots[i] > 1) {
            unsigned char b = snap.slots[i];
            int w = shell_text_width(&b, 1);
            ui_text(c, (UiRect){x + (14 - w) / 2, y, w + 1, 16}, &b, 1, UI_LEFT, UI_INK);
        }
    }
}

static void draw_tabs(Canvas *c)
{
    /* the L and R tags beside the tabs (layout 10, ids 9 and 10) */
    draw_element_at(c, L_FRAME, 0x09, UI_W / 2 - 75 - 22, TABS_Y + 6);
    draw_element_at(c, L_FRAME, 0x0a, UI_W / 2 + 75 + 4, TABS_Y + 6);
    for (int k = 0; k < NAME_LAYOUTS; k++) {
        int x = UI_W / 2 - 75 + 50 * k;
        int focused = snap.state == 2 && snap.selector_focus == k;
        int id = k == snap.selector_selected ? tab_selected[k][focused] : tab_other[k][focused];
        draw_element_at(c, L_TABS, id, x, TABS_Y);
        tab_hits[k] = (UiRect){x, TABS_Y, 45, 24};
    }
}

static void draw_keyboard(Canvas *c)
{
    static const int frame[] = {0x00, 0x01, 0x03, 0x04, 0x06, 0x08, 0x0b};
    shell_rebox(c, panel, art, L_FRAME, frame, 7, keys_box);
    static const int side[] = {0x0d, 0x0e, 0x0f, 0x10, 0x11, 0x05, 0x02};
    shell_rebox(c, panel, art, L_FRAME, side, 7, actions_box);
    ncells = 0;
    int blocked = snap.state != 2;
    for (int r = 0; r < snap.rows; r++)
        for (int col = 0; col < snap.cols; col++) {
            int x = GRID_X + PITCH * col, y = GRID_Y + PITCH * r;
            int focused = !blocked && r == snap.focus_row && col == snap.focus_col;
            draw_element_at(c, L_CELL, focused ? 0x02 : 0x01, x, y);
            /* the cell's message: {glyph, 0} (NameEntryKeyboardRuntime.c:31) */
            ui_message(c, (UiRect){x, y + 1, 18, 16}, snap.message_base + r * snap.cols + col, UI_CENTER, UI_INK);
            cell_hits[ncells++] = (UiRect){x, y, PITCH, PITCH};
        }
    for (int a = 0; a < 2; a++) {
        int alt = (snap.action_alternate >> a) & 1;
        int focused = !snap.actions_blocked && snap.state == 2 && snap.action_focus == a;
        int id = action_ids[a][2 * alt + focused];
        int y = a ? DONE_Y : DELETE_Y;
        draw_element_at(c, L_ACTIONS, id, ACT_X, y);
        action_hits[a] = (UiRect){ACT_X, y, 46, 28};
    }
}

static void build(const SceneState *scene, Canvas *c, ViewFrame *frame)
{
    frame->backdrop = UI_RGBA(20, 12, 8, 255);
    nhints = 0;
    if (loading) {
        /* the DS shows the scene behind the coming window: the event's
         * room (clan name) full-bleed, else the screen as it is (black
         * between the prologue's pictures) */
        if (scene_map_loaded(scene))
            frame->backdrop_3d = 1;
        else
            shell_transition(c, frame, 1 - scene->top_engine);
        return;
    }
    if (scene_map_loaded(scene)) {
        /* named inside an event scene (the clan): its 3D room behind the
         * panel, full-bleed */
        frame->backdrop_3d = 1;
    } else {
        /* full-bleed: a dark warm wash, darker toward the bottom */
        for (int y = 0; y < UI_H; y++)
            canvas_fill(c, (UiRect){0, y, UI_W, 1}, UI_RGBA(44 - y * 24 / UI_H, 28 - y * 16 / UI_H, 18 - y * 10 / UI_H, 255));
    }
    draw_panel(c);
    draw_slots(c);
    draw_tabs(c);
    draw_keyboard(c);
    nhints = 0;
    int prompt = shell_windows_draw(c, &windows, (UiRect){0, 0, UI_W, UI_H - 16});
    if (prompt) {
        hints[nhints++] = (UiHint){UI_GLYPH_A, KEY_A, 0, ui_string(S_OK)};
        hints[nhints++] = (UiHint){UI_GLYPH_B, KEY_B, M_CANCEL, NULL};
    } else if (snap.state == 2) {
        hints[nhints++] = (UiHint){UI_GLYPH_L, KEY_L, 0, ui_string(S_PREVIOUS_SET)};
        hints[nhints++] = (UiHint){UI_GLYPH_R, KEY_R, 0, ui_string(S_NEXT_SET)};
        hints[nhints++] = (UiHint){UI_GLYPH_A, KEY_A, 0, ui_string(S_ENTER)};
        hints[nhints++] = (UiHint){UI_GLYPH_B, KEY_B, 0, ui_string(S_DELETE)};
        hints[nhints++] = (UiHint){UI_GLYPH_X, KEY_X, 0, ui_string(S_DONE)};
    }
    if (nhints)
        ui_hint_bar(c, hints, nhints, hint_hits);
}

/* A tap on the game's touch rectangle I of the window's HitRectSet. */
static int tap_hit(int i)
{
    if (i >= snap.hit_count || snap.hits[i].w <= 0 || snap.hits[i].h <= 0)
        return 0;
    ui_inject_touch(snap.hits[i].x + snap.hits[i].w / 2, snap.hits[i].y + snap.hits[i].h / 2, 1);
    return 1;
}

static int input(const SceneState *scene, const UiEvent *e)
{
    (void)scene;
    if (e->kind != UI_POINTER_DOWN || loading)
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
    if (snap.state != 2)
        return 0;
    for (int i = 0; i < ncells; i++)
        if (ui_hit(cell_hits[i], e->x, e->y)) {
            /* the stock cell under the keyboard list (NameEntry_ProcessInput.c:54-73) */
            int r = i / snap.cols, col = i % snap.cols;
            if (snap.cell_w <= 0 || snap.cell_h <= 0)
                return 1;
            int x = snap.kb_x0 + col * snap.cell_w + snap.cell_w / 2, y = snap.kb_y0 + r * snap.cell_h + snap.cell_h / 2;
            if (x <= snap.kb_x1 && y <= snap.kb_y1)
                ui_inject_touch(x, y, 1);
            return 1;
        }
    for (int k = 0; k < NAME_LAYOUTS; k++)
        if (ui_hit(tab_hits[k], e->x, e->y))
            return tap_hit(k) || 1;
    for (int a = 0; a < 2; a++)
        if (ui_hit(action_hits[a], e->x, e->y)) {
            if (!tap_hit(3 + a))
                ui_inject_buttons(a ? KEY_X : KEY_B, 1);
            return 1;
        }
    for (int i = 0; i < NAME_SLOTS; i++)
        if (ui_hit(slot_hits[i], e->x, e->y))
            return tap_hit(5 + i) || 1;
    return 0;
}

const View view_name = {"name", match, build, input};
