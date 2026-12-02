/* The dispatch party (gClanPubWindow), designed for one screen
 * (docs/native/views/clan-travel.md "Dispatch party"):
 *   backdrop  the game's 3D: the pub's room, the formation's tiles and the
 *             units standing on them (the game's own 3D, widened);
 *   Navigate  the quest and its destinations, left: per destination the
 *             area, the lead (the game's unit picture, name and level, or
 *             "Leader not yet assigned."), the party size as the game's
 *             indicators (filled for each member), and the Dispatch row
 *             once every destination has a lead;
 *   Detail    the formation's candidates, right: the sub display's unit
 *             strip (picture, name, job, level, HP), the selected one
 *             framed, the placed ones marked; elsewhere the clan card;
 *   dialogue  the dispatch lines and questions (textwin.h).
 * The game shows no number for the party's chances: the lead's evaluation
 * code only picks the lead's preview animation (MenuWidget_GetUnitPreviewAnimationId),
 * which the 3D layer keeps; the view adds no rating of its own. */
#include <stddef.h>
#include <stdio.h>

#include "art.h"
#include "clan_card.h"
#include "dsl.h"
#include "input.h"
#include "ram.h"
#include "read_battle.h"
#include "read_dispatch.h"
#include "read_pub.h"
#include "strings.h"
#include "text.h"
#include "textwin.h"
#include "view.h"
#include "widgets.h"

enum {
    KEY_A = 1, KEY_B = 2, KEY_RIGHT = 0x10, KEY_LEFT = 0x20, KEY_UP = 0x40, KEY_DOWN = 0x80, KEY_R = 0x100,
    KEY_L = 0x200, KEY_X = 0x400, KEY_Y = 0x800,
    ROW_H = 16, DEST_H = 52, ROSTER_H = 40, ROSTER_ROWS = 7,
    MSG_OF = 9000, MSG_DAY = 9184, MSG_CP = 16002, MSG_CANCEL = 9182,
    MSG_DESTINATION = 17058, MSG_NO_LEADER = 17059, MSG_DISPATCH_ROW = 17168,
};

static const UiRect nav = {8, 24, 344, 312}, side = {UI_W - 8 - CLAN_CARD_W, 24, CLAN_CARD_W, 312};
static DispatchSnapshot snap;
static BattleSnapshot strip;
static int have_strip;
static ClanCard clan;
static TextWindows windows;
static UiRect window_drawn[TEXTWIN_MAX];
static int window_index[TEXTWIN_MAX], nwindows;
static const Dsl *art;
static UiRect dest_hits[DISPATCH_ENTRIES], dispatch_hit, roster_hits[ROSTER_ROWS];
static int roster_index[ROSTER_ROWS], nroster, roster_first;
static UiHint hints[7];
static UiRect hint_hits[7];
static int nhints;
/* a clicked destination (or DISPATCH_ENTRIES: the Dispatch row) or
 * candidate: the presses that reach it, one per frame the game takes */
static int target_dest = -1, target_unit = -1, target_confirm, steps;

static int match(const SceneState *scene)
{
    if ((scene->sub != UI_SUB_QUEST_LIST && scene->sub != UI_SUB_CLAN_MENU) || !ui_kit_ready())
        return 0;
    if (!art && dsl_open("pub_clan", &art) != 0)
        return 0;
    if (!dispatch_read(&snap))
        return 0;
    have_strip = snap.header && battle_read_dispatch_strip(&strip);
    return 1;
}

