/* The clan menu, designed for one screen (docs/native/views/clan-travel.md
 * "Clan menu list", "Clan card"):
 *   backdrop  the menu's own parchment, extended full-bleed from its
 *             plain part (mirrored tiles of the DS wallpaper);
 *   Navigate  the seven clan menu rows, left;
 *   Subject   the wallpaper's clan emblem at 1:1, centre;
 *   Detail    the clan card with the talents, right, drawn natively from
 *             the save (clan_card.h).
 * Its sub-screens keep the frame: the privilege and law lists, and the
 * owned loot with its tabs, in Navigate; the emblem in Subject; the card
 * in Detail with the chosen row's description under it (43000 +
 * privilege, 42000 + law, 39000 + item). The Quest List and Clan Primer
 * rows' lists and sheets are view_pub's (on this parchment,
 * clan_parchment).
 *
 * The Quest Report (row 1) keeps the frame too: the grid in Navigate and
 * Subject, redrawn from RAM with the game's quest_report art (its map
 * backdrop, each quest's icon by variant, the connectors, the flag mark,
 * the cell frame and the sword cursor) over a wider window than the DS's,
 * centred on the selected cell; the card in Detail with the selected
 * quest's strip under it (name, rank, the variant stamp, the rewards with
 * their icons). A quest's details are view_pub's sheet.
 *
 * Clan Territory (scene 6, the mini map in mode 6) uses the same frame:
 * the clan menu's parchment full-bleed, the map lifted at 1:1 from
 * the DS screen (the areas coloured by their holders, the cursor and the
 * hovered area's name, as the game draws them), the holder of the chosen
 * area and its description natively under it, the card in Detail. */
#include <stddef.h>

#include "art.h"
#include "clan_card.h"
#include "dsl.h"
#include "font.h"
#include "gpu2d.h"
#include "input.h"
#include "lift.h"
#include "read_clan.h"
#include "read_report.h"
#include "strings.h"
#include "text.h"
#include "textwin.h"
#include "view.h"
#include "widgets.h"

enum {
    KEY_A = 1, KEY_B = 2, KEY_RIGHT = 0x10, KEY_LEFT = 0x20, KEY_UP = 0x40, KEY_DOWN = 0x80, KEY_Y = 0x800,
    ROW_H = 16, MSG_CLAN_INFO = 9027, MSG_OF = 9000, MSG_DAY = 9184, MSG_CP = 16002, MSG_BACK = 9183,
    ENGINE_A = 0, ENGINE_B = 1,
};

static const UiRect nav = {8, 24, 144, 312}, card = {UI_W - 8 - CLAN_CARD_W, 24, CLAN_CARD_W, CLAN_CARD_H};
static ClanSnapshot snap;
static ClanSub sub;
static int in_sub;
static ClanTerritory territory;
static int in_territory;
static ReportSnapshot report;
static int in_report;
static const Dsl *qr, *pub_art;
static const Dsl *mini;
enum { MAP_X = 60, MAP_Y = 32, MAP_W = 256, MAP_H = 112 };
static ClanCard clan;
static UiRect rows[CLAN_CHOICES];
enum { SUB_ROWS = 17 };
static UiRect sub_rows[SUB_ROWS], tab_hits[CLAN_LOOT_TABS];
static int sub_row_index[SUB_ROWS], nsub_rows, sub_first;
static int sub_target = -1, sub_target_tab = -1;
static UiHint hints[4];
static UiRect hint_hits[4];
static int nhints;
static int target = -1, target_confirm, steps;

static int match(const SceneState *scene)
{
    in_territory = 0;
    if (scene->sub == UI_SUB_MINI_MAP && ui_kit_ready()) {
        if (!mini && dsl_open("mini_map", &mini) != 0)
            return 0;
        in_territory = clan_territory_read(&territory);
        return in_territory;
    }
    if (scene->sub != UI_SUB_CLAN_MENU || !ui_kit_ready())
        return 0;
    in_sub = 0;
    in_report = 0;
    if (report_read(&report)) {
        if ((!qr && dsl_open("quest_report", &qr) != 0) || (!pub_art && dsl_open("pub_clan", &pub_art) != 0))
            return 0;
        in_report = 1;
        return 1;
    }
    if (clan_read(&snap))
        return 1;
    in_sub = clan_sub_read(&sub);
    return in_sub;
}

