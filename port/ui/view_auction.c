/* Auction bidding (ov004), designed for one screen as its own full-screen
 * arrangement (docs/superpowers/specs/2026-12-01-onescreen-ui-design.md
 * section 2, Commerce; docs/native/views/remaining.md section 2):
 *   the bidding field   the game's own field (lanes, clan figures, chip
 *                       stacks, bid bubbles), engine A's picture at 1:1,
 *                       left; the bidding clock under it, native;
 *   the lane table      every clan's lane extended to the right of its
 *                       field lane: name, points bid, the tokens it has
 *                       left of each value and the chip it has picked;
 *   the controls        the player's four chips (value, count, button),
 *                       Pass and Retire, all clickable.
 * The lot choice, the round banner and tutorial, the retire prompt and
 * the round result are the game's windows as modals over it. After the
 * last round the records screen (Auction_RunProgressCounterResults) is a
 * centred sheet: every counter, its milestone and how far it has come,
 * with the milestone awards as modals over it. The hall (ov005) is
 * view_auction_hall below. */
#include <stddef.h>
#include <stdio.h>

#include "art.h"
#include "font.h"
#include "gpu2d.h"
#include "input.h"
#include "lift.h"
#include "ram.h"
#include "read_auction.h"
#include "strings.h"
#include "text.h"
#include "textwin.h"
#include "view.h"
#include "widgets.h"

enum {
    KEY_A = 1, KEY_B = 2, KEY_START = 8, KEY_UP = 0x40, KEY_DOWN = 0x80, KEY_R = 0x100, KEY_X = 0x400, KEY_Y = 0x800,
    MSG_RETIRE = 16023, MSG_PLAYER_CLAN = 13032, ENGINE_A = 0,
    LANE_PITCH = 26, LANE_Y0 = 14,     /* field lane i at y 26i + 14 (BR:90) */
};

static const UiRect field = {16, 32, 256, 192};
static const UiRect table = {280, 24, 352, 200};
static const UiRect clock = {16, 232, 256, 24};
static const UiRect controls = {280, 232, 352, 104};

/* chip k is bid with these keys (Auction_HandleBidderSlotInput.c:11-33) */
static const unsigned int chip_key[AUCTION_CHIPS] = {KEY_Y, KEY_B, KEY_A, KEY_X};
static const UiGlyph chip_glyph[AUCTION_CHIPS] = {UI_GLYPH_Y, UI_GLYPH_B, UI_GLYPH_A, UI_GLYPH_X};

static AuctionSnapshot snap;
static AuctionRecords records;
static int showing_records;
static TextWindows windows;
static UiRect window_drawn[TEXTWIN_MAX];
static int window_index[TEXTWIN_MAX], nwindows;
static UiRect chip_hits[AUCTION_CHIPS], pass_hit, retire_hit, hint_hits[8];
static UiHint hints[8];
static int nhints;
static int prize_target = -1, prize_steps;

static int match(const SceneState *scene)
{
    if ((scene->sub != UI_SUB_AUCTION && scene->sub != UI_SUB_AUCTION_BID) || scene->overlay != 4 || !ui_kit_ready())
        return 0;
    showing_records = 0;
    if (auction_read(&snap))
        return 1;
    showing_records = auction_read_records(&records);
    if (!showing_records || !records.prizes_open)
        prize_target = -1;
    return showing_records;
}

static int clan_message(int clan) { return clan == 0x20 ? MSG_PLAYER_CLAN : 13000 + clan; }

static void draw_status(Canvas *c)
{
    UiStatus status = {snap.lot_item ? 11000 + snap.lot_item : 4000 + snap.area, NULL, -1};
    ui_status_strip(c, &status);
    UiRect r = {UI_W - 120, 0, 112, 16};
    int x = r.x;
    x += ui_ascii(c, (UiRect){x, 0, 60, 16}, ui_string(S_ROUND), UI_LEFT, UI_INK_HEADER) + 6;
    x += ui_number(c, (UiRect){x, 0, 20, 16}, snap.round + 1, UI_LEFT, UI_INK);
    x += ui_ascii(c, (UiRect){x, 0, 10, 16}, "/", UI_LEFT, UI_INK_SOFT);
    ui_number(c, (UiRect){x, 0, 20, 16}, snap.rounds, UI_LEFT, UI_INK);
}

