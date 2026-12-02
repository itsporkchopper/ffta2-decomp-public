/* The bazaar, designed for one screen (docs/native/views/remaining.md
 * section 1), over the shop's own 3D room:
 *   Navigate  the recipe groups with their five grade marks, or, while
 *             loot is being chosen, the slot's loot list with its tabs;
 *   Subject   what the recipe makes: the result (or the group's name, or
 *             ????), the group's grade marks with the matched grade lit,
 *             and the help for the row under the cursor;
 *   Detail    the ingredients: each slot's category, the loot chosen for
 *             it and the grades that loot serves.
 * The trade and back-out prompts are modals; after a trade the
 * item-available notice sits over the list and the Item Info pages (item
 * sheet, job grid) are the top screen's own picture, lifted at 1:1. */
#include <stddef.h>

#include "art.h"
#include "dsl.h"
#include "font.h"
#include "gpu2d.h"
#include "input.h"
#include "lift.h"
#include "read_bazaar.h"
#include "strings.h"
#include "text.h"
#include "textwin.h"
#include "view.h"
#include "widgets.h"

enum {
    KEY_A = 1, KEY_B = 2, KEY_RIGHT = 0x10, KEY_LEFT = 0x20, KEY_UP = 0x40, KEY_DOWN = 0x80,
    KEY_R = 0x100, KEY_L = 0x200, KEY_Y = 0x800,
    ROW_H = 16,
    MSG_BAZAAR = 24110, MSG_CANCEL = 9182, MSG_REMOVE = 9160, MSG_ITEM_INFO = 9155, MSG_UNKNOWN = 18018,
};

static const UiRect nav = {8, 24, 304, 312}, subject = {320, 24, 312, 136}, detail = {320, 168, 312, 168};
/* the receipt: the lifted Item Info screen and the item's description */
static const UiRect info = {320, 24, 312, 208}, note = {320, 240, 312, 96};

/* shop_menu (docs/formats/dsl.md): layout 9 the group list window (BAZAAR
 * 0x2a, GRADE 0x3a, letters 0x2b-0x2f), 0xa its row (grade i's five
 * states are ids 0x0b + 6i .. 0x0f + 6i), 0xd the loot list window (ITEM
 * 0x13, HELD 0x14, RANK 0x15), 0x18 its row (rank mark 0x09, chosen mark
 * 0x2c). */
static const Dsl *art;
enum { L_GROUPS = 9, L_GROUP_ROW = 0xa, L_LOOT = 0xd, L_LOOT_ROW = 0x18 };
/* the grade block's left edge in the layout (grade 4's last state, x 165) */
enum { GRADE_X0 = 165, GRADE_W = 74, GRADE_ROW_Y = 33, LETTER_Y = 22, GRADE_HEAD_Y = 6 };

static BazaarSnapshot snap;
static int first_group, first_loot;
static TextWindows windows;
static UiRect window_drawn[TEXTWIN_MAX];
static int window_index[TEXTWIN_MAX], nwindows, modal;
static UiRect row_hits[24], tab_hits[BAZAAR_CATEGORIES], hint_hits[6];
static int row_index[24], nrows, ntabs;
static UiHint hints[6];
static int nhints;
/* clicks steer the game's cursor one press a frame (as view_shop.c) */
static int target_row = -1, target_confirm, target_tab = -1, steps;

static int match(const SceneState *scene)
{
    if (scene->sub != UI_SUB_BAZAAR || !ui_kit_ready())
        return 0;
    if (!bazaar_read(&snap))
        return 0;
    if (!art && dsl_open("shop_menu", &art) != 0)
        return 0;
    return 1;
}

static void draw_element(Canvas *c, UiRect clip, int layout, int id, int x, int y)
{
    const DslElement *e = dsl_find(art, layout, id);
    if (e)
        dsl_draw_image(c, clip, x, y, art, e);
}

/* Grade I's mark in STATE (0-4) with the block's left edge at X. */
static void draw_grade(Canvas *c, UiRect clip, int x, int y, int grade, int state)
{
    const DslElement *e = dsl_find(art, L_GROUP_ROW, 0x0b + 6 * grade + state);
    if (e)
        dsl_draw_image(c, clip, x + e->x - GRADE_X0, y + e->y - GRADE_ROW_Y, art, e);
}

