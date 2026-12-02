/* The pub, designed for one screen (docs/native/views/clan-travel.md
 * "Pub greeting / choice", "Quest lists", "Quest detail"):
 *   backdrop  the pub's own 3D room, full-bleed, in every state;
 *   Navigate  the quest list with its tabs, sort line and the game's RANK /
 *             FEE / DAYS header art; or the quest sheet: its header and the
 *             current page (briefing, requirements, rewards, dispatch)
 *             re-laid in the kit from the texts the game set; or the pub
 *             menu (Notices, Quest Roster, Current Quests, Rumors), left;
 *   Detail    the clan card with the talents, right (clan_card.h);
 *   dialogue  the pub master's and the event's lines bottom-centre with
 *             their faces, the accept question as a modal (textwin.h).
 * Rumors and notices: their lists (a mark for an unread notice and its
 * kind's image) and their one-page sheets, the text scrolling as the DS
 * list scrolls. The clan menu's Quest List and Clan Primer rows open the
 * same lists and sheets (clan_list_read, clan_sheet_read): drawn here with
 * the clan menu's parchment for a backdrop. While the room loads, fades
 * or a sheet is being made or closed (PUB_HOLD) the frame stays: status,
 * card, an empty sheet. The dispatch party is not designed yet. */
#include <stddef.h>

#include "art.h"

#include "clan_card.h"
#include "dsl.h"
#include "gpu2d.h"
#include "input.h"
#include "lift.h"
#include "ram.h"
#include "read_pub.h"
#include "strings.h"
#include "textwin.h"
#include "view.h"
#include "widgets.h"

enum {
    KEY_A = 1, KEY_B = 2, KEY_RIGHT = 0x10, KEY_LEFT = 0x20, KEY_UP = 0x40, KEY_DOWN = 0x80, KEY_R = 0x100,
    KEY_L = 0x200, KEY_Y = 0x800, MSG_BACK = 9183,
    ROW_H = 16, ROWS = 14,
    MSG_OF = 9000, MSG_DAY = 9184, MSG_CP = 16002, MSG_SORT = 17012, MSG_CANCEL = 9182,
    ENGINE_B = 1,
    RESOURCE_SOURCE = 0x02142970,  /* gMenuWidgetResourceSource (ov007): +4 applies fee adjustments */
};


static const UiRect nav = {8, 24, 344, 312}, card = {376, 24, 256, 192};
static PubMode mode;
static PubSnapshot snap;
static PubSheet sheet;
static ClanCard clan;
static TextWindows windows;
static UiRect window_drawn[TEXTWIN_MAX];
static int window_index[TEXTWIN_MAX], nwindows;
static const Dsl *art;
static UiRect tab_hits[PUB_TABS], row_hits[ROWS];
static int row_index[ROWS], nrow_hits, first_row;
static UiHint hints[6];
static UiRect hint_hits[6];
static int nhints;
static int target_tab = -1, target_row = -1, target_confirm, steps;
static int in_clan;     /* the clan menu's list or sheet, not the pub's */

static int match(const SceneState *scene)
{
    in_clan = 0;
    if ((scene->sub != UI_SUB_QUEST_LIST && scene->sub != UI_SUB_CLAN_MENU) || !ui_kit_ready())
        return 0;
    if (!art && dsl_open("pub_clan", &art) != 0)
        return 0;
    if (scene->sub == UI_SUB_CLAN_MENU) {
        /* view_clan (registered first) takes the clan menu's own rows */
        if (clan_list_read(&snap))
            mode = PUB_LIST;
        else if (clan_sheet_read(&sheet))
            mode = PUB_SHEET;
        else if (clan_hold())
            mode = PUB_HOLD;
        else
            return 0;
        in_clan = 1;
        return 1;
    }
    mode = pub_mode();
    if (mode == PUB_LIST)
        return pub_read(&snap);
    if (mode == PUB_SHEET)
        return pub_sheet_read(&sheet);
    return mode == PUB_TALK || mode == PUB_HOLD;
}