static void draw_status(Canvas *c)
{
    UiStatus status = {in_territory ? 17073 : in_report ? 17072 : in_sub ? 17071 + sub.row_code : MSG_CLAN_INFO, NULL, clan.gil};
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

static void steer(void)
{
    if (target < 0 || ui_input_pending())
        return;
    if (target >= snap.count || ++steps > 2 * CLAN_CHOICES) {
        target = -1;
        return;
    }
    if (snap.cursor != target) {
        ui_inject_buttons(snap.cursor < target ? KEY_DOWN : KEY_UP, 1);
        return;
    }
    /* A only opens an enabled row (MenuWidget_HandleValueChoiceHostMessage.c:103-106) */
    if (target_confirm && snap.enabled[target])
        ui_inject_buttons(KEY_A, 1);
    target = -1;
}

/* The DS wallpaper (engine A, 256x192) and its plain parchment: columns
 * PLAIN_X0..PLAIN_X1 and rows PLAIN_Y0..PLAIN_Y1 hold no emblem, the
 * emblem lies in EMBLEM, right of the list window (stock-map-quests
 * clan-menu fixture). */
enum { PLAIN_X0 = 214, PLAIN_X1 = 230, PLAIN_Y0 = 28, PLAIN_Y1 = 188, FEATHER = 28 };
static const UiRect emblem = {90, 28, 130, 164};
static Canvas wall;
static int wall_ready;

static int channel(unsigned int p, int k) { return (int)(p >> (8 * k)) & 255; }

/* The parchment over the whole canvas: the paper's tone,
 * darkening toward the canvas edges as the scroll does toward its own,
 * with the patch's fine grain (each texel less its 5x5 neighbourhood's
 * mean, mirrored tiles) so it keeps the paper's texture without its
 * folds repeating. */
static void parchment(Canvas *c)
{
    enum { PW = PLAIN_X1 - PLAIN_X0, PH = PLAIN_Y1 - PLAIN_Y0 };
    static int grain[PH][PW][3];
    /* the paper's tone: the emblem crop's outer ring, so the emblem sits
     * in it without a seam */
    long sum[3] = {0, 0, 0}, n = 0;
    for (int y = 0; y < emblem.h; y++)
        for (int x = 0; x < emblem.w; x++) {
            if (x >= 6 && y >= 6 && x < emblem.w - 6 && y < emblem.h - 6)
                continue;
            for (int k = 0; k < 3; k++)
                sum[k] += channel(wall.px[emblem.y + y][emblem.x + x], k);
            n++;
        }
    int mean[3];
    for (int k = 0; k < 3; k++)
        mean[k] = (int)(sum[k] / n);
    for (int y = 0; y < PH; y++)
        for (int x = 0; x < PW; x++)
            for (int k = 0; k < 3; k++) {
                int local = 0, n = 0;
                for (int dy = -2; dy <= 2; dy++)
                    for (int dx = -2; dx <= 2; dx++) {
                        int yy = y + dy, xx = x + dx;
                        if (yy < 0 || yy >= PH || xx < 0 || xx >= PW)
                            continue;
                        local += channel(wall.px[PLAIN_Y0 + yy][PLAIN_X0 + xx], k);
                        n++;
                    }
                grain[y][x][k] = channel(wall.px[PLAIN_Y0 + y][PLAIN_X0 + x], k) - local / n;
            }
    for (int y = 0; y < UI_H; y++) {
        int ty = y % (2 * PH);
        ty = ty < PH ? ty : 2 * PH - 1 - ty;
        int dy = 2 * y - UI_H;
        for (int x = 0; x < UI_W; x++) {
            int tx = x % (2 * PW);
            tx = tx < PW ? tx : 2 * PW - 1 - tx;
            int dx = (2 * x - UI_W) * UI_H / UI_W;
            /* 100% at the centre, 62% in the corners */
            int keep = 256 - 96 * (dx * dx + dy * dy) / (2 * UI_H * UI_H);
            unsigned int out = 0xff000000u;
            for (int k = 0; k < 3; k++) {
                int v = mean[k] * keep / 256 + grain[ty][tx][k];
                out |= (unsigned int)(v < 0 ? 0 : v > 255 ? 255 : v) << (8 * k);
            }
            c->px[y][x] = out;
        }
    }
}

/* The emblem at X, Y, its edges faded into the parchment over FEATHER
 * pixels. */
int clan_parchment(Canvas *c)
{
    if (!wall_ready)
        return 0;
    parchment(c);
    return 1;
}

static void draw_emblem(Canvas *c, int x, int y)
{
    for (int sy = 0; sy < emblem.h; sy++)
        for (int sx = 0; sx < emblem.w; sx++) {
            int ty = y + sy, tx = x + sx;
            if (ty < 16 || ty >= UI_H - 16 || tx < 0 || tx >= UI_W)
                continue;
            int e = sx < sy ? sx : sy;
            if (emblem.w - 1 - sx < e) e = emblem.w - 1 - sx;
            if (emblem.h - 1 - sy < e) e = emblem.h - 1 - sy;
            int a = e >= FEATHER ? 256 : 256 * e / FEATHER;
            unsigned int p = wall.px[emblem.y + sy][emblem.x + sx], q = c->px[ty][tx], out = 0xff000000u;
            for (int k = 0; k < 3; k++)
                out |= (unsigned int)((channel(p, k) * a + channel(q, k) * (256 - a)) / 256) << (8 * k);
            c->px[ty][tx] = out;
        }
}

/* ----------------------------------------------------------- sub-screens */

static void sub_steer(void)
{
    if (ui_input_pending())
        return;
    if (++steps > 2 * CLAN_SUB_ROWS) {
        sub_target = sub_target_tab = -1;
        return;
    }
    if (sub_target_tab >= 0) {
        if (sub_target_tab >= sub.tab_count || sub_target_tab == sub.tab)
            sub_target_tab = -1;
        else
            ui_inject_buttons(sub_target_tab > sub.tab ? KEY_RIGHT : KEY_LEFT, 1);
        return;
    }
    if (sub_target < 0)
        return;
    if (sub_target >= sub.count || sub_target == sub.selected) {
        /* the lists have no A (MenuWidget_HandleValueChoiceHostMessage.c:103-109,
         * ItemSelectWindowRuntime.c:302) */
        sub_target = -1;
        return;
    }
    ui_inject_buttons(sub.selected < sub_target ? KEY_DOWN : KEY_UP, 1);
}

static void draw_sub(Canvas *c)
{
    int loot = sub.kind == CLAN_SUB_LOOT;
    UiRect box = {nav.x, nav.y, 200, 0};
    int top = loot ? 24 : 8, shown = sub.count < SUB_ROWS ? sub.count : SUB_ROWS;
    box.h = top + (shown ? shown : 1) * ROW_H + 8;
    ui_panel(c, box, loot ? UI_PANEL_SHOP : UI_PANEL_DARK);
    if (loot) {
        int x = box.x + 6;
        for (int i = 0; i < sub.tab_count; i++) {
            int m = 18100 + sub.tab_category[i], w = ui_message_width(m) + 10;
            UiRect r = {x, box.y + 4, w, ROW_H};
            if (i == sub.tab)
                ui_bar(c, r, UI_RGBA(236, 120, 64, 220));
            ui_message(c, r, m, UI_CENTER, i == sub.tab ? UI_INK : UI_INK_SOFT);
            tab_hits[i] = r;
            x += w + 2;
        }
    }
    if (sub.selected < sub_first)
        sub_first = sub.selected;
    if (sub.selected >= sub_first + SUB_ROWS)
        sub_first = sub.selected - SUB_ROWS + 1;
    if (sub_first > sub.count - SUB_ROWS)
        sub_first = sub.count - SUB_ROWS;
    if (sub_first < 0)
        sub_first = 0;
    nsub_rows = 0;
    for (int k = 0; k < SUB_ROWS && sub_first + k < sub.count; k++) {
        int i = sub_first + k;
        UiRect r = {box.x + 4, box.y + top + k * ROW_H, box.w - 8, ROW_H};
        int selected = i == sub.selected;
        if (selected)
            ui_select_bar(c, 0x5320, r, UI_RGBA(236, 120, 64, 220)); /* motion.h key: a sub-screen's list */
        if (loot) {
            UiImage icon;
            if (art_item_icon(sub.id[i], &icon) == 0)
                canvas_blit(c, box, r.x + 2, r.y, &icon, (UiRect){0, 0, icon.w, icon.h});
            ui_message(c, (UiRect){r.x + 20, r.y, r.w - 52, ROW_H}, 11000 + sub.id[i], UI_LEFT, selected ? UI_INK : UI_INK_SOFT);
            ui_number(c, (UiRect){r.x, r.y, r.w - 4, ROW_H}, clan_owned_count(sub.id[i]),
                      UI_RIGHT, UI_INK);
        } else
            ui_message(c, (UiRect){r.x + 6, r.y, r.w - 8, ROW_H},
                       (sub.kind == CLAN_SUB_LAWS ? 14000 : 15000) + sub.id[i], UI_LEFT, selected ? UI_INK : UI_INK_SOFT);
        sub_rows[nsub_rows] = r;
        sub_row_index[nsub_rows++] = i;
    }
    /* the chosen row's description (multi-line game text, as wide as the
     * DS window), under the card */
    if (sub.selected < sub.count) {
        int m = (sub.kind == CLAN_SUB_LOOT ? 39000 : sub.kind == CLAN_SUB_LAWS ? 42000 : 43000) + sub.id[sub.selected];
        int length = 0;
        const unsigned char *text = text_message(m / 1000, m % 1000, &length);
        int lines = 1;
        for (int i = 0; text && i < length; i++)
            if ((text[i] & 0xc0) == 0xc0) {
                if ((text[i] & 0x1f) == 0)
                    lines++;
                i++;
            }
        UiRect d = {card.x, card.y + card.h + 8, card.w, 16 + lines * ROW_H};
        ui_panel(c, d, UI_PANEL_DARK);
        if (text)
            font_draw(c, (UiRect){d.x + 8, d.y + 8, d.w - 16, d.h - 16}, d.x + 10, d.y + 8, text, length, UI_INK);
    }
}

/* ---------------------------------------------------------- Quest Report */

/* The grid's window: larger than the DS's 256 x 139, over the 436 x 436
 * map (quest_report layout 0: 5 x 5 tiles of 80 from 18,18 and the border
 * pieces to 429; MenuWidget_GetMaskedIconGridBounds.c:12-15), centred on
 * the selected cell. */
enum { GRID_X = 8, GRID_Y = 24, GRID_W = 352, GRID_H = 312, GRID_MAP = 436, CELL = 20, CELL0 = 18 };
static UiRect report_box;
static int report_vx, report_vy;
static int report_target = -1, report_confirm;
static TextWindows report_windows;
static UiRect report_window_drawn[TEXTWIN_MAX];
static int report_window_index[TEXTWIN_MAX], report_nwindows;

/* image element E at its DS map position (plus DX, DY) less the window's scroll */
static void report_image(Canvas *c, UiRect clip, const DslElement *e, int dx, int dy)
{
    if (e)
        dsl_draw_image(c, clip, GRID_X + 4 + e->x + dx - report_vx, GRID_Y + 4 + e->y + dy - report_vy, qr, e);
}

static void draw_report_grid(Canvas *c)
{
    report_box = (UiRect){GRID_X, GRID_Y, GRID_W, GRID_H};
    ui_panel(c, report_box, UI_PANEL_DARK);
    UiRect clip = {GRID_X + 4, GRID_Y + 4, GRID_W - 8, GRID_H - 8};
    int col = report.selected % REPORT_COLS, row = report.selected / REPORT_COLS;
    int cx = CELL0 + CELL * col + CELL / 2, cy = CELL0 + CELL * row + CELL / 2;
    report_vx = cx - clip.w / 2;
    report_vy = cy - clip.h / 2;
    if (report_vx > GRID_MAP - clip.w) report_vx = GRID_MAP - clip.w;
    if (report_vy > GRID_MAP - clip.h) report_vy = GRID_MAP - clip.h;
    if (report_vx < 0) report_vx = 0;
    if (report_vy < 0) report_vy = 0;
    if (!report.ready)
        return;
    /* the map: layout 0's images but its backdrop (element 1, rect 33,
     * 502 x 524 behind the DS window), then its list's tiles (layout 7,
     * 5 x 5 cells of 80 from 18,18) */
    for (int i = 0;; i++) {
        const DslElement *e = dsl_element(qr, 0, i);
        if (!e)
            break;
        if (e->id != 0x01)
            report_image(c, clip, e, 0, 0);
    }
    const DslElement *tile = dsl_element(qr, 7, 0);
    for (int ty = 0; tile && ty < 5; ty++)
        for (int tx = 0; tx < 5; tx++)
            report_image(c, clip, tile, 80 * tx, 80 * ty);
    /* the cells (layout 3, origin 18,18; MenuWidget_DrawMaskedIconListItem.c:
     * connectors by neighbour bit :3, :38-43, the icon by display code
     * :48-84, the flag mark :85-93) */
    /* the cell frame (layout 9, opaque in its texture) under the icons:
     * the DS shows the selected quest's icon inside it (clan-report
     * fixture, frame 5250) */
    report_image(c, clip, dsl_element(qr, 9, 0), CELL * col, CELL * row);
    static const int connector[8] = {2, 9, 8, 7, 6, 5, 4, 3};
    for (int i = 0; i < REPORT_CELLS; i++) {
        if (report.quest[i] == REPORT_EMPTY && !report.mask[i])
            continue;
        int dx = CELL * (i % REPORT_COLS), dy = CELL * (i / REPORT_COLS);
        for (int b = 0; b < 8; b++)
            if (report.mask[i] & (1 << b))
                report_image(c, clip, dsl_find(qr, 3, connector[b]), dx, dy);
        int variant = report_variant(report.flags[i] & 15), alt = (report.flags[i] >> 6) & 1;
        const DslElement *icon = dsl_find(qr, 3, 0x0b);
        if (variant && icon) {
            static const int rects[5] = {0x16, 0x17, 0x18, 0x15, 0x19}, alt_rects[5] = {0x1b, 0x1c, 0x1d, 0x1a, 0x1e};
            static const int palettes[5] = {4, 5, 6, 3, 7};
            DslElement styled = *icon;
            styled.rect = alt ? alt_rects[variant - 1] : rects[variant - 1];
            styled.palette = palettes[variant - 1];
            report_image(c, clip, &styled, dx, dy);
        }
        const DslElement *mark = dsl_find(qr, 3, 0x0a);
        if ((report.flags[i] & 0x20) && mark) {
            DslElement styled = *mark;
            styled.rect = alt ? 0x20 : 0x1f;
            report_image(c, clip, &styled, dx, dy);
        }
    }
    /* the sword cursor (layout 8) at the selected cell
     * (MenuWidget_StartGridCellOverlayMove.c:11-13); its 0-4 pixel bob is
     * not drawn */
    report_image(c, clip, dsl_element(qr, 8, 0), CELL * col, CELL * row);
}

/* the selected quest's strip (quest_report layout 4): the variant stamp
 * (pub_pubmenu_2 rects {3, 4, 5, 2, 6}, palettes {2, 3, 4, 1, 5};
 * MenuWidget_PopulateItemIconTextList.c:55-56), name, rank, the rewards
 * (item icon and name, :68-79) */
static void draw_report_strip(Canvas *c)
{
    if (!report.ready || report.strip_quest == REPORT_EMPTY)
        return;
    UiRect box = {card.x, card.y + card.h + 8, card.w, 26 + (report.reward_count ? report.reward_count : 1) * ROW_H + 26};
    ui_panel(c, box, UI_PANEL_SHOP);
    int variant = report_variant(report.flags[report.selected] & 15);
    const DslElement *stamp = dsl_find(qr, 4, 0x10);
    if (stamp && variant) {
        static const int rects[5] = {3, 4, 5, 2, 6}, palettes[5] = {2, 3, 4, 1, 5};
        DslElement styled = *stamp;
        styled.rect = rects[variant - 1];
        styled.palette = palettes[variant - 1];
        dsl_draw_image(c, box, box.x + 6, box.y + 6, qr, &styled);
    }
    UiRect head = {box.x + 6, box.y + 24, box.w - 12, ROW_H};
    canvas_fill(c, head, UI_RGBA(0, 0, 0, 72));
    ui_message(c, (UiRect){head.x + 4, head.y, head.w - 48, ROW_H}, 6000 + report.strip_quest, UI_LEFT, UI_INK);
    ui_number(c, (UiRect){head.x, head.y, head.w - 4, ROW_H}, report.rank, UI_RIGHT, UI_INK);
    for (int i = 0; i < report.reward_count; i++) {
        int y = head.y + ROW_H + 4 + ROW_H * i;
        UiImage icon;
        if (art_item_icon(report.reward_item[i], &icon) == 0)
            canvas_blit(c, box, head.x + 8, y, &icon, (UiRect){0, 0, icon.w, icon.h});
        ui_message(c, (UiRect){head.x + 28, y, head.w - 32, ROW_H}, report.reward_message[i], UI_LEFT, UI_INK);
    }
}

static void report_steer(void)
{
    if (report_target < 0 || ui_input_pending())
        return;
    if (++steps > 4 * REPORT_COLS) {
        report_target = -1;
        return;
    }
    int col = report.selected % REPORT_COLS, row = report.selected / REPORT_COLS;
    int tc = report_target % REPORT_COLS, tr = report_target / REPORT_COLS;
    if (tc != col)
        ui_inject_buttons(tc > col ? KEY_RIGHT : KEY_LEFT, 1);
    else if (tr != row)
        ui_inject_buttons(tr > row ? KEY_DOWN : KEY_UP, 1);
    else {
        if (report_confirm)
            ui_inject_buttons(KEY_A, 1);
        report_target = -1;
    }
}

static void build_report(Canvas *c, ViewFrame *frame)
{
    if (wall_ready)
        parchment(c);
    else
        canvas_fill(c, (UiRect){0, 0, UI_W, UI_H}, UI_RGBA(0, 0, 0, 255));
    frame->backdrop = c->px[UI_H / 2][UI_W / 2] | 0xff000000u;
    clan_card_read(&clan);
    draw_status(c);
    draw_report_grid(c);
    clan_card_draw(c, card.x, card.y, &clan);
    draw_report_strip(c);
    /* the Help window (MenuWidget_CreateGridEntryMessageRequest.c:28-31, :68) */
    textwin_read(&report_windows);
    textwin_steer(&report_windows);
    report_nwindows = 0;
    UiRect area = {0, 16, UI_W, UI_H - 32};
    for (int i = 0; i < report_windows.count; i++) {
        const TextWindow *w = &report_windows.w[i];
        if (!w->draw_enabled || w->row_count == 0 || w->kind == TEXTWIN_LIST)
            continue;
        textwin_draw(c, w, area, TEXTWIN_MODAL);
        report_window_drawn[report_nwindows] = textwin_layout(w, area, TEXTWIN_MODAL);
        report_window_index[report_nwindows++] = i;
    }
    report_steer();
    nhints = 0;
    if (report.help_open)
        hints[nhints++] = (UiHint){UI_GLYPH_A, KEY_A, 0, ui_string(S_NEXT)};
    else if (report.state == 14 && report.ready) {
        hints[nhints++] = (UiHint){UI_GLYPH_DPAD_UP, 0, 0, ui_string(S_CHOOSE)};
        /* Help (9019, panel 0x70) only on a quest's cell
         * (MenuWidget_SetTextPanelHostVisibility.c:7-9) */
        if (report.quest[report.selected] != REPORT_EMPTY)
            hints[nhints++] = (UiHint){UI_GLYPH_Y, KEY_Y, 9019, NULL};
        hints[nhints++] = (UiHint){UI_GLYPH_A, KEY_A, 0, ui_string(S_OK)};
        hints[nhints++] = (UiHint){UI_GLYPH_B, KEY_B, MSG_BACK, NULL};
    }
    ui_hint_bar(c, hints, nhints, hint_hits);
}

/* A click on a cell: d-pad steps to it (the DS turns a touch into steps
 * toward the touched cell, MenuWidget_HandleGridListInput.c:49-97), A on
 * the selected one. */
static int report_input(const UiEvent *e)
{
    for (int i = report_nwindows - 1; i >= 0; i--)
        if (textwin_pointer(&report_windows.w[report_window_index[i]], report_window_drawn[i], e->x, e->y))
            return 1;
    for (int i = 0; i < report_nwindows; i++)
        if (report_windows.w[report_window_index[i]].waits_a) {
            ui_inject_buttons(KEY_A, 1);
            return 1;
        }
    if (!report.ready || report.state != 14 || !ui_hit(report_box, e->x, e->y))
        return 0;
    int mx = (int)e->x - (GRID_X + 4) + report_vx - CELL0, my = (int)e->y - (GRID_Y + 4) + report_vy - CELL0;
    if (mx < 0 || my < 0 || mx >= CELL * REPORT_COLS || my >= CELL * REPORT_COLS)
        return 1;
    report_target = mx / CELL + REPORT_COLS * (my / CELL);
    report_confirm = report_target == report.selected;
    steps = 0;
    report_steer();
    return 1;
}

/* ------------------------------------------------------------ Territory */

static void build_territory(const SceneState *scene, Canvas *c, ViewFrame *frame)
{
    /* the clan menu's parchment (Territory opens from it), else the mini
     * map's background (mini_map layout 0 element 0, a rect the game
     * stretches over its screen) stretched over the canvas */
    const DslElement *back = dsl_find(mini, 0, 0);
    if (wall_ready)
        parchment(c);
    else if (back)
        dsl_draw_image_as(c, (UiRect){0, 0, UI_W, UI_H}, 0, 0, UI_W, UI_H, mini, back, NULL);
    frame->backdrop = c->px[UI_H / 2][UI_W / 2] | 0xff000000u;
    clan_card_read(&clan);
    draw_status(c);
    /* Subject: the map, lifted 1:1 from the screen engine A or B shows at
     * the bottom (the touch screen) */
    int bottom = scene->top_engine ? 0 : 1;
    UiRect map = {MAP_X - 4, MAP_Y - 4, MAP_W + 8, MAP_H + 8};
    ui_panel(c, map, UI_PANEL_DARK);
    lift_layers(c, &gpu2d_compose_frame, bottom, (UiRect){0, 0, MAP_W, MAP_H}, MAP_X, MAP_Y, LIFT_ALL);
    /* the chosen area's holder (13032 the player's clan, else 13000 +
     * holder) and its description (54000 + holder, three segments) */
    if (territory.sel > 0) {
        int name = territory.owner == 0x20 ? 13032 : 13000 + territory.owner;
        UiRect info = {map.x, map.y + map.h + 8, map.w, 24 + 3 * ROW_H + 12};
        ui_panel(c, info, UI_PANEL_SHOP);
        ui_message(c, (UiRect){info.x + 10, info.y + 6, info.w - 20, ROW_H}, 4000 + territory.sel, UI_LEFT, UI_INK_HEADER);
        ui_message(c, (UiRect){info.x + 10, info.y + 6, info.w - 20, ROW_H}, name, UI_RIGHT, UI_INK);
        int length = 0, m = territory.info_message ? territory.info_message : 54000 + territory.owner;
        const unsigned char *text = text_message(m / 1000, m % 1000, &length);
        if (text)
            font_draw(c, (UiRect){info.x + 8, info.y + 26, info.w - 16, 3 * ROW_H + 4}, info.x + 10, info.y + 26, text, length, UI_INK);
    }
    clan_card_draw(c, card.x, card.y, &clan);
    nhints = 0;
    hints[nhints++] = (UiHint){UI_GLYPH_DPAD_UP, 0, 9013, NULL};
    hints[nhints++] = (UiHint){UI_GLYPH_B, KEY_B, MSG_BACK, NULL};
    ui_hint_bar(c, hints, nhints, hint_hits);
}

/* A click on the map: a held touch at that DS point steers the cursor
 * toward it 3 pixels a frame (WorldMapMiniRuntime.c:1600-1631). */
static int territory_input(const UiEvent *e)
{
    int x = (int)e->x - MAP_X, y = (int)e->y - MAP_Y;
    if (x < 0 || y < 0 || x >= MAP_W || y >= MAP_H)
        return 0;
    int dx = x - territory.cursor_x, dy = y - territory.cursor_y;
    if (dx < 0) dx = -dx;
    if (dy < 0) dy = -dy;
    ui_inject_touch(x, y, (dx > dy ? dx : dy) / 3 + 2);
    return 1;
}

static void build(const SceneState *scene, Canvas *c, ViewFrame *frame)
{
    if (in_territory) {
        build_territory(scene, c, frame);
        return;
    }
    if (in_report) {
        build_report(c, frame);
        return;
    }
    const ComposeFrame *f = &gpu2d_compose_frame;
    /* the wallpaper as the list shows it; the sub-screens' panels cover
     * it, so they keep the list's */
    if (!in_sub || !wall_ready) {
        canvas_clear(&wall, 0);
        lift_layers(&wall, f, ENGINE_A, (UiRect){0, 0, 256, 192}, 0, 0, LIFT_BG0);
        wall_ready = !in_sub;
    }
    frame->backdrop = wall.px[100][220] | 0xff000000u;
    clan_card_read(&clan);
    parchment(c);
    /* Subject: the emblem, centred between the list and the card */
    draw_emblem(c, nav.x + nav.w + (card.x - nav.x - nav.w - emblem.w) / 2, 24 + (312 - emblem.h) / 2);
    draw_status(c);
    clan_card_draw(c, card.x, card.y, &clan);
    if (in_sub) {
        draw_sub(c);
        sub_steer();
        nhints = 0;
        if (sub.kind == CLAN_SUB_LOOT && sub.tab_count > 1)
            hints[nhints++] = (UiHint){UI_GLYPH_DPAD_RIGHT, KEY_RIGHT, 0, ui_string(S_CATEGORY)};
        hints[nhints++] = (UiHint){UI_GLYPH_DPAD_UP, 0, 0, ui_string(S_CHOOSE)};
        hints[nhints++] = (UiHint){UI_GLYPH_B, KEY_B, MSG_BACK, NULL};
        ui_hint_bar(c, hints, nhints, hint_hits);
        return;
    }
    /* Navigate: the rows */
    UiRect box = {nav.x, nav.y, nav.w, 8 + snap.count * ROW_H + 8};
    ui_panel(c, box, UI_PANEL_DARK);
    for (int i = 0; i < snap.count; i++) {
        UiRect r = {box.x + 4, box.y + 8 + i * ROW_H, box.w - 8, ROW_H};
        rows[i] = r;
        int selected = i == snap.cursor;
        if (selected)
            ui_select_bar(c, 0x5321, r, UI_RGBA(236, 120, 64, 220)); /* motion.h key: the clan menu */
        ui_message(c, (UiRect){r.x + 6, r.y, r.w - 8, ROW_H}, clan_row_message(&snap, i), UI_LEFT,
                   !snap.enabled[i] ? UI_INK_DIM : selected ? UI_INK : UI_INK_SOFT);
    }
    steer();
    nhints = 0;
    hints[nhints++] = (UiHint){UI_GLYPH_DPAD_UP, 0, 0, ui_string(S_CHOOSE)};
    hints[nhints++] = (UiHint){UI_GLYPH_A, KEY_A, 0, ui_string(S_OK)};
    hints[nhints++] = (UiHint){UI_GLYPH_B, KEY_B, MSG_BACK, NULL};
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
    if (in_territory)
        return territory_input(e);
    if (in_report)
        return report_input(e);
    if (in_sub) {
        for (int i = 0; i < sub.tab_count && sub.kind == CLAN_SUB_LOOT; i++)
            if (ui_hit(tab_hits[i], e->x, e->y)) {
                sub_target_tab = i, sub_target = -1, steps = 0;
                sub_steer();
                return 1;
            }
        for (int i = 0; i < nsub_rows; i++)
            if (ui_hit(sub_rows[i], e->x, e->y)) {
                sub_target = sub_row_index[i], sub_target_tab = -1, steps = 0;
                sub_steer();
                return 1;
            }
        return 0;
    }
    for (int i = 0; i < snap.count; i++)
        if (ui_hit(rows[i], e->x, e->y)) {
            target = i;
            target_confirm = i == snap.cursor;
            steps = 0;
            steer();
            return 1;
        }
    return 0;
}

const View view_clan = {"clan", match, build, input};