static void draw_status(Canvas *c)
{
    UiStatus status = {snap.quest ? 6000 + snap.quest : 17002, NULL, clan.gil};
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

static void unit_name(Canvas *c, UiRect r, const BattleUnit *u, int ink)
{
    if (u->name_length)
        ui_text(c, r, u->name, u->name_length, UI_LEFT, ink);
    else
        ui_message(c, r, u->name_message, UI_LEFT, ink);
}

static void unit_picture(Canvas *c, UiRect clip, int x, int y, const BattleUnit *u)
{
    UiImage img;
    if (u->atl >= 0 && art_unit_image(u->atl, 0, &img) == 0)
        canvas_blit(c, clip, x, y, &img, (UiRect){0, 0, img.w, img.h});
}

/* The quest's header (as the quest sheet's: name, rank, fee, days) */
static int draw_quest(Canvas *c, UiRect box)
{
    UiRect head = {box.x + 6, box.y + 8, box.w - 12, ROW_H};
    ui_bar(c, head, UI_RGBA(0, 0, 0, 72));
    ui_message(c, (UiRect){head.x + 8, head.y, head.w - 16, ROW_H}, 6000 + snap.quest, UI_LEFT, UI_INK);
    return head.y + ROW_H + 6;
}

/* One destination: the DS row (pub_clan layout 0x11) re-laid: area,
 * lead, size indicators (elements 0x1a-0x1f, rect 0x44 filled / 0x45 empty,
 * MenuWidget_DrawUnitPreviewListRow.c:133-145) */
static void draw_destination(Canvas *c, UiRect box, UiRect r, const DispatchEntry *e, int selected)
{
    if (selected)
        ui_bar(c, r, UI_RGBA(236, 120, 64, 200));
    else
        canvas_fill(c, r, UI_RGBA(0, 0, 0, 48));
    int x = r.x + 44;
    int w = ui_message(c, (UiRect){x, r.y + 4, r.w - 48, ROW_H}, MSG_DESTINATION, UI_LEFT, UI_INK_SOFT);
    ui_message(c, (UiRect){x + w, r.y + 4, r.w - 48 - w, ROW_H}, e->area_message, UI_LEFT, UI_INK);
    BattleUnit lead;
    if (e->slot_unit[0] && battle_read_unit(e->slot_unit[0], &lead)) {
        unit_picture(c, box, r.x + 6, r.y + 6, &lead);
        const DslElement *lv = dsl_find(art, 0x11, 0x13);
        if (lv)
            dsl_draw_image(c, box, x, r.y + 24, art, lv);
        ui_number(c, (UiRect){x + 10, r.y + 24, 22, ROW_H}, lead.level, UI_RIGHT, UI_INK);
        unit_name(c, (UiRect){x + 38, r.y + 24, 120, ROW_H}, &lead, UI_INK);
    } else {
        ui_message(c, (UiRect){x, r.y + 24, r.w - 140, ROW_H}, MSG_NO_LEADER, UI_LEFT, UI_INK_SOFT);
    }
    const DslElement *dot = dsl_find(art, 0x11, 0x1a);
    for (int k = 0; dot && k < e->size && k < DISPATCH_SLOTS; k++) {
        DslElement d = *dot;
        d.rect = k < e->units ? 0x44 : 0x45;
        dsl_draw_image(c, box, r.x + r.w - 8 - 10 * (e->size - k), r.y + 26, art, &d);
    }
}

static void draw_destinations(Canvas *c)
{
    int rows = snap.count ? snap.count : 1;
    UiRect box = {nav.x, nav.y, nav.w, 36 + rows * (DEST_H + 4) + (snap.dispatch_row ? ROW_H + 12 : 0) + 6};
    ui_panel(c, box, UI_PANEL_SHOP);
    int y = draw_quest(c, box);
    for (int i = 0; i < snap.count; i++) {
        UiRect r = {box.x + 6, y, box.w - 12, DEST_H};
        draw_destination(c, box, r, &snap.entries[i], snap.lists && !snap.dispatch_focus && i == snap.cursor);
        dest_hits[i] = r;
        y += DEST_H + 4;
    }
    dispatch_hit = (UiRect){0, 0, 0, 0};
    if (snap.dispatch_row) {
        /* the Dispatch row (17168, layout 0x12; MenuWidget_HandleTextRowMessage.c:56-61) */
        UiRect r = {box.x + 6, y + 4, box.w - 12, ROW_H + 4};
        if (snap.dispatch_focus)
            ui_bar(c, r, UI_RGBA(236, 120, 64, 220));
        else
            canvas_fill(c, r, UI_RGBA(0, 0, 0, 48));
        ui_message(c, (UiRect){r.x, r.y + 2, r.w, ROW_H}, MSG_DISPATCH_ROW, UI_CENTER, UI_INK);
        dispatch_hit = r;
    }
}

/* the members chosen for the selected destination, under its row: the
 * game shows them only as the indicator count and on the formation */
static void draw_members(Canvas *c)
{
    const DispatchEntry *e = &snap.entries[snap.cursor < snap.count ? snap.cursor : 0];
    if (!snap.count || e->units < 2)
        return;
    int n = 0;
    for (int k = 1; k < DISPATCH_SLOTS; k++)
        n += e->slot_unit[k] != 0;
    UiRect box = {nav.x, nav.y + 36 + snap.count * (DEST_H + 4) + (snap.dispatch_row ? ROW_H + 12 : 0) + 14, nav.w,
                  12 + n * ROSTER_H};
    ui_panel(c, box, UI_PANEL_DARK);
    int y = box.y + 6;
    for (int k = 1; k < DISPATCH_SLOTS; k++) {
        BattleUnit u;
        if (!e->slot_unit[k] || !battle_read_unit(e->slot_unit[k], &u))
            continue;
        unit_picture(c, box, box.x + 8, y, &u);
        unit_name(c, (UiRect){box.x + 48, y + 4, 140, ROW_H}, &u, UI_INK);
        ui_message(c, (UiRect){box.x + 48, y + 20, 140, ROW_H}, u.job_message, UI_LEFT, UI_INK_SOFT);
        char lv[16];
        snprintf(lv, sizeof lv, "%s %d", ui_string(S_LV), u.level);
        ui_ascii(c, (UiRect){box.x + 200, y + 4, box.w - 210, ROW_H}, lv, UI_RIGHT, UI_INK_HEADER);
        y += ROSTER_H;
    }
}

/* the formation's header (pub_clan layout 0x10: DISPATCH n/m and the area,
 * ClanPub_HandleEntryHeaderMessage.c:71-75) */
static void draw_header(Canvas *c)
{
    UiRect box = {nav.x, nav.y, nav.w, 64};
    ui_panel(c, box, UI_PANEL_SHOP);
    draw_quest(c, box);
    const DispatchEntry *e = &snap.entries[snap.header_index < snap.count ? snap.header_index : 0];
    UiRect r = {box.x + 6, box.y + 32, box.w - 12, ROW_H + 4};
    canvas_fill(c, r, UI_RGBA(0, 0, 0, 72));
    const DslElement *label = dsl_find(art, 0x10, 0x0b);
    if (label)
        dsl_draw_image(c, box, r.x + 6, r.y + 2, art, label);
    char n[16];
    snprintf(n, sizeof n, "%d/%d", snap.header_index + 1, snap.count);
    ui_ascii(c, (UiRect){r.x + 90, r.y + 2, 40, ROW_H}, n, UI_LEFT, UI_INK);
    ui_message(c, (UiRect){r.x + 130, r.y + 2, r.w - 136, ROW_H}, e->area_message, UI_LEFT, UI_INK);
}

/* the candidates: the sub display's strip as a list (mode 2,
 * MenuGraphicsUnitStripModeRuntime.c:154-160) */
static void draw_roster(Canvas *c)
{
    int n = strip.roster_count < ROSTER_ROWS ? strip.roster_count : ROSTER_ROWS;
    if (strip.roster_selected >= 0 && strip.roster_selected < roster_first)
        roster_first = strip.roster_selected;
    if (strip.roster_selected >= roster_first + ROSTER_ROWS)
        roster_first = strip.roster_selected - ROSTER_ROWS + 1;
    if (roster_first > strip.roster_count - n)
        roster_first = strip.roster_count - n;
    if (roster_first < 0)
        roster_first = 0;
    UiRect box = {side.x, side.y, side.w, 12 + n * ROSTER_H};
    ui_panel(c, box, UI_PANEL_DARK);
    nroster = 0;
    for (int k = 0; k < n; k++) {
        int i = roster_first + k;
        const BattleUnit *u = &strip.roster[i];
        UiRect r = {box.x + 4, box.y + 6 + k * ROSTER_H, box.w - 8, ROSTER_H};
        if (i == strip.roster_selected)
            ui_bar(c, r, UI_RGBA(236, 120, 64, 200));
        unit_picture(c, box, r.x + 4, r.y, u);
        int ink = strip.roster_placed[i] ? UI_INK_DIM : UI_INK;
        unit_name(c, (UiRect){r.x + 44, r.y + 4, 120, ROW_H}, u, ink);
        ui_message(c, (UiRect){r.x + 44, r.y + 20, 120, ROW_H}, u->job_message, UI_LEFT, UI_INK_SOFT);
        char s[24];
        snprintf(s, sizeof s, "%s %d", ui_string(S_LV), u->level);
        ui_ascii(c, (UiRect){r.x + 160, r.y + 4, r.w - 166, ROW_H}, s, UI_RIGHT, UI_INK_HEADER);
        snprintf(s, sizeof s, "%d/%d", u->hp, u->hp_max);
        ui_ascii(c, (UiRect){r.x + 160, r.y + 20, r.w - 166, ROW_H}, s, UI_RIGHT, UI_INK_SOFT);
        /* placed on the formation: a bar along the row's foot, as the
         * battle roster marks a placed unit */
        if (strip.roster_placed[i])
            canvas_fill(c, (UiRect){r.x + 4, r.y + r.h - 3, r.w - 8, 2}, UI_RGBA(236, 200, 120, 255));
        roster_hits[nroster] = r;
        roster_index[nroster++] = i;
    }
}

static void draw_windows(Canvas *c)
{
    textwin_read(&windows);
    textwin_steer(&windows);
    nwindows = 0;
    UiRect area = {0, 16, UI_W, UI_H - 32};
    for (int pass = 0; pass < 2; pass++)
        for (int i = 0; i < windows.count; i++) {
            const TextWindow *w = &windows.w[i];
            if (!w->draw_enabled || w->row_count == 0 || w->kind == TEXTWIN_LIST)
                continue;
            int style = w->kind == TEXTWIN_MESSAGE && (w->face || w->placement >= 0) ? TEXTWIN_DIALOGUE : TEXTWIN_MODAL;
            if ((style == TEXTWIN_MODAL) != (pass == 0))
                continue;
            textwin_draw(c, w, area, style);
            window_drawn[nwindows] = textwin_layout(w, area, style);
            window_index[nwindows++] = i;
        }
}

/* A formation panel's key: the button icon its message starts with
 * (inline code 11; icons 4-7 and 9 are A, B, X, Y and R, as view_battle
 * reads the deployment panels). */
static int panel_key(int message, UiGlyph *glyph)
{
    int length = 0;
    const unsigned char *t = text_message(message / 1000, message % 1000, &length);
    if (!t || length < 2 || t[0] != 0xcb)
        return 0;
    switch (t[1]) {
    case 4: *glyph = UI_GLYPH_A; return KEY_A;
    case 5: *glyph = UI_GLYPH_B; return KEY_B;
    case 6: *glyph = UI_GLYPH_X; return KEY_X;
    case 7: *glyph = UI_GLYPH_Y; return KEY_Y;
    case 9: *glyph = UI_GLYPH_R; return KEY_R;
    }
    return 0;
}

static void steer(void)
{
    if (ui_input_pending())
        return;
    if (++steps > 32) {
        target_dest = target_unit = -1;
        return;
    }
    if (target_unit >= 0) {
        /* R moves the strip forward (MenuGraphicsUnitStripModeRuntime.c:530-534) */
        if (!have_strip || target_unit >= strip.roster_count || strip.roster_selected == target_unit)
            target_unit = -1;
        else if (strip.roster_idle)
            ui_inject_buttons(KEY_R, 1);
        return;
    }
    if (target_dest < 0 || !snap.lists || snap.state != 5)
        return;
    if (target_dest == DISPATCH_ENTRIES) {
        /* the Dispatch row takes the focus from Up on the first row or
         * Down on the last (MenuWidget_HandleListFocusInput.c:77-110) */
        if (!snap.dispatch_row)
            target_dest = -1;
        else if (!snap.dispatch_focus)
            ui_inject_buttons(snap.cursor == 0 ? KEY_UP : KEY_DOWN, 1);
        else {
            if (target_confirm)
                ui_inject_buttons(KEY_A, 1);
            target_dest = -1;
        }
        return;
    }
    if (snap.dispatch_focus) {
        ui_inject_buttons(KEY_UP, 1);
        return;
    }
    if (target_dest >= snap.count)
        target_dest = -1;
    else if (snap.cursor != target_dest)
        ui_inject_buttons(snap.cursor < target_dest ? KEY_DOWN : KEY_UP, 1);
    else {
        if (target_confirm)
            ui_inject_buttons(KEY_A, 1);
        target_dest = -1;
    }
}

static void build(const SceneState *scene, Canvas *c, ViewFrame *frame)
{
    (void)scene;
    frame->backdrop_3d = 1;
    frame->backdrop = UI_RGBA(20, 14, 12, 255);
    clan_card_read(&clan);
    draw_status(c);
    nroster = 0;
    dispatch_hit = (UiRect){0, 0, 0, 0};
    for (int i = 0; i < DISPATCH_ENTRIES; i++)
        dest_hits[i] = (UiRect){0, 0, 0, 0};
    if (snap.header) {
        draw_header(c);
        if (have_strip)
            draw_roster(c);
    } else {
        draw_destinations(c);
        draw_members(c);
        clan_card_draw(c, side.x, side.y, &clan);
    }
    draw_windows(c);
    steer();
    int choosing = 0, waiting = 0;
    for (int i = 0; i < nwindows; i++) {
        const TextWindow *w = &windows.w[window_index[i]];
        choosing |= w->choosing;
        waiting |= w->waits_a;
    }
    nhints = 0;
    if (choosing) {
        hints[nhints++] = (UiHint){UI_GLYPH_DPAD_UP, 0, 0, ui_string(S_CHOOSE)};
        hints[nhints++] = (UiHint){UI_GLYPH_A, KEY_A, 0, ui_string(S_OK)};
    } else if (waiting) {
        hints[nhints++] = (UiHint){UI_GLYPH_A, KEY_A, 0, ui_string(S_NEXT)};
    } else if (snap.header && have_strip) {
        /* the formation: the d-pad moves the tile cursor; the script's
         * panels as hints (Place Unit, Swap Units, Confirm Party, Equip
         * Units, Cancel), live ones only */
        hints[nhints++] = (UiHint){UI_GLYPH_DPAD_RIGHT, KEY_RIGHT, 0, ui_string(S_CURSOR)};
        static const unsigned int order[] = {KEY_B, KEY_R, KEY_Y, KEY_X, KEY_A};
        for (unsigned k = 0; k < sizeof order / sizeof *order; k++)
            for (int i = 0; i < strip.panel_count && nhints < 7; i++) {
                UiGlyph glyph = UI_GLYPH_A;
                int key = strip.panel_live[i] ? panel_key(strip.panel_message[i], &glyph) : 0;
                if (key && (unsigned)key == order[k])
                    hints[nhints++] = (UiHint){glyph, (unsigned)key, strip.panel_message[i], NULL};
            }
    } else if (snap.state == 5) {
        hints[nhints++] = (UiHint){UI_GLYPH_DPAD_UP, 0, 0, ui_string(S_CHOOSE)};
        hints[nhints++] = (UiHint){UI_GLYPH_A, KEY_A, 0, ui_string(S_OK)};
        hints[nhints++] = (UiHint){UI_GLYPH_B, KEY_B, MSG_CANCEL, NULL};
    }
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
    for (int i = nwindows - 1; i >= 0; i--)
        if (textwin_pointer(&windows.w[window_index[i]], window_drawn[i], e->x, e->y))
            return 1;
    for (int i = 0; i < nwindows; i++)
        if (windows.w[window_index[i]].waits_a) {
            ui_inject_buttons(KEY_A, 1);
            return 1;
        }
    for (int k = 0; k < nroster; k++)
        if (ui_hit(roster_hits[k], e->x, e->y)) {
            target_unit = roster_index[k], target_dest = -1, steps = 0;
            steer();
            return 1;
        }
    if (ui_hit(dispatch_hit, e->x, e->y)) {
        target_dest = DISPATCH_ENTRIES, target_confirm = snap.dispatch_focus, target_unit = -1, steps = 0;
        steer();
        return 1;
    }
    for (int i = 0; i < snap.count; i++)
        if (ui_hit(dest_hits[i], e->x, e->y)) {
            target_dest = i, target_confirm = !snap.dispatch_focus && i == snap.cursor, target_unit = -1, steps = 0;
            steer();
            return 1;
        }
    return 0;
}

const View view_dispatch = {"dispatch", match, build, input};