static void draw_table(Canvas *c)
{
    ui_panel(c, table, UI_PANEL_DARK);
    enum { NAME_X = 8, POINTS_X = 168, TOKENS_X = 208, TOKEN_W = 34 };
    /* header: the four chip values */
    int hy = field.y - 6;
    ui_ascii(c, (UiRect){table.x + POINTS_X - 8, hy, 40, 16}, ui_string(S_BID), UI_RIGHT, UI_INK_HEADER);
    for (int k = 0; k < AUCTION_CHIPS; k++)
        ui_number(c, (UiRect){table.x + TOKENS_X + TOKEN_W * k, hy, TOKEN_W - 6, 16}, snap.value[k], UI_RIGHT,
                  UI_INK_HEADER);
    for (int i = 0; i < snap.lane_count; i++) {
        const AuctionLane *l = &snap.lanes[i];
        if (!l->active)
            continue;
        /* each row continues its field lane */
        UiRect r = {table.x + 4, field.y + LANE_Y0 + LANE_PITCH * i - 6, table.w - 8, 24};
        canvas_fill(c, r, i == 0 ? UI_RGBA(24, 55, 96, 150) : UI_RGBA(18, 18, 18, 18));
        UiRect band = {r.x, r.y + 4, r.w, 16};
        ui_message(c, (UiRect){r.x + NAME_X, band.y, POINTS_X - NAME_X - 20, 16}, clan_message(l->clan), UI_LEFT,
                   i == 0 ? UI_INK : UI_INK_SOFT);
        ui_number(c, (UiRect){table.x + POINTS_X - 8, band.y, 40, 16}, l->points, UI_RIGHT, UI_INK);
        for (int k = 0; k < AUCTION_CHIPS; k++) {
            UiRect cell = {table.x + TOKENS_X + TOKEN_W * k, band.y, TOKEN_W - 6, 16};
            if (snap.bidding && l->pick == k)
                ui_bar(c, (UiRect){cell.x - 2, r.y + 2, cell.w + 4, r.h - 4}, UI_RGBA(236, 120, 64, 200));
            ui_number(c, cell, l->tokens[k], UI_RIGHT, l->tokens[k] ? UI_INK : UI_INK_DIM);
        }
    }
}

/* The bidding clock (Auction_DrawProgressGauge.c:29-82): elapsed over the
 * round's length, with a mark at each tick where the picks are spent. */
static void draw_clock(Canvas *c)
{
    ui_panel(c, clock, UI_PANEL_DARK);
    UiRect bar = {clock.x + 8, clock.y + 8, clock.w - 16, 8};
    canvas_fill(c, bar, UI_RGBA(0, 0, 0, 160));
    if (snap.length <= 0)
        return;
    int t = snap.timer < 0 ? 0 : snap.timer > snap.length ? snap.length : snap.timer;
    canvas_fill(c, (UiRect){bar.x, bar.y, (int)((long)bar.w * t / snap.length), bar.h}, UI_RGBA(236, 120, 64, 255));
    for (int i = 0; i < snap.tick_count; i++) {
        int f = snap.tick_frame[i];
        if (f <= 0 || f > snap.length)
            continue;
        int x = bar.x + (int)((long)bar.w * f / snap.length) - 1;
        canvas_fill(c, (UiRect){x, bar.y - 3, 2, bar.h + 6}, i < snap.tick ? UI_RGBA(120, 110, 100, 255)
                                                                         : UI_RGBA(255, 214, 120, 255));
    }
}

