/* Player-controlled battle states, designed for one 16:9 screen
 * (docs/native/views/battle.md; spec section 2 "Battle"):
 *   full-bleed widened battlefield (the game's UI layer left out of it)
 *   top-left   objective, law and privilege
 *   top-right  turn order, the game's own unit pictures (atl.pak)
 *   bottom-left  the active unit's card (face, name, job, level, HP, MP)
 *   bottom-right the command list (MENU) or the target card (TILE, CONFIRM)
 *   centre-bottom the selected command's help (MENU), the ability being
 *                 aimed (TILE) or the forecast with Confirm / Back (CONFIRM)
 *   hint bar   the controls that work now
 * Between the player's choices (AI turns, actions playing out, lists
 * opening) the same frame shows the game's face windows and forecast
 * without controls (BATTLE_WATCH); the free cursor shows the unit under it
 * (BATTLE_FREE). Every other Obj window (dialogue, notices, the help
 * window, prompts) is drawn with textwin over that: dialogue bottom-centre
 * with the portrait, the rest as modals. After the battle the EXP cards
 * and the loot list are a centred sheet (BATTLE_RESULTS). The party pick
 * before a battle shows the strip's roster and the script's button panels
 * as hints (BATTLE_DEPLOY); the objective and clear banners are redrawn,
 * the timed battle start's effect art stays in the widened picture. A
 * UiObj the view does not redraw (the quest title, game-over art, the
 * unit summary, the party and config menus) keeps the game's own UI
 * layer in the picture under the objective and turn order (keep_ui), and a
 * click there is a tap at the DS pixel under it. Every battle frame is
 * claimed (docs/native/views/battle.md section 8). */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "art.h"
#include "dsl.h"
#include "font.h"
#include "input.h"
#include "read_battle.h"
#include "gpu3d_raster.h"
#include "strings.h"
#include "text.h"
#include "textwin.h"
#include "ui.h"
#include "view.h"
#include "widgets.h"

enum {
    KEY_A = 1, KEY_B = 2, KEY_RIGHT = 0x10, KEY_LEFT = 0x20, KEY_UP = 0x40, KEY_DOWN = 0x80,
    KEY_R = 0x100, KEY_L = 0x200, KEY_X = 0x400, KEY_Y = 0x800,
    ROW_H = 16,
    /* game words (docs/native/views/battle.md section 3) */
    MSG_HELP = 9019, MSG_CONFIG = 9124, MSG_CANCEL = 9182, MSG_BACK = 9183, MSG_HP = 9129, MSG_MP = 9130,
    MSG_ABILITY = 3000, MSG_ABILITY_HELP = 31000, MSG_MOVE = 9013, MSG_LAW = 14000, MSG_PRIVILEGE = 15000,
    MSG_REWARD = 17061,
};

uint32_t Unit_GetDataProperty(uint32_t unit, int property);
uint32_t battle_unit_data(uint32_t unit, int property) { return Unit_GetDataProperty(unit, property); }

static BattleSnapshot snap;
/* layout of the last build, for input */
static UiRect list_box, list_rows, confirm_hit, back_hit, hint_hits[8], cards_hit[2], sheet_hit, facing_hits[4];
/* the deployment roster as drawn: entry i at roster_hits[i] is roster index roster_index[i] */
static UiRect roster_hits[8];
static int roster_index[8], roster_shown;
/* a clicked roster unit: L presses until it is selected (as target above) */
static struct { int active, index, presses; } pick;
/* the other text windows as drawn (input) */
static UiRect drawn[TEXTWIN_MAX];
static int drawn_window[TEXTWIN_MAX], ndrawn, dialogue_up;
static UiHint hints[8];
static int nhints, list_first;
/* a clicked command row: stepped to one press at a time, then confirmed */
static struct { int active, window, row, presses; } target;

static const UiRect mission = {8, 8, 296, 56};
static const UiRect order_box = {336, 8, 296, 56};
static const UiRect actor_box = {8, 264, 232, 72};
static const UiRect right_box = {400, 264, 232, 72};
static const UiRect centre_box = {248, 272, 144, 64};
static const UiRect help_box = {248, 296, 384, 40};   /* two lines; help_rect grows it */

static int match(const SceneState *scene)
{
    int battle = scene->sub == UI_SUB_BATTLE || (scene->sub == UI_SUB_RESULTS && scene->scene == 2);
    int ok = battle && ui_kit_ready() && battle_read(&snap);
    /* FFTA2_UI_TRACE: log the claimed sub-state and what is over it (finding
     * fixture frames) and declined runs */
    static int last = -2, last_layer = -1, last_windows = -1, last_seq = -1;
    int now = !battle ? -2 : ok ? (int)snap.sub : -1;
    if (getenv("FFTA2_UI_TRACE") && (now != last || (ok && (snap.game_layer != last_layer ||
                                                            (snap.window_count > 0) != last_windows ||
                                                            (int)snap.sequence != last_seq)))) {
        static const char *const names[] = {"none", "menu", "tile", "confirm", "watch", "free", "results", "facing", "deploy"};
        fprintf(stderr, "battle: %s at frame %llu", now == -2 ? "left" : now < 0 ? "fallback" : names[now], ui_frame());
        if (ok)
            fprintf(stderr, " (windows %d, sequence %d, game layer %08x)", snap.window_count, (int)snap.sequence,
                    snap.game_layer ? snap.game_layer_handler : 0);
        fprintf(stderr, "\n");
        last = now;
        last_layer = ok ? snap.game_layer : -1;
        last_windows = ok ? snap.window_count > 0 : -1;
        last_seq = ok ? (int)snap.sequence : -1;
    }
    return ok;
}

/* ---- pieces ---- */

static void label(Canvas *c, UiRect r, int message, int align, int ink) { ui_message(c, r, message, align, ink); }

/* A unit's name: the entered name for the hero, else its name message. */
static int unit_name(Canvas *c, UiRect r, const BattleUnit *u, int align, int ink)
{
    if (u->name_length)
        return ui_text(c, r, u->name, u->name_length, align, ink);
    return ui_message(c, r, u->name_message, align, ink);
}

static unsigned int side_colour(const BattleUnit *u)
{
    if (u->enemy)
        return UI_RGBA(200, 64, 56, 255);
    if (u->guest)
        return UI_RGBA(88, 176, 96, 255);
    return UI_RGBA(72, 120, 216, 255);
}

/* A gauge: a dark track and the filled part. */
static void gauge(Canvas *c, UiRect r, int value, int max, unsigned int rgba)
{
    canvas_fill(c, r, UI_RGBA(0, 0, 0, 160));
    if (max <= 0 || value <= 0)
        return;
    int w = value >= max ? r.w : r.w * value / max;
    if (w < 1)
        w = 1;
    canvas_fill(c, (UiRect){r.x, r.y, w, r.h}, rgba);
}

/* The unit card: face over the left of the panel (bottom-aligned, clipped
 * to the screen), name, job, level, HP and MP. MIRRORED puts the face at
 * the right (the target card, facing the actor). */
