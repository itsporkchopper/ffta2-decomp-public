#include "settings.h"

#include <stdio.h>
#include <string.h>

#include "font.h"
#include "strings.h"
#include "text.h"
#include "widgets.h"

/* What each option does, after its paragraph in docs/native/README.md
 * ("Optional gameplay rules"; line numbers there). The .def has labels
 * only (codex-gameplay-qol owns it). */
static const char *const descriptions[GAMEPLAY_OPTION_COUNT] = {
    [GAMEPLAY_player_initiative_ties] = /* :46-49 */
        "A unit you control acts first when it ties another unit for readiness.",
    [GAMEPLAY_protect_limited_stock] = /* :51-53 */
        "Blocks selling equipment marked as limited stock. Every copy is protected.",
    [GAMEPLAY_protect_ready_bazaar_loot] = /* :55-58 */
        "Keeps loot for an available Bazaar recipe whose ingredients you own. Select and A sells anyway.",
    [GAMEPLAY_protect_rare_consumable_sales] = /* :60-62 */
        "Protects consumables no Shop stocks from sale. Hold Select and press A to sell anyway.",
    [GAMEPLAY_protect_unlisted_equipment_sales] = /* :64-66 */
        "Protects equipment the Shop does not sell right now. Hold Select and press A to sell anyway.",
    [GAMEPLAY_shop_consumable_top_up] = /* :68-70 */
        "Select while buying a listed consumable sets the quantity that brings you up to 10.",
    [GAMEPLAY_double_ap] = /* :72-73 */
        "Doubles the base AP quests give for equipment abilities. Clan bonuses are added after.",
    [GAMEPLAY_continue_ap_training] = /* :75-77 */
        "Keeps earning AP toward a partly learned ability after a job change, with the gear equipped.",
    [GAMEPLAY_protect_dispatched_units] = /* :79-81 */
        "A unit on a dispatch cannot be dismissed or replaced until the dispatch ends.",
    [GAMEPLAY_protect_training_units] = /* :83-85 */
        "Disables Dismiss for a unit with AP toward an ability it has not mastered.",
    [GAMEPLAY_longer_quest_deadlines] = /* :91-93 */
        "Timed regular quests get five more days when you accept them.",
    [GAMEPLAY_longer_quest_offers] = /* :95-98 */
        "New timed regular quests stay on offer for five more days.",
    [GAMEPLAY_shorter_quest_retries] = /* :100-102 */
        "Halves the wait before a timed quest that ended is posted again (at most ten days less).",
    [GAMEPLAY_preserve_optimize_abilities] = /* :104-106 */
        "Optimize keeps your reaction and support abilities when the new gear still grants them.",
    [GAMEPLAY_optimize_for_ability_training] = /* :108-112 */
        "Optimize prefers gear that teaches an ability in progress. Hold Select for the usual ranking.",
    [GAMEPLAY_find_training_gear] = /* :114-117 */
        "Select in the Party equipment list previews the next item that teaches an ability in progress.",
    [GAMEPLAY_swap_job_ability_sets] = /* :119-122 */
        "Changing to your secondary job keeps the outgoing job as the secondary ability set.",
    [GAMEPLAY_auto_advance_battle_banner] = /* :124-126 */
        "The battle-start banner closes itself after 45 frames. A and B still close it sooner.",
    [GAMEPLAY_prioritize_unowned_auction_prizes] = /* :128-130 */
        "Auction lots and sweep prizes favor equipment you do not own yet.",
    [GAMEPLAY_shorter_dispatches] = /* :132-134 */
        "New dispatches take half as many days (rounded up). Dispatches underway are unchanged.",
    [GAMEPLAY_suggest_dispatch_lead] = /* :136-139 */
        "Select on a Pub dispatch with an empty lead slot highlights a suggested lead.",
    [GAMEPLAY_accurate_dispatch_scoring] = /* :141-143 */
        "Dispatch evaluations use the original lead and member scores.",
    [GAMEPLAY_guard_friendly_basic_attacks] = /* :145-147 */
        "Blocks aiming a one-tile Attack at your own side. Hold Select and press A to attack anyway.",
    [GAMEPLAY_protect_last_rare_consumable] = /* :149-152 */
        "Guards the last copy of a consumable no Shop stocks. Hold Select and press A to use it.",
    [GAMEPLAY_restore_target_cursor] = /* :154-156 */
        "Cancelling a free-tile target preview puts the cursor back on the tile you aimed at.",
    [GAMEPLAY_snap_battle_cursor_to_unit] = /* :162-163 */
        "Y returns the cursor to the active unit while you choose a Move or ability tile.",
    [GAMEPLAY_cycle_attack_targets] = /* :165-168 */
        "Select moves the cursor between enemies in range while you aim a basic Attack.",
    [GAMEPLAY_cycle_unplaced_deployment_units] = /* :170-172 */
        "Select highlights the next unit you can still place during deployment.",
    [GAMEPLAY_face_nearest_enemy] = /* :158-160 */
        "Y while choosing a facing after Wait turns the unit toward the nearest enemy.",
    [GAMEPLAY_faster_battle_animations] = /* :30-31 */
        "Speeds up battle action sprites between their animation cues.",
    [GAMEPLAY_fast_text] = /* :31-33 */
        "Shows text at once even when the save uses Slow text.",
    [GAMEPLAY_skip_cutscenes] = /* :35-37 */
        "Hold Start to fast-forward story scenes. Choices still need input.",
    [GAMEPLAY_remember_cursor] = /* :39-41 */
        "Reopening Move in the same turn starts on the last legal tile. Act stays highlighted.",
    [GAMEPLAY_remember_party_unit] = /* :87-89 */
        "Party from the World Map reopens on the unit you last selected.",
};