/* The A-E letters over the grade block (layout 9, ids 0x2b + i over grade i). */
static void draw_letters(Canvas *c, UiRect clip, int x, int y, int lit_mask)
{
    for (int i = 0; i < BAZAAR_GRADES; i++) {
        const DslElement *e = dsl_find(art, L_GROUPS, 0x2b + i);
        if (!e)
            continue;
        int lx = x + e->x - GRADE_X0;
        dsl_draw_image(c, clip, lx, y + e->y - LETTER_Y, art, e);
        if (lit_mask >= 0 && !(lit_mask >> i & 1))
            canvas_dim(c, ui_rect_intersect((UiRect){lx, y + e->y - LETTER_Y, e->w, e->h}, clip), 170);
    }
}

static void scroll(int *first, int selected, int count, int rows)
{
    if (selected < *first)
        *first = selected;
    if (selected >= *first + rows)
        *first = selected - rows + 1;
    if (*first > count - rows)
        *first = count - rows;
    if (*first < 0)
        *first = 0;
}

static void draw_groups(Canvas *c)
{
    enum { HEAD_Y = 30, ROWS_Y = 64, ROWS = 16 };
    ui_panel(c, nav, UI_PANEL_SHOP);
    int block = nav.x + nav.w - 16 - GRADE_W;
    const DslElement *e = dsl_find(art, L_GROUPS, 0x2a);
    if (e)
        dsl_draw_image(c, nav, nav.x + 12, HEAD_Y + e->y - GRADE_HEAD_Y, art, e);
    e = dsl_find(art, L_GROUPS, 0x3a);
    if (e)
        dsl_draw_image(c, nav, block + e->x - GRADE_X0, HEAD_Y + e->y - GRADE_HEAD_Y, art, e);
    draw_letters(c, nav, block, HEAD_Y + 16, -1);
    scroll(&first_group, snap.selected, snap.count, ROWS);
    nrows = 0;
    for (int k = 0; k < ROWS && first_group + k < snap.count; k++) {
        int i = first_group + k;
        const BazaarGroup *g = &snap.groups[i];
        UiRect r = {nav.x + 8, ROWS_Y + k * ROW_H, nav.w - 16, ROW_H};
        if (i == snap.selected)
            ui_select_bar(c, 0x5310, r, UI_RGBA(236, 120, 64, 220)); /* motion.h key: the group list */
        ui_message(c, (UiRect){r.x + 6, r.y, block - r.x - 10, ROW_H}, 24000 + g->group, UI_LEFT,
                   g->dimmed ? UI_INK_DIM : UI_INK);
        /* the marks sit on the row's light plate, as on the DS */
        canvas_fill(c, (UiRect){block - 2, r.y + 1, GRADE_W + 2, ROW_H - 2}, UI_RGBA(236, 214, 178, 200));
        for (int k2 = 0; k2 < BAZAAR_GRADES; k2++)
            draw_grade(c, nav, block, r.y, k2, g->grade[k2]);
        row_hits[nrows] = r;
        row_index[nrows++] = i;
    }
    if (snap.count > ROWS) {
        UiRect track = {nav.x + nav.w - 6, ROWS_Y, 2, ROWS * ROW_H};
        canvas_fill(c, track, UI_RGBA(0, 0, 0, 96));
        int h = track.h * ROWS / snap.count, y = track.y + (track.h - h) * first_group / (snap.count - ROWS);
        canvas_fill(c, (UiRect){track.x, y, 2, h}, UI_RGBA(255, 210, 140, 220));
    }
}