static void draw_controls(Canvas *c, int live)
{
    ui_panel(c, controls, UI_PANEL_INFO);
    const AuctionLane *me = &snap.lanes[0];
    for (int k = 0; k < AUCTION_CHIPS; k++) {
        UiRect r = {controls.x + 8 + 84 * k, controls.y + 8, 78, 40};
        chip_hits[k] = r;
        int empty = me->tokens[k] == 0;
        if (live && me->pick == k)
            ui_bar(c, r, UI_RGBA(236, 120, 64, 220));
        else
            canvas_fill(c, r, UI_RGBA(0, 0, 0, 64));
        ui_glyph(c, r.x + 4, r.y + 4, chip_glyph[k]);
        ui_number(c, (UiRect){r.x + 24, r.y + 4, 24, 16}, snap.value[k], UI_LEFT, empty ? UI_INK_DIM : UI_INK_HEADER);
        ui_ascii(c, (UiRect){r.x + 4, r.y + 22, 20, 16}, "x", UI_LEFT, UI_INK_SOFT);
        ui_number(c, (UiRect){r.x + 16, r.y + 22, 24, 16}, me->tokens[k], UI_LEFT, empty ? UI_INK_DIM : UI_INK);
        if (!live)
            canvas_dim(c, r, 110);
    }
    pass_hit = (UiRect){controls.x + 8, controls.y + 56, 160, 40};
    retire_hit = (UiRect){controls.x + 184, controls.y + 56, 160, 40};
    canvas_fill(c, pass_hit, me->pick == AUCTION_PICK_NONE && live ? UI_RGBA(236, 120, 64, 120) : UI_RGBA(0, 0, 0, 64));
    ui_glyph(c, pass_hit.x + 6, pass_hit.y + 12, UI_GLYPH_R);
    ui_ascii(c, (UiRect){pass_hit.x + 28, pass_hit.y + 12, 120, 16}, ui_string(S_PASS), UI_LEFT, UI_INK);
    canvas_fill(c, retire_hit, UI_RGBA(0, 0, 0, 64));
    ui_message(c, (UiRect){retire_hit.x, retire_hit.y + 12, retire_hit.w, 16}, MSG_RETIRE, UI_CENTER, UI_INK);
    if (!live) {
        canvas_dim(c, pass_hit, 110);
        canvas_dim(c, retire_hit, 110);
    }
}

/* Retired or skipped (RT+0x9f0, Auction_HandleRoundExitChoiceInput.c:85;
 * Auction_RunRecordChoiceLoop.c:107-113): the other clans bid alone
 * (Auction_RunBidderSequenceWithSpriteContexts) and the player watches.
 * The controls say why: the lit Retire button, or for a skipped lot the
 * Skip choice's own description (44101, gAuctionChoiceDescriptionMessageIds,
 * Auction_ShowChoiceMessageWithDescription.c:135). */
enum { MSG_SKIP_DESCRIPTION = 44101 };

static void draw_spectating(Canvas *c)
{
    UiRect row = {controls.x + 8, controls.y + 56, controls.w - 16, 40};
    canvas_fill(c, row, UI_RGBA(20, 16, 28, 255));
    if (!snap.lot_listed) {
        ui_bar(c, retire_hit, UI_RGBA(236, 120, 64, 200));
        ui_message(c, (UiRect){retire_hit.x, retire_hit.y + 12, retire_hit.w, 16}, MSG_RETIRE, UI_CENTER, UI_INK);
        ui_glyph(c, pass_hit.x + 6, pass_hit.y + 12, UI_GLYPH_R);
        ui_ascii(c, (UiRect){pass_hit.x + 28, pass_hit.y + 12, 120, 16}, ui_string(S_PASS), UI_LEFT, UI_INK_DIM);
        return;
    }
    int length = 0;
    const unsigned char *text = text_message(MSG_SKIP_DESCRIPTION / 1000, MSG_SKIP_DESCRIPTION % 1000, &length);
    if (text)
        font_draw(c, row, row.x + 8, row.y + 4, text, length, UI_INK_SOFT);
}

/* The game's windows draw in the field's 3D layer, so the lifted field
 * holds them; each is drawn natively over its own place on the field. */
static void draw_windows(Canvas *c)
{
    textwin_read(&windows);
    textwin_steer(&windows);
    nwindows = 0;
    for (int i = 0; i < windows.count; i++) {
        const TextWindow *w = &windows.w[i];
        if (!w->draw_enabled || w->row_count == 0)
            continue;
        UiRect area = {field.x + w->rect.x, field.y + w->rect.y, w->rect.w, w->rect.h};
        /* cover the lifted stock window under it */
        canvas_fill(c, ui_rect_intersect(area, field), UI_RGBA(20, 16, 28, 255));
        textwin_draw(c, w, area, TEXTWIN_INLINE);
        window_drawn[nwindows] = textwin_layout(w, area, TEXTWIN_INLINE);
        window_index[nwindows++] = i;
    }
}

/* Off the field (the records sheet): each window a modal, centred over
 * the dimmed canvas (spec section 2, Modals). */