static void unit_card(Canvas *c, UiRect box, const BattleUnit *u, int mirrored)
{
    ui_panel(c, box, u->enemy ? UI_PANEL_SHOP : UI_PANEL_INFO);
    canvas_fill(c, (UiRect){box.x + 4, box.y + 3, box.w - 8, 2}, side_colour(u));
    UiImage face;
    int face_w = 0;
    if (u->face > 0 && art_face(u->face, &face) == 0) {
        face_w = face.w < 88 ? face.w : 88;
        int x = mirrored ? box.x + box.w - face_w : box.x;
        /* bottom-aligned; a tall face rises above the panel */
        int y = box.y + box.h - 4 - face.h;
        UiRect clip = {mirrored ? box.x + box.w - face_w - 4 : box.x, 0, face_w + 4, box.y + box.h - 4};
        static unsigned int flipped[192 * 192];
        UiImage img = face;
        if (mirrored && face.w * face.h <= (int)(sizeof flipped / sizeof *flipped)) {
            for (int j = 0; j < face.h; j++)
                for (int i = 0; i < face.w; i++)
                    flipped[j * face.w + i] = face.px[j * face.w + face.w - 1 - i];
            img.px = flipped;
        }
        canvas_blit(c, clip, mirrored ? box.x + box.w - face.w : x, y, &img, (UiRect){0, 0, face.w, face.h});
    }
    int tx = mirrored ? box.x + 10 : box.x + face_w + 6;
    int tw = box.w - face_w - 16;
    int y = box.y + 6;
    unit_name(c, (UiRect){tx, y, tw, 16}, u, UI_LEFT, UI_INK);
    char lv[16];
    snprintf(lv, sizeof lv, "%s%d", ui_string(S_LV), u->level);
    ui_ascii(c, (UiRect){tx, y, tw, 16}, lv, UI_RIGHT, UI_INK_HEADER);
    y += 16;
    if (u->job_message)
        label(c, (UiRect){tx, y, tw, 16}, u->job_message, UI_LEFT, UI_INK_ACCENT);
    y += 17;
    static const int labels[2] = {MSG_HP, MSG_MP};
    const int cur[2] = {u->hp, u->mp}, max[2] = {u->hp_max, u->mp_max};
    const unsigned int colours[2] = {UI_RGBA(96, 200, 96, 255), UI_RGBA(96, 144, 232, 255)};
    for (int i = 0; i < 2; i++, y += 15) {
        label(c, (UiRect){tx, y, 24, 16}, labels[i], UI_LEFT, UI_INK_HEADER);
        char n[24];
        snprintf(n, sizeof n, "%d/%d", cur[i], max[i]);
        ui_ascii(c, (UiRect){tx + 24, y, tw - 24, 16}, n, UI_RIGHT, u->ko && i == 0 ? UI_INK_HOT : UI_INK);
        gauge(c, (UiRect){tx + 24, y + 13, tw - 24, 2}, cur[i], max[i], colours[i]);
    }
}

/* Objective, law and privilege, top-left. */
static void draw_mission(Canvas *c)
{
    int lines = (snap.objective_length > 0) + (snap.law >= 0) + (snap.privilege >= 0);
    if (!lines)
        return;
    UiRect box = mission;
    box.h = 8 + 16 * lines;
    ui_panel(c, box, UI_PANEL_DARK);
    int y = box.y + 4;
    UiRect line = {box.x + 10, y, box.w - 20, 16};
    if (snap.objective_length > 0) {
        ui_text(c, line, snap.objective, snap.objective_length, UI_LEFT, UI_INK_HEADER);
        line.y += 16;
    }
    if (snap.law >= 0) {
        int w = ui_ascii(c, line, ui_string(S_FORBIDDEN), UI_LEFT, UI_INK_HOT);
        label(c, (UiRect){line.x + w + 6, line.y, line.w - w - 6, 16}, MSG_LAW + snap.law, UI_LEFT,
              snap.law_broken ? UI_INK_DIM : UI_INK);
        line.y += 16;
    }
    if (snap.privilege >= 0)
        label(c, line, MSG_PRIVILEGE + snap.privilege, UI_LEFT, UI_INK_ACCENT);
}

static void draw_pair(Canvas *c, int y);

static void draw_mission_and_pair(Canvas *c)
{
    draw_mission(c);
    if (snap.pair_shown) {
        int lines = (snap.objective_length > 0) + (snap.law >= 0) + (snap.privilege >= 0);
        draw_pair(c, lines ? mission.y + 8 + 16 * lines + 4 : mission.y);
    }
}

/* The script's two-number window ("first / second"), under the mission
 * box: the game shows it as digits only, so it is drawn that way. */
static void draw_pair(Canvas *c, int y)
{
    char s[24];
    snprintf(s, sizeof s, "%d / %d", snap.pair_first, snap.pair_second);
    UiRect r = {mission.x, y, 88, 22};
    ui_panel(c, r, UI_PANEL_DARK);
    ui_ascii(c, (UiRect){r.x + 8, r.y + 3, r.w - 16, 16}, s, UI_CENTER, UI_INK);
}

/* Turn order, top-right: the units' own pictures, the acting unit first
 * and framed, then the coming turns left to right. */
static void draw_order(Canvas *c)
{
    if (!snap.order_count)
        return;
    int n = snap.order_count, pitch = 36;
    UiRect box = {order_box.x + order_box.w - (n * pitch + 12), order_box.y, n * pitch + 12, order_box.h};
    ui_panel(c, box, UI_PANEL_DARK);
    for (int i = 0; i < n; i++) {
        const BattleUnit *u = &snap.order[i];
        int x = box.x + 8 + i * pitch, y = box.y + 6;
        if (i == 0)
            ui_bar(c, (UiRect){x - 2, y - 2, 36, 46}, UI_RGBA(236, 120, 64, 160));
        UiImage img;
        if (u->atl >= 0 && art_unit_image(u->atl, 0, &img) == 0)
            canvas_blit(c, box, x, y, &img, (UiRect){0, 0, img.w, img.h});
        canvas_fill(c, (UiRect){x + 2, y + 41, 28, 2}, side_colour(u));
    }
}

/* One TextObject row as the game laid it out, from pen X. */
static void row_text(Canvas *c, UiRect clip, int x, int y, const TextRow *r, int ink)
{
    for (int g = 0; g < r->revealed; g++) {
        unsigned char b = r->text[g];
        if ((b & 0xc0) == 0xc0)
            continue;
        font_draw(c, clip, x + r->xoff[g], y, &b, 1, ink);
    }
}

static int row_disabled(int choice)
{
    for (int i = 0; i < snap.row_count; i++)
        if (snap.rows[i].row == choice)
            return snap.rows[i].disabled;
    return 0;
}

/* The help panel for MESSAGE along the bottom, tall enough for its lines
 * (codes 0 and 8 break a line, 1 ends the text: font.h); a zero-height
 * rect at the bottom when there is no text. */
