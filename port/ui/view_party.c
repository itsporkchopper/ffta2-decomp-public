/* The party menu, designed for one screen (docs/native/views/party.md;
 * spec section 2, Party row):
 *   Navigate  the roster rail: every member's face, name, job and level
 *   Subject   the selected unit's sheet: HP, MP, EXP, stats with live deltas
 *   Detail    equipment and abilities; the editors (unit menu, equipment
 *             slots, candidates, jobs, ability slots) replace it
 * The game's own lineup and sheet are not shown: the rail and the sheet
 * redraw them. Clicks steer the game's cursor one press at a time,
 * re-reading the state each frame, then confirm. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "art.h"
#include "dsl.h"
#include "font.h"
#include "input.h"
#include "item_info.h"
#include "read_party.h"
#include "strings.h"
#include "text.h"
#include "textwin.h"
#include "ui.h"
#include "view.h"
#include "widgets.h"

enum {
    KEY_A = 1, KEY_B = 2, KEY_RIGHT = 0x10, KEY_LEFT = 0x20, KEY_UP = 0x40, KEY_DOWN = 0x80,
    KEY_R = 0x100, KEY_L = 0x200, KEY_X = 0x400, KEY_Y = 0x800,
};

/* Game messages (JD_message group 9 menu words, docs/formats/text.md). */
enum {
    MSG_HELP = 9019, MSG_UNIT_INFO = 9026, MSG_VIEW_EQUIPMENT = 9084, MSG_VIEW_ABILITIES = 9085,
    MSG_CHANGE_EQUIPMENT = 9086, MSG_SET_ABILITIES = 9087, MSG_CHANGE_JOBS = 9088,
    MSG_LEVEL = 9128, MSG_HP = 9129, MSG_MP = 9130,
    MSG_ITEM_LIST = 9151, MSG_REMOVE_EQUIPMENT = 9152, MSG_CLEAR_ABILITY = 9153, MSG_UNKNOWN_JOB = 9154,
    MSG_CANCEL = 9182, MSG_BACK = 9183,
    MSG_JOB = 1000, MSG_SET = 2000, MSG_ABILITY = 3000, MSG_ITEM = 11000, MSG_ITEM_HELP_GROUP = 39,
    MSG_BANK = 18006,
};

static const UiRect nav = {8, 24, 144, 312}, subject = {160, 24, 248, 312}, detail = {416, 24, 216, 312};
enum { RAIL_ROW = 32, ROW_H = 16 };

static PartySnapshot snap;
static TextWindows windows;
static UiRect window_drawn[TEXTWIN_MAX];
static int window_index[TEXTWIN_MAX], nwindows;

static UiHint hints[8];
static UiRect hint_hits[8];
static int nhints;

/* clickable things laid out by the last build */
static UiRect rail_hits[PARTY_UNITS];
static int rail_unit[PARTY_UNITS], nrail, rail_first;
static UiRect row_hits[PARTY_JOB_ROWS];
static int row_index[PARTY_JOB_ROWS], nrows;
static UiRect tab_hits[PARTY_BANKS];
static int tab_bank[PARTY_BANKS], ntabs;
static int list_first;

/* steering targets */
static struct {
    PartySub sub;
    int view;
    int unit, row, bank, confirm, presses;
} want = {PARTY_NONE, 0, -1, -1, -1, 0, 0};

static void want_clear(void)
{
    want.unit = want.row = want.bank = -1;
    want.confirm = want.presses = 0;
}

/* ---- art ---- */

static const Dsl *hensei, *hensei_item;

static void load_art(void)
{
    if (!hensei)
        dsl_open("hensei", &hensei);
    if (!hensei_item)
        dsl_open("hensei_item", &hensei_item);
}

/* E drawn W wide (its rect stretched, as the game stretches its pieces). */
static void draw_wide(Canvas *c, UiRect clip, int x, int y, const Dsl *dsl, const DslElement *e, int w)
{
    if (!e || w <= 0)
        return;
    DslElement copy = *e;
    copy.w = w;
    dsl_draw_image(c, clip, x, y, dsl, &copy);
}

/* A section header from hensei: the diamond (DIAMOND), the band (BAND, then
 * its end cap BAND + 1) and the title art (TITLE), as LAYOUT places them,
 * the band stretched to W. Returns the height used. */
static int header(Canvas *c, UiRect clip, int x, int y, int w, int layout, int title)
{
    if (!hensei)
        return 0;
    const DslElement *diamond = dsl_find(hensei, layout, 1), *band = dsl_find(hensei, layout, 2),
                     *cap = dsl_find(hensei, layout, 3), *label = dsl_find(hensei, layout, title);
    if (!diamond || !band || !cap || !label)
        return 0;
    int ox = x - diamond->x, oy = y - diamond->y;
    int band_w = w - (band->x - diamond->x) - cap->w;
    draw_wide(c, clip, ox + band->x, oy + band->y, hensei, band, band_w);
    dsl_draw_image(c, clip, ox + band->x + band_w, oy + cap->y, hensei, cap);
    dsl_draw_image(c, clip, x, y, hensei, diamond);
    dsl_draw_image(c, clip, ox + label->x, oy + label->y, hensei, label);
    return diamond->h;
}

/* The selected-row bar of hensei layout 4 (ids 2, 3, 4: end, middle,
 * mirrored end) across R. */
static void row_bar(Canvas *c, UiRect clip, UiRect r)
{
    if (!hensei) {
        ui_bar(c, r, UI_RGBA(236, 120, 64, 220));
        return;
    }
    const DslElement *a = dsl_find(hensei, 4, 2), *m = dsl_find(hensei, 4, 3), *b = dsl_find(hensei, 4, 4);
    if (!a || !m || !b)
        return;
    int y = r.y + (r.h - a->h) / 2;
    dsl_draw_image(c, clip, r.x, y, hensei, a);
    draw_wide(c, clip, r.x + a->w, y, hensei, m, r.w - a->w - b->w);
    dsl_draw_image(c, clip, r.x + r.w - b->w, y, hensei, b);
}