/* Tab names in gameplay_overlay.m's order (the GameplayOptionGroup order). */
static const UiString group_names[GAMEPLAY_GROUP_COUNT] = {
    S_GROUP_PRESENTATION, S_GROUP_BATTLE, S_GROUP_PARTY, S_GROUP_QUESTS, S_GROUP_SHOPS,
};

enum { ROW_H = 18, GROUP_H = 20, VISIBLE_ROWS = 10, HINTS = 4 };
static const UiRect nav = {8, 24, 144, 232}, subject = {160, 24, 472, 232}, detail = {8, 262, 624, 76};

static struct {
    int open, closing, group, row, top, status;
    SettingsStore store;
} st;
static UiRect group_hits[GAMEPLAY_GROUP_COUNT], row_hits[VISIBLE_ROWS], hint_hits[HINTS];
static const UiHint hints[HINTS] = {
    {UI_GLYPH_L, 1u << 9, 0, NULL}, {UI_GLYPH_R, 1u << 8, 0, NULL},
    {UI_GLYPH_A, 1u << 0, 0, NULL}, {UI_GLYPH_B, 1u << 1, 0, NULL},
};

const char *settings_description(unsigned id)
{
    return id < GAMEPLAY_OPTION_COUNT && descriptions[id] ? descriptions[id] : "";
}

int settings_rows(int group)
{
    int n = 0;
    for (unsigned id = 0; id < GAMEPLAY_OPTION_COUNT; id++)
        n += (int)gameplay_options[id].group == group;
    return n;
}

int settings_option(int group, int row)
{
    for (unsigned id = 0; id < GAMEPLAY_OPTION_COUNT; id++)
        if ((int)gameplay_options[id].group == group && row-- == 0)
            return (int)id;
    return -1;
}

/* As the panel shows it: the saved preference over the build default,
 * without this launch's switches (gameplay_overlay.m, "saved"). */
int settings_saved_on(unsigned id)
{
    GameplayOptions saved = gameplay_resolve_options(st.store.saved, (GameplayOverrides){0});
    return id < GAMEPLAY_OPTION_COUNT && (saved & gameplay_option_bit(id)) != 0;
}

int settings_group(void) { return st.group; }
int settings_row(void) { return st.row; }
int settings_status(void) { return st.status; }
int settings_is_open(void) { return st.open; }
int settings_should_close(void) { return st.closing; }

void settings_open(const SettingsStore *store)
{
    memset(&st, 0, sizeof st);
    st.open = 1;
    if (store)
        st.store = *store;
}

void settings_close(void) { st.open = 0, st.closing = 0; }

static void focus(int group, int row)
{
    int rows = settings_rows(group);
    st.group = group;
    st.row = rows ? (row % rows + rows) % rows : 0;
    if (st.row < st.top)
        st.top = st.row;
    if (st.row >= st.top + VISIBLE_ROWS)
        st.top = st.row - VISIBLE_ROWS + 1;
}

static void step_group(int by)
{
    st.top = 0;
    focus(((st.group + by) % GAMEPLAY_GROUP_COUNT + GAMEPLAY_GROUP_COUNT) % GAMEPLAY_GROUP_COUNT, 0);
}

/* Toggle the focused option through the store, as the panel's checkbox
 * does: on failure the shown state stays the saved one. */