static UiRect help_rect(int message)
{
    int length = 0;
    const unsigned char *text = message > 0 ? text_message(message / 1000, message % 1000, &length) : NULL;
    if (!text)
        return (UiRect){help_box.x, help_box.y + help_box.h + 8, help_box.w, 0};
    int lines = 1;
    for (int i = 0; i + 1 < length; i++)
        if ((text[i] & 0xc0) == 0xc0) {
            int code = text[i] & 0x1f;
            if (code == 1)
                break;
            if ((code == 0 || code == 8) && i + 2 < length)
                lines++;
            i++;
        }
    if (lines > 4)
        lines = 4;
    int h = 8 + 16 * lines;
    return (UiRect){help_box.x, help_box.y + help_box.h - h, help_box.w, h};
}

static void draw_help(Canvas *c, int message);
static void draw_banner(Canvas *c, UiRect box);

/* The command list, bottom-right above the help panel. */
static void draw_menu(Canvas *c)
{
    const TextWindow *w = &snap.list;
    int visible = w->visible_rows < 1 ? 1 : w->visible_rows;
    if (visible > 8)
        visible = 8;
    int head = snap.title_message ? 18 : 0;
    int h = head + visible * ROW_H + 12;
    /* above the tallest help of the list's rows, so the list stays put as
     * the cursor moves */
    int top = help_rect(snap.help_message).y;
    for (int i = 0; i < snap.row_count; i++) {
        UiRect r = help_rect(snap.rows[i].help);
        if (r.y < top)
            top = r.y;
    }
    list_box = (UiRect){right_box.x + 48, top - 8 - h, right_box.w - 48, h};
    ui_panel(c, list_box, UI_PANEL_INFO);
    if (head)
        label(c, (UiRect){list_box.x + 10, list_box.y + 5, list_box.w - 20, 16}, snap.title_message, UI_LEFT, UI_INK_HEADER);
    list_rows = (UiRect){list_box.x + 4, list_box.y + 6 + head, list_box.w - 8, visible * ROW_H};
    list_first = w->first_visible;
    int min_x = 0x7fff;
    for (int i = 0; i < w->row_count; i++)
        if (w->rows[i].column == 0 && w->rows[i].revealed && w->rows[i].x < min_x)
            min_x = w->rows[i].x;
    for (int i = 0; i < w->row_count; i++) {
        const TextRow *r = &w->rows[i];
        int line = r->choice - w->first_visible;
        if (line < 0 || line >= visible)
            continue;
        UiRect band = {list_rows.x, list_rows.y + line * ROW_H, list_rows.w, ROW_H};
        int selected = r->choice == w->cursor;
        if (selected && r->column == 0)
            ui_bar(c, band, UI_RGBA(236, 120, 64, 200));
        int ink = row_disabled(r->choice) ? UI_INK_DIM : UI_INK;
        if (r->column == 1)
            row_text(c, band, band.x + band.w - 6 - r->width, band.y, r, ink);
        else
            row_text(c, band, band.x + 8 + r->x - min_x, band.y, r, ink);
    }
    /* more rows above / below: the d-pad glyphs at the list's right edge */
    if (w->first_visible > 0)
        ui_glyph(c, list_box.x + list_box.w - 18, list_box.y - 6, UI_GLYPH_DPAD_UP);
    if (w->first_visible + visible < w->choice_count)
        ui_glyph(c, list_box.x + list_box.w - 18, list_box.y + list_box.h - 10, UI_GLYPH_DPAD_DOWN);
    /* the selected command's help, and the game's name banner for it */
    draw_help(c, snap.help_message);
    if (snap.banner.kind >= 0)
        draw_banner(c, (UiRect){list_box.x, list_box.y - 28, list_box.w, 24});
}

/* A help message in the panel along the bottom. */
static void draw_help(Canvas *c, int message)
{
    int length = 0;
    const unsigned char *text = message > 0 ? text_message(message / 1000, message % 1000, &length) : NULL;
    if (!text)
        return;
    UiRect box = help_rect(message);
    ui_panel(c, box, UI_PANEL_DARK);
    UiRect inner = {box.x + 10, box.y + 4, box.w - 20, box.h - 8};
    font_draw(c, inner, inner.x, inner.y, text, length, UI_INK_SOFT);
}

/* The ability-name banner the game shows while aiming (its own text row). */
static void draw_banner(Canvas *c, UiRect box)
{
    const TextWindow *w = &snap.banner;
    if (w->kind < 0 || !w->row_count)
        return;
    const TextRow *r = &w->rows[0];
    int width = r->width + 32;
    UiRect chip = {box.x + (box.w - width) / 2, box.y, width, 24};
    ui_panel(c, chip, UI_PANEL_DARK);
    row_text(c, chip, chip.x + 16, chip.y + 4, r, UI_INK);
}

/* A game message in a chip centred in BOX. */
static void draw_chip(Canvas *c, UiRect box, int message)
{
    int width = ui_message_width(message) + 32;
    UiRect chip = {box.x + (box.w - width) / 2, box.y, width, 24};
    ui_panel(c, chip, UI_PANEL_DARK);
    label(c, (UiRect){chip.x + 16, chip.y + 4, width - 32, 16}, message, UI_LEFT, UI_INK);
}

/* The forecast, centre-bottom: what the command is, its chance and value,
 * and Confirm / Back buttons. */
static void draw_forecast(Canvas *c)
{
    UiRect box = centre_box;
    box.y -= 8;
    box.h += 8;
    if (snap.sub != BATTLE_CONFIRM) {
        /* an AI's forecast: no buttons row */
        box.y += 22;
        box.h -= 22;
    }
    ui_panel(c, box, snap.sub == BATTLE_CONFIRM ? UI_PANEL_MODAL : UI_PANEL_DARK);
    int x = box.x + 10, w = box.w - 20, y = box.y + 6;
    if (snap.banner.kind >= 0 && snap.banner.row_count)
        row_text(c, (UiRect){x, y, w, 16}, x, y, &snap.banner.rows[0], UI_INK_HEADER);
    y += 18;
    char s[32];
    if (snap.hit < 0)
        snprintf(s, sizeof s, "--%%");
    else
        snprintf(s, sizeof s, "%d%%", snap.hit);
    ui_ascii(c, (UiRect){x, y, w, 16}, ui_string(S_HIT), UI_LEFT, UI_INK_HEADER);
    ui_ascii(c, (UiRect){x, y, 64, 16}, s, UI_RIGHT, UI_INK);
    if (snap.value != 10000 && snap.value != 10001) {
        int v = snap.value < 0 ? -snap.value : snap.value;
        snprintf(s, sizeof s, "%s%d", snap.value < 0 ? "+" : "", v > 999 ? 999 : v);
        ui_ascii(c, (UiRect){x + 64, y, w - 64, 16}, s, UI_RIGHT, snap.value < 0 ? UI_INK_ACCENT : UI_INK_HOT);
    }
    gauge(c, (UiRect){x, y + 15, w, 2}, snap.hit < 0 ? 0 : snap.hit, 100, UI_RGBA(255, 210, 120, 255));
    y += 22;
    if (snap.sub != BATTLE_CONFIRM)
        return; /* an AI's forecast: nothing to press */
    /* Confirm and Back, each the button's glyph and word */
    confirm_hit = (UiRect){x, y, w / 2 - 2, 18};
    back_hit = (UiRect){x + w / 2 + 2, y, w / 2 - 2, 18};
    ui_bar(c, confirm_hit, UI_RGBA(236, 120, 64, 200));
    ui_glyph(c, confirm_hit.x + 1, y + 1, UI_GLYPH_A);
    ui_ascii(c, (UiRect){confirm_hit.x + 18, y + 1, confirm_hit.w - 18, 16}, ui_string(S_CONFIRM), UI_LEFT, UI_INK);
    if (snap.can_back) {
        ui_bar(c, back_hit, UI_RGBA(40, 36, 48, 200));
        ui_glyph(c, back_hit.x + 1, y + 1, UI_GLYPH_B);
        label(c, (UiRect){back_hit.x + 18, y + 1, back_hit.w - 18, 16}, MSG_BACK, UI_LEFT, UI_INK);
    } else {
        back_hit = (UiRect){0, 0, 0, 0};
    }
}