static void draw_windows_centred(Canvas *c)
{
    textwin_read(&windows);
    textwin_steer(&windows);
    nwindows = 0;
    for (int i = 0; i < windows.count; i++) {
        const TextWindow *w = &windows.w[i];
        if (!w->draw_enabled || w->row_count == 0)
            continue;
        if (!nwindows)
            canvas_dim(c, (UiRect){0, 17, UI_W, UI_H - 33}, 120);
        UiRect area = {(UI_W - w->rect.w) / 2, (UI_H - w->rect.h) / 2, w->rect.w, w->rect.h};
        textwin_draw(c, w, area, TEXTWIN_INLINE);
        window_drawn[nwindows] = textwin_layout(w, area, TEXTWIN_INLINE);
        window_index[nwindows++] = i;
    }
}

/* The records sheet: each counter's name (7128 + i,
 * Auction_DrawProgressCounterListItem.c:30), its value, its milestone and a
 * gauge (value / milestone, full once reached, :46-52); a row whose step
 * mark is up (stage 1-6, :62-74) is lit while it counts. */
enum { MSG_RECORDS = 16006, MSG_RECORD_NAME = 7128, MSG_PRIZES = 16024 };
static const UiRect sheet = {136, 32, 368, 296};

static void build_records(Canvas *c, ViewFrame *frame)
{
    frame->backdrop = UI_RGBA(30, 24, 48, 255);
    UiStatus status = {MSG_RECORDS, NULL, -1};
    ui_status_strip(c, &status);
    ui_panel(c, sheet, UI_PANEL_DARK);
    enum { ROW_H = 26, NAME_X = 16, VALUE_X = 168, LIMIT_X = 212, GAUGE_X = 248, GAUGE_W = 104 };
    for (int i = 0; i < AUCTION_RECORDS; i++) {
        UiRect r = {sheet.x + 8, sheet.y + 18 + ROW_H * i, sheet.w - 16, ROW_H - 2};
        int reached = records.limit[i] > 0 && records.value[i] >= records.limit[i];
        if (records.stage[i] > 0 && records.stage[i] <= 6)
            ui_bar(c, r, UI_RGBA(236, 120, 64, 150));
        else
            canvas_fill(c, r, i % 2 ? UI_RGBA(0, 0, 0, 40) : UI_RGBA(10, 10, 10, 10)); /* premultiplied */
        UiRect band = {r.x, r.y + 4, r.w, 16};
        if (records.names)
            ui_message(c, (UiRect){sheet.x + NAME_X, band.y, VALUE_X - NAME_X - 8, 16}, MSG_RECORD_NAME + i, UI_LEFT,
                       UI_INK);
        ui_number(c, (UiRect){sheet.x + VALUE_X, band.y, 32, 16}, records.value[i], UI_RIGHT,
                  reached ? UI_INK_HOT : UI_INK);
        ui_ascii(c, (UiRect){sheet.x + VALUE_X + 34, band.y, 8, 16}, "/", UI_LEFT, UI_INK_SOFT);
        ui_number(c, (UiRect){sheet.x + LIMIT_X - 4, band.y, 28, 16}, records.limit[i], UI_RIGHT, UI_INK_SOFT);
        UiRect gauge = {sheet.x + GAUGE_X, r.y + 8, GAUGE_W, 8};
        canvas_fill(c, gauge, UI_RGBA(0, 0, 0, 160));
        int w = records.limit[i] <= 0 || reached ? gauge.w : gauge.w * records.value[i] / records.limit[i];
        canvas_fill(c, (UiRect){gauge.x, gauge.y, w, gauge.h},
                    reached ? UI_RGBA(255, 214, 120, 255) : UI_RGBA(236, 120, 64, 255));
    }
    draw_windows_centred(c);
    nhints = 0;
    if (nwindows || records.done)
        hints[nhints++] = (UiHint){UI_GLYPH_A, KEY_A, 0, ui_string(S_OK)};
    if (!nwindows && records.done && records.prizes)
        hints[nhints++] = (UiHint){UI_GLYPH_X, KEY_X, MSG_PRIZES, NULL};
    ui_hint_bar(c, hints, nhints, hint_hits);
}

static int records_input(const UiEvent *e)
{
    if (e->kind != UI_POINTER_DOWN || ui_input_pending())
        return e->kind == UI_POINTER_DOWN;
    for (int i = 0; i < nhints; i++)
        if (ui_hit(hint_hits[i], e->x, e->y)) {
            ui_inject_buttons(hints[i].keys, 1);
            return 1;
        }
    /* a click on the sheet or a message: A (leave once every counter is in,
     * or close the award) */
    if ((nwindows || records.done) && ui_hit(sheet, e->x, e->y)) {
        ui_inject_buttons(KEY_A, 1);
        return 1;
    }
    return 0;
}