static void draw_status(Canvas *c)
{
    /* the pub's name (the place's node) is not kept; the pub choice names
     * the list, the quest roster names the rest; in the clan menu its row
     * (17071 + code, MenuWidget_HandleValueChoiceHostMessage.c:97) */
    int choice = pub_choice();
    int title = in_clan ? (mode == PUB_HOLD ? 9027 : 17071 + (mode == PUB_LIST ? snap.choice : sheet.row == 1 ? 1 : sheet.kind == 0 || sheet.kind == 7 ? 3 : 0))
                        : mode == PUB_LIST ? 17001 + snap.choice : choice >= 0 ? 17001 + choice : 17002;
    UiStatus status = {title, NULL, clan.gil};
    ui_status_strip(c, &status);
    int v = clan.calendar;
    if (v >= 1 && v <= 240) {
        int month = (v - 1) / 20 + 1, day = v % 20 ? v % 20 : 20;
        int w = ui_message_width(MSG_DAY + day) + ui_message_width(MSG_OF) + ui_message_width(MSG_OF + month);
        int x = (UI_W - w) / 2;
        x += ui_message(c, (UiRect){x, 0, 120, 16}, MSG_DAY + day, UI_LEFT, UI_INK);
        x += ui_message(c, (UiRect){x, 0, 60, 16}, MSG_OF, UI_LEFT, UI_INK_SOFT);
        ui_message(c, (UiRect){x, 0, 120, 16}, MSG_OF + month, UI_LEFT, UI_INK);
    }
    UiRect cp = {UI_W - 228, 0, 100, 16};
    int w = ui_message(c, cp, MSG_CP, UI_RIGHT, UI_INK_HEADER);
    ui_number(c, (UiRect){cp.x, 0, cp.w - w - 4, 16}, clan.cp, UI_RIGHT, UI_INK);
}

/* the layout's header art: RANK, FEE, DAYS (pub_clan layout 0 group 0x0a),
 * in the DS's column order */
enum { COL_NAME = 32, COL_RANK = 216, COL_FEE = 256, COL_DAYS = 300, HEAD_Y = 64, ROWS_Y = 84 };

/* RANK, FEE (or CP) and DAYS (pub_clan layout 0: 0x0c rect 11, 0x0e,
 * 0x0d rect 13) as the list record's type shows them
 * (gMenuWidgetListImagePresets: 0x0e rect 12 FEE or 0x46 CP, or hidden;
 * RANK and DAYS hidden for rumors and notices) */
static void draw_heads(Canvas *c, UiRect box, int y, int type)
{
    if (!pub_has_columns(type))
        return;
    static const int heads[3] = {0x0c, 0x0e, 0x0d}, head_x[3] = {COL_RANK, COL_FEE, COL_DAYS};
    for (int i = 0; i < 3; i++) {
        const DslElement *e = dsl_find(art, 0, heads[i]);
        if (!e)
            continue;
        DslElement head = *e;
        if (heads[i] == 0x0e) {
            if (pub_fee_header_rect(type) < 0)
                continue;
            head.rect = pub_fee_header_rect(type);
        }
        dsl_draw_image(c, box, box.x + head_x[i], y, art, &head);
    }
}