static void draw_height(Canvas *c)
{
    if (snap.height_tenths < 0)
        return;
    char s[16];
    snprintf(s, sizeof s, "h %d.%d", snap.height_tenths / 10, snap.height_tenths % 10);
    UiRect r = {actor_box.x + actor_box.w - 56, actor_box.y - 18, 56, 16};
    canvas_fill(c, r, UI_RGBA(12, 10, 14, 160));
    ui_ascii(c, r, s, UI_CENTER, UI_INK);
}

/* The deployment roster, top-right where the turn order goes: the units
 * the strip offers (the game's unit pictures), the selected one framed,
 * the placed ones with a mark under them; at most eight, the selected one
 * kept in view. */
static void draw_roster(Canvas *c)
{
    int n = snap.roster_count < 8 ? snap.roster_count : 8, pitch = 36;
    int first = 0;
    if (snap.roster_selected >= n)
        first = snap.roster_selected - n + 1;
    UiRect box = {order_box.x + order_box.w - (n * pitch + 12), order_box.y, n * pitch + 12, order_box.h};
    ui_panel(c, box, UI_PANEL_DARK);
    roster_shown = n;
    for (int k = 0; k < n; k++) {
        int i = first + k;
        const BattleUnit *u = &snap.roster[i];
        int x = box.x + 8 + k * pitch, y = box.y + 6;
        roster_hits[k] = (UiRect){x - 2, y - 2, 36, 46};
        roster_index[k] = i;
        if (i == snap.roster_selected)
            ui_bar(c, roster_hits[k], UI_RGBA(236, 120, 64, 160));
        UiImage img;
        if (u->atl >= 0 && art_unit_image(u->atl, 0, &img) == 0)
            canvas_blit(c, box, x, y, &img, (UiRect){0, 0, img.w, img.h});
        /* placed: a full-width bar in the side colour; not placed: a dim one */
        canvas_fill(c, (UiRect){x + 2, y + 41, 28, 2}, snap.roster_placed[i] ? side_colour(u) : UI_RGBA(255, 255, 255, 48));
    }
}

/* A deployment button panel's key: the button icon its message starts
 * with (inline code 11, docs/native/views/windows.md section 4). Icons 4-7
 * and 9 are A, B, X, Y and R: 9182 Cancel (B) shows icon 5, 9019 Help (Y,
 * BattleMenuChoiceRuntime.c:1279-1290) icon 7, 9124 Config (X, :1294-1300)
 * icon 6, and the deployment panels 9180 (icon 4), 9181 (9), 9017 (6),
 * 9018 (7) show A, R, X and Y on the DS (quest movie frame 60450). Other
 * icons: not established (no hint). */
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

/* The objective banner (the start banner sequence, UiWindow_BuildBattleStartBannerSequence.c:
 * a resource display of message 0xfffe, the scene's selected ev_msg record):
 * the objective in a card across the middle, where the game's banner runs
 * (canvas y 125..200 in the widened picture, quest movie frame 17950: it
 * draws outside the UI scope, as the law name does), so the card covers it. */
static void draw_start_banner(Canvas *c)
{
    UiRect card = {UI_W / 2 - 240, 120, 480, 84};
    /* opaque: the game's banner (a resource display, outside the UI
     * scope) shows through a translucent panel (frame 17950) */
    canvas_fill(c, (UiRect){card.x + 2, card.y + 2, card.w - 4, card.h - 4}, UI_RGBA(28, 12, 12, 255));
    ui_panel(c, card, UI_PANEL_MODAL);
    ui_ascii(c, (UiRect){card.x + 16, card.y + 10, card.w - 32, 16}, ui_string(S_OBJECTIVE), UI_LEFT, UI_INK_HOT);
    canvas_fill(c, (UiRect){card.x + 12, card.y + 30, card.w - 24, 1}, UI_RGBA(255, 255, 255, 64));
    ui_text(c, (UiRect){card.x + 16, card.y + 46, card.w - 32, 16}, snap.banner_objective, snap.banner_objective_length,
            UI_LEFT, UI_INK_HEADER);
}

/* The clear banner (UiWindowBattleClearChild.c:47-55): `battle_clear`
 * layout 0, element 1 for variant 0 and element 0 for variant 1 (the
 * other is hidden), at its DS place in a DS-sized area centred on the
 * canvas, at DS scale. */
static void draw_clear(Canvas *c)
{
    static const Dsl *art;
    if (!art && dsl_open("battle_clear", &art) != 0)
        return;
    const DslElement *e = dsl_find(art, 0, snap.clear_variant == 0 ? 1 : 0);
    if (e)
        dsl_draw_image(c, (UiRect){0, 0, UI_W, UI_H}, (UI_W - 256) / 2 + e->x, (UI_H - 192) / 2 + e->y, art, e);
}

/* ---- input ---- */

static void press(unsigned int keys) { ui_inject_buttons(keys, 1); }

/* One step toward the clicked command row: a move, then A on arrival.
 * Gives up when the list changes or after more presses than rows. */
static void steer(void)
{
    if (!target.active || ui_input_pending())
        return;
    const TextWindow *w = &snap.list;
    if (snap.sub != BATTLE_MENU || w->id != target.window || target.row >= w->choice_count ||
        target.presses > w->choice_count + 4) {
        target.active = 0;
        return;
    }
    if (w->cursor != target.row) {
        press(w->cursor < target.row ? KEY_DOWN : KEY_UP);
        target.presses++;
        return;
    }
    press(KEY_A);
    target.active = 0;
}

/* One L press toward the clicked roster unit, each once the strip is
 * idle (L scrolls the strip, ScriptBuiltin_ScrollUnitStripFromPadMasks.c:
 * 0x200 -> scroll 1, which in a deployment strip steps to the previous
 * unit, from the first to the last, MenuGraphicsUnitStripModeRuntime.c:594-632;
 * a request while the strip moves is dropped, :520-522); gives up when
 * deployment ends or after more presses than units. */