/* The prizes list (Auction_RunProgressCounterResults.c:79-160): opened
 * once by itself after a milestone that unlocks a prize, then by X or the
 * prizes button; B leaves it. A centred sheet: the six rows, each its
 * prize's name once unlocked (else the locked label), the selected row
 * lit, and the selected row's three lines under them
 * (docs/native/views/remaining.md section 2). */
enum { MSG_PRIZES_BACK = 9182, PRIZE_ROW_H = 28 };
static const UiRect prize_sheet = {136, 32, 368, 296};
static UiRect prize_rows[AUCTION_PRIZES];

static void steer_prizes(void)
{
    if (prize_target < 0 || ui_input_pending())
        return;
    if (records.prize_cursor < 0 || ++prize_steps > 2 * AUCTION_PRIZES || records.prize_cursor == prize_target) {
        prize_target = -1;
        return;
    }
    ui_inject_buttons(records.prize_cursor < prize_target ? KEY_DOWN : KEY_UP, 1);
}

static void build_prizes(Canvas *c, ViewFrame *frame)
{
    frame->backdrop = UI_RGBA(30, 24, 48, 255);
    steer_prizes();
    UiStatus status = {MSG_PRIZES, NULL, -1};
    ui_status_strip(c, &status);
    ui_panel(c, prize_sheet, UI_PANEL_DARK);
    for (int i = 0; i < AUCTION_PRIZES; i++) {
        UiRect r = {prize_sheet.x + 8, prize_sheet.y + 12 + PRIZE_ROW_H * i, prize_sheet.w - 16, PRIZE_ROW_H - 4};
        prize_rows[i] = r;
        if (i == records.prize_cursor)
            ui_bar(c, r, UI_RGBA(236, 120, 64, 200));
        else
            canvas_fill(c, r, i % 2 ? UI_RGBA(0, 0, 0, 40) : UI_RGBA(10, 10, 10, 10)); /* premultiplied */
        /* a lit pip for an unlocked prize */
        canvas_fill(c, (UiRect){r.x + 8, r.y + 8, 8, 8},
                    records.prize_unlocked[i] ? UI_RGBA(255, 214, 120, 255) : UI_RGBA(0, 0, 0, 160));
        ui_message(c, (UiRect){r.x + 26, r.y + 4, r.w - 34, 16}, records.prize_label[i], UI_LEFT,
                   records.prize_unlocked[i] ? UI_INK : UI_INK_DIM);
    }
    UiRect detail = {prize_sheet.x + 8, prize_sheet.y + 12 + PRIZE_ROW_H * AUCTION_PRIZES + 8, prize_sheet.w - 16, 0};
    detail.h = prize_sheet.y + prize_sheet.h - 10 - detail.y;
    ui_panel(c, detail, UI_PANEL_INFO);
    int length = 0;
    const unsigned char *text = records.prize_detail ? text_message(records.prize_detail / 1000, records.prize_detail % 1000, &length) : NULL;
    if (text) {
        UiRect box = {detail.x + 10, detail.y + 8, detail.w - 20, detail.h - 16};
        font_draw(c, box, box.x, box.y, text, length, UI_INK);
    }
    nhints = 0;
    hints[nhints++] = (UiHint){UI_GLYPH_DPAD_DOWN, KEY_DOWN, 0, ui_string(S_SELECT)};
    hints[nhints++] = (UiHint){UI_GLYPH_B, KEY_B, MSG_PRIZES_BACK, NULL};
    ui_hint_bar(c, hints, nhints, hint_hits);
}

/* a row selects it (the cursor steers there a press a frame); a click off
 * the sheet leaves, as B */
static int prizes_input(const UiEvent *e)
{
    if (e->kind != UI_POINTER_DOWN || ui_input_pending())
        return e->kind == UI_POINTER_DOWN;
    for (int i = 0; i < nhints; i++)
        if (ui_hit(hint_hits[i], e->x, e->y)) {
            ui_inject_buttons(hints[i].keys, 1);
            return 1;
        }
    for (int i = 0; i < AUCTION_PRIZES; i++)
        if (ui_hit(prize_rows[i], e->x, e->y)) {
            prize_target = i;
            prize_steps = 0;
            return 1;
        }
    if (!ui_hit(prize_sheet, e->x, e->y)) {
        ui_inject_buttons(KEY_B, 1);
        return 1;
    }
    return 0;
}