/* The orange cursor dot (win_misk rect 0, layout 4 id 8). */
static void cursor_dot(Canvas *c, UiRect clip, int x, int y)
{
    const DslElement *e = hensei ? dsl_find(hensei, 4, 8) : NULL;
    if (e)
        dsl_draw_image(c, clip, x, y, hensei, e);
}

/* The mastery gauge of hensei layout 0xc (ids 8-0xb), PERCENT filled. */
static void gauge(Canvas *c, UiRect clip, int x, int y, int percent)
{
    if (!hensei)
        return;
    const DslElement *l = dsl_find(hensei, 0xc, 8), *m = dsl_find(hensei, 0xc, 9), *r = dsl_find(hensei, 0xc, 0xa),
                     *fill = dsl_find(hensei, 0xc, 0xb);
    if (!l || !m || !r || !fill)
        return;
    int ox = x - l->x, oy = y - l->y;
    dsl_draw_image(c, clip, x, y, hensei, l);
    dsl_draw_image(c, clip, ox + m->x, oy + m->y, hensei, m);
    dsl_draw_image(c, clip, ox + r->x, oy + r->y, hensei, r);
    if (percent > 100)
        percent = 100;
    if (percent > 0)
        draw_wide(c, clip, ox + fill->x, oy + fill->y, hensei, fill, fill->w * percent / 100 > 0 ? fill->w * percent / 100 : 1);
}

/* A plain meter (HP, MP, EXP): track and fill in the sheet's colours. */
static void meter(Canvas *c, UiRect r, long value, long max, unsigned int colour)
{
    canvas_fill(c, r, UI_RGBA(0, 0, 0, 120));
    if (max <= 0 || value <= 0)
        return;
    int w = (int)(r.w * (value > max ? max : value) / max);
    canvas_fill(c, (UiRect){r.x, r.y, w, r.h}, colour);
}

static void unit_name(Canvas *c, UiRect r, const PartyUnit *u, int align, int ink)
{
    if (u->name_message >= 0)
        ui_message(c, r, u->name_message, align, ink);
    else
        ui_text(c, r, u->name, u->name_length, align, ink);
}

/* Faces are drawn from their bottom edge (art.h art_face_anchor), and hats,
 * ears and crests grow them upward (heights 72 to 160), so the eyes sit
 * about this far above the bottom edge whatever the height (looked at
 * over all 283 faces). */
enum { FACE_EYE_ABOVE_BOTTOM = 50 };

/* FACE's portrait: the window W x H of its image, centred. TOP >= 0: from
 * that row; TOP < 0: with the eye line two fifths down the window. */
static void face(Canvas *c, UiRect clip, int x, int y, int face_id, int w, int h, int top)
{
    UiImage img;
    if (face_id <= 0 || art_face(face_id, &img) != 0)
        return;
    int sx = (img.w - w) / 2, sy = top >= 0 ? top : img.h - FACE_EYE_ABOVE_BOTTOM - h * 2 / 5;
    if (sy < 0)
        sy = 0;
    if (sx < 0) { x -= sx; w = img.w; sx = 0; }
    if (sy + h > img.h) h = img.h - sy;
    UiRect box = ui_rect_intersect(clip, (UiRect){x, y, w, h});
    canvas_blit(c, box, x, y, &img, (UiRect){sx, sy, w, h});
}

/* ---- regions ---- */

/* A frame region: the game's window skin over a darker underlay, so the
 * live lineup behind reads as backdrop, not as content. */
static void region(Canvas *c, UiRect r, int tint)
{
    canvas_fill(c, (UiRect){r.x + 3, r.y + 3, r.w - 6, r.h - 6}, UI_RGBA(6, 6, 10, 150));
    ui_panel(c, r, tint);
}

static void draw_rail(Canvas *c)
{
    region(c, nav, UI_PANEL_INFO);
    UiRect rows = {nav.x + 6, nav.y + 6, nav.w - 12, nav.h - 12};
    int visible = rows.h / RAIL_ROW;
    if (snap.selected < rail_first)
        rail_first = snap.selected;
    if (snap.selected >= rail_first + visible)
        rail_first = snap.selected - visible + 1;
    if (rail_first > snap.count - visible)
        rail_first = snap.count - visible;
    if (rail_first < 0)
        rail_first = 0;
    nrail = 0;
    for (int k = 0; k < visible && rail_first + k < snap.count; k++) {
        int i = rail_first + k;
        const PartyUnit *u = &snap.units[i];
        UiRect r = {rows.x, rows.y + k * RAIL_ROW, rows.w, RAIL_ROW};
        if (i == snap.selected)
            canvas_fill(c, (UiRect){r.x, r.y + 1, r.w, r.h - 2},
                        snap.sub == PARTY_ROSTER && !snap.cursor_on_unit ? UI_RGBA(236, 120, 64, 72) : UI_RGBA(236, 120, 64, 200));
        else if (k % 2)
            canvas_fill(c, (UiRect){r.x, r.y + 1, r.w, r.h - 2}, UI_RGBA(0, 0, 0, 40));
        canvas_fill(c, (UiRect){r.x + 2, r.y + 2, 28, 28}, UI_RGBA(0, 0, 0, 96));
        face(c, (UiRect){r.x + 2, r.y + 2, 28, 28}, r.x + 2, r.y + 2, u->face, 28, 28, -1);
        int ink = u->dispatched ? UI_INK_DIM : UI_INK;
        UiRect line1 = {r.x + 34, r.y, r.w - 36, 16}, line2 = {r.x + 34, r.y + 15, r.w - 36, 16};
        unit_name(c, line1, u, UI_LEFT, ink);
        ui_message(c, line2, u->label_message, UI_LEFT, u->dispatched ? UI_INK_DIM : UI_INK_SOFT);
        char lv[16];
        snprintf(lv, sizeof lv, "%d", u->level);
        ui_ascii(c, line1, lv, UI_RIGHT, UI_INK_HEADER);
        rail_hits[nrail] = r;
        rail_unit[nrail++] = i;
    }
    if (snap.count > visible) {
        UiRect track = {nav.x + nav.w - 6, rows.y, 2, visible * RAIL_ROW};
        canvas_fill(c, track, UI_RGBA(0, 0, 0, 96));
        int h = track.h * visible / snap.count, y = track.y + (track.h - h) * rail_first / (snap.count - visible);
        canvas_fill(c, (UiRect){track.x, y, 2, h}, UI_RGBA(255, 210, 140, 220));
    }
}