static void steer_pick(void)
{
    if (!pick.active || ui_input_pending() || (snap.sub == BATTLE_DEPLOY && !snap.roster_idle))
        return;
    if (snap.sub != BATTLE_DEPLOY || pick.index >= snap.roster_count || pick.presses > snap.roster_count + 2 ||
        snap.roster_selected == pick.index) {
        pick.active = 0;
        return;
    }
    press(KEY_L);
    pick.presses++;
}

static void add_hint(UiGlyph glyph, unsigned int keys, int message, const char *ascii)
{
    if (nhints < (int)(sizeof hints / sizeof *hints))
        hints[nhints++] = (UiHint){glyph, keys, message, ascii};
}

/* ---- over the battle: text windows, the law card, results ---- */

static int window_style(const TextWindow *w)
{
    return w->kind == TEXTWIN_MESSAGE && w->face ? TEXTWIN_DIALOGUE : TEXTWIN_MODAL;
}

/* The law card (the law sequence, UiWindow_BuildBattleStartTextSequence.c):
 * the law's name over its description, which is the game's own message
 * window (drawn in the card when open). Returns the window it drew, or -1. */
static int draw_law_card(Canvas *c)
{
    int description = -1;
    for (int i = 0; i < snap.window_count && description < 0; i++)
        if (snap.windows[i].kind != TEXTWIN_LIST && snap.windows[i].row_count && snap.windows[i].draw_enabled)
            description = i;
    /* the description's own box (its rows' metrics) sets the card's height */
    int text_h = description >= 0 ? textwin_layout(&snap.windows[description], (UiRect){0, 0, UI_W, UI_H}, TEXTWIN_MODAL).h : 24;
    /* the law name's own display (a resource display, node 9) draws outside
     * the UI scope, so it shows in the widened picture: the card covers its
     * band (seen across the DS screen's width at canvas y 125..200, quest
     * movie frame 18260) */
    UiRect card = {UI_W / 2 - 240, 104, 480, 36 + text_h < 108 ? 108 : 36 + text_h};
    canvas_dim(c, (UiRect){0, 0, UI_W, UI_H}, 96);
    /* opaque: the law name shows through a translucent panel (frame 18300) */
    canvas_fill(c, (UiRect){card.x + 2, card.y + 2, card.w - 4, card.h - 4}, UI_RGBA(28, 12, 12, 255));
    ui_panel(c, card, UI_PANEL_MODAL);
    int w = ui_ascii(c, (UiRect){card.x + 16, card.y + 8, card.w - 32, 16}, ui_string(S_FORBIDDEN), UI_LEFT, UI_INK_HOT);
    label(c, (UiRect){card.x + 16 + w + 8, card.y + 8, card.w - 40 - w, 16}, MSG_LAW + snap.sequence_law, UI_LEFT,
          UI_INK_HEADER);
    canvas_fill(c, (UiRect){card.x + 12, card.y + 28, card.w - 24, 1}, UI_RGBA(255, 255, 255, 64));
    if (description >= 0)
        textwin_draw(c, &snap.windows[description], (UiRect){card.x + 8, card.y + 32, card.w - 16, card.h - 36},
                     TEXTWIN_INLINE);
    return description;
}

/* The privilege pick (WINSLOTS[14], UiWindow_HandleMessageIndexSelectionMessage):
 * its title, list (names 15000 + i) and description windows, top to bottom
 * in one card, as the game stacks them. Returns the windows it drew (a
 * mask); the list takes clicks as any list does. */
static unsigned draw_privilege_card(Canvas *c)
{
    int order[TEXTWIN_MAX], n = 0;
    for (int i = 0; i < snap.window_count; i++)
        if (snap.windows[i].draw_enabled && snap.windows[i].row_count)
            order[n++] = i;
    /* the game's top-to-bottom order (DS rect y) */
    for (int a = 1; a < n; a++)
        for (int b = a; b > 0 && snap.windows[order[b]].rect.y < snap.windows[order[b - 1]].rect.y; b--) {
            int t = order[b];
            order[b] = order[b - 1];
            order[b - 1] = t;
        }
    if (!n)
        return 0;
    int h[TEXTWIN_MAX], total = 8;
    for (int k = 0; k < n; k++) {
        h[k] = textwin_layout(&snap.windows[order[k]], (UiRect){0, 0, UI_W, UI_H}, TEXTWIN_MODAL).h;
        total += h[k] + 6;
    }
    UiRect card = {UI_W / 2 - 220, (UI_H - 16 - total) / 2, 440, total};
    if (card.y < 4)
        card.y = 4;
    canvas_dim(c, (UiRect){0, 0, UI_W, UI_H}, 112);
    ui_panel(c, card, UI_PANEL_MODAL);
    unsigned mask = 0;
    int y = card.y + 6;
    for (int k = 0; k < n; k++) {
        UiRect r = {card.x + 6, y, card.w - 12, h[k]};
        const TextWindow *w = &snap.windows[order[k]];
        textwin_draw(c, w, r, TEXTWIN_INLINE);
        drawn[ndrawn] = r;
        drawn_window[ndrawn++] = order[k];
        mask |= 1u << order[k];
        y += h[k] + 6;
        if (k + 1 < n)
            canvas_fill(c, (UiRect){card.x + 12, y - 4, card.w - 24, 1}, UI_RGBA(255, 255, 255, 48));
    }
    return mask;
}

/* The other Obj windows: dialogue bottom-centre, the rest as modals
 * (the view_story arrangement). SKIP is one already drawn. */
static void draw_windows(Canvas *c, unsigned skip)
{
    UiRect area = {0, 0, UI_W, UI_H - 16};
    for (int i = 0; i < snap.window_count; i++) {
        const TextWindow *w = &snap.windows[i];
        if ((skip >> i & 1) || !w->draw_enabled || w->row_count == 0)
            continue;
        int style = window_style(w);
        textwin_draw(c, w, area, style);
        drawn[ndrawn] = textwin_layout(w, area, style);
        drawn_window[ndrawn++] = i;
    }
}

/* Whether a dialogue window is up (it takes the bottom of the screen). */
static int dialogue_shown(void)
{
    for (int i = 0; i < snap.window_count; i++)
        if (snap.windows[i].draw_enabled && snap.windows[i].row_count && window_style(&snap.windows[i]) == TEXTWIN_DIALOGUE)
            return 1;
    return 0;
}

/* The gil window over a gil-cost list (UiWindow_GetOrCreateNumericWindow
 * from BattleMenuChoiceRuntime.c:548-554): the party's gil above the list. */
static void draw_gil(Canvas *c)
{
    UiRect r = {right_box.x + 48, (list_box.h ? list_box.y : right_box.y) - 26, right_box.w - 48, 22};
    ui_panel(c, r, UI_PANEL_DARK);
    label(c, (UiRect){r.x + 10, r.y + 3, 80, 16}, M_GIL, UI_LEFT, UI_INK_HEADER);
    ui_number(c, (UiRect){r.x + 10, r.y + 3, r.w - 20, 16}, snap.gil, UI_RIGHT, UI_INK);
}