static void build(const SceneState *scene, Canvas *c, ViewFrame *frame)
{
    (void)scene;
    if (showing_records && records.prizes_open) {
        build_prizes(c, frame);
        return;
    }
    if (showing_records) {
        build_records(c, frame);
        return;
    }
    frame->backdrop = UI_RGBA(30, 24, 48, 255);
    draw_status(c);
    ui_panel(c, (UiRect){field.x - 8, field.y - 8, field.w + 16, field.h + 16}, UI_PANEL_DARK);
    lift_layers(c, &gpu2d_compose_frame, ENGINE_A, (UiRect){0, 0, 256, 192}, field.x, field.y, LIFT_ALL);
    draw_table(c);
    draw_clock(c);
    /* the clock runs until the round's length (then the result shows) */
    int live = snap.bidding && snap.timer < snap.length && !snap.retire_open && !snap.retired;
    draw_controls(c, live);
    if (snap.retired && !snap.retire_open)
        draw_spectating(c);
    /* the retire prompt: the game blanks the field under it (POWCNT1 bit 15
     * clear, Auction_ShowRoundExitChoiceMessage.c:86), so it is a modal over
     * the whole canvas */
    if (snap.retire_open) {
        /* the lifted field holds the stock prompt: cover it */
        canvas_fill(c, field, UI_RGBA(20, 16, 28, 255));
        draw_windows_centred(c);
    }
    else
        draw_windows(c);
    nhints = 0;
    if (snap.retired && !snap.retire_open) {
        /* the clans bid on their own; only the result waits for A */
        for (int i = 0; i < nwindows; i++)
            if (windows.w[window_index[i]].waits_a) {
                hints[nhints++] = (UiHint){UI_GLYPH_A, KEY_A, 0, ui_string(S_OK)};
                break;
            }
    } else if (nwindows) {
        hints[nhints++] = (UiHint){UI_GLYPH_A, KEY_A, 0, ui_string(S_OK)};
        hints[nhints++] = (UiHint){UI_GLYPH_B, KEY_B, 0, ui_string(S_CANCEL_SHORT)};
    } else if (live) {
        static char labels[AUCTION_CHIPS][8];
        for (int k = 0; k < AUCTION_CHIPS; k++) {
            snprintf(labels[k], sizeof labels[k], "%d", snap.value[k]);
            hints[nhints++] = (UiHint){chip_glyph[k], chip_key[k], 0, labels[k]};
        }
        hints[nhints++] = (UiHint){UI_GLYPH_R, KEY_R, 0, ui_string(S_PASS)};
    }
    ui_hint_bar(c, hints, nhints, hint_hits);
}

/* A choice takes the click on its row; any other window over the field
 * (the round banner waits on the field's own A, A:147-188) gets A. */
static int windows_pointer(const UiEvent *e)
{
    for (int i = nwindows - 1; i >= 0; i--) {
        const TextWindow *w = &windows.w[window_index[i]];
        if (w->choosing && w->choice_count > 0 && textwin_pointer(w, window_drawn[i], e->x, e->y))
            return 1;
    }
    if (ui_hit(field, e->x, e->y)) {
        ui_inject_buttons(KEY_A, 1);
        return 1;
    }
    return 0;
}

static int input(const SceneState *scene, const UiEvent *e)
{
    (void)scene;
    if (showing_records && records.prizes_open)
        return prizes_input(e);
    if (showing_records)
        return records_input(e);
    if (e->kind != UI_POINTER_DOWN || ui_input_pending())
        return e->kind == UI_POINTER_DOWN;
    for (int i = 0; i < nhints; i++)
        if (ui_hit(hint_hits[i], e->x, e->y)) {
            ui_inject_buttons(hints[i].keys, 1);
            return 1;
        }
    if (nwindows)
        return windows_pointer(e);
    if (!snap.bidding || snap.timer >= snap.length || snap.retire_open || snap.retired)
        return 0;
    for (int k = 0; k < AUCTION_CHIPS; k++)
        if (ui_hit(chip_hits[k], e->x, e->y)) {
            ui_inject_buttons(chip_key[k], 1);
            return 1;
        }
    if (ui_hit(pass_hit, e->x, e->y)) {
        ui_inject_buttons(KEY_R, 1);
        return 1;
    }
    if (ui_hit(retire_hit, e->x, e->y)) {
        ui_inject_buttons(KEY_START, 1);
        return 1;
    }
    return 0;
}