static const int stat_labels[STAT_COUNT] = {
    [STAT_ATTACK] = M_ATTACK, [STAT_DEFENSE] = M_DEFENSE, [STAT_MAGICK] = M_MAGICK, [STAT_RESISTANCE] = M_RESISTANCE,
    [STAT_MOVE] = M_MOVE, [STAT_JUMP] = M_JUMP, [STAT_EVASION] = M_EVASION, [STAT_SPEED] = M_SPEED,
};
/* the sheet's order: Move, Jump, Evasion, Speed, then the four powers
 * (ItemInfoUnitViewRuntime.c:133-143) */
static const int stat_order[STAT_COUNT] = {STAT_MOVE, STAT_JUMP, STAT_EVASION, STAT_SPEED,
                                           STAT_ATTACK, STAT_DEFENSE, STAT_MAGICK, STAT_RESISTANCE};

/* The change a stat would see: comparison 1 holds totals, 3 deltas
 * (ItemInfoUnitViewRuntime.c:144-155). */
static int stat_change(int stat, int *shown)
{
    *shown = 0;
    if (snap.comparison == 1) {
        *shown = 1;
        return snap.compare[stat] - snap.stats[stat];
    }
    if (snap.comparison == 3) {
        *shown = 1;
        return snap.compare[stat];
    }
    return 0;
}

static void draw_text_box(Canvas *c, UiRect box, const unsigned char *text, int length)
{
    canvas_fill(c, box, UI_RGBA(0, 0, 0, 56));
    if (text)
        font_draw(c, (UiRect){box.x + 4, box.y + 2, box.w - 8, box.h - 4}, box.x + 4, box.y + 2, text, length, UI_INK_SOFT);
}

/* The item a list points at, for the description under the sheet. */
static int focused_item(void)
{
    if (snap.sub == PARTY_CANDIDATES && snap.list_selected >= 0 && snap.list_selected < snap.list_count)
        return snap.candidates[snap.list_selected].item;
    if (snap.sub == PARTY_SLOTS_VIEW && snap.list_selected >= 0 && snap.list_selected < PARTY_SLOTS)
        return snap.slots[snap.list_selected].item;
    return 0;
}