/* An EXP card: the unit's picture, name, level (old -> new on a level
 * up), the EXP gained and the bonus. */
static void result_card(Canvas *c, UiRect box, const BattleResultCard *card)
{
    const BattleUnit *u = &card->unit;
    ui_panel(c, box, card->levels ? UI_PANEL_SHOP : UI_PANEL_INFO);
    canvas_fill(c, (UiRect){box.x + 4, box.y + 3, box.w - 8, 2}, side_colour(u));
    UiImage img;
    if (u->atl >= 0 && art_unit_image(u->atl, 0, &img) == 0)
        canvas_blit(c, box, box.x + 6, box.y + (box.h - img.h) / 2, &img, (UiRect){0, 0, img.w, img.h});
    int x = box.x + 44, w = box.w - 52, y = box.y + 7;
    unit_name(c, (UiRect){x, y, w, 16}, u, UI_LEFT, UI_INK);
    if (card->mvp)
        ui_ascii(c, (UiRect){x, y, w, 16}, ui_string(S_MVP), UI_RIGHT, UI_INK_HOT);
    y += 17;
    char s[32];
    if (card->levels) {
        snprintf(s, sizeof s, "%s%d", ui_string(S_LV), u->level - card->levels);
        int lw = ui_ascii(c, (UiRect){x, y, w, 16}, s, UI_LEFT, UI_INK_DIM);
        /* an arrow: a small right-pointing triangle */
        for (int i = 0; i < 4; i++)
            canvas_fill(c, (UiRect){x + lw + 5 + i, y + 4 + i, 1, 8 - 2 * i}, UI_RGBA(255, 210, 120, 255));
        snprintf(s, sizeof s, "%s%d", ui_string(S_LV), u->level);
        int nw = ui_ascii(c, (UiRect){x + lw + 13, y, w - lw - 13, 16}, s, UI_LEFT, UI_INK_HOT);
        ui_ascii(c, (UiRect){x + lw + 13 + nw + 8, y, w - lw - 21 - nw, 16}, ui_string(S_LEVEL_UP), UI_LEFT, UI_INK_ACCENT);
    } else {
        snprintf(s, sizeof s, "%s%d", ui_string(S_LV), u->level);
        ui_ascii(c, (UiRect){x, y, w, 16}, s, UI_LEFT, UI_INK_HEADER);
    }
    y += 16;
    snprintf(s, sizeof s, "%s +%d", ui_string(S_EXP), card->gain);
    ui_ascii(c, (UiRect){x, y, w / 2, 16}, s, UI_LEFT, UI_INK);
    if (card->bonus_shown) {
        snprintf(s, sizeof s, "%s +%d", ui_string(S_BONUS), card->bonus);
        ui_ascii(c, (UiRect){x + w / 2, y, w - w / 2, 16}, s, UI_LEFT, UI_INK_ACCENT);
    }
}

/* The results sheet, centred: the EXP cards two by three, or the loot. */
/* also the map's dispatch EXP cards (view_travel.c, read_battle.h) */
void battle_draw_results(Canvas *c, const BattleResults *r, UiRect *sheet)
{
    canvas_dim(c, (UiRect){0, 0, UI_W, UI_H}, 112);
    if (r->loot_count) {
        int h = 36 + 22 * r->loot_count + 8;
        *sheet = (UiRect){UI_W / 2 - 150, (UI_H - h) / 2, 300, h};
        ui_panel(c, *sheet, UI_PANEL_MODAL);
        label(c, (UiRect){sheet->x + 16, sheet->y + 8, sheet->w - 32, 16}, MSG_REWARD, UI_LEFT, UI_INK_HEADER);
        canvas_fill(c, (UiRect){sheet->x + 12, sheet->y + 28, sheet->w - 24, 1}, UI_RGBA(255, 255, 255, 64));
        for (int i = 0; i < r->loot_rows; i++) {
            int y = sheet->y + 36 + 22 * i;
            UiImage icon;
            if (art_item_icon(r->loot[i], &icon) == 0)
                canvas_blit(c, *sheet, sheet->x + 20, y, &icon, (UiRect){0, 0, 16, 16});
            label(c, (UiRect){sheet->x + 44, y, sheet->w - 60, 16}, 11000 + r->loot[i], UI_LEFT, UI_INK);
        }
        return;
    }
    int rows = (r->card_count + 1) / 2;
    int cw = 260, ch = 60, gap = 8;
    int w = 2 * cw + gap + 24, h = 34 + rows * (ch + gap) + 8;
    *sheet = (UiRect){(UI_W - w) / 2, (UI_H - 16 - h) / 2, w, h};
    ui_panel(c, *sheet, UI_PANEL_DARK);
    ui_ascii(c, (UiRect){sheet->x + 16, sheet->y + 8, w - 32, 16}, ui_string(S_EXP), UI_LEFT, UI_INK_HEADER);
    for (int i = 0; i < r->card_count; i++) {
        UiRect box = {sheet->x + 12 + (i % 2) * (cw + gap), sheet->y + 32 + (i / 2) * (ch + gap), cw, ch};
        result_card(c, box, &r->cards[i]);
    }
}

static void draw_results(Canvas *c) { battle_draw_results(c, &snap.results, &sheet_hit); }

/* The facing pick: the four d-pad directions as buttons, centre-bottom
 * (each presses its direction; the game turns the unit). */
static const unsigned int facing_keys[4] = {KEY_LEFT, KEY_UP, KEY_DOWN, KEY_RIGHT};

static void draw_facing(Canvas *c)
{
    UiRect box = {UI_W / 2 - 80, help_box.y + 4, 160, 32};
    ui_panel(c, box, UI_PANEL_DARK);
    ui_ascii(c, (UiRect){box.x + 8, box.y + 8, 56, 16}, ui_string(S_FACING), UI_LEFT, UI_INK_HEADER);
    for (int i = 0; i < 4; i++) {
        facing_hits[i] = (UiRect){box.x + 68 + i * 22, box.y + 6, 20, 20};
        UiRect r = facing_hits[i];
        ui_bar(c, r, UI_RGBA(40, 36, 48, 220));
        /* an arrow toward its d-pad direction: rows (up/down) or columns
         * (left/right) narrowing to the tip */
        unsigned int ink = UI_RGBA(255, 210, 120, 255);
        int cx = r.x + r.w / 2, cy = r.y + r.h / 2;
        for (int k = 0; k < 6; k++) {
            int len = 2 * k + 1;
            if (facing_keys[i] == KEY_UP)
                canvas_fill(c, (UiRect){cx - k, cy - 3 + k, len, 1}, ink);
            else if (facing_keys[i] == KEY_DOWN)
                canvas_fill(c, (UiRect){cx - k, cy + 2 - k, len, 1}, ink);
            else if (facing_keys[i] == KEY_LEFT)
                canvas_fill(c, (UiRect){cx - 3 + k, cy - k, 1, len}, ink);
            else
                canvas_fill(c, (UiRect){cx + 2 - k, cy - k, 1, len}, ink);
        }
    }
}