const View view_auction = {"auction", match, build, input};

/* The auction hall (ov005) between event lines: the story view (the
 * room full-bleed, the host's dialogue and choices) with the hall's board
 * beside it, the other DS screen's own picture at 1:1 (its token counts,
 * the areas on offer and their champions), so the board stays in view
 * while the host talks (docs/native/views/remaining.md section 2, "hall
 * board"). */
extern const View view_story;

enum { AUCTION_SUB = 0x02138dc0 /* gAuctionSub (ov005): BOARD, heap 0x994 */ };

static const UiRect board = {376, 24, 256, 192};

static int hall_match(const SceneState *scene)
{
    if (scene->sub != UI_SUB_EVENT || ui_read32(0x0211c114) != 5)
        return 0;
    if (!ui_in_main_ram(ui_read32(AUCTION_SUB), 0x994))
        return 0;
    return view_story.match(scene);
}

/* The hall's info windows (the DS's touch screen, beside the room): what
 * entering costs and what the clan has, and the prize for winning every
 * lot, natively in the left column (AuctionSub_PrepareInfoWindowsAndMessage.c:28-38). */
static void draw_hall_info(Canvas *c)
{
    AuctionHallInfo info;
    if (!auction_read_hall(&info) || !(info.fee_shown || info.balance_shown || info.prize_shown))
        return;
    enum { MSG_ENTRY_FEE = 16001, MSG_CP = 16002, MSG_CLAN_POINTS = 17062, ROW_H = 20 };
    int rows = info.fee_shown + info.balance_shown + (info.prize_shown && info.prize_item);
    UiRect panel = {16, 24, 232, 12 + ROW_H * rows};
    ui_panel(c, panel, UI_PANEL_INFO);
    int y = panel.y + 6;
    if (info.fee_shown) {
        ui_message(c, (UiRect){panel.x + 10, y, 120, 16}, MSG_ENTRY_FEE, UI_LEFT, UI_INK_HEADER);
        int w = ui_message(c, (UiRect){panel.x + 10, y, panel.w - 20, 16}, MSG_CP, UI_RIGHT, UI_INK_SOFT);
        ui_number(c, (UiRect){panel.x + 10, y, panel.w - 24 - w, 16}, info.fee, UI_RIGHT, UI_INK);
        y += ROW_H;
    }
    if (info.balance_shown) {
        ui_message(c, (UiRect){panel.x + 10, y, 120, 16}, MSG_CLAN_POINTS, UI_LEFT, UI_INK_HEADER);
        int w = ui_message(c, (UiRect){panel.x + 10, y, panel.w - 20, 16}, MSG_CP, UI_RIGHT, UI_INK_SOFT);
        ui_number(c, (UiRect){panel.x + 10, y, panel.w - 24 - w, 16}, info.balance, UI_RIGHT,
                  info.fee_shown && info.balance < info.fee ? UI_INK_HOT : UI_INK);
        y += ROW_H;
    }
    if (info.prize_shown && info.prize_item) {
        UiImage icon;
        if (art_item_icon(info.prize_item, &icon) == 0)
            canvas_blit(c, panel, panel.x + 10, y, &icon, (UiRect){0, 0, 16, 16});
        ui_message(c, (UiRect){panel.x + 30, y, panel.w - 40, 16}, 11000 + info.prize_item, UI_LEFT, UI_INK);
    }
}

static void hall_build(const SceneState *scene, Canvas *c, ViewFrame *frame)
{
    /* the board first: the host's windows draw over it */
    ui_panel(c, (UiRect){board.x - 6, board.y - 6, board.w + 12, board.h + 12}, UI_PANEL_DARK);
    lift_layers(c, &gpu2d_compose_frame, scene->top_engine, (UiRect){0, 0, 256, 192}, board.x, board.y, LIFT_ALL);
    view_story.build(scene, c, frame);
    draw_hall_info(c);
}

static int hall_input(const SceneState *scene, const UiEvent *e)
{
    return view_story.input(scene, e);
}

const View view_auction_hall = {"auction hall", hall_match, hall_build, hall_input};