static void draw_list(Canvas *c)
{
    int shown = snap.count < ROWS ? snap.count : ROWS;
    UiRect box = {nav.x, nav.y, nav.w, ROWS_Y - nav.y + (shown ? shown : 1) * ROW_H + 8};
    ui_panel(c, box, UI_PANEL_SHOP);
    /* tabs: the records' content selectors (Left / Right) */
    int x = box.x + 8;
    for (int i = 0; i < snap.tab_count; i++) {
        int message = pub_tab_message(snap.tab_type[i]);
        int w = ui_message_width(message) + 12;
        UiRect r = {x, box.y + 6, w, 16};
        if (i == snap.tab)
            ui_bar(c, r, UI_RGBA(236, 120, 64, 220));
        ui_message(c, r, message, UI_CENTER, i == snap.tab ? UI_INK : UI_INK_SOFT);
        tab_hits[i] = r;
        x += w + 4;
    }
    /* the sort line (ov007/MenuWidget_UpdateIndexedTextPanel.c:18-27) */
    int sort = pub_sort_message(snap.sort_view);
    UiRect sr = {box.x + box.w - 152, box.y + 6, 144, 16};
    if (sort) {
        int w = ui_message_width(MSG_SORT) + ui_message_width(sort);
        int sx = sr.x + sr.w - w;
        sx += ui_message(c, (UiRect){sx, sr.y, 80, 16}, MSG_SORT, UI_LEFT, UI_INK_HEADER);
        ui_message(c, (UiRect){sx, sr.y, 120, 16}, sort, UI_LEFT, UI_INK);
    }
    canvas_fill(c, (UiRect){box.x + 6, HEAD_Y, box.w - 12, 16}, UI_RGBA(0, 0, 0, 72));
    int type = snap.tab_type[snap.tab];
    draw_heads(c, box, HEAD_Y, type);
    if (snap.selected < first_row)
        first_row = snap.selected;
    if (snap.selected >= first_row + ROWS)
        first_row = snap.selected - ROWS + 1;
    if (first_row > snap.count - ROWS)
        first_row = snap.count - ROWS;
    if (first_row < 0)
        first_row = 0;
    nrow_hits = 0;
    unsigned int apply = ui_read32(RESOURCE_SOURCE + 4);
    const DslElement *new_mark = dsl_find(art, 1, 0x04);
    /* a notice's unread mark (0x17) and its kind's image (0x16), layout 1
     * (ov007/MenuWidget_DrawIndexedMessageImageRow.c:15-25) */
    const DslElement *unread = dsl_find(art, 1, 0x17), *kind_image = dsl_find(art, 1, 0x16);
    int columns = pub_has_columns(type);
    for (int k = 0; k < ROWS && first_row + k < snap.count; k++) {
        int i = first_row + k;
        const PubRow *row = &snap.rows[i];
        UiRect r = {box.x + 6, ROWS_Y + k * ROW_H, box.w - 12, ROW_H};
        if (i == snap.selected)
            ui_bar(c, r, UI_RGBA(236, 120, 64, 220));
        int name_x = box.x + COL_NAME - 8;
        if (row->is_new && new_mark)
            dsl_draw_image(c, box, r.x + 4, r.y + 2, art, new_mark);
        if (row->unread && unread)
            dsl_draw_image(c, box, r.x + 2, r.y + 1, art, unread);
        if (row->image_rect >= 0 && kind_image) {
            DslElement styled = *kind_image;
            styled.rect = row->image_rect;
            styled.palette = row->image_palette;
            dsl_draw_image(c, box, r.x + 12, r.y, art, &styled);
            name_x += 14;
        }
        ui_message(c, (UiRect){name_x, r.y, (columns ? box.x + COL_RANK : r.x + r.w) - name_x, ROW_H}, row->message,
                   UI_LEFT, UI_INK);
        if (!columns)
            goto hit;
        ui_number(c, (UiRect){box.x + COL_RANK, r.y, 32, ROW_H}, row->rank, UI_RIGHT, UI_INK);
        /* fee only for the roster, trial and other lists
         * (ov007/MenuWidget_DrawEntryValueListItem.c:60-68) */
        if (type == 1 || type == 2 || type == 3 || type == 6)
            ui_number(c, (UiRect){box.x + COL_FEE, r.y, 36, ROW_H},
                      (long)pub_fee(row->quest, (int)apply), UI_RIGHT, UI_INK);
        if (row->days)
            ui_number(c, (UiRect){box.x + COL_DAYS, r.y, 32, ROW_H}, row->days, UI_RIGHT, UI_INK);
        else
            ui_ascii(c, (UiRect){box.x + COL_DAYS, r.y, 32, ROW_H}, "---", UI_RIGHT, UI_INK_SOFT);
    hit:
        row_hits[nrow_hits] = r;
        row_index[nrow_hits++] = i;
    }
}

static void steer(void)
{
    if (ui_input_pending())
        return;
    if (++steps > 64) {
        target_tab = target_row = -1;
        return;
    }
    if (target_tab >= 0) {
        if (target_tab >= snap.tab_count || target_tab == snap.tab) {
            target_tab = -1;
            return;
        }
        ui_inject_buttons(target_tab > snap.tab ? KEY_RIGHT : KEY_LEFT, 1);
        return;
    }
    if (target_row < 0)
        return;
    if (target_row >= snap.count) {
        target_row = -1;
        return;
    }
    if (snap.selected != target_row) {
        ui_inject_buttons(snap.selected < target_row ? KEY_DOWN : KEY_UP, 1);
        return;
    }
    if (target_confirm)
        ui_inject_buttons(KEY_A, 1);
    target_row = -1;
}

