/* The shop, designed for one screen (docs/native/views/shop.md):
 *   Navigate  stock list with its category, left
 *   Subject   the selected item's sheet, right
 *   Detail    the transaction and the quantity editor, under the sheet
 * over the shop's own 3D room. */
#include <stdio.h>

#include "font.h"
#include "art.h"
#include "dsl.h"
#include "input.h"
#include "item_info.h"
#include "read_shop.h"
#include "ram.h"
#include "textwin.h"
#include "strings.h"
#include "text.h"
#include "view.h"
#include "widgets.h"

enum {
    KEY_A = 1, KEY_B = 2, KEY_RIGHT = 0x10, KEY_LEFT = 0x20, KEY_UP = 0x40, KEY_DOWN = 0x80,
    KEY_R = 0x100, KEY_L = 0x200,
    ROW_H = 16, ROWS = 15,
    MSG_BUY = M_BUY, MSG_SELL = M_SELL, MSG_CANCEL = M_CANCEL,
};

static const UiRect nav = {8, 24, 304, 312}, subject = {320, 24, 312, 200}, detail = {320, 232, 312, 104};
static const UiRect list_rows = {16, 72, 288, ROWS * ROW_H};
/* The tab band (24 high: the selected tab art is 16x24) and the header
 * row above the list. */
enum { TAB_Y = 32, TAB_X = 40, TAB_PITCH = 16, TAB_H = 24, HEAD_Y = 56 };

/* The shop's own layout file (docs/formats/dsl.md "shop_menu"): layout 2
 * is the category tab bar, layout 3 the list window. */
static const Dsl *art;
enum { LAYOUT_TABS = 2, LAYOUT_LIST = 3 };
enum { MOTION_LIST = 0x5300 }; /* motion.h keys */
/* the loot list window and its row (view_bazaar.c: ITEM 0x13, HELD 0x14,
 * RANK 0x15; rank mark 0x09) */
enum { LAYOUT_LOOT = 0xd, LAYOUT_LOOT_ROW = 0x18 };
/* Tab c: selected variant id 0xf + 3c (16x24), other 0x10 + 3c (16x16),
 * palette 2 (ItemMenu_HandleCategoryPanelEvent.c:62-77). */
static int tab_selected_id(int c) { return 0xf + 3 * c; }
static int tab_other_id(int c) { return 0x10 + 3 * c; }

/* List columns under the layout's header art (layout 3 group 0x37, no code
 * touches it: always shown): the label's opaque width, at least MIN_W for
 * the numbers below, rounded up to the 8-pixel grid, packed right to left
 * from the list's right edge with 8-pixel gutters; ITEM sits over the
 * icons. */
enum { COL_ITEM, COL_PRICE, COL_EQUIPPED, COL_HELD, COLS };
static const int col_header[COLS] = {0x3b, 0x38, 0x39, 0x3a};
static const int col_min_w[COLS] = {0, 40, 16, 16};
static int col_x[COLS], col_w[COLS], col_dx[COLS], cols_ready;

static ShopSnapshot snap;
static int first_row;
/* A clicked row: the view steps the game's cursor to it one press at a
 * time, reading the result each frame, then confirms if asked. */
static int target = -1, target_confirm;
/* A clicked tab: the view presses Left/Right one at a time until the
 * game's category (LIST+0xa10) is the target, at most 2 x 8 presses. */
static int target_category = -1, category_presses;
static UiRect tab_hits[SHOP_CATEGORIES];
static int tab_category[SHOP_CATEGORIES], ntabs;
static UiRect hint_hits[6], tab_left, tab_right, qty_up, qty_down;
static UiHint hints[6];
static int nhints;

/* The lobby: the shopkeeper's line and the Buy / Sell / ... choice are Obj
 * windows with no list panel (docs/native/views/shop.md, Lobby). */
static int lobby;
static TextWindows windows;
static UiRect window_drawn[TEXTWIN_MAX];
static int window_index[TEXTWIN_MAX], nwindows;