static void draw_sheet(Canvas *c)
{
    region(c, subject, UI_PANEL_DARK);
    const PartyUnit *u = &snap.units[snap.selected];
    int x = subject.x + 8, y = subject.y + 8;
    UiRect portrait = {x, y, 64, 72};
    canvas_fill(c, portrait, UI_RGBA(0, 0, 0, 72));
    face(c, portrait, x, y, u->face, 64, 72, -1);
    int tx = x + 72, tw = subject.x + subject.w - 8 - tx;
    char number[8];
    snprintf(number, sizeof number, "%02d", u->number);
    ui_ascii(c, (UiRect){tx, y, 20, 16}, number, UI_LEFT, UI_INK_HEADER);
    unit_name(c, (UiRect){tx + 22, y, tw - 22, 16}, u, UI_LEFT, UI_INK);
    ui_message(c, (UiRect){tx, y + 16, tw, 16}, u->label_message, UI_LEFT, UI_INK_ACCENT);
    /* level and EXP (bar x = exp * 0x45 / 99, ItemInfoUnitViewRuntime.c:109-114) */
    int w = ui_message(c, (UiRect){tx, y + 34, 60, 16}, MSG_LEVEL, UI_LEFT, UI_INK_HEADER);
    ui_number(c, (UiRect){tx + w + 4, y + 34, 24, 16}, u->level, UI_LEFT, UI_INK);
    ui_ascii(c, (UiRect){tx + 70, y + 34, 30, 16}, ui_string(S_EXP), UI_LEFT, UI_INK_HEADER);
    ui_number(c, (UiRect){tx + 70, y + 34, tw - 70, 16}, u->exp, UI_RIGHT, UI_INK);
    meter(c, (UiRect){tx + 70, y + 50, tw - 70, 2}, u->exp, 99, UI_RGBA(236, 140, 56, 255));
    /* HP and MP with their bars (ItemInfoUnitLabelSprites.c:240-254) */
    static const int labels[2] = {MSG_HP, MSG_MP};
    int values[2][2] = {{u->hp, u->hp_max}, {u->mp, u->mp_max}};
    for (int k = 0; k < 2; k++) {
        int ry = y + 56 + k * 18;
        ui_message(c, (UiRect){tx, ry, 24, 16}, labels[k], UI_LEFT, UI_INK_HEADER);
        char s[24];
        snprintf(s, sizeof s, "%d/%d", values[k][0], values[k][1]);
        ui_ascii(c, (UiRect){tx + 24, ry, tw - 24, 16}, s, UI_RIGHT, UI_INK);
        meter(c, (UiRect){tx + 24, ry + 15, tw - 24, 2}, values[k][0], values[k][1],
              k ? UI_RGBA(96, 160, 240, 255) : UI_RGBA(96, 208, 120, 255));
    }
    /* stats: two columns of four, the change beside each */
    int sy = y + 98;
    canvas_fill(c, (UiRect){subject.x + 6, sy - 4, subject.w - 12, 1}, UI_RGBA(255, 230, 180, 64));
    for (int k = 0; k < STAT_COUNT; k++) {
        int stat = stat_order[k];
        UiRect cell = {subject.x + 10 + (k / 4) * 106, sy + (k % 4) * 16, 100, 16};
        ui_message(c, (UiRect){cell.x, cell.y, 64, 16}, stat_labels[stat], UI_LEFT, UI_INK_HEADER);
        if (snap.stats_valid)
            ui_number(c, (UiRect){cell.x + 56, cell.y, 22, 16}, snap.stats[stat], UI_RIGHT, UI_INK);
        int shown, change = stat_change(stat, &shown);
        char s[16];
        if (shown && change) {
            snprintf(s, sizeof s, "%+d", change);
            ui_ascii(c, (UiRect){cell.x + 80, cell.y, 22, 16}, s, UI_LEFT, change > 0 ? UI_INK_ACCENT : UI_INK_HOT);
        } else if (snap.comparison == 2 && snap.item_bonus[stat]) {
            snprintf(s, sizeof s, "%+d", snap.item_bonus[stat]);
            ui_ascii(c, (UiRect){cell.x + 80, cell.y, 22, 16}, s, UI_LEFT, UI_INK_DIM);
        }
    }
    /* the focused item's name and description, or the help window */
    UiRect box = {subject.x + 6, sy + 72, subject.w - 12, subject.y + subject.h - 6 - (sy + 72)};
    int item = focused_item();
    if (snap.help_window >= 0) {
        /* the help window (Y) is drawn here (draw_windows) */
    } else if (item) {
        UiImage icon;
        if (art_item_icon(item, &icon) == 0)
            canvas_blit(c, box, box.x + 2, box.y + 2, &icon, (UiRect){0, 0, 16, 16});
        ui_message(c, (UiRect){box.x + 22, box.y + 2, box.w - 24, 16}, MSG_ITEM + item, UI_LEFT, UI_INK);
        int length = 0;
        const unsigned char *text = text_message(MSG_ITEM_HELP_GROUP, item, &length);
        draw_text_box(c, (UiRect){box.x, box.y + 20, box.w, box.h - 20}, text, length);
    } else if (u->help_message) {
        /* the job's description: the unit menu's help line for this unit
         * (ResolveHelpContentKey.c:20-22) */
        int length = 0;
        const unsigned char *text = text_message(u->help_message / 1000, u->help_message % 1000, &length);
        draw_text_box(c, box, text, length);
    }
}

static void draw_equipment(Canvas *c, int x, int y, int w, const PartyUnit *u)
{
    UiRect clip = detail;
    y += header(c, clip, x, y, w, 0, 0x0d) + 2;
    for (int i = 0; i < PARTY_SLOTS; i++) {
        UiRect r = {x + 4, y + i * ROW_H, w - 8, ROW_H};
        UiImage icon;
        if (u->equipment[i] && art_item_icon(u->equipment[i], &icon) == 0) {
            canvas_blit(c, clip, r.x, r.y, &icon, (UiRect){0, 0, 16, 16});
            ui_message(c, (UiRect){r.x + 20, r.y, r.w - 20, 16}, MSG_ITEM + u->equipment[i], UI_LEFT, UI_INK);
        } else {
            const DslElement *empty = hensei ? dsl_find(hensei, 4, 6) : NULL;
            if (empty)
                dsl_draw_image(c, clip, r.x, r.y, hensei, empty);
        }
    }
}

static void draw_abilities(Canvas *c, int x, int y, int w, const PartyUnit *u)
{
    UiRect clip = detail;
    y += header(c, clip, x, y, w, 2, 0x0d) + 2;
    int rows[4] = {u->sets[0] ? MSG_SET + u->sets[0] : 0, u->sets[1] ? MSG_SET + u->sets[1] : 0,
                   u->r_ability ? MSG_ABILITY + u->r_ability : 0, u->p_ability ? MSG_ABILITY + u->p_ability : 0};
    static const char *const kinds[4] = {"A", "A", "R", "P"};
    static const int kind_ink[4] = {UI_INK_ACCENT, UI_INK_ACCENT, UI_INK_HOT, UI_INK_HEADER};
    for (int i = 0; i < 4; i++) {
        UiRect r = {x + 4, y + i * ROW_H, w - 8, ROW_H};
        ui_ascii(c, (UiRect){r.x + 4, r.y, 12, 16}, kinds[i], UI_LEFT, kind_ink[i]);
        if (rows[i])
            ui_message(c, (UiRect){r.x + 20, r.y, r.w - 20, 16}, rows[i], UI_LEFT, UI_INK);
        else
            ui_ascii(c, (UiRect){r.x + 20, r.y, r.w - 20, 16}, "-", UI_LEFT, UI_INK_DIM);
    }
}

/* Rows R of a list in BOX: the selected one barred and dotted. */
static UiRect list_row(int k, UiRect box)
{
    return (UiRect){box.x, box.y + k * ROW_H, box.w, ROW_H};
}

static void list_select(Canvas *c, UiRect clip, UiRect r, int selected)
{
    if (selected) {
        row_bar(c, clip, (UiRect){r.x + 10, r.y, r.w - 10, r.h});
        cursor_dot(c, clip, r.x, r.y + 4);
    }
}