/* ------------------------------------------------------------ the sheet */

/* The detail pages (pub_clan layout 2) re-laid in the kit: the DS page
 * (its group at 8,30, 240 wide) lands 1:1 under the sheet's header. */
enum { PAGE_X = 8, PAGE_Y = 30, PAGE_W = 240 };
static UiRect page_hits[2];

static int sheet_origin_x(UiRect box) { return box.x + (box.w - PAGE_W) / 2 - PAGE_X; }

enum { SHEET_LINES = 10 };
static UiRect scroll_hits[2];

/* the briefing (page 0) or a rumor's or notice's text: its rows from the
 * DS list's first row shown, as many as fit (list 0x16, cells of layout
 * 0xb at 12,35, 16 apart) */
static void draw_lines(Canvas *c, int x, int y, int right)
{
    int start = sheet.scroll;
    if (start > sheet.segment_count - SHEET_LINES)
        start = sheet.segment_count - SHEET_LINES;
    if (start < 0)
        start = 0;
    for (int k = 0; k < SHEET_LINES && start + k < sheet.segment_count; k++) {
        const PubText *t = &sheet.segments[start + k];
        ui_text(c, (UiRect){x, y + 16 * k, right - x, ROW_H}, t->bytes, t->length, UI_LEFT, UI_INK);
    }
    /* more above / below: a bar at the edge it continues past */
    if (start > 0)
        canvas_fill(c, (UiRect){x, y - 3, right - x - 8, 1}, UI_RGBA(236, 200, 120, 160));
    if (start + SHEET_LINES < sheet.segment_count)
        canvas_fill(c, (UiRect){x, y + 16 * SHEET_LINES + 1, right - x - 8, 1}, UI_RGBA(236, 200, 120, 160));
}