static int match(const SceneState *scene)
{
    if (scene->sub != UI_SUB_SHOP || !ui_kit_ready())
        return 0;
    lobby = 0;
    if (shop_read(&snap))
        return 1;
    /* lobby: no list state, nothing but the shared UI roots, a window open */
    if (ui_read32(0x02132418) == 0 && ui_roots_only(NULL, 0, 0) && shop_open_windows()) {
        lobby = 1;
        return 1;
    }
    return 0;
}

/* Every open game text window: dialogue with a face bottom-centre, lists
 * and notices as modals (port/ui/textwin.h). */
static void draw_windows(Canvas *c)
{
    textwin_read(&windows);
    textwin_steer(&windows);
    nwindows = 0;
    UiRect area = {0, 16, UI_W, UI_H - 32};
    /* modals (which dim what is under them) first, dialogue over them */
    for (int pass = 0; pass < 2; pass++)
        for (int i = 0; i < windows.count; i++) {
            const TextWindow *w = &windows.w[i];
            if (!w->draw_enabled || w->row_count == 0)
                continue;
            int style = w->kind == TEXTWIN_MESSAGE && (w->face || w->placement >= 0) ? TEXTWIN_DIALOGUE : TEXTWIN_MODAL;
            if ((style == TEXTWIN_DIALOGUE) != pass)
                continue;
            textwin_draw(c, w, area, style);
            window_drawn[nwindows] = textwin_layout(w, area, style);
            window_index[nwindows++] = i;
        }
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

static void load_art(void)
{
    if (art || dsl_open("shop_menu", &art) != 0)
        return;
    int right = list_rows.x + list_rows.w;
    UiRect b[COLS];
    for (int i = 0; i < COLS; i++) {
        b[i] = dsl_image_bounds(art, dsl_find(art, LAYOUT_LIST, col_header[i]));
        col_dx[i] = b[i].x;
    }
    for (int i = COLS - 1; i > COL_ITEM; i--) {
        int w = b[i].w > col_min_w[i] ? b[i].w : col_min_w[i];
        col_w[i] = (w + 7) & ~7;
        col_x[i] = right - col_w[i];
        right = col_x[i] - 8;
    }
    col_x[COL_ITEM] = list_rows.x;
    col_w[COL_ITEM] = col_x[COL_PRICE] - 8 - list_rows.x;
    cols_ready = 1;
}

static void default_columns(void)
{
    if (cols_ready)
        return;
    static const int x[COLS] = {16, 184, 232, 280}, w[COLS] = {160, 40, 40, 24};
    for (int i = 0; i < COLS; i++)
        col_x[i] = x[i], col_w[i] = w[i];
}

/* The category tabs, left to right in category order, each the game's tab
 * art (selected variant for the current category); arrows at the ends, the
 * category name after the tabs. */
/* Sell Loot's tabs: the loot categories by name (18101 + c,
 * Shop_HandleSellCategoryPanelMessage.c:95-106), the empty ones left out. */
static void draw_loot_tabs(Canvas *c)
{
    UiRect band = {nav.x + 8, TAB_Y, nav.w - 16, TAB_H};
    tab_left = (UiRect){band.x, band.y, 16, TAB_H};
    tab_right = (UiRect){band.x + band.w - 16, band.y, 16, TAB_H};
    ntabs = 0;
    /* the selected category's name, with the others as dots either side */
    int x = band.x + 20;
    for (int i = 0; i < SHOP_CATEGORIES; i++) {
        if (snap.category_hidden[i] && i != snap.category)
            continue;
        UiRect r = {x, band.y + 4, 10, 16};
        if (i == snap.category) {
            r.w = ui_message_width(18101 + i) + 12;
            ui_bar(c, r, UI_RGBA(236, 120, 64, 220));
            ui_message(c, r, 18101 + i, UI_CENTER, UI_INK);
        } else {
            canvas_fill(c, (UiRect){r.x + 3, r.y + 6, 4, 4}, UI_RGBA(255, 255, 255, 120));
        }
        tab_hits[ntabs] = r;
        tab_category[ntabs++] = i;
        x += r.w + 4;
    }
    if (ntabs > 1) {
        ui_glyph(c, tab_left.x, band.y + 4, UI_GLYPH_DPAD_LEFT);
        ui_glyph(c, tab_right.x, band.y + 4, UI_GLYPH_DPAD_RIGHT);
    }
}

static void draw_tabs(Canvas *c)
{
    UiRect band = {nav.x + 8, TAB_Y, nav.w - 16, TAB_H};
    tab_left = (UiRect){band.x, band.y, 16, TAB_H};
    tab_right = (UiRect){band.x + band.w - 16, band.y, 16, TAB_H};
    ntabs = 0;
    for (int i = 0; i < SHOP_CATEGORIES; i++) {
        if (snap.category_hidden[i])
            continue;
        int x = TAB_X + TAB_PITCH * ntabs;
        const DslElement *sel = dsl_find(art, LAYOUT_TABS, tab_selected_id(i));
        const DslElement *other = dsl_find(art, LAYOUT_TABS, tab_other_id(i));
        if (i == snap.category && sel)
            dsl_draw_image(c, nav, x, band.y, art, sel);
        else if (other && sel)
            /* the game's offset between the variants: y 5 against y 2 */
            dsl_draw_image(c, nav, x, band.y + other->y - sel->y, art, other);
        tab_hits[ntabs] = (UiRect){x, band.y, TAB_PITCH, TAB_H};
        tab_category[ntabs++] = i;
    }
    if (ntabs > 1) {
        ui_glyph(c, tab_left.x, band.y + 4, UI_GLYPH_DPAD_LEFT);
        ui_glyph(c, tab_right.x, band.y + 4, UI_GLYPH_DPAD_RIGHT);
    }
    int name_x = TAB_X + TAB_PITCH * SHOP_CATEGORIES + 8;
    ui_message(c, (UiRect){name_x, band.y + 4, tab_right.x - 8 - name_x, 16}, 18006 + snap.category, UI_LEFT, UI_INK_HEADER);
}

static void draw_list(Canvas *c)
{
    load_art();
    default_columns();
    ui_panel(c, nav, UI_PANEL_SHOP);
    if (snap.loot)
        draw_loot_tabs(c);
    else
        draw_tabs(c);
    /* the header row: the game's own ITEM / PRICE / EQUIPPED / HELD art,
     * each at its column's left edge; Sell Loot has RANK (the loot list
     * window's, layout 0xd 0x15) where EQUIPPED is */
    canvas_fill(c, (UiRect){nav.x + 6, HEAD_Y, nav.w - 12, 16}, UI_RGBA(0, 0, 0, 72));
    for (int i = 0; i < COLS; i++) {
        const DslElement *e = snap.loot && i == COL_EQUIPPED ? dsl_find(art, LAYOUT_LOOT, 0x15)
                                                             : dsl_find(art, LAYOUT_LIST, col_header[i]);
        if (e)
            dsl_draw_image(c, nav, col_x[i] - col_dx[i], HEAD_Y + (16 - e->h) / 2, art, e);
    }
    const DslElement *mark = snap.loot ? dsl_find(art, LAYOUT_LOOT_ROW, 0x09) : NULL;
    if (snap.selected < first_row)
        first_row = snap.selected;
    if (snap.selected >= first_row + ROWS)
        first_row = snap.selected - ROWS + 1;
    if (first_row > snap.count - ROWS)
        first_row = snap.count - ROWS;
    if (first_row < 0)
        first_row = 0;
    for (int k = 0; k < ROWS && first_row + k < snap.count; k++) {
        int i = first_row + k;
        const ShopRow *row = &snap.rows[i];
        UiRect r = {list_rows.x, list_rows.y + k * ROW_H, list_rows.w, ROW_H};
        int selected = i == snap.selected;
        if (selected)
            ui_select_bar(c, MOTION_LIST, (UiRect){r.x - 4, r.y, r.w + 4, r.h}, UI_RGBA(236, 120, 64, 220));
        UiImage icon;
        if (art_item_icon(row->item, &icon) == 0)
            canvas_blit(c, r, r.x, r.y, &icon, (UiRect){0, 0, 16, 16});
        int ink = row->dimmed ? UI_INK_DIM : UI_INK;
        int name_w = col_x[COL_PRICE] - 16 - (r.x + 20);
        ui_message(c, (UiRect){r.x + 20, r.y, name_w, 16}, 11000 + row->item, UI_LEFT, ink);
        if (row->limited)
            ui_ascii(c, (UiRect){r.x + 20 + name_w, r.y, 12, 16}, "*", UI_LEFT, UI_INK_ACCENT);
        ui_number(c, (UiRect){col_x[COL_PRICE], r.y, col_w[COL_PRICE], 16}, row->price, UI_RIGHT, ink);
        if (snap.loot) {
            for (int m = 0; m < row->rank_marks && mark; m++)
                dsl_draw_image(c, nav, col_x[COL_EQUIPPED] + 10 * m, r.y + 3, art, mark);
        } else {
            ui_number(c, (UiRect){col_x[COL_EQUIPPED], r.y, col_w[COL_EQUIPPED], 16}, row->equipped, UI_RIGHT, ink);
        }
        ui_number(c, (UiRect){col_x[COL_HELD], r.y, col_w[COL_HELD], 16}, row->held, UI_RIGHT, ink);
    }
    if (snap.count > ROWS) {
        UiRect track = {nav.x + nav.w - 6, list_rows.y, 2, list_rows.h};
        canvas_fill(c, track, UI_RGBA(0, 0, 0, 96));
        int h = track.h * ROWS / snap.count, y = track.y + (track.h - h) * first_row / (snap.count - ROWS);
        canvas_fill(c, (UiRect){track.x, y, 2, h}, UI_RGBA(255, 210, 140, 220));
    }
}

static void draw_sheet(Canvas *c)
{
    ui_panel(c, subject, UI_PANEL_INFO);
    if (snap.selected >= snap.count)
        return;
    int item = snap.rows[snap.selected].item;
    UiImage icon;
    int x = subject.x + 10, y = subject.y + 8;
    if (art_item_icon(item, &icon) == 0)
        canvas_blit(c, subject, x, y, &icon, (UiRect){0, 0, 16, 16});
    ui_message(c, (UiRect){x + 20, y, 200, 16}, 11000 + item, UI_LEFT, UI_INK);
    /* type line: ItemMenu_FormatItemHelp.c:67-100 (docs/native/views/shop.md) */
    if (item >= 0x19c && item <= 0x1ae)
        ui_message(c, (UiRect){subject.x + 10, y + 16, 290, 16}, 18054, UI_LEFT, UI_INK_ACCENT);
    else if (snap.type) {
        int w = ui_message(c, (UiRect){subject.x + 10, y + 16, 290, 16}, 18018 + snap.type, UI_LEFT, UI_INK_ACCENT);
        if (snap.type >= 1 && snap.type <= 25)
            w += ui_message(c, (UiRect){subject.x + 10 + w, y + 16, 80, 16}, snap.two_handed ? 18017 : 18016, UI_LEFT, UI_INK_ACCENT);
        if (snap.element) {
            w += ui_message(c, (UiRect){subject.x + 10 + w, y + 16, 40, 16}, 18015, UI_LEFT, UI_INK_ACCENT);
            ui_message(c, (UiRect){subject.x + 10 + w, y + 16, 120, 16}, 18108 + snap.element, UI_LEFT, UI_INK_ACCENT);
        }
    }
    /* description: up to three lines */
    int length = 0;
    const unsigned char *text = text_message(39, item, &length);
    UiRect box = {subject.x + 10, y + 36, subject.w - 20, 48};
    canvas_fill(c, (UiRect){subject.x + 6, box.y - 2, subject.w - 12, box.h + 4}, UI_RGBA(0, 0, 0, 56));
    if (text)
        font_draw(c, box, box.x, box.y, text, length, UI_INK_SOFT);
    /* stats, two columns of four, only the nonzero ones as the game draws them */
    static const int labels[8] = {M_MOVE, M_JUMP, M_EVASION, M_SPEED, M_ATTACK, M_DEFENSE, M_MAGICK, M_RESISTANCE};
    int sy = box.y + box.h + 8;
    for (int i = 0, shown = 0; i < 8; i++) {
        if (!snap.stat[i])
            continue;
        UiRect cell = {subject.x + 10 + (shown % 2) * 150, sy + (shown / 2) * 16, 140, 16};
        ui_message(c, cell, labels[i], UI_LEFT, UI_INK_HEADER);
        ui_number(c, cell, snap.stat[i], UI_RIGHT, UI_INK);
        shown++;
    }
    /* abilities the item teaches */
    int ay = subject.y + subject.h - 8 - 3 * 16;
    for (int i = 0; i < 3; i++)
        if (snap.abilities[i])
            ui_message(c, (UiRect){subject.x + 10, ay + i * 16, 290, 16}, 3000 + snap.abilities[i], UI_LEFT, UI_INK_ACCENT);
}

/* The permission page (Item Info's L page, item_info.h) takes the sheet's
 * and the transaction's place; the ability preview (R) the sheet's, with
 * the selected ability's help in the transaction's place, so no popup is
 * needed (shop.md "Ability preview"). */
static int shown_item(void)
{
    return snap.selected < snap.count ? snap.rows[snap.selected].item : 0;
}

static void draw_permissions(Canvas *c)
{
    UiRect r = {subject.x, subject.y, subject.w, detail.y + detail.h - subject.y};
    item_info_draw_permissions(c, r, shown_item(), snap.jobs, snap.njobs);
}

static void draw_preview(Canvas *c)
{
    item_info_draw_preview(c, subject, shown_item(), &snap.preview_abilities, NULL);
    ui_panel(c, detail, UI_PANEL_DARK);
    item_info_draw_ability_help(c, (UiRect){detail.x + 12, detail.y + 8, detail.w - 24, detail.h - 16}, &snap.preview_abilities);
}

static void draw_transaction(Canvas *c)
{
    int editing = snap.sub == SHOP_QUANTITY;
    ui_panel(c, detail, editing ? UI_PANEL_MODAL : UI_PANEL_DARK);
    if (snap.selected >= snap.count)
        return;
    const ShopRow *row = &snap.rows[snap.selected];
    int x = detail.x + 12, w = detail.w - 24, y = detail.y + 8;
    ui_message(c, (UiRect){x, y, w, 16}, snap.selling ? MSG_SELL : MSG_BUY, UI_LEFT, UI_INK_HEADER);
    ui_ascii(c, (UiRect){x + 120, y, 60, 16}, ui_string(S_HELD), UI_LEFT, UI_INK_HEADER);
    ui_number(c, (UiRect){x + 120, y, 80, 16}, row->held, UI_RIGHT, UI_INK);
    if (!snap.loot) { /* loot is never equipped */
        ui_ascii(c, (UiRect){x + 210, y, 60, 16}, ui_string(S_EQUIPPED_SHORT), UI_LEFT, UI_INK_HEADER);
        ui_number(c, (UiRect){x + 210, y, w - 210, 16}, row->equipped, UI_RIGHT, UI_INK);
    }
    int quantity = editing ? snap.quantity : 1;
    long total = (long)row->price * quantity;
    long after = snap.selling ? snap.gil + total : snap.gil - total;
    y += 22;
    ui_number(c, (UiRect){x, y, 70, 16}, row->price, UI_RIGHT, UI_INK);
    ui_ascii(c, (UiRect){x + 74, y, 12, 16}, "x", UI_CENTER, UI_INK_SOFT);
    qty_up = (UiRect){x + 90, y - 2, 20, 20};
    qty_down = (UiRect){x + 150, y - 2, 20, 20};
    if (editing) {
        ui_glyph(c, qty_up.x + 2, qty_up.y + 2, UI_GLYPH_DPAD_DOWN);
        ui_glyph(c, qty_down.x + 2, qty_down.y + 2, UI_GLYPH_DPAD_UP);
        ui_bar(c, (UiRect){x + 112, y, 36, 16}, UI_RGBA(236, 120, 64, 220));
    }
    ui_number(c, (UiRect){x + 112, y, 36, 16}, quantity, UI_CENTER, UI_INK);
    ui_ascii(c, (UiRect){x + 176, y, 12, 16}, "=", UI_CENTER, UI_INK_SOFT);
    ui_number(c, (UiRect){x + 190, y, w - 190, 16}, total, UI_RIGHT, editing ? UI_INK_HOT : UI_INK);
    y += 22;
    canvas_fill(c, (UiRect){x, y - 3, w, 1}, UI_RGBA(255, 230, 180, 64));
    ui_ascii(c, (UiRect){x, y, 120, 16}, ui_string(S_GIL_AFTER), UI_LEFT, UI_INK_HEADER);
    ui_number(c, (UiRect){x, y, w, 16}, after, UI_RIGHT, after < 0 ? UI_INK_HOT : UI_INK);
    if (editing) {
        y += 18;
        ui_ascii(c, (UiRect){x, y, 120, 16}, ui_string(S_MOST), UI_LEFT, UI_INK_DIM);
        ui_number(c, (UiRect){x, y, w, 16}, snap.quantity_max, UI_RIGHT, UI_INK_DIM);
    }
}

static void press(unsigned int keys, int times);

/* Left or Right, whichever reaches TARGET among the enabled categories in
 * fewer presses (Left/Right step to the previous/next enabled category and
 * wrap on a fresh press, docs/native/views/shop.md section 5). */
static unsigned int category_key(int target)
{
    int n = 0, at = -1, to = -1;
    for (int i = 0; i < SHOP_CATEGORIES; i++) {
        if (snap.category_hidden[i])
            continue;
        if (i == snap.category)
            at = n;
        if (i == target)
            to = n;
        n++;
    }
    if (at < 0 || to < 0)
        return KEY_RIGHT;
    int forward = (to - at + n) % n;
    return forward <= n - forward ? KEY_RIGHT : KEY_LEFT;
}

static void steer(void)
{
    if (ui_input_pending())
        return;
    if (target_category >= 0) {
        if (snap.sub != SHOP_LIST || target_category >= SHOP_CATEGORIES || snap.category_hidden[target_category] ||
            snap.category == target_category || category_presses >= 2 * SHOP_CATEGORIES) {
            target_category = -1;
        } else {
            press(category_key(target_category), 1);
            category_presses++;
            return;
        }
    }
    if (target < 0)
        return;
    if (target >= snap.count || snap.sub != SHOP_LIST) {
        target = -1;
        return;
    }
    if (snap.selected != target) {
        press(snap.selected < target ? KEY_DOWN : KEY_UP, 1);
        return;
    }
    if (target_confirm)
        press(KEY_A, 1);
    target = -1;
}

static void build(const SceneState *scene, Canvas *c, ViewFrame *frame)
{
    (void)scene;
    frame->backdrop_3d = 1;
    frame->backdrop = UI_RGBA(14, 16, 26, 255);
    if (lobby) {
        draw_windows(c);
        nhints = 0;
        hints[nhints++] = (UiHint){UI_GLYPH_A, KEY_A, 0, ui_string(S_OK)};
        hints[nhints++] = (UiHint){UI_GLYPH_B, KEY_B, MSG_CANCEL, NULL};
        ui_hint_bar(c, hints, nhints, hint_hits);
        return;
    }
    if (!snap.modal)
        steer();
    UiStatus status = {snap.selling ? MSG_SELL : MSG_BUY, NULL, snap.gil};
    ui_status_strip(c, &status);
    draw_list(c);
    /* the preview has the input when both are up (the game keeps the
     * permission page on its top screen under it: shop-details 4900) */
    if (snap.preview) {
        draw_preview(c);
    } else if (snap.permissions) {
        draw_permissions(c);
    } else {
        draw_sheet(c);
        draw_transaction(c);
    }
    nhints = 0;
    if (snap.modal) {
        canvas_dim(c, (UiRect){0, 16, UI_W, UI_H - 32}, 120);
        draw_windows(c);
        hints[nhints++] = (UiHint){UI_GLYPH_A, KEY_A, 0, ui_string(S_OK)};
    } else if (snap.preview) {
        /* shop.md section 5: Up/Down move, B or R close, L the Item Info page */
        hints[nhints++] = (UiHint){UI_GLYPH_DPAD_UP, KEY_UP, 0, ui_string(S_CHOOSE)};
        hints[nhints++] = (UiHint){UI_GLYPH_L, KEY_L, 0, ui_string(snap.permissions ? S_STATS : S_WHO_CAN_EQUIP)};
        hints[nhints++] = (UiHint){UI_GLYPH_B, KEY_B, MSG_CANCEL, NULL};
    } else if (snap.sub == SHOP_QUANTITY) {
        hints[nhints++] = (UiHint){UI_GLYPH_DPAD_UP, KEY_UP, 0, "1"};
        hints[nhints++] = (UiHint){UI_GLYPH_DPAD_RIGHT, KEY_RIGHT, 0, "10"};
        hints[nhints++] = (UiHint){UI_GLYPH_A, KEY_A, snap.selling ? MSG_SELL : MSG_BUY, NULL};
        hints[nhints++] = (UiHint){UI_GLYPH_B, KEY_B, MSG_CANCEL, NULL};
    } else {
        hints[nhints++] = (UiHint){UI_GLYPH_DPAD_RIGHT, KEY_RIGHT, 0, ui_string(S_CATEGORY)};
        if (!snap.loot) { /* Sell Loot has no Item Info pages (SRS) */
            hints[nhints++] = (UiHint){UI_GLYPH_L, KEY_L, 0, ui_string(snap.permissions ? S_STATS : S_WHO_CAN_EQUIP)};
            hints[nhints++] = (UiHint){UI_GLYPH_R, KEY_R, M_ABILITIES, NULL};
        }
        hints[nhints++] = (UiHint){UI_GLYPH_A, KEY_A, snap.selling ? MSG_SELL : MSG_BUY, NULL};
        hints[nhints++] = (UiHint){UI_GLYPH_B, KEY_B, MSG_CANCEL, NULL};
    }
    ui_hint_bar(c, hints, nhints, hint_hits);
}

static void press(unsigned int keys, int times)
{
    for (int i = 0; i < times; i++)
        ui_inject_buttons(keys, 1);
}

static int input(const SceneState *scene, const UiEvent *e)
{
    (void)scene;
    if (e->kind != UI_POINTER_DOWN || ui_input_pending())
        return e->kind == UI_POINTER_DOWN;
    for (int i = 0; i < nhints; i++)
        if (ui_hit(hint_hits[i], e->x, e->y)) {
            press(hints[i].keys, 1);
            return 1;
        }
    if (lobby || snap.modal)
        return windows_pointer(e);
    if (snap.sub == SHOP_QUANTITY) {
        if (ui_hit(qty_up, e->x, e->y)) press(KEY_DOWN, 1);
        else if (ui_hit(qty_down, e->x, e->y)) press(KEY_UP, 1);
        else if (ui_hit(detail, e->x, e->y)) press(KEY_A, 1);
        return 1;
    }
    for (int i = 0; i < ntabs; i++)
        if (ui_hit(tab_hits[i], e->x, e->y)) {
            if (tab_category[i] != snap.category) {
                target_category = tab_category[i];
                category_presses = 0;
                target = -1;
                steer();
            }
            return 1;
        }
    if (ui_hit(tab_left, e->x, e->y)) { press(KEY_LEFT, 1); return 1; }
    if (ui_hit(tab_right, e->x, e->y)) { press(KEY_RIGHT, 1); return 1; }
    if (ui_hit(list_rows, e->x, e->y)) {
        int i = first_row + (int)(e->y - list_rows.y) / ROW_H;
        if (i >= snap.count)
            return 1;
        target = i;
        target_confirm = i == snap.selected;
        target_category = -1;
        steer();
        return 1;
    }
    return 0;
}

const View view_shop = {"shop", match, build, input};