static void draw_loot(Canvas *c)
{
    enum { TAB_Y = 32, HEAD_Y = 56, ROWS_Y = 76, ROWS = 15, COL_HELD = 208, COL_RANK = 248 };
    ui_panel(c, nav, UI_PANEL_SHOP);
    /* one tab per slot category the recipe asks for (18100 + code) */
    int x = nav.x + 28;
    ntabs = 0;
    for (int i = 0; i < snap.category_count; i++) {
        int message = 18100 + snap.category_code[i];
        UiRect r = {x, TAB_Y, ui_message_width(message) + 12, 16};
        if (i == snap.category)
            ui_bar(c, r, UI_RGBA(236, 120, 64, 220));
        ui_message(c, r, message, UI_CENTER, i == snap.category ? UI_INK : UI_INK_SOFT);
        tab_hits[ntabs++] = r;
        x += r.w + 4;
    }
    if (snap.category_count > 1) {
        ui_glyph(c, nav.x + 8, TAB_Y, UI_GLYPH_DPAD_LEFT);
        ui_glyph(c, x + 4, TAB_Y, UI_GLYPH_DPAD_RIGHT);
    }
    canvas_fill(c, (UiRect){nav.x + 6, HEAD_Y, nav.w - 12, 16}, UI_RGBA(0, 0, 0, 72));
    draw_element(c, nav, L_LOOT, 0x13, nav.x + 12, HEAD_Y);
    draw_element(c, nav, L_LOOT, 0x14, nav.x + COL_HELD - 12, HEAD_Y);
    draw_element(c, nav, L_LOOT, 0x15, nav.x + COL_RANK - 4, HEAD_Y);
    scroll(&first_loot, snap.loot_selected, snap.loot_count, ROWS);
    nrows = 0;
    const DslElement *mark = dsl_find(art, L_LOOT_ROW, 0x09), *chosen = dsl_find(art, L_LOOT_ROW, 0x2c);
    for (int k = 0; k < ROWS && first_loot + k < snap.loot_count; k++) {
        int i = first_loot + k;
        const BazaarLoot *l = &snap.loot[i];
        UiRect r = {nav.x + 8, ROWS_Y + k * ROW_H, nav.w - 16, ROW_H};
        if (i == snap.loot_selected)
            ui_select_bar(c, 0x5311, r, UI_RGBA(236, 120, 64, 220)); /* motion.h key: the loot list */
        if (l->chosen && chosen)
            dsl_draw_image(c, nav, r.x + 2, r.y, art, chosen);
        UiImage icon;
        if (art_item_icon(l->item, &icon) == 0)
            canvas_blit(c, r, r.x + 20, r.y, &icon, (UiRect){0, 0, 16, 16});
        int ink = l->dimmed ? UI_INK_DIM : UI_INK;
        ui_message(c, (UiRect){r.x + 40, r.y, COL_HELD - 48, ROW_H}, 11000 + l->item, UI_LEFT, ink);
        ui_number(c, (UiRect){nav.x + COL_HELD - 12, r.y, 28, ROW_H}, l->owned, UI_RIGHT, ink);
        for (int m = 0; m < l->rank_marks && mark; m++)
            dsl_draw_image(c, nav, nav.x + COL_RANK + 10 * m, r.y + 3, art, mark);
        row_hits[nrows] = r;
        row_index[nrows++] = i;
    }
}

/* Encoded text over up to LINES rows of 16 from Y. */
static void draw_text(Canvas *c, UiRect box, int table, int id)
{
    int length = 0;
    const unsigned char *text = text_message(table, id, &length);
    if (text)
        font_draw(c, box, box.x, box.y, text, length, UI_INK_SOFT);
}

static void draw_subject(Canvas *c)
{
    ui_panel(c, subject, UI_PANEL_INFO);
    int x = subject.x + 10, y = subject.y + 12;
    const BazaarGroup *g = snap.selected < snap.count ? &snap.groups[snap.selected] : NULL;
    /* the result line: the result's name when matched and owned, ????
     * when matched but none owned, else the group's name (SSDP:558-569) */
    if (snap.matched_item && snap.result_message == 11000 + snap.matched_item) {
        UiImage icon;
        if (art_item_icon(snap.matched_item, &icon) == 0)
            canvas_blit(c, subject, x, y, &icon, (UiRect){0, 0, 16, 16});
    }
    int message = snap.sub == BAZAAR_PICK && snap.result_message ? snap.result_message : g ? 24000 + g->group : 0;
    if (message)
        ui_message(c, (UiRect){x + 20, y, subject.w - 40 - GRADE_W, 16}, message, UI_LEFT,
                   message == MSG_UNKNOWN ? UI_INK_SOFT : UI_INK);
    /* the group's grade marks; the matched grade is drawn lit */
    int block = subject.x + subject.w - 12 - GRADE_W;
    if (g) {
        draw_letters(c, subject, block, subject.y + 6, -1);
        canvas_fill(c, (UiRect){block - 2, subject.y + 18, GRADE_W + 2, 14}, UI_RGBA(236, 214, 178, 200));
        for (int k = 0; k < BAZAAR_GRADES; k++) {
            /* the matched grade: its mark lit (the game blinks it, state 4) and underlined */
            int matched = snap.matched_grade == k + 1;
            draw_grade(c, subject, block, subject.y + 17, k, matched ? 3 : g->grade[k]);
            const DslElement *e = matched ? dsl_find(art, L_GROUP_ROW, 0x0b + 6 * k) : NULL;
            if (e)
                canvas_fill(c, (UiRect){block + e->x - GRADE_X0, subject.y + 33, 16, 2}, UI_RGBA(236, 120, 64, 255));
        }
    }
    /* help: the loot under the cursor while picking, else the group's */
    UiRect box = {x, y + 32, subject.w - 20, 80};
    canvas_fill(c, (UiRect){subject.x + 6, box.y - 4, subject.w - 12, box.h + 8}, UI_RGBA(0, 0, 0, 56));
    if (snap.sub == BAZAAR_PICK && snap.loot_selected < snap.loot_count)
        draw_text(c, box, 39, snap.loot[snap.loot_selected].item);
    else if (g)
        draw_text(c, box, 53, g->group);
}