static void toggle(void)
{
    int id = settings_option(st.group, st.row);
    if (id < 0)
        return;
    int enabled = !settings_saved_on((unsigned)id);
    if (!st.store.save || st.store.save(st.store.context, (unsigned)id, enabled) != 0) {
        st.status = SETTINGS_STATUS_FAILED;
        return;
    }
    GameplayOptions bit = gameplay_option_bit((unsigned)id);
    st.store.saved.specified |= bit;
    st.store.saved.values = enabled ? st.store.saved.values | bit : st.store.saved.values & ~bit;
    st.status = SETTINGS_STATUS_SAVED;
}

static void press(unsigned int keys)
{
    if (keys & 1u << 6) focus(st.group, st.row - 1);           /* Up */
    if (keys & 1u << 7) focus(st.group, st.row + 1);           /* Down */
    if (keys & (1u << 5 | 1u << 9)) step_group(-1);            /* Left, L */
    if (keys & (1u << 4 | 1u << 8)) step_group(1);             /* Right, R */
    if (keys & 1u << 0) toggle();                              /* A */
    if (keys & 1u << 1) st.closing = 1;                        /* B */
}

int settings_input(const UiEvent *e)
{
    if (!st.open || !e)
        return 0;
    if (e->kind == UI_KEYS) {
        press(e->keys);
        return 1;
    }
    if (e->kind == UI_POINTER_UP)
        return 1;
    int down = e->kind == UI_POINTER_DOWN;
    for (int i = 0; i < VISIBLE_ROWS; i++)
        if (row_hits[i].w && ui_hit(row_hits[i], e->x, e->y)) {
            focus(st.group, st.top + i);
            if (down)
                toggle();
            return 1;
        }
    if (!down)
        return 1;
    for (int g = 0; g < GAMEPLAY_GROUP_COUNT; g++)
        if (ui_hit(group_hits[g], e->x, e->y)) {
            if (g != st.group) {
                st.top = 0;
                focus(g, 0);
            }
            return 1;
        }
    for (int i = 0; i < HINTS; i++)
        if (hint_hits[i].w && ui_hit(hint_hits[i], e->x, e->y)) {
            press(hints[i].keys);
            return 1;
        }
    return 1;
}

/* ASCII wrapped onto lines of R's width, at most MAX_LINES 16 pixels apart. */
static void wrapped(Canvas *c, UiRect r, const char *ascii, int max_lines, int ink)
{
    char line[160];
    const char *p = ascii;
    for (int n = 0; *p && n < max_lines; n++) {
        int len = 0, fit = 0;
        while (p[len]) {
            int end = len;
            while (p[end] && p[end] != ' ')
                end++;
            if (end >= (int)sizeof line)
                break;
            memcpy(line, p, (size_t)end);
            line[end] = 0;
            unsigned char b[200];
            int bytes = text_encode_ascii(line, b, sizeof b);
            if (fit && (bytes < 0 || font_measure(b, bytes) > r.w))
                break;
            fit = end;
            len = p[end] ? end + 1 : end;
        }
        if (!fit)
            fit = len ? len : (int)strlen(p);
        if (fit >= (int)sizeof line)
            fit = (int)sizeof line - 1;
        memcpy(line, p, (size_t)fit);
        line[fit] = 0;
        ui_ascii(c, (UiRect){r.x, r.y + 16 * n, r.w, 16}, line, UI_LEFT, ink);
        p += fit;
        while (*p == ' ')
            p++;
    }
}