static void build(const SceneState *scene, Canvas *c, ViewFrame *frame)
{
    (void)scene;
    steer();
    steer_pick();
    roster_shown = 0;
    frame->backdrop_3d = 1;
    frame->backdrop = UI_RGBA(8, 10, 14, 255);
    nhints = 0;
    ndrawn = 0;
    confirm_hit = back_hit = list_box = list_rows = sheet_hit = (UiRect){0, 0, 0, 0};
    cards_hit[0] = cards_hit[1] = (UiRect){0, 0, 0, 0};
    for (int i = 0; i < 4; i++)
        facing_hits[i] = (UiRect){0, 0, 0, 0};
    dialogue_up = 0;
    if (snap.game_layer) {
        /* the game's UI layer is in the picture (its windows, banners and
         * art): only the objective and the turn order over it */
        frame->keep_ui = 1;
        frame->keep_2d = 1;   /* as view_scene: art may sit on engine A's 2D layers */
        textwin_steer_cancel();
        draw_mission_and_pair(c);
        draw_order(c);
        return;
    }
    static TextWindows others;
    others.count = snap.window_count;
    memcpy(others.w, snap.windows, sizeof *others.w * (size_t)snap.window_count);
    textwin_steer(&others);
    draw_mission_and_pair(c);
    if (snap.sub == BATTLE_DEPLOY)
        draw_roster(c);
    else
        draw_order(c);
    dialogue_up = dialogue_shown();
    int over = snap.sub == BATTLE_RESULTS || snap.sequence == BATTLE_SEQ_LAW;
    /* the bottom cards give way to dialogue, the results and the law card */
    if (snap.actor_valid && !dialogue_up && !over) {
        unit_card(c, actor_box, &snap.actor, 0);
        cards_hit[0] = actor_box;
    }
    if (!over)
        draw_height(c);
    int right_card = snap.target_valid && !dialogue_up && !over &&
        (snap.sub == BATTLE_TILE || snap.sub == BATTLE_CONFIRM || snap.sub == BATTLE_WATCH || snap.sub == BATTLE_FREE ||
         snap.sub == BATTLE_DEPLOY);
    if (right_card) {
        unit_card(c, right_box, &snap.target, 1);
        cards_hit[1] = right_box;
    }
    switch (snap.sub) {
    case BATTLE_MENU:
        draw_menu(c);
        if (snap.help_open && snap.window_count == 1) {
            add_hint(UI_GLYPH_Y, KEY_Y, MSG_HELP, NULL); /* Y closes it */
            break;
        }
        if (!snap.menu_live || snap.window_count)
            break; /* opening or closing, or under a window: nothing takes input */
        add_hint(UI_GLYPH_DPAD_DOWN, KEY_DOWN, 0, ui_string(S_SELECT));
        if (snap.config_enabled)
            add_hint(UI_GLYPH_X, KEY_X, MSG_CONFIG, NULL);
        add_hint(UI_GLYPH_Y, KEY_Y, MSG_HELP, NULL);
        if (snap.can_cancel)
            add_hint(UI_GLYPH_B, KEY_B, MSG_CANCEL, NULL);
        add_hint(UI_GLYPH_A, KEY_A, 0, ui_string(S_CONFIRM));
        break;
    case BATTLE_TILE:
        if (snap.tile_ability > 0)
            draw_help(c, MSG_ABILITY_HELP + snap.tile_ability);
        if (snap.banner.kind >= 0)
            draw_banner(c, (UiRect){help_box.x, help_rect(snap.tile_ability > 0 ? MSG_ABILITY_HELP + snap.tile_ability : 0).y - 28,
                                    help_box.w, 24});
        else if (snap.tile_ability == 0)
            draw_chip(c, (UiRect){help_box.x, help_box.y + 16, help_box.w, 24}, MSG_MOVE);
        add_hint(UI_GLYPH_DPAD_RIGHT, KEY_RIGHT, 0, ui_string(S_CURSOR));
        add_hint(UI_GLYPH_L, KEY_L, 0, ui_string(S_UNITS));
        add_hint(UI_GLYPH_B, KEY_B, MSG_CANCEL, NULL);
        add_hint(UI_GLYPH_A, KEY_A, 0, ui_string(S_CONFIRM));
        break;
    case BATTLE_CONFIRM:
        draw_forecast(c);
        add_hint(UI_GLYPH_R, KEY_R, 0, ui_string(S_TARGET));
        if (snap.can_back)
            add_hint(UI_GLYPH_B, KEY_B, MSG_BACK, NULL);
        add_hint(UI_GLYPH_A, KEY_A, 0, ui_string(S_CONFIRM));
        break;
    case BATTLE_WATCH:
        if (snap.forecast_shown && !dialogue_up)
            draw_forecast(c);
        else if (snap.banner.kind >= 0 && !dialogue_up)
            draw_banner(c, (UiRect){help_box.x, help_box.y + 8, help_box.w, 24});
        break;
    case BATTLE_FACING:
        draw_facing(c);
        if (snap.facing_cancel)
            add_hint(UI_GLYPH_B, KEY_B, MSG_CANCEL, NULL);
        add_hint(UI_GLYPH_A, KEY_A, 0, ui_string(S_CONFIRM));
        break;
    case BATTLE_FREE:
        if (!snap.window_count)
            add_hint(UI_GLYPH_DPAD_RIGHT, KEY_RIGHT, 0, ui_string(S_CURSOR));
        break;
    case BATTLE_DEPLOY:
        if (snap.window_count)
            break; /* a prompt or a tutorial line has the input */
        add_hint(UI_GLYPH_DPAD_RIGHT, KEY_RIGHT, 0, ui_string(S_CURSOR));
        add_hint(UI_GLYPH_L, KEY_L, 0, ui_string(S_UNITS));
        /* the panels as hints, A last as in the other states */
        static const unsigned int order[] = {KEY_B, KEY_R, KEY_Y, KEY_X, KEY_A};
        for (unsigned k = 0; k < sizeof order / sizeof *order; k++)
            for (int i = 0; i < snap.panel_count; i++) {
                UiGlyph glyph = UI_GLYPH_A;
                int key = snap.panel_live[i] ? panel_key(snap.panel_message[i], &glyph) : 0;
                if (key && (unsigned)key == order[k])
                    add_hint(glyph, (unsigned)key, snap.panel_message[i], NULL);
            }
        break;
    case BATTLE_RESULTS:
        draw_results(c);
        if (snap.results.live && !snap.window_count)
            add_hint(UI_GLYPH_A, KEY_A, 0, ui_string(S_OK));
        break;
    default:
        break;
    }
    if (snap.gil_shown)
        draw_gil(c);
    /* the start and clear banners; the timed battle start is the game's
     * effect art in the widened picture (not redrawn) */
    int banner = snap.sequence_shown && (snap.sequence == BATTLE_SEQ_START_BANNER || snap.sequence == BATTLE_SEQ_CLEAR);
    if (banner && snap.sequence == BATTLE_SEQ_START_BANNER && snap.banner_objective_length)
        draw_start_banner(c);
    else if (banner && snap.sequence == BATTLE_SEQ_CLEAR)
        draw_clear(c);
    if (banner && snap.sequence_waits && !snap.window_count)
        add_hint(UI_GLYPH_A, KEY_A, 0, ui_string(S_OK));
    unsigned skip = 0;
    if (snap.sequence == BATTLE_SEQ_LAW) {
        int i = draw_law_card(c);
        skip = i >= 0 ? 1u << i : 0;
    } else if (snap.sequence == BATTLE_SEQ_PRIVILEGE)
        skip = draw_privilege_card(c);
    draw_windows(c, skip);
    int waiting = 0, choosing = 0;
    for (int i = 0; i < snap.window_count; i++) {
        waiting |= snap.windows[i].waits_a;
        choosing |= snap.windows[i].choosing;
    }
    if (choosing)
        add_hint(UI_GLYPH_DPAD_UP, KEY_UP, 0, ui_string(S_CHOOSE));
    if (waiting || choosing)
        add_hint(UI_GLYPH_A, KEY_A, 0, ui_string(S_OK));
    if (nhints)
        ui_hint_bar(c, hints, nhints, hint_hits);
    /* FFTA2_UI_TRACE: where the clickable parts are (writing pointer tests) */
    static UiRect traced;
    if (getenv("FFTA2_UI_TRACE") && (list_rows.y != traced.y || list_rows.h != traced.h || confirm_hit.y != traced.x)) {
        traced = (UiRect){confirm_hit.y, list_rows.y, 0, list_rows.h};
        fprintf(stderr, "battle: list rows %d,%d %dx%d; confirm %d,%d back %d,%d;", list_rows.x, list_rows.y,
                list_rows.w, list_rows.h, confirm_hit.x, confirm_hit.y, back_hit.x, back_hit.y);
        for (int i = 0; i < nhints; i++)
            fprintf(stderr, " hint %d at %d-%d", i, hint_hits[i].x, hint_hits[i].x + hint_hits[i].w);
        fprintf(stderr, "\n");
    }
}