static void draw_slot_list(Canvas *c)
{
    int x = detail.x + 8, y = detail.y + 8, w = detail.w - 16;
    y += header(c, detail, x, y, w, 0, 0x0d) + 4;
    UiRect box = {x, y, w, 6 * ROW_H};
    nrows = 0;
    for (int i = 0; i < snap.list_count && i < 6; i++) {
        UiRect r = list_row(i, box);
        list_select(c, detail, r, i == snap.list_selected);
        int tx = r.x + 12;
        if (i < PARTY_SLOTS) {
            const PartySlotRow *s = &snap.slots[i];
            UiImage icon;
            if (s->item && art_item_icon(s->item, &icon) == 0) {
                canvas_blit(c, detail, tx, r.y, &icon, (UiRect){0, 0, 16, 16});
                ui_message(c, (UiRect){tx + 20, r.y, r.w - 32, 16}, MSG_ITEM + s->item, UI_LEFT,
                           s->dimmed ? UI_INK_DIM : s->changed ? UI_INK_ACCENT : UI_INK);
            } else {
                const DslElement *empty = hensei ? dsl_find(hensei, 4, 6) : NULL;
                if (empty)
                    dsl_draw_image(c, detail, tx, r.y, hensei, empty);
            }
        } else if (snap.slot_last_message) {
            ui_message(c, (UiRect){tx + 20, r.y, r.w - 32, 16}, snap.slot_last_message, UI_LEFT,
                       snap.slots[i].dimmed ? UI_INK_DIM : UI_INK);
        }
        row_hits[nrows] = r;
        row_index[nrows++] = i;
    }
    /* the unit's abilities stay visible under the editor */
    draw_abilities(c, x, y + 6 * ROW_H + 12, w, &snap.units[snap.selected]);
}

static void draw_tabs(Canvas *c, int x, int y)
{
    ntabs = 0;
    if (!hensei_item)
        return;
    for (int b = 0; b < PARTY_BANKS; b++) {
        if (!snap.bank_present[b] && b != snap.bank)
            continue;
        const DslElement *sel = dsl_find(hensei_item, 0x10, 8 + 3 * b), *other = dsl_find(hensei_item, 0x10, 9 + 3 * b);
        int tx = x + 16 * ntabs;
        if (b == snap.bank && sel)
            dsl_draw_image(c, detail, tx, y, hensei_item, sel);
        else if (sel && other)
            dsl_draw_image(c, detail, tx, y + other->y - sel->y, hensei_item, other);
        tab_hits[ntabs] = (UiRect){tx, y, 16, 24};
        tab_bank[ntabs++] = b;
    }
}

static void draw_candidates(Canvas *c)
{
    int x = detail.x + 8, y = detail.y + 8, w = detail.w - 16;
    draw_tabs(c, x, y);
    ui_message(c, (UiRect){x + 16 * ntabs + 6, y + 4, w - 16 * ntabs - 6, 16}, MSG_BANK + snap.bank, UI_LEFT, UI_INK_HEADER);
    y += 28;
    canvas_fill(c, (UiRect){x, y - 2, w, 1}, UI_RGBA(255, 230, 180, 64));
    int visible = (detail.y + detail.h - 8 - y) / ROW_H;
    if (snap.list_selected < list_first)
        list_first = snap.list_selected;
    if (snap.list_selected >= list_first + visible)
        list_first = snap.list_selected - visible + 1;
    if (list_first > snap.list_count - visible)
        list_first = snap.list_count - visible;
    if (list_first < 0)
        list_first = 0;
    UiRect box = {x, y, w, visible * ROW_H};
    nrows = 0;
    for (int k = 0; k < visible && list_first + k < snap.list_count; k++) {
        int i = list_first + k;
        const PartyCandidate *cand = &snap.candidates[i];
        UiRect r = list_row(k, box);
        list_select(c, detail, r, i == snap.list_selected);
        UiImage icon;
        if (art_item_icon(cand->item, &icon) == 0)
            canvas_blit(c, detail, r.x + 12, r.y, &icon, (UiRect){0, 0, 16, 16});
        int ink = cand->allowed ? UI_INK : UI_INK_DIM;
        ui_message(c, (UiRect){r.x + 32, r.y, r.w - 32 - 56, 16}, MSG_ITEM + cand->item, UI_LEFT, ink);
        ui_number(c, (UiRect){r.x + r.w - 56, r.y, 20, 16}, cand->equipped, UI_RIGHT, ink);
        ui_number(c, (UiRect){r.x + r.w - 28, r.y, 20, 16}, cand->owned, UI_RIGHT, ink);
        row_hits[nrows] = r;
        row_index[nrows++] = i;
    }
}

/* The ability preview (R) in Detail: the item's abilities with the AP each
 * needs, the job that learns it and the unit's progress, the selected
 * one's help under them (no popup needed, as in the shop). */
static void draw_preview(Canvas *c)
{
    UiRect hits[3];
    int y = item_info_draw_preview(c, detail, snap.info_item, &snap.abilities, hits);
    for (int i = 0; i < snap.abilities.count; i++) {
        row_hits[nrows] = hits[i];
        row_index[nrows++] = i;
    }
    canvas_fill(c, (UiRect){detail.x + 6, y + 4, detail.w - 12, 1}, UI_RGBA(255, 230, 180, 64));
    item_info_draw_ability_help(c, (UiRect){detail.x + 10, y + 10, detail.w - 20, detail.y + detail.h - 8 - (y + 10)},
                                &snap.abilities);
}