static void draw_sheet(Canvas *c)
{
    UiRect box = {nav.x, nav.y, nav.w, 232};
    ui_panel(c, box, UI_PANEL_SHOP);
    scroll_hits[0] = scroll_hits[1] = (UiRect){0, 0, 0, 0};
    if (mode == PUB_HOLD)
        return;
    /* header: as the list row (MenuWidget_UpdateEntryPanelTextAndNumbers.c:35-109) */
    UiRect head = {box.x + 6, box.y + 8, box.w - 12, ROW_H};
    if (sheet.title) {
        /* a rumor or notice: its title, then its text */
        head.y = box.y + 8;
        ui_bar(c, head, UI_RGBA(0, 0, 0, 72));
        ui_message(c, (UiRect){box.x + COL_NAME - 8, head.y, box.w - COL_NAME, ROW_H}, sheet.title, UI_LEFT, UI_INK);
        int x = box.x + (box.w - PAGE_W) / 2 + 4;
        draw_lines(c, x, box.y + 32, box.x + box.w - 8);
        scroll_hits[0] = (UiRect){box.x, box.y + 28, box.w, 16 * SHEET_LINES / 2};
        scroll_hits[1] = (UiRect){box.x, box.y + 28 + 16 * SHEET_LINES / 2, box.w, 16 * SHEET_LINES / 2};
        return;
    }
    draw_heads(c, box, box.y + 6, sheet.cp ? 6 : 1);
    head.y = box.y + 24;
    ui_bar(c, head, UI_RGBA(0, 0, 0, 72));
    const DslElement *new_mark = dsl_find(art, 1, 0x04);
    if (sheet.is_new && new_mark)
        dsl_draw_image(c, box, head.x + 4, head.y + 2, art, new_mark);
    ui_message(c, (UiRect){box.x + COL_NAME - 8, head.y, COL_RANK - COL_NAME, ROW_H}, 6000 + sheet.quest, UI_LEFT, UI_INK);
    ui_number(c, (UiRect){box.x + COL_RANK, head.y, 32, ROW_H}, sheet.rank, UI_RIGHT, UI_INK);
    unsigned int apply = ui_read32(RESOURCE_SOURCE + 4);
    ui_number(c, (UiRect){box.x + COL_FEE, head.y, 36, ROW_H},
              (long)pub_fee(sheet.quest, (int)apply), UI_RIGHT, UI_INK);
    if (sheet.days)
        ui_number(c, (UiRect){box.x + COL_DAYS, head.y, 32, ROW_H}, sheet.days, UI_RIGHT, UI_INK);
    else
        ui_ascii(c, (UiRect){box.x + COL_DAYS, head.y, 32, ROW_H}, "---", UI_RIGHT, UI_INK_SOFT);
    /* the page */
    int ox = sheet_origin_x(box), oy = box.y + 48 - PAGE_Y;
    UiRect body = {box.x + 6, box.y + 44, box.w - 12, box.h - 72};
    if (sheet.page == 0) {
        draw_lines(c, ox + 12, oy + 35, body.x + body.w);
    } else {
        for (int i = 0; i < sheet.text_count; i++) {
            const PubText *t = &sheet.texts[i];
            ui_text(c, (UiRect){ox + t->x, oy + t->y, body.x + body.w - ox - t->x, ROW_H}, t->bytes, t->length, UI_LEFT, UI_INK);
        }
    }
    if (sheet.page == 1) {
        /* the talents: icon, name and the threshold (groups 0x26, 0x2c,
         * 0x6f, 0x75; their numbers 0x29, 0x2f, 0x72, 0x78) */
        static const int numbers[4] = {0x29, 0x2f, 0x72, 0x78};
        for (int i = 0; i < 4; i++) {
            DslElement named;
            const DslElement *icon = clan_talent_icon(art, i), *name = clan_talent_name(art, i, sheet.talents[i] != 0, &named);
            const DslElement *number = dsl_find(art, 2, numbers[i]);
            if (icon)
                dsl_draw_image(c, box, ox + icon->x, oy + icon->y, art, icon);
            if (name)
                dsl_draw_image(c, box, ox + name->x, oy + name->y, art, name);
            if (number && sheet.talents[i])
                ui_number(c, (UiRect){ox + number->x, oy + number->y - 2, number->w - 8, ROW_H}, sheet.talents[i], UI_RIGHT, UI_INK);
            else if (number)
                ui_ascii(c, (UiRect){ox + number->x, oy + number->y - 2, number->w - 8, ROW_H}, "-", UI_RIGHT, UI_INK_SOFT);
        }
    }
    if (sheet.page == 2) {
        /* the rewards (list 0x65, cells of layout 0xc at 57,54, 16 apart):
         * the gil row (45050, the record's gil), then items with their
         * icons and counts */
        for (int i = 0; i < sheet.reward_count; i++) {
            int y = oy + 54 + 16 * i, x = ox + 74;
            if (sheet.reward_kind[i] == 1) {
                UiImage icon;
                int item = sheet.reward_message[i] - 11000;
                if (art_item_icon(item, &icon) == 0)
                    canvas_blit(c, box, x, y, &icon, (UiRect){0, 0, icon.w, icon.h});
                ui_message(c, (UiRect){x + 16, y, 110, ROW_H}, sheet.reward_message[i], UI_LEFT, UI_INK);
                ui_number(c, (UiRect){x + 16, y, 120, ROW_H}, sheet.reward_value[i], UI_RIGHT, UI_INK);
            } else {
                int w = ui_message(c, (UiRect){x + 16, y, 120, ROW_H}, M_GIL, UI_RIGHT, UI_INK_SOFT);
                ui_number(c, (UiRect){x + 16, y, 120 - w - 4, ROW_H}, sheet.reward_gil, UI_RIGHT, UI_INK);
            }
        }
    }
    if (sheet.page == 3) {
        /* the dispatch previews: "Destination:" (17058) and the area, then
         * a slot per unit the dispatch takes, filled for each chosen
         * (list 0x6e, cells of layout 0x11) */
        for (int i = 0; i < sheet.preview_count; i++) {
            int y = oy + 40 + 36 * i, x = ox + 20;
            int w = ui_message(c, (UiRect){x, y, 200, ROW_H}, 17058, UI_LEFT, UI_INK_SOFT);
            ui_message(c, (UiRect){x + w, y, 200 - w, ROW_H}, sheet.preview_area[i], UI_LEFT, UI_INK);
            for (int k = 0; k < sheet.preview_slots[i] && k < 8; k++) {
                UiRect slot = {x + 120 + 12 * k, y + 18, 9, 9};
                canvas_fill(c, slot, UI_RGBA(0, 0, 0, 120));
                canvas_fill(c, (UiRect){slot.x + 1, slot.y + 1, 7, 7},
                            k < sheet.preview_units[i] ? UI_RGBA(236, 200, 120, 255) : UI_RGBA(120, 60, 40, 255));
            }
        }
    }
    /* the page bar: PAGE n/m (layout 5) with the arrows that turn it */
    int by = box.y + box.h - 22;
    const DslElement *bar = dsl_find(art, 5, 0x04);
    if (bar)
        dsl_draw_image(c, box, box.x + 8, by, art, bar);
    int px = box.x + 8 + 86;
    ui_number(c, (UiRect){px, by - 2, 10, ROW_H}, sheet.page + 1, UI_RIGHT, UI_INK);
    ui_ascii(c, (UiRect){px + 10, by - 2, 24, ROW_H}, sheet.page_count ? "/" : "", UI_LEFT, UI_INK_SOFT);
    if (sheet.page_count)
        ui_number(c, (UiRect){px + 16, by - 2, 12, ROW_H}, sheet.page_count, UI_LEFT, UI_INK);
    page_hits[0] = (UiRect){box.x + 8, by - 2, 16, 18};
    page_hits[1] = (UiRect){box.x + 24, by - 2, 16, 18};
}