void settings_build(Canvas *c, const Canvas *under)
{
    if (under)
        memcpy(c, under, sizeof *c);
    else
        canvas_clear(c, UI_RGBA(12, 10, 14, 255));
    canvas_dim(c, (UiRect){0, 0, UI_W, UI_H}, 150);
    /* the paused view shows only around the panels: under the translucent
     * skins and bands it would read as text */
    const unsigned int ground = UI_RGBA(12, 10, 14, 255);
    const UiRect solid[] = {{0, 0, UI_W, 17}, nav, subject, detail, {0, UI_H - 17, UI_W, 17}};
    for (unsigned int i = 0; i < sizeof solid / sizeof solid[0]; i++)
        canvas_fill(c, solid[i], ground);
    ui_status_strip(c, &(UiStatus){0, ui_string(S_GAMEPLAY_OPTIONS), -1});

    ui_panel(c, nav, UI_PANEL_SHOP);
    for (int g = 0; g < GAMEPLAY_GROUP_COUNT; g++) {
        UiRect r = {nav.x + 8, nav.y + 8 + g * GROUP_H, nav.w - 16, GROUP_H - 2};
        group_hits[g] = r;
        if (g == st.group)
            ui_bar(c, r, UI_RGBA(236, 120, 64, 220));
        ui_ascii(c, (UiRect){r.x + 4, r.y + 1, r.w - 32, 16}, ui_string(group_names[g]), UI_LEFT,
                 g == st.group ? UI_INK_HEADER : UI_INK);
        int on = 0;
        for (int row = 0; row < settings_rows(g); row++)
            on += settings_saved_on((unsigned)settings_option(g, row));
        ui_number(c, (UiRect){r.x + r.w - 28, r.y + 1, 24, 16}, on, UI_RIGHT, on ? UI_INK : UI_INK_DIM);
    }

    ui_panel(c, subject, UI_PANEL_INFO);
    ui_ascii(c, (UiRect){subject.x + 12, subject.y + 6, 300, 16}, ui_string(group_names[st.group]), UI_LEFT, UI_INK_HEADER);
    int rows = settings_rows(st.group);
    for (int i = 0; i < VISIBLE_ROWS; i++) {
        int row = st.top + i, id = settings_option(st.group, row);
        if (row >= rows || id < 0) {
            row_hits[i] = (UiRect){0};
            continue;
        }
        UiRect r = {subject.x + 8, subject.y + 26 + i * ROW_H, subject.w - 16, ROW_H - 1};
        row_hits[i] = r;
        if (row == st.row)
            ui_bar(c, r, UI_RGBA(236, 120, 64, 160));
        int on = settings_saved_on((unsigned)id);
        ui_ascii(c, (UiRect){r.x + 4, r.y + 1, r.w - 150, 16}, gameplay_options[id].label, UI_LEFT, UI_INK);
        GameplayOptions bit = gameplay_option_bit((unsigned)id);
        if (st.store.cli.specified & bit)
            ui_ascii(c, (UiRect){r.x + r.w - 150, r.y + 1, 108, 16},
                     ui_string(st.store.cli.values & bit ? S_CLI_ON : S_CLI_OFF), UI_RIGHT, UI_INK_DIM);
        UiRect pill = {r.x + r.w - 36, r.y + 2, 32, 14};
        canvas_fill(c, pill, on ? UI_RGBA(72, 152, 96, 255) : UI_RGBA(0, 0, 0, 128));
        ui_ascii(c, (UiRect){pill.x, pill.y - 1, pill.w, 16}, ui_string(on ? S_ON : S_OFF), UI_CENTER,
                 on ? UI_INK_HEADER : UI_INK_DIM);
    }
    if (st.top > 0)
        ui_glyph_ds(c, subject.x + subject.w - 24, subject.y + 6, UI_GLYPH_DPAD_UP);
    if (st.top + VISIBLE_ROWS < rows)
        ui_glyph_ds(c, subject.x + subject.w - 24, subject.y + subject.h - 20, UI_GLYPH_DPAD_DOWN);

    ui_panel(c, detail, UI_PANEL_DARK);
    int id = settings_option(st.group, st.row);
    if (id >= 0) {
        UiRect text = {detail.x + 12, detail.y + 4, detail.w - 24, 16};
        ui_ascii(c, text, gameplay_options[id].label, UI_LEFT, UI_INK_HEADER);
        char flag[80];
        snprintf(flag, sizeof flag, "--%s", gameplay_options[id].flag);
        ui_ascii(c, text, flag, UI_RIGHT, UI_INK_DIM);
        wrapped(c, (UiRect){text.x, text.y + 16, text.w, 32}, settings_description((unsigned)id), 2, UI_INK);
    }
    static const UiString status[] = {S_SETTINGS_IDLE, S_SETTINGS_SAVED, S_SETTINGS_FAILED};
    ui_ascii(c, (UiRect){detail.x + 12, detail.y + detail.h - 22, detail.w - 24, 16}, ui_string(status[st.status]),
             UI_LEFT, st.status == SETTINGS_STATUS_FAILED ? UI_INK_HOT : UI_INK_SOFT);

    UiHint bar[HINTS];
    memcpy(bar, hints, sizeof bar);
    bar[0].ascii = ui_string(S_PREVIOUS);
    bar[1].ascii = ui_string(S_NEXT);
    bar[2].ascii = ui_string(S_TOGGLE);
    bar[3].ascii = ui_string(S_CANCEL_SHORT);
    ui_hint_bar(c, bar, HINTS, hint_hits);
}