static void draw_detail(Canvas *c)
{
    ui_panel(c, detail, UI_PANEL_DARK);
    int block = detail.x + detail.w - 12 - GRADE_W;
    for (int i = 0; i < snap.slot_count; i++) {
        UiRect r = {detail.x + 6, detail.y + 8 + 52 * i, detail.w - 12, 44};
        if (snap.sub == BAZAAR_PICK && i == snap.slot)
            ui_bar(c, r, UI_RGBA(236, 120, 64, 160));
        if (snap.slot_label[i])
            ui_message(c, (UiRect){r.x + 6, r.y + 4, 160, 16}, snap.slot_label[i], UI_LEFT, UI_INK_HEADER);
        int item = snap.chosen[i];
        if (item) {
            UiImage icon;
            if (art_item_icon(item, &icon) == 0)
                canvas_blit(c, r, r.x + 10, r.y + 22, &icon, (UiRect){0, 0, 16, 16});
            ui_message(c, (UiRect){r.x + 30, r.y + 22, block - r.x - 34, 16}, 11000 + item, UI_LEFT, UI_INK);
            /* the grades the chosen loot serves (P+0xd) */
            draw_letters(c, detail, block, r.y + 26, snap.slot_mask[i]);
        } else {
            ui_ascii(c, (UiRect){r.x + 30, r.y + 22, 40, 16}, "-", UI_LEFT, UI_INK_DIM);
        }
    }
}

static void draw_windows(Canvas *c, UiRect area)
{
    textwin_read(&windows);
    textwin_steer(&windows);
    nwindows = 0;
    for (int i = 0; i < windows.count; i++) {
        const TextWindow *w = &windows.w[i];
        if (!w->draw_enabled || w->row_count == 0)
            continue;
        textwin_draw(c, w, area, TEXTWIN_MODAL);
        window_drawn[nwindows] = textwin_layout(w, area, TEXTWIN_MODAL);
        window_index[nwindows++] = i;
    }
}

static int windows_open(void)
{
    TextWindows w;
    textwin_read(&w);
    for (int i = 0; i < w.count; i++)
        if (w.w[i].draw_enabled && w.w[i].row_count)
            return 1;
    return 0;
}

static void steer(void)
{
    if (ui_input_pending() || modal)
        return;
    if (++steps > 64) {
        target_row = target_tab = -1;
        return;
    }
    if (target_tab >= 0) {
        if (snap.sub != BAZAAR_PICK || target_tab >= snap.category_count || target_tab == snap.category)
            target_tab = -1;
        else
            ui_inject_buttons(target_tab > snap.category ? KEY_RIGHT : KEY_LEFT, 1);
        return;
    }
    if (target_row < 0)
        return;
    int count = snap.sub == BAZAAR_PICK ? snap.loot_count : snap.count;
    int at = snap.sub == BAZAAR_PICK ? snap.loot_selected : snap.selected;
    if (target_row >= count) {
        target_row = -1;
        return;
    }
    if (at != target_row) {
        ui_inject_buttons(at < target_row ? KEY_DOWN : KEY_UP, 1);
        return;
    }
    if (target_confirm)
        ui_inject_buttons(KEY_A, 1);
    target_row = -1;
}