/* ---------------------------------------------------------- the windows */

/* The pub's text windows: the pub menu (a list) in Navigate, lines with a
 * face bottom-centre, questions as modals. */
static void draw_windows(Canvas *c)
{
    textwin_read(&windows);
    textwin_steer(&windows);
    nwindows = 0;
    UiRect area = {0, 16, UI_W, UI_H - 32};
    for (int pass = 0; pass < 3; pass++)
        for (int i = 0; i < windows.count; i++) {
            const TextWindow *w = &windows.w[i];
            if (!w->draw_enabled || w->row_count == 0)
                continue;
            int style = w->kind == TEXTWIN_LIST ? TEXTWIN_INLINE
                : w->kind == TEXTWIN_MESSAGE && (w->face || w->placement >= 0) ? TEXTWIN_DIALOGUE : TEXTWIN_MODAL;
            int order = style == TEXTWIN_INLINE ? 0 : style == TEXTWIN_MODAL ? 1 : 2;
            if (order != pass)
                continue;
            UiRect r = area;
            if (style == TEXTWIN_INLINE) {
                r = (UiRect){nav.x, nav.y, 144, 16 + (w->row_count + 1) * ROW_H};
                ui_panel(c, r, UI_PANEL_SHOP);
                r = (UiRect){r.x + 4, r.y + 8, r.w - 8, r.h - 16};
            }
            textwin_draw(c, w, r, style);
            window_drawn[nwindows] = textwin_layout(w, r, style);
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

/* ---------------------------------------------------------------- build */

static void build(const SceneState *scene, Canvas *c, ViewFrame *frame)
{
    (void)scene;
    if (in_clan) {
        /* the clan menu's parchment; before the menu has been drawn once
         * (entering it) the DS screens are black */
        if (!clan_parchment(c))
            canvas_fill(c, (UiRect){0, 0, UI_W, UI_H}, UI_RGBA(0, 0, 0, 255));
        frame->backdrop = c->px[UI_H / 2][UI_W / 2] | 0xff000000u;
    } else {
        /* the pub's room (none while it loads or fades: the colour) */
        frame->backdrop_3d = 1;
        frame->backdrop = UI_RGBA(20, 14, 12, 255);
    }
    clan_card_read(&clan);
    draw_status(c);
    if (mode == PUB_LIST)
        draw_list(c);
    else if (mode == PUB_SHEET || (mode == PUB_HOLD && !in_clan))
        draw_sheet(c);
    clan_card_draw(c, card.x, card.y, &clan);
    draw_windows(c);
    if (mode == PUB_LIST)
        steer();
    int choosing = 0, waiting = 0;
    for (int i = 0; i < nwindows; i++) {
        const TextWindow *w = &windows.w[window_index[i]];
        choosing |= w->choosing;
        waiting |= w->waits_a;
    }
    nhints = 0;
    if (mode == PUB_LIST && !choosing) {
        if (snap.tab_count > 1)
            hints[nhints++] = (UiHint){UI_GLYPH_DPAD_RIGHT, KEY_RIGHT, 0, ui_string(S_CATEGORY)};
        /* Y only where the preset has sort views (trials have none) */
        if (snap.sort_view)
            hints[nhints++] = (UiHint){UI_GLYPH_Y, KEY_Y, MSG_SORT, NULL};
        hints[nhints++] = (UiHint){UI_GLYPH_A, KEY_A, 0, ui_string(S_OK)};
        hints[nhints++] = (UiHint){UI_GLYPH_B, KEY_B, MSG_CANCEL, NULL};
    } else if (mode == PUB_SHEET && sheet.title && !choosing) {
        /* a rumor or notice: one page that scrolls */
        hints[nhints++] = (UiHint){UI_GLYPH_DPAD_UP, KEY_UP, 0, ui_string(S_PREVIOUS)};
        hints[nhints++] = (UiHint){UI_GLYPH_DPAD_DOWN, KEY_DOWN, 0, ui_string(S_NEXT)};
        hints[nhints++] = (UiHint){UI_GLYPH_B, KEY_B, MSG_BACK, NULL};
    } else if (mode == PUB_SHEET && !choosing) {
        hints[nhints++] = (UiHint){UI_GLYPH_DPAD_LEFT, KEY_LEFT, 0, ui_string(S_PREVIOUS)};
        hints[nhints++] = (UiHint){UI_GLYPH_DPAD_RIGHT, KEY_RIGHT, 0, ui_string(S_NEXT)};
        hints[nhints++] = (UiHint){UI_GLYPH_A, KEY_A, 0, ui_string(S_OK)};
        hints[nhints++] = (UiHint){UI_GLYPH_B, KEY_B, MSG_BACK, NULL};
    } else if (choosing) {
        hints[nhints++] = (UiHint){UI_GLYPH_DPAD_UP, 0, 0, ui_string(S_CHOOSE)};
        hints[nhints++] = (UiHint){UI_GLYPH_A, KEY_A, 0, ui_string(S_OK)};
        hints[nhints++] = (UiHint){UI_GLYPH_B, KEY_B, MSG_CANCEL, NULL};
    } else if (waiting)
        hints[nhints++] = (UiHint){UI_GLYPH_A, KEY_A, 0, ui_string(S_NEXT)};
    ui_hint_bar(c, hints, nhints, hint_hits);
}

static int input(const SceneState *scene, const UiEvent *e)
{
    (void)scene;
    if (e->kind != UI_POINTER_DOWN || ui_input_pending())
        return e->kind == UI_POINTER_DOWN;
    for (int i = 0; i < nhints; i++)
        if (ui_hit(hint_hits[i], e->x, e->y)) {
            if (hints[i].keys)
                ui_inject_buttons(hints[i].keys, 1);
            return 1;
        }
    if (nwindows && windows_pointer(e))
        return 1;
    if (mode == PUB_SHEET) {
        for (int i = 0; i < 2; i++)
            if (ui_hit(sheet.title ? scroll_hits[i] : page_hits[i], e->x, e->y)) {
                ui_inject_buttons(sheet.title ? (i ? KEY_DOWN : KEY_UP) : i ? KEY_RIGHT : KEY_LEFT, 1);
                return 1;
            }
        return 0;
    }
    if (mode != PUB_LIST)
        return 0;
    for (int i = 0; i < snap.tab_count; i++)
        if (ui_hit(tab_hits[i], e->x, e->y)) {
            target_tab = i, target_row = -1, steps = 0;
            steer();
            return 1;
        }
    for (int i = 0; i < nrow_hits; i++)
        if (ui_hit(row_hits[i], e->x, e->y)) {
            target_row = row_index[i], target_confirm = row_index[i] == snap.selected, target_tab = -1, steps = 0;
            steer();
            return 1;
        }
    return 0;
}

const View view_pub = {"pub", match, build, input};