static void draw_jobs(Canvas *c)
{
    int x = detail.x + 8, y = detail.y + 8, w = detail.w - 16;
    y += header(c, detail, x, y, w, 0xb, 0x0e) + 4;
    UiRect box = {x, y, w, detail.y + detail.h - 8 - y};
    int visible = box.h / ROW_H;
    if (snap.list_selected < list_first)
        list_first = snap.list_selected;
    if (snap.list_selected >= list_first + visible)
        list_first = snap.list_selected - visible + 1;
    if (list_first > snap.list_count - visible)
        list_first = snap.list_count - visible;
    if (list_first < 0)
        list_first = 0;
    nrows = 0;
    for (int k = 0; k < visible && list_first + k < snap.list_count; k++) {
        int i = list_first + k;
        const PartyJobRow *j = &snap.jobs[i];
        UiRect r = list_row(k, box);
        list_select(c, detail, r, i == snap.list_selected);
        int ink = j->current ? UI_INK_ACCENT : j->selectable ? UI_INK : UI_INK_DIM;
        UiRect name = {r.x + 12, r.y, r.w - 12 - 80, 16};
        if (j->hidden)
            ui_message(c, name, MSG_UNKNOWN_JOB, UI_LEFT, UI_INK_DIM);
        else
            ui_message(c, name, MSG_JOB + j->type, UI_LEFT, ink);
        if (j->bar || j->mastered)
            gauge(c, detail, r.x + r.w - 78, r.y + 4, j->mastered ? 100 : j->percent);
        row_hits[nrows] = r;
        row_index[nrows++] = i;
    }
}

static void draw_categories(Canvas *c)
{
    int x = detail.x + 8, y = detail.y + 8, w = detail.w - 16;
    y += header(c, detail, x, y, w, 2, 0x0d) + 4;
    UiRect box = {x, y, w, 5 * ROW_H};
    static const char *const kinds[5] = {"A", "A", "A", "R", "P"};
    nrows = 0;
    for (int i = 0; i < snap.list_count && i < 5; i++) {
        const PartyCategoryRow *row = &snap.categories[i];
        UiRect r = list_row(i, box);
        list_select(c, detail, r, i == snap.list_selected);
        int category = row->category - 0x60;
        ui_ascii(c, (UiRect){r.x + 12, r.y, 12, 16}, category >= 0 && category < 5 ? kinds[category] : "", UI_LEFT,
                 category >= 3 ? UI_INK_HOT : UI_INK_ACCENT);
        /* 0x60-0x62 ability sets (0x7d0 + id), 0x63/0x64 R and P (0xbb8 + id) */
        int message = row->id ? (category < 3 ? MSG_SET : MSG_ABILITY) + row->id : 0;
        UiRect name = {r.x + 28, r.y, r.w - 28, 16};
        if (message)
            ui_message(c, name, message, UI_LEFT, row->disabled ? UI_INK_DIM : UI_INK);
        else
            ui_ascii(c, name, "-", UI_LEFT, UI_INK_DIM);
        row_hits[nrows] = r;
        row_index[nrows++] = i;
    }
    draw_equipment(c, x, y + 5 * ROW_H + 12, w, &snap.units[snap.selected]);
}

/* The game's text windows over the state: the unit menu inline in Detail,
 * the help window under the sheet, a message as a modal. */
static void draw_windows(Canvas *c)
{
    textwin_read(&windows);
    textwin_steer(&windows);
    nwindows = 0;
    for (int pass = 0; pass < 3; pass++)
        for (int i = 0; i < windows.count; i++) {
            const TextWindow *w = &windows.w[i];
            if (!w->draw_enabled || w->row_count == 0)
                continue;
            UiRect area;
            int style;
            if (w->id == snap.menu_window) {
                if (pass != 0)
                    continue;
                int h = w->row_count * ROW_H + 16;
                area = (UiRect){detail.x, detail.y, detail.w, h};
                style = TEXTWIN_INLINE;
            } else if (w->id == snap.help_window) {
                if (pass != 1)
                    continue;
                area = (UiRect){subject.x + 6, subject.y + 176, subject.w - 12, subject.h - 182};
                style = TEXTWIN_INLINE;
            } else {
                if (pass != 2)
                    continue;
                area = (UiRect){0, 16, UI_W, UI_H - 32};
                style = TEXTWIN_MODAL;
            }
            textwin_draw(c, w, area, style);
            window_drawn[nwindows] = textwin_layout(w, area, style);
            window_index[nwindows++] = i;
        }
}

/* ---- steering ---- */

static void press(unsigned int keys) { ui_inject_buttons(keys, 1); }

static int cycles_units(void)
{
    /* L/R cycle the unit on the roster, in the unit menu and in views 2-6
     * and 9 (party.md section 5), when the context allows (flag bit 6) */
    if (!(snap.flags & 0x40))
        return 0;
    return snap.sub == PARTY_ROSTER || snap.sub == PARTY_COMMANDS || snap.sub == PARTY_SLOTS_VIEW ||
           snap.sub == PARTY_JOBS || snap.sub == PARTY_ABILITY_SLOTS;
}