static void build(const SceneState *scene, Canvas *c, ViewFrame *frame)
{
    frame->backdrop_3d = 1;
    frame->backdrop = UI_RGBA(14, 16, 26, 255);
    UiStatus status = {MSG_BAZAAR, NULL, -1};
    ui_status_strip(c, &status);
    modal = windows_open();
    nhints = 0;
    if (snap.sub == BAZAAR_RECEIPT) {
        draw_groups(c);
        nrows = 0;
        /* Item Info: the top screen's picture, 1:1 */
        ui_panel(c, info, UI_PANEL_DARK);
        lift_layers(c, &gpu2d_compose_frame, scene->top_engine, (UiRect){0, 0, 256, 192}, info.x + 28, info.y + 8, LIFT_ALL);
        ui_panel(c, note, UI_PANEL_INFO);
        if (snap.receipt_item) {
            ui_message(c, (UiRect){note.x + 10, note.y + 8, note.w - 20, 16}, 11000 + snap.receipt_item, UI_LEFT, UI_INK);
            draw_text(c, (UiRect){note.x + 10, note.y + 28, note.w - 20, 60}, 39, snap.receipt_item);
        }
        draw_windows(c, nav);
        hints[nhints++] = (UiHint){UI_GLYPH_L, KEY_L, MSG_ITEM_INFO, NULL};
        hints[nhints++] = (UiHint){UI_GLYPH_A, KEY_A, 0, ui_string(S_OK)};
        ui_hint_bar(c, hints, nhints, hint_hits);
        return;
    }
    steer();
    if (snap.sub == BAZAAR_PICK)
        draw_loot(c);
    else
        draw_groups(c);
    draw_subject(c);
    draw_detail(c);
    if (modal) {
        canvas_dim(c, (UiRect){0, 16, UI_W, UI_H - 32}, 120);
        draw_windows(c, (UiRect){0, 16, UI_W, UI_H - 32});
        hints[nhints++] = (UiHint){UI_GLYPH_A, KEY_A, 0, ui_string(S_OK)};
        hints[nhints++] = (UiHint){UI_GLYPH_B, KEY_B, MSG_CANCEL, NULL};
    } else if (snap.sub == BAZAAR_PICK) {
        if (snap.category_count > 1)
            hints[nhints++] = (UiHint){UI_GLYPH_DPAD_RIGHT, KEY_RIGHT, 0, ui_string(S_CATEGORY)};
        hints[nhints++] = (UiHint){UI_GLYPH_Y, KEY_Y, MSG_REMOVE, NULL};
        hints[nhints++] = (UiHint){UI_GLYPH_A, KEY_A, 0, ui_string(S_OK)};
        hints[nhints++] = (UiHint){UI_GLYPH_B, KEY_B, MSG_CANCEL, NULL};
    } else {
        hints[nhints++] = (UiHint){UI_GLYPH_A, KEY_A, 0, ui_string(S_OK)};
        hints[nhints++] = (UiHint){UI_GLYPH_B, KEY_B, MSG_CANCEL, NULL};
    }
    ui_hint_bar(c, hints, nhints, hint_hits);
}

static int windows_pointer(const UiEvent *e)
{
    for (int i = nwindows - 1; i >= 0; i--)
        if (textwin_pointer(&windows.w[window_index[i]], window_drawn[i], e->x, e->y))
            return 1;
    for (int i = 0; i < nwindows; i++)
        if (windows.w[window_index[i]].waits_a) {
            ui_inject_buttons(KEY_A, 1);
            return 1;
        }
    return 0;
}

static int input(const SceneState *scene, const UiEvent *e)
{
    (void)scene;
    if (e->kind != UI_POINTER_DOWN || ui_input_pending())
        return e->kind == UI_POINTER_DOWN;
    for (int i = 0; i < nhints; i++)
        if (ui_hit(hint_hits[i], e->x, e->y)) {
            ui_inject_buttons(hints[i].keys, 1);
            return 1;
        }
    if (modal || snap.sub == BAZAAR_RECEIPT)
        return windows_pointer(e);
    if (snap.sub == BAZAAR_PICK)
        for (int i = 0; i < ntabs && i < snap.category_count; i++)
            if (ui_hit(tab_hits[i], e->x, e->y)) {
                target_tab = i, target_row = -1, steps = 0;
                steer();
                return 1;
            }
    for (int i = 0; i < nrows; i++)
        if (ui_hit(row_hits[i], e->x, e->y)) {
            int at = snap.sub == BAZAAR_PICK ? snap.loot_selected : snap.selected;
            target_row = row_index[i], target_confirm = row_index[i] == at, target_tab = -1, steps = 0;
            steer();
            return 1;
        }
    return 0;
}

const View view_bazaar = {"bazaar", match, build, input};