/* A click on the battlefield as a tap at the DS pixel under it, when
 * engine A (the widened picture) is the touch screen: the wide render is
 * the canvas at RASTER_WIDE_WIDTH / UI_W, its DS columns start at the
 * margin, RASTER_WIDE_SCALE render pixels per DS pixel (view_scene.c). */
static int tap_battlefield(const SceneState *scene, const UiEvent *e)
{
    if (scene->top_engine == 0)
        return 0;
    float wx = e->x * RASTER_WIDE_WIDTH / UI_W, wy = e->y * RASTER_WIDE_HEIGHT / UI_H;
    int x = (int)((wx - (RASTER_WIDE_WIDTH - 256 * RASTER_WIDE_SCALE) / 2) / RASTER_WIDE_SCALE);
    int y = (int)(wy / RASTER_WIDE_SCALE);
    if (x < 0 || x >= 256 || y < 0 || y >= 192)
        return 0;
    if (!ui_input_pending())
        ui_inject_touch(x, y, 4);
    return 1;
}

static int input(const SceneState *scene, const UiEvent *e)
{
    if (e->kind != UI_POINTER_DOWN)
        return 0;
    /* the game's own UI is in the picture: its touch areas are where they show */
    if (snap.game_layer)
        return tap_battlefield(scene, e);
    for (int i = 0; i < nhints; i++)
        if (ui_hit(hint_hits[i], e->x, e->y)) {
            if (!ui_input_pending())
                press(hints[i].keys);
            return 1;
        }
    for (int i = ndrawn - 1; i >= 0; i--)
        if (textwin_pointer(&snap.windows[drawn_window[i]], drawn[i], e->x, e->y))
            return 1;
    /* a click anywhere advances a page that waits for A, as a tap does */
    for (int i = 0; i < ndrawn; i++)
        if (snap.windows[drawn_window[i]].waits_a) {
            if (!ui_input_pending())
                press(KEY_A);
            return 1;
        }
    /* a banner waiting for A takes a tap too (UiSequence_ProcessCommands.c case 6) */
    if (snap.sequence_shown && snap.sequence_waits && !snap.window_count &&
        (snap.sequence == BATTLE_SEQ_START_BANNER || snap.sequence == BATTLE_SEQ_CLEAR)) {
        if (!ui_input_pending())
            press(KEY_A);
        return 1;
    }
    if (snap.sub == BATTLE_FACING)
        for (int i = 0; i < 4; i++)
            if (ui_hit(facing_hits[i], e->x, e->y)) {
                if (!ui_input_pending())
                    press(facing_keys[i]);
                return 1;
            }
    if (snap.sub == BATTLE_DEPLOY && !snap.window_count)
        for (int k = 0; k < roster_shown; k++)
            if (ui_hit(roster_hits[k], e->x, e->y)) {
                pick.active = 1;
                pick.index = roster_index[k];
                pick.presses = 0;
                steer_pick();
                return 1;
            }
    if (snap.sub == BATTLE_RESULTS) {
        /* the sheet closes on A or a tap (UiWindow_UpdateItemRewardList.c:74-79) */
        if (snap.results.live && !ui_input_pending())
            press(KEY_A);
        return 1;
    }
    if (snap.sub == BATTLE_CONFIRM) {
        if (ui_hit(confirm_hit, e->x, e->y)) {
            if (!ui_input_pending())
                press(KEY_A);
            return 1;
        }
        if (ui_hit(back_hit, e->x, e->y)) {
            if (!ui_input_pending())
                press(KEY_B);
            return 1;
        }
    }
    if (snap.sub == BATTLE_MENU && snap.menu_live && ui_hit(list_rows, e->x, e->y)) {
        int row = list_first + (int)(e->y - list_rows.y) / ROW_H;
        if (row < snap.list.choice_count) {
            target.active = 1;
            target.window = snap.list.id;
            target.row = row;
            target.presses = 0;
            steer();
        }
        return 1;
    }
    if (snap.sub == BATTLE_MENU && ui_hit(list_box, e->x, e->y))
        return 1;
    if (ui_hit(cards_hit[0], e->x, e->y) || ui_hit(cards_hit[1], e->x, e->y))
        return 1;
    /* the battlefield: a tap where it shows, for the cursor's tile (the
     * game steps the cursor toward it and takes a tap on the cursor as A,
     * MapCursor_HandleTileInput.c:60-99, Battle_ApplyTouchConfirmCancel.c:28-34) */
    if (snap.sub == BATTLE_TILE || snap.sub == BATTLE_FREE || snap.sub == BATTLE_FACING || snap.sub == BATTLE_DEPLOY)
        return tap_battlefield(scene, e);
    return 0;
}

const View view_battle = {"battle", match, build, input};