static void steer(void)
{
    if (ui_input_pending())
        return;
    if (snap.sub != want.sub || snap.view != want.view || want.presses > 2 * PARTY_JOB_ROWS) {
        want_clear();
        return;
    }
    if (want.unit >= 0) {
        if (!cycles_units() || want.unit >= snap.count) {
            want_clear();
        } else if (snap.selected != want.unit) {
            int forward = (want.unit - snap.selected + snap.count) % snap.count;
            press(forward <= snap.count - forward ? KEY_R : KEY_L);
            want.presses++;
        } else {
            want_clear();
        }
        return;
    }
    if (want.bank >= 0) {
        if (snap.sub != PARTY_CANDIDATES || snap.bank == want.bank) {
            want.bank = -1;
        } else {
            int n = 0, at = -1, to = -1;
            for (int b = 0; b < PARTY_BANKS; b++) {
                if (!snap.bank_present[b] && b != snap.bank)
                    continue;
                if (b == snap.bank) at = n;
                if (b == want.bank) to = n;
                n++;
            }
            if (at < 0 || to < 0) {
                want.bank = -1;
            } else {
                int forward = (to - at + n) % n;
                press(forward <= n - forward ? KEY_RIGHT : KEY_LEFT);
                want.presses++;
            }
            return;
        }
    }
    if (want.row < 0)
        return;
    if (want.row >= snap.list_count) {
        want_clear();
        return;
    }
    if (snap.list_selected != want.row) {
        int columns = snap.list_columns > 0 ? snap.list_columns : 1;
        int at_row = snap.list_selected / columns, to_row = want.row / columns;
        if (at_row != to_row)
            press(at_row < to_row ? KEY_DOWN : KEY_UP);
        else
            press(snap.list_selected < want.row ? KEY_RIGHT : KEY_LEFT);
        want.presses++;
        return;
    }
    if (want.confirm)
        press(KEY_A);
    want_clear();
}

/* ---- the view ---- */

static int match(const SceneState *scene)
{
    if (scene->sub != UI_SUB_PARTY || !ui_kit_ready())
        return 0;
    int ok = party_read(&snap);
    /* FFTA2_UI_TRACE: log the frames the view declines (fixture frames) */
    static int declined;
    if (getenv("FFTA2_UI_TRACE") && ok == declined)
        fprintf(stderr, "party: %s at frame %llu\n", ok ? "designed" : "declined", ui_frame());
    declined = !ok;
    return ok;
}

static void add_hint(UiGlyph glyph, unsigned int keys, int message, const char *ascii)
{
    if (nhints < (int)(sizeof hints / sizeof *hints))
        hints[nhints++] = (UiHint){glyph, keys, message, ascii};
}

static int title_message(void)
{
    switch (snap.sub) {
    case PARTY_SLOTS_VIEW: case PARTY_CANDIDATES: case PARTY_PREVIEW:
        return snap.view == 2 ? MSG_VIEW_EQUIPMENT : MSG_CHANGE_EQUIPMENT;
    case PARTY_JOBS: return MSG_CHANGE_JOBS;
    case PARTY_ABILITY_SLOTS: return snap.view == 4 ? MSG_VIEW_ABILITIES : MSG_SET_ABILITIES;
    default: return MSG_UNIT_INFO;
    }
}

static void build_hints(Canvas *c)
{
    nhints = 0;
    int modal = snap.list_message;
    if (modal) {
        int choices = 0;
        for (int i = 0; i < windows.count; i++)
            if (windows.w[i].id == snap.message_window)
                choices = windows.w[i].choice_count > 0;
        add_hint(UI_GLYPH_A, KEY_A, 0, ui_string(S_OK));
        if (choices)
            add_hint(UI_GLYPH_B, KEY_B, MSG_CANCEL, NULL);
    } else {
        if (cycles_units()) {
            add_hint(UI_GLYPH_L, KEY_L, 0, ui_string(S_PREVIOUS));
            add_hint(UI_GLYPH_R, KEY_R, 0, ui_string(S_NEXT));
        }
        switch (snap.sub) {
        case PARTY_ROSTER:
            if (!(snap.flags & 0x100))
                add_hint(UI_GLYPH_X, KEY_X, MSG_ITEM_LIST, NULL);
            if (snap.cursor_on_unit)
                add_hint(UI_GLYPH_A, KEY_A, 0, ui_string(S_CHOOSE));
            add_hint(UI_GLYPH_B, KEY_B, MSG_BACK, NULL);
            break;
        case PARTY_COMMANDS:
            if (!(snap.flags & 0x100))
                add_hint(UI_GLYPH_X, KEY_X, MSG_ITEM_LIST, NULL);
            add_hint(UI_GLYPH_A, KEY_A, 0, ui_string(S_OK));
            add_hint(UI_GLYPH_B, KEY_B, MSG_CANCEL, NULL);
            break;
        case PARTY_SLOTS_VIEW:
            add_hint(UI_GLYPH_Y, KEY_Y, MSG_HELP, NULL);
            if (snap.view == 3 && snap.list_selected < PARTY_SLOTS && snap.slots[snap.list_selected].item)
                add_hint(UI_GLYPH_X, KEY_X, MSG_REMOVE_EQUIPMENT, NULL);
            if (snap.view != 2)
                add_hint(UI_GLYPH_A, KEY_A, MSG_CHANGE_EQUIPMENT, NULL);
            add_hint(UI_GLYPH_B, KEY_B, MSG_CANCEL, NULL);
            break;
        case PARTY_CANDIDATES:
            add_hint(UI_GLYPH_DPAD_RIGHT, KEY_RIGHT, 0, ui_string(S_CATEGORY));
            add_hint(UI_GLYPH_L, KEY_L, 0, ui_string(snap.permissions ? S_STATS : S_WHO_CAN_EQUIP));
            add_hint(UI_GLYPH_R, KEY_R, M_ABILITIES, NULL);
            add_hint(UI_GLYPH_A, KEY_A, 0, ui_string(S_OK));
            add_hint(UI_GLYPH_B, KEY_B, MSG_CANCEL, NULL);
            break;
        case PARTY_PREVIEW:
            /* PartyMenu_ProcessPreviewListInput.c: Y the ability's help, L
             * the permission page, R back to the candidates */
            add_hint(UI_GLYPH_Y, KEY_Y, MSG_HELP, NULL);
            add_hint(UI_GLYPH_L, KEY_L, 0, ui_string(snap.permissions ? S_STATS : S_WHO_CAN_EQUIP));
            add_hint(UI_GLYPH_R, KEY_R, M_ABILITIES, NULL);
            add_hint(UI_GLYPH_B, KEY_B, MSG_BACK, NULL);
            break;
        case PARTY_JOBS:
            add_hint(UI_GLYPH_Y, KEY_Y, MSG_HELP, NULL);
            add_hint(UI_GLYPH_A, KEY_A, MSG_CHANGE_JOBS, NULL);
            add_hint(UI_GLYPH_B, KEY_B, MSG_CANCEL, NULL);
            break;
        case PARTY_ABILITY_SLOTS:
            add_hint(UI_GLYPH_Y, KEY_Y, MSG_HELP, NULL);
            if (snap.view == 5)
                add_hint(UI_GLYPH_X, KEY_X, MSG_CLEAR_ABILITY, NULL);
            if (snap.view == 5)
                add_hint(UI_GLYPH_A, KEY_A, MSG_SET_ABILITIES, NULL);
            add_hint(UI_GLYPH_B, KEY_B, MSG_CANCEL, NULL);
            break;
        default:
            break;
        }
    }
    ui_hint_bar(c, hints, nhints, hint_hits);
}

static void build(const SceneState *scene, Canvas *c, ViewFrame *frame)
{
    (void)scene;
    frame->backdrop_3d = 1;
    frame->backdrop = UI_RGBA(14, 16, 26, 255);
    load_art();
    if (!snap.list_message)
        steer();
    UiStatus status = {title_message(), NULL, snap.gil};
    ui_status_strip(c, &status);
    nrows = ntabs = 0;
    if (snap.permissions) {
        /* the permission page over the rail and the sheet */
        nrail = 0;
        item_info_draw_permissions(c, (UiRect){nav.x, nav.y, subject.x + subject.w - nav.x, nav.h}, snap.info_item,
                                   snap.equippers, snap.nequippers);
    } else {
        draw_rail(c);
        draw_sheet(c);
    }
    region(c, detail, UI_PANEL_DARK);
    const PartyUnit *u = &snap.units[snap.selected];
    switch (snap.sub) {
    case PARTY_SLOTS_VIEW: draw_slot_list(c); break;
    case PARTY_CANDIDATES: draw_candidates(c); break;
    case PARTY_JOBS: draw_jobs(c); break;
    case PARTY_ABILITY_SLOTS: draw_categories(c); break;
    case PARTY_PREVIEW: draw_preview(c); break;
    case PARTY_NOTICE:
        if (snap.menu_window < 0) {
            draw_equipment(c, detail.x + 8, detail.y + 8, detail.w - 16, u);
            draw_abilities(c, detail.x + 8, detail.y + 8 + 5 * ROW_H + 40, detail.w - 16, u);
            break;
        }
        /* fall through: over the unit menu */
    case PARTY_COMMANDS:
        /* the unit menu over Detail's top, the abilities under it */
        draw_abilities(c, detail.x + 8, detail.y + 120, detail.w - 16, u);
        break;
    default:
        draw_equipment(c, detail.x + 8, detail.y + 8, detail.w - 16, u);
        draw_abilities(c, detail.x + 8, detail.y + 8 + 5 * ROW_H + 40, detail.w - 16, u);
        break;
    }
    draw_windows(c);
    build_hints(c);
    if (getenv("FFTA2_UI_TRACE")) {
        static int traced = -1;
        int key = snap.sub * 1000 + snap.view;
        if (key != traced)
            fprintf(stderr, "party: sub %d view %d at frame %llu\n", snap.sub, snap.view, ui_frame());
        traced = key;
    }
}

static int input(const SceneState *scene, const UiEvent *e)
{
    (void)scene;
    if (e->kind != UI_POINTER_DOWN || ui_input_pending())
        return e->kind == UI_POINTER_DOWN;
    for (int i = 0; i < nhints; i++)
        if (ui_hit(hint_hits[i], e->x, e->y)) {
            want_clear();
            press(hints[i].keys);
            return 1;
        }
    if (snap.list_message) {
        /* the message: a click on a choice picks it, anywhere else turns a
         * page that waits for A, as a tap does */
        for (int i = nwindows - 1; i >= 0; i--)
            if (windows.w[window_index[i]].id == snap.message_window &&
                textwin_pointer(&windows.w[window_index[i]], window_drawn[i], e->x, e->y))
                return 1;
        for (int i = 0; i < nwindows; i++)
            if (windows.w[window_index[i]].id == snap.message_window && windows.w[window_index[i]].waits_a) {
                press(KEY_A);
                break;
            }
        return 1;
    }
    /* the unit menu and the help window are game windows */
    for (int i = nwindows - 1; i >= 0; i--)
        if (windows.w[window_index[i]].id == snap.menu_window &&
            textwin_pointer(&windows.w[window_index[i]], window_drawn[i], e->x, e->y))
            return 1;
    want_clear();
    want.sub = snap.sub;
    want.view = snap.view;
    for (int i = 0; i < nrail; i++)
        if (ui_hit(rail_hits[i], e->x, e->y)) {
            if (rail_unit[i] == snap.selected && snap.sub == PARTY_ROSTER && snap.cursor_on_unit)
                press(KEY_A); /* a second click opens the unit menu, as A */
            else if (cycles_units())
                want.unit = rail_unit[i];
            steer();
            return 1;
        }
    for (int i = 0; i < ntabs; i++)
        if (ui_hit(tab_hits[i], e->x, e->y)) {
            want.bank = tab_bank[i];
            steer();
            return 1;
        }
    for (int i = 0; i < nrows; i++)
        if (ui_hit(row_hits[i], e->x, e->y)) {
            want.row = row_index[i];
            want.confirm = row_index[i] == snap.list_selected && snap.sub != PARTY_PREVIEW;
            steer();
            return 1;
        }
    return 0;
}

const View view_party = {"party", match, build, input};
