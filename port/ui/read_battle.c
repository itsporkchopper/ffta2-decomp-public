#include "read_battle.h"

#include <string.h>

#include "ram.h"

/* Every address and field: docs/native/views/battle.md "RAM anchors". */
enum {
    BATTLE_CONTROL = 0x02129a74,   /* gBattleControl: +0 BattleContext* */
    SECONDARY = 0x02129aa0,        /* gSecondarySaveBlock: +0 control word, +4 battle slots */
    SLOTS = SECONDARY + 4, SLOT_SIZE = 0x48, SLOT_COUNT = 18,
    SELECTED_RECORD = SECONDARY + 0x138c + 0x12,   /* sceneLoadParameters.selectedMessageRecordIndex (u8) */
    MAIN_SAVE = 0x0212b0a0,        /* gMainSaveBlock */
    ENTERED_NAME_0 = MAIN_SAVE + 0x2c, ENTERED_NAME_1 = MAIN_SAVE + 0x18,   /* SaveMetadata name entry texts */
    PRIVILEGE_INDEX = MAIN_SAVE + 0x44,
    LAW_INDEX = 0x0212d9a6,        /* byte var 0x172 */
    EVENT_RESOURCES = 0x0212ef38,  /* gEventResources: +0x14 ev_msg table (-1 none) */
    MAP_CURSOR = 0x0212f014,       /* gMapCursorCoreState: +0 mode, +3 suspended, +4 enabled, +6/+8 tile */
    SUB_DISPLAY = 0x02130174,      /* gMenuGraphicsSubDisplayTransitionOffsetX: [10] shared setup requested */
    SUB_TEXT = 0x0211d2ac,         /* {privilege, -, law, message line} TextObject ids */
    FACE_WINDOWS = 0x02131690,     /* gUiWindowSharedUnitFaceTextWindowsStorage[2][2] */
    HOST = 0x021310fc,             /* gBattleMenuChoiceHost */
    RESULT = 0x0213110c,           /* gBattleMenuChoiceResult */
    RETAINED = 0x02131104,         /* gBattleMenuRetainedChoiceState: +0 ability, +4 root ability */
    UWIN = 0x021298b0,             /* unit window descriptors, 2 x 0x10 */
    UI_WINDOWS = 0x02131644,       /* gUiWindows */
    TEXT_PANELS = UI_WINDOWS + 0x14, TEXT_REQUESTS = UI_WINDOWS + 0x1c, FORECAST = UI_WINDOWS + 0x20,
    HIT_REGISTRY = 0x02131178, CONFIRM_HITS = 0x02131198,
    HELP_WINDOW = 0x0211e0f4,
    SCENE_TASK_PARTY = 0x0212ee70, SCENE_TASK_CONFIG = 0x0212ee74,
    OBJ_MANAGER = 0x021299e8,
    MSG_CANCEL_PANEL = 0x23de,
    GIL = MAIN_SAVE + 0x265c,      /* SaveMainBlock gil (include/save_data.h) */
    /* gUiWindows slots (battle.md WINSLOTS) */
    WIN_QUEST_TITLE = UI_WINDOWS, WIN_UNIT_SUMMARY = UI_WINDOWS + 8, WIN_GAME_OVER = UI_WINDOWS + 0x2c,
    WIN_CLEAR = UI_WINDOWS + 0x30, WIN_PRIVILEGE = UI_WINDOWS + 0x38, WIN_LAW = UI_WINDOWS + 0x3c,
    WIN_START_BANNER = UI_WINDOWS + 0x40, WIN_TIMED_START = UI_WINDOWS + 0x34,
    GROWTH = 0x02131ce8,           /* gUiWindowEntryUnitGrowthResultsFlowObject */
    /* the sub display's unit strip (include/menu_graphics_unit_strip_storage.h,
     * gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix 0x02130510): subDisplayState,
     * requestedUnit (gMenuGraphicsSubDisplayTransitionOffsetX +0x14, +0x54),
     * centre slot unit, strip state, display mode (1 = deployment), the
     * collected units, their marked flags and count */
    SUB_DISPLAY_STATE = 0x02130188, STRIP_REQUESTED_UNIT = 0x021301c8, STRIP_CENTRE_UNIT = 0x021305d0,
    STRIP_STATE = 0x021306c0, STRIP_DISPLAY_MODE = 0x02130be6, STRIP_UNITS = 0x02130c04,
    STRIP_MARKS = 0x02130c64, STRIP_COUNT = 0x02130c7c,
    UI_REGISTRY = 0x02130fc8, UI_ROOTS = 0x1c,
};

/* The UiObj roots a designed battle state may show: the battle's shared
 * hosts (face windows, text requests), the unit face windows, the height
 * window, the command menu, the forecast and the ability-name request. */
enum {
    H_SHARED_TEXTURE = 0x020dd464,   /* UiWindow_HandleSharedTextureHostMessage */
    H_TEXT_REQUEST_HOST = 0x020de3a4, /* UiWindow_HandleAlternatingTextRequestHostMessage */
    H_FACE = 0x020ddc10,             /* UiWindow_HandleUnitFaceTextMessage */
    H_HEIGHT = 0x020de4e8,           /* UiWindow_HandleFixedPointValueMessage */
    H_MENU = 0x020bf890,             /* BattleMenu_HandleChoiceHostMessage */
    H_FORECAST = 0x020de1e4,         /* UiWindow_HandlePercentAndValueMessage */
    H_TEXT_REQUEST = 0x020e1e48,     /* UiWindow_HandleTextRequestMessage */
    H_NUMERIC = 0x020e34a4,          /* UiWindow_HandleNumericWindowMessage (a common root) */
};
/* Roots this view redraws from their data: the results (growth flow
 * UiWindow_HandleEntryGrowthAndItemRewardsMessage, EXP panel, unit card,
 * loot list; remaining.md section 3) and the law card (its sequence and
 * the law-name display, UiWindow_BuildBattleStartTextSequence.c:41-90). */
enum {
    H_GROWTH_FLOW = 0x02100ad8, H_EXP_PANEL = 0x020fe260, H_EXP_CARD = 0x020fddb8, H_EXP_LAYOUT = 0x020fd828,
    H_LOOT = 0x020ff11c, H_LOOT_INDICATOR = 0x020fe83c, H_LOOT_ROW = 0x020feab0,
    H_LAW_SEQUENCE = 0x020db730, H_RESOURCE_DISPLAY = 0x020e3088,
    /* a message request: a UiObj around an Obj framed window, which is
     * drawn as a text window (UiWindow_HandleMessageRequest.c:87-107) */
    H_MESSAGE_REQUEST = 0x020e2588,
    /* the script's two-number window (gUiWindows[10], ScriptBuiltin_CreateTwoNumberWindow):
     * +0x7e first value, +0x7d second (UiWindow_HandleNumberPairMessage.c:7-12, :47-49) */
    H_NUMBER_PAIR = 0x020dcfa0,
    /* the privilege pick: its sequence, the index selection, a choice
     * request; title, list and description are Obj windows */
    H_CHILD_SEQUENCE = 0x020dadd0, H_INDEX_SELECTION = 0x020dbac8, H_CHOICE_REQUEST = 0x020e21d8,
    H_TEXT_PANEL = 0x020deb14, H_TEXT_PANEL_GROUP = 0x020def9c, H_RESOURCE_LOAD = 0x020e40bc,
    /* the battle's banners, drawn natively or left to their effect art:
     * the objective banner, the timed battle start, the clear banner */
    H_START_BANNER = 0x020db338, H_TIMED_START = 0x020dc7e8, H_CLEAR = 0x020dcb84,
    H_CLEAR_CHILD = 0x020dc998,      /* UiWindow_HandleBattleClearSequenceChildMessage (the DSL art) */
};
static const uint32_t drawn_roots[] = {
    H_SHARED_TEXTURE, H_TEXT_REQUEST_HOST, H_FACE, H_HEIGHT, H_MENU, H_FORECAST, H_TEXT_REQUEST,
    H_GROWTH_FLOW, H_EXP_PANEL, H_EXP_CARD, H_EXP_LAYOUT, H_LOOT, H_LOOT_INDICATOR, H_LOOT_ROW,
    H_TEXT_PANEL, H_TEXT_PANEL_GROUP, H_RESOURCE_LOAD, H_NUMERIC, H_MESSAGE_REQUEST, H_NUMBER_PAIR,
};

static int16_t s16(uint32_t a) { return (int16_t)ui_read16(a); }

static uint32_t context(void)
{
    uint32_t ctx = ui_read32(BATTLE_CONTROL);
    return ui_in_main_ram(ctx, 0xc940) ? ctx : 0;
}

/* Unit_TestFlagSafe: bit I of the status bits at +0x28. */
static int status_bit(uint32_t unit, int i)
{
    return (ui_read8(unit + 0x28 + (i >> 3)) >> (i & 7)) & 1;
}

/* The atl.pak entry MenuGraphics_BeginUnitResourceRead opens for UNIT
 * (MenuGraphics_BeginUnitResourceRead.c:20-43). */
static int unit_atl(uint32_t unit, int flags)
{
    if (!(flags & 0x80))
        return -1;
    int entry = (int)battle_unit_data(unit, flags & 1 ? 0xb4 : 0xb3);
    if (entry)
        entry--;
    if (status_bit(unit, 2)) {
        int type = ui_read8(unit + 6);
        if (type >= 0x68 && type <= 0x6d)
            entry = type == 0x68 ? 0xfe : type == 0x69 ? 0xff : 0x101 + (type - 0x6a);
    } else if (status_bit(unit, 0xb)) {
        entry = flags & 1 ? 0xfa : 0xf9;
    } else if (status_bit(unit, 0xe)) {
        int v = (int)battle_unit_data(unit, 0x7e);
        if (v == 0)
            entry = 0xfc;
        else if (v == 1)
            entry = 0xfd;
    }
    return entry;
}

/* Unit fields: include/unit.h (battle.md "Unit fields"). */
static int read_unit(uint32_t unit, BattleUnit *u)
{
    memset(u, 0, sizeof *u);
    u->atl = -1;
    if (!ui_in_main_ram(unit, 0x52))
        return 0;
    int flags = ui_read16(unit + 0xa);
    if (flags & 0x40)
        return 0; /* a compact record holds no battle fields */
    u->address = unit;
    int name = ui_read16(unit + 0xc) & 0x7fff;
    u->name_message = name;
    /* ids 1 and 0x32e8 are the entered names (Msg_GetString,
     * MsgGroupEventMessageRuntime.c:409-426; Text_ResolveSubstitution 0/1) */
    if (name == 1 || name == 0x32e8) {
        uint32_t text = name == 1 ? ENTERED_NAME_0 : ENTERED_NAME_1;
        while (u->name_length < 0x14 && u->name_length < (int)sizeof u->name - 1 && ui_read8(text + u->name_length))
            u->name[u->name_length] = ui_read8(text + u->name_length), u->name_length++;
    }
    u->job_message = ui_read16(unit + 0x10);
    u->level = ui_read8(unit + 0x1a);
    u->hp = ui_read16(unit + 0x34);
    u->hp_max = ui_read16(unit + 0x36);
    u->mp = ui_read16(unit + 0x38);
    u->mp_max = ui_read16(unit + 0x3a);
    u->enemy = flags & 1;
    u->guest = (flags >> 2) & 1;
    u->ko = status_bit(unit, 1);
    /* Unit_GetFaceTextureId.c:6-10 */
    u->face = (int)battle_unit_data(unit, u->enemy ? 0x50 : 0x4f);
    u->atl = unit_atl(unit, flags);
    return 1;
}

static uint32_t slot_unit(int slot)
{
    if (slot < 1 || slot > SLOT_COUNT)
        return 0;
    return ui_read32(SLOTS + SLOT_SIZE * (uint32_t)(slot - 1));
}

/* The scene's selected ev_msg record (EventScript_ReadSelectedMessageRecord.c,
 * EventMessage_ReadRecord in MsgGroupEventMessageRuntime.c:388-400): its
 * bytes into OUT (BATTLE_TEXT_MAX), the count returned. */
static int read_selected_record(unsigned char *out)
{
    uint32_t table = ui_read32(EVENT_RESOURCES + 0x14);
    if (!ui_in_main_ram(table, 12))
        return 0;
    int index = ui_read8(SELECTED_RECORD);
    if (index >= ui_read16(table))
        return 0;
    uint32_t r = table + 10u * (uint32_t)index;
    uint32_t length = ui_read16(r + 2) | (uint32_t)ui_read16(r + 4) << 16;
    uint32_t offset = ui_read16(r + 6) | (uint32_t)ui_read16(r + 8) << 16;
    if (offset > 0x400000 || !ui_in_main_ram(table + offset, length < BATTLE_TEXT_MAX ? length : BATTLE_TEXT_MAX))
        return 0;
    /* the record's bytes; a control code's argument may be 0, so the
     * drawing stops at the end codes, not here */
    int n = 0;
    while (n < BATTLE_TEXT_MAX && (uint32_t)n < length) {
        out[n] = ui_read8(table + offset + (uint32_t)n);
        n++;
    }
    return n;
}

/* The sub display's message line: the selected record
 * (MenuGraphics_CreateSubDisplayMessageText.c:25-31), while the line's
 * TextObject exists. Not read for the shared setup's message id path. */
static void read_objective(BattleSnapshot *s)
{
    if ((int32_t)ui_read32(SUB_TEXT + 0xc) < 0 || ui_read32(SUB_DISPLAY + 4 * 10))
        return;
    s->objective_length = read_selected_record(s->objective);
}

/* The Obj window ID's address, or 0. */
static uint32_t obj_window(int id)
{
    uint32_t list = ui_read32(OBJ_MANAGER + 4);
    if (!ui_in_main_ram(list, 4))
        return 0;
    uint32_t w = ui_read32(list);
    for (int guard = 0; guard < 64 && ui_in_main_ram(w, 0x908); guard++, w = ui_read32(w + 4))
        if ((int)ui_read32(w + 8) == id && ui_read32(w + 0xc) <= 2)
            return w;
    return 0;
}

/* The window of the current text request (the ability name banner), or
 * -1: gUiWindows +0x1c host, request +0x7e index, request +0xf4 window
 * (the redesign's battle_hud_is_forecast_banner; checked against an Obj
 * framed window in the quest movie, frame 21000). */
static int banner_window(void)
{
    uint32_t host = ui_read32(TEXT_REQUESTS);
    if (!ui_in_main_ram(host, 0x88))
        return -1;
    int index = ui_read8(host + 0x7e);
    if (index > 1)
        return -1;
    uint32_t request = ui_read32(host + 0x80 + 4u * (uint32_t)index);
    if (!ui_in_main_ram(request, 0xf8) || ui_read8(request + 0x80) != 0x80 || ui_read8(request + 0xd0) != 1)
        return -1;
    return (int)ui_read32(request + 0xf4);
}

/* A text panel showing MESSAGE: state 1 (sliding in) or 2 (shown,
 * touchable; docs/native/views/windows.md section 4), so tile selection
 * starts with its Cancel panel's slide rather than a frame of free cursor. */
static int panel_shown(int message)
{
    uint32_t ctx = ui_read32(TEXT_PANELS);
    if (!ui_in_main_ram(ctx, 0xa4))
        return 0;
    for (int i = 0; i < 6; i++) {
        uint32_t p = ui_read32(ctx + 0x8c + 4u * (uint32_t)i);
        int state = ui_in_main_ram(p, 0x8c) ? ui_read8(p + 0x80) : 0;
        if ((state == 1 || state == 2) && ui_read16(p + 0x82) == message)
            return 1;
    }
    return 0;
}

/* The Cancel panel (MESSAGE) shown at normal brightness: +0x88 bit 18
 * dimmed (windows.md section 4), as UiTextPanel_SetNormalBrightnessById
 * sets it from the selection's cancelEnabled. */
static int panel_live(int message)
{
    uint32_t ctx = ui_read32(TEXT_PANELS);
    if (!ui_in_main_ram(ctx, 0xa4))
        return 0;
    for (int i = 0; i < 6; i++) {
        uint32_t p = ui_read32(ctx + 0x8c + 4u * (uint32_t)i);
        if (ui_in_main_ram(p, 0x8c) && ui_read8(p + 0x80) == 2 && ui_read16(p + 0x82) == message)
            return !(ui_read32(p + 0x88) & (1u << 18));
    }
    return 0;
}

/* A UiSequence object at its command 6, which completes on a press of
 * the operand's keys or a touch release (UiSequence_ProcessCommands.c:
 * +0x9c commands, 8 bytes each, +0xa2 current index; case 6). */
static int sequence_waits(uint32_t object)
{
    uint32_t commands = ui_read32(object + 0x9c);
    int index = ui_read8(object + 0xa2), count = ui_read8(object + 0xa0);
    if (index >= count || !ui_in_main_ram(commands + 8u * (uint32_t)index, 8))
        return 0;
    return ui_read8(commands + 8u * (uint32_t)index) == 6;
}

/* The visible UiObj roots (the registry walk of ui_roots_only:
 * gUiObjectRegistry 0x02130fc8, 0x1c roots, +0x78 bit 2 visible): marks
 * the numeric (gil) window and the first root this view does not redraw. */
static void scan_roots(BattleSnapshot *s)
{
    for (int i = 0; i < UI_ROOTS; i++) {
        uint32_t object = ui_read32(UI_REGISTRY + 4u * (uint32_t)i);
        if (!ui_in_main_ram(object, 0x7c) || !(ui_read32(object + 0x78) & 4))
            continue;
        uint32_t handler = ui_read32(object) & ~1u;
        if (handler == H_NUMERIC)
            s->gil_shown = 1;
        if (handler == H_NUMBER_PAIR) {
            s->pair_shown = 1;
            s->pair_first = ui_read8(object + 0x7e);
            s->pair_second = ui_read8(object + 0x7d);
        }
        int known = (s->sequence == BATTLE_SEQ_LAW && (handler == H_LAW_SEQUENCE || handler == H_RESOURCE_DISPLAY)) ||
            ((s->sequence == BATTLE_SEQ_START_BANNER || s->sequence == BATTLE_SEQ_TIMED_START) &&
             (handler == H_START_BANNER || handler == H_TIMED_START || handler == H_RESOURCE_DISPLAY)) ||
            (s->sequence == BATTLE_SEQ_CLEAR && (handler == H_CLEAR || handler == H_CLEAR_CHILD)) ||
            (s->sequence == BATTLE_SEQ_PRIVILEGE &&
             (handler == H_CHILD_SEQUENCE || handler == H_INDEX_SELECTION || handler == H_CHOICE_REQUEST));
        for (unsigned k = 0; k < sizeof drawn_roots / sizeof *drawn_roots && !known; k++)
            known = handler == drawn_roots[k];
        if ((s->sequence == BATTLE_SEQ_START_BANNER && handler == H_START_BANNER) ||
            (s->sequence == BATTLE_SEQ_TIMED_START && handler == H_TIMED_START) ||
            (s->sequence == BATTLE_SEQ_CLEAR && handler == H_CLEAR) ||
            (s->sequence == BATTLE_SEQ_LAW && handler == H_LAW_SEQUENCE)) {
            s->sequence_shown = 1;
            s->sequence_waits = sequence_waits(object);
        }
        if (!known && !s->game_layer) {
            s->game_layer = 1;
            s->game_layer_handler = handler;
        }
    }
}

/* The sequence UiObj over the battle, from its gUiWindows slot (battle.md
 * section 1 rows Quest title .. Game over). */
static void read_sequence(BattleSnapshot *s)
{
    uint32_t w;
    if ((w = ui_read32(WIN_GAME_OVER)) != 0)
        s->sequence = BATTLE_SEQ_GAME_OVER;
    else if ((w = ui_read32(WIN_CLEAR)) != 0) {
        s->sequence = BATTLE_SEQ_CLEAR;
        /* UiWindow_HandleBattleClearSequenceMessage.c:14-23 */
        s->clear_variant = ui_in_main_ram(w, 0xb8) ? (int)ui_read32(w + 0xb4) : 0;
    } else if ((w = ui_read32(WIN_LAW)) != 0) {
        s->sequence = BATTLE_SEQ_LAW;
        /* the law index (UiWindow_BuildBattleStartTextSequence.c:45, :67) */
        s->sequence_law = ui_in_main_ram(w, 0xbc) ? (int)ui_read32(w + 0xb8) : -1;
        if (s->sequence_law < 0 || s->sequence_law > 999)
            s->sequence = BATTLE_SEQ_NONE;
    } else if (ui_read32(WIN_START_BANNER)) {
        s->sequence = BATTLE_SEQ_START_BANNER;
        /* message 0xfffe: the selected record
         * (UiWindow_BuildBattleStartBannerSequence.c:35,
         * UiWindow_InitializeResourceRequestDisplay.c:127-129) */
        s->banner_objective_length = read_selected_record(s->banner_objective);
    } else if (ui_read32(WIN_TIMED_START))
        s->sequence = BATTLE_SEQ_TIMED_START;
    else if (ui_read32(WIN_PRIVILEGE))
        s->sequence = BATTLE_SEQ_PRIVILEGE;
    else if (ui_read32(WIN_QUEST_TITLE))
        s->sequence = BATTLE_SEQ_QUEST_TITLE;
    else if (ui_read32(WIN_UNIT_SUMMARY))
        s->sequence = BATTLE_SEQ_UNIT_SUMMARY;
}

/* The EXP panel PANEL (UiObj 0xb4, remaining.md section 3): after a
 * battle the growth flow's (+0x88), on the map after a dispatch the result
 * sequence's (+0xb0). */
int battle_exp_panel_read(uint32_t panel, BattleResults *r)
{
    memset(r, 0, sizeof *r);
    if (!ui_in_main_ram(panel, 0xb0))
        return 0;
    /* UiWindow_HandleEntryUnitGrowthResultsMessage.c:7-24: +0x7c phase
     * (3 built, 4 input), +0x86 count, +0x88 delay, +0x94 cards */
    int phase = ui_read8(panel + 0x7c);
    if (phase < 3)
        return 0;
    int count = ui_read8(panel + 0x86);
    if (count > BATTLE_CARDS_MAX)
        count = BATTLE_CARDS_MAX;
    int live = phase == 4 && ui_read16(panel + 0x88) == 0;
    for (int i = 0; i < count; i++) {
        uint32_t card = ui_read32(panel + 0x94 + 4u * (uint32_t)i);
        if (!ui_in_main_ram(card, 0x9c))
            continue;
        live &= ui_read8(card + 0x7c) == 4;
        BattleResultCard *c = &r->cards[r->card_count];
        if (!read_unit(ui_read32(card + 0x80), &c->unit))
            continue;
        /* UiWindow_ApplyAndDisplayUnitGrowthResults.c:51-80 */
        c->gain = ui_read8(card + 0x87);
        c->bonus = ui_read16(card + 0x88);
        uint32_t flags = ui_read32(card + 0x98);
        c->mvp = flags & 1;
        c->bonus_shown = !(flags & 2);
        if (flags & 4) {
            /* Unit_AddGrowthProgress.c: EXP += gain + bonus, a level per
             * 100 with the rest kept (99 at the cap), so the levels are
             * the L with 0 <= EXP + 100 L - progress <= 99 */
            int progress = c->gain + c->bonus, exp = ui_read8(c->unit.address + 0x1b);
            int levels = (progress - exp + 99) / 100;
            c->levels = levels < 1 ? 1 : levels;
            if (c->levels > c->unit.level - 1)
                c->levels = c->unit.level - 1;
        }
        r->card_count++;
    }
    r->shown = r->card_count > 0;
    r->live = live && r->shown;
    return r->shown;
}

/* The EXP panel's cards or the loot list (remaining.md section 3: GROWTH
 * +0x7c state, +0x88 EXP panel, +0x8c loot list). */
static int read_results(BattleResults *r)
{
    uint32_t flow = ui_read32(GROWTH);
    if (!ui_in_main_ram(flow, 0x90))
        return 0;
    int state = ui_read8(flow + 0x7c);
    uint32_t panel = ui_read32(flow + 0x88), loot = ui_read32(flow + 0x8c);
    if (state == 2 && ui_in_main_ram(panel, 0xb0))
        return battle_exp_panel_read(panel, r);
    if (state == 4 && ui_in_main_ram(loot, 0xa8)) {
        /* UiWindowItemRewardList.c:2-4, UiWindow_UpdateItemRewardList.c:
         * +0x7c state (3 rows appearing, 4 input, 5 closing), +0x82 wait,
         * +0x84 rows created, +0x85 count, +0x86 items */
        int phase = ui_read8(loot + 0x7c);
        int count = ui_read8(loot + 0x85);
        if (count > BATTLE_LOOT_MAX)
            count = BATTLE_LOOT_MAX;
        for (int i = 0; i < count; i++)
            r->loot[i] = ui_read16(loot + 0x86 + 2u * (uint32_t)i);
        r->loot_count = count;
        r->loot_rows = ui_read8(loot + 0x84) < count ? ui_read8(loot + 0x84) : count;
        r->shown = count > 0 && phase >= 3 && phase <= 5;
        r->live = phase == 4 && ui_read16(loot + 0x82) == 0;
        return r->shown;
    }
    return 0;
}

/* HitRects_IsRegistered(CONFIRM_HITS) with a flag-0x10 rect
 * (TouchHitRectRuntime.c:151-208, battle.md "Forecast / confirm"). */
static int confirm_hits(void)
{
    int registered = 0;
    for (int i = 0; i < 8; i++)
        registered |= ui_read32(HIT_REGISTRY + 4u * (uint32_t)i) == CONFIRM_HITS;
    if (!registered || !ui_read16(CONFIRM_HITS + 0x142))
        return 0;
    int count = s16(CONFIRM_HITS + 0x140);
    for (int i = 0; i < count && i < 16; i++)
        if (ui_read32(CONFIRM_HITS + 20u * (uint32_t)i + 16) & 0x10)
            return 1;
    return 0;
}

/* BattleMenu_GetSelectedChoiceHelpMessageId
 * (BattleMenuChoiceRuntime.c:1027-1071), from the row's item id. */
static int help_message(uint32_t host, int type, int item, uint32_t unit)
{
    switch (type) {
    case 0:
        if (item >= 2 && item <= 4)
            return 0x9089 + item - 2;
        if (item == 1) {
            int code = (ui_read32(host + 0x7e0) >> 16) & 15;
            if ((ui_read32(host + 0x7e0) >> 29 & 1) || code == 12 || code == 15)
                return 0x90e0;
            return code == 14 ? 0x90de : code == 13 ? 0x90df : code + 0x90d3;
        }
        return 0;
    case 1:
        switch (item) {
        case 5: return 0x7c37;
        case 6: return ui_in_main_ram(unit, 0x10) ? ui_read8(unit + 0xe) + 0x7530 : 0;
        case 7: return ui_in_main_ram(unit, 0x10) ? ui_read8(unit + 0xf) + 0x7530 : 0;
        case 8: return 0x7586;
        case 9: return 0x908c;
        }
        return 0;
    case 2: case 5: case 6: case 7: case 10: case 12:
        if (item < 10 || item - 10 >= 0x40)
            return 0;
        return ui_read16(host + 0x5c4 + 8u * (uint32_t)(item - 10)) + 0x7918;
    case 3: case 4: case 8: case 9: case 11:
        return ui_read32(RETAINED) + 0x7918;
    }
    return 0;
}

/* The list's title: the builders' extraText (BattleMenuChoiceRuntime.c:262,
 * :280-294) for the lists that set one. */
static int title_message(uint32_t host, int type)
{
    switch (type) {
    case 1: return 0x2336;
    case 2: return 0x7d0 + (int)ui_read32(host + 0x5b0);
    case 5: case 6: return (int)(ui_read32(RETAINED + 4) & 0xffff) + 0xbb8;
    }
    return 0;
}

static int read_menu(BattleSnapshot *s, uint32_t host, const TextWindows *windows)
{
    uint32_t control = ui_read32(host + 0x7e0);
    int id = (int)ui_read32(host + 0x84);
    uint32_t w = obj_window(id);
    if (!w)
        return 0;
    int found = 0;
    for (int i = 0; i < windows->count; i++)
        if (windows->w[i].kind == TEXTWIN_LIST && windows->w[i].id == id) {
            s->list = windows->w[i];
            found = 1;
        }
    if (!found)
        return 0;
    /* opening and closing lists are drawn too, without input */
    s->menu_live = (control & 0x8000) && s->list.choosing;
    s->list_type = (int)(control >> 8) & 0x7f;
    uint32_t unit = ui_read32(host + 0x7c);
    int type = s->list_type;
    int ability_rows = type == 2 || type == 5 || type == 6 || type == 7 || type == 10 || type == 12;
    s->row_count = s->list.choice_count < BATTLE_MENU_MAX ? s->list.choice_count : BATTLE_MENU_MAX;
    for (int i = 0; i < s->row_count; i++) {
        BattleMenuRow *r = &s->rows[i];
        r->row = i;
        r->item = ui_read16(w + 0x69c + 2u * (uint32_t)i);
        r->disabled = ui_read8(w + 0x79c + (uint32_t)i) & 1;
        r->ability = -1;
        r->cost = -1;
        if (ability_rows && r->item >= 10 && r->item - 10 < 0x40) {
            uint32_t row = host + 0x5c4 + 8u * (uint32_t)(r->item - 10);
            r->ability = ui_read16(row);
            if (ui_read8(row + 5) & 4) /* showCostOrItemCount */
                r->cost = ui_read8(row + 4);
        }
    }
    for (int i = 0; i < s->row_count; i++)
        s->rows[i].help = help_message(host, type, s->rows[i].item, unit);
    if (s->list.cursor >= 0 && s->list.cursor < s->row_count)
        s->help_message = s->rows[s->list.cursor].help;
    s->title_message = title_message(host, type);
    s->can_cancel = type != 0 || (ui_read32(host + 0x5ac) & 4);
    s->config_enabled = type == 0 && (ui_read32(host + 0x5ac) & 1);
    return 1;
}

/* The forecast window (PCT): shown in phases 3 and 4. */
static int read_forecast(BattleSnapshot *s)
{
    uint32_t forecast = ui_read32(FORECAST);
    int phase = ui_in_main_ram(forecast, 0x80) ? ui_read8(forecast + 0x7c) : 0;
    if (phase != 3 && phase != 4)
        return 0;
    s->forecast_shown = 1;
    int hit = ui_read8(forecast + 0x7d);
    s->hit = hit == 0xff ? -1 : hit > 100 ? 100 : hit;
    s->value = s16(forecast + 0x7e);
    return 1;
}

/* The unit face windows the game shows (FACEWIN; window state 3 showing,
 * 4 shown, as Battle_GetBusyUnitWindowCode.c:8-11 reads them): the first
 * into the actor card, the second into the target card. */
static void read_face_windows(BattleSnapshot *s)
{
    for (int i = 0; i < 4; i++) {
        uint32_t w = ui_read32(FACE_WINDOWS + 4u * (uint32_t)i);
        if (!ui_in_main_ram(w, 0x88) || !(ui_read32(w + 0x78) & 4))
            continue;
        int state = ui_read8(w + 0x84);
        uint32_t unit = ui_read32(w + 0x80);
        if ((state != 3 && state != 4) || !unit)
            continue;
        if (!s->actor_valid)
            s->actor_valid = read_unit(unit, &s->actor);
        else if (!s->target_valid && unit != s->actor.address)
            s->target_valid = read_unit(unit, &s->target);
    }
}

/* The unit standing on tile X, Y other than SKIP (BattleSlot +8/+9). */
static int unit_at(int x, int y, uint32_t skip, BattleUnit *u)
{
    for (int i = 1; i <= SLOT_COUNT; i++) {
        uint32_t slot = SLOTS + SLOT_SIZE * (uint32_t)(i - 1);
        uint32_t unit = ui_read32(slot);
        if (unit && unit != skip && ui_read8(slot + 8) == x && ui_read8(slot + 9) == y && read_unit(unit, u))
            return 1;
    }
    return 0;
}

/* The objective, law, privilege, cursor height and turn order: the HUD
 * every battle frame shows. */
static void read_hud(BattleSnapshot *s, uint32_t ctx)
{
    /* the cursor height window (Battle_UpdateRuntimeTask.c:36-51;
     * UiWindow_SetFixedPointValue.c:18-22) */
    if (ui_read32(ctx + 0xc930) & 2) {
        int h = s16(ctx + 0xc938);
        if (h >= 0)
            s->height_tenths = h / 16 * 10 + (h % 16) * 10 / 16;
    }
    for (int i = 0; i < BATTLE_ORDER_MAX; i++) {
        uint32_t unit = ui_read32(ctx + 0xc380 + 4u * (uint32_t)i);
        if (!unit || !read_unit(unit, &s->order[s->order_count]))
            break;
        s->order_count++;
    }
    read_objective(s);
    uint32_t control = ui_read32(SECONDARY);
    s->law_broken = (control >> 8) & 1;
    if ((int32_t)ui_read32(SUB_TEXT + 8) >= 0)
        s->law = ui_read8(LAW_INDEX);
    if ((int32_t)ui_read32(SUB_TEXT) >= 0)
        s->privilege = ui_read8(PRIVILEGE_INDEX);
}

/* The deployment strip: display mode 1 while the sub display shows the
 * strip (state 7), as the deployment picker reads it
 * (port/runtime/deployment_cycle.c; MenuGraphics_FindNextUnmarkedUnitStripUnit.c:
 * mode 1 walks the collected units and their marked flags). The selected
 * unit is MenuGraphics_GetSelectedUnit's, by plain reads
 * (MenuGraphics_GetSelectedUnit.c:4-11). */
static int read_deployment(BattleSnapshot *s, int mode)
{
    if (ui_read8(STRIP_DISPLAY_MODE) != mode || (int32_t)ui_read32(SUB_DISPLAY_STATE) != 7)
        return 0;
    int count = ui_read8(STRIP_COUNT);
    if (count <= 0)
        return 0;
    if (count > BATTLE_ROSTER_MAX)
        count = BATTLE_ROSTER_MAX;
    uint32_t selected = ui_read32(STRIP_STATE) == 2 ? ui_read32(STRIP_REQUESTED_UNIT) : ui_read32(STRIP_CENTRE_UNIT);
    /* 1 idle, 2 moving (battle.md "strip scroll state") */
    s->roster_idle = ui_read32(STRIP_STATE) == 1;
    s->roster_selected = -1;
    for (int i = 0; i < count; i++) {
        uint32_t unit = ui_read32(STRIP_UNITS + 4u * (uint32_t)i);
        if (!read_unit(unit, &s->roster[s->roster_count]))
            continue;
        s->roster_placed[s->roster_count] = ui_read8(STRIP_MARKS + (uint32_t)i) & 1;
        if (unit == selected)
            s->roster_selected = s->roster_count;
        s->roster_count++;
    }
    /* the button panels the script shows (windows.md section 4): state 2
     * shown and touchable, +0x88 bit 18 dimmed */
    uint32_t ctx = ui_read32(TEXT_PANELS);
    for (int i = 0; ui_in_main_ram(ctx, 0xa4) && i < 6; i++) {
        uint32_t p = ui_read32(ctx + 0x8c + 4u * (uint32_t)i);
        int state = ui_in_main_ram(p, 0x8c) ? ui_read8(p + 0x80) : 0;
        if (state != 1 && state != 2)
            continue;
        s->panel_message[s->panel_count] = ui_read16(p + 0x82);
        s->panel_live[s->panel_count] = state == 2 && !(ui_read32(p + 0x88) & (1u << 18));
        s->panel_count++;
    }
    return s->roster_count > 0;
}

int battle_read(BattleSnapshot *s)
{
    memset(s, 0, sizeof *s);
    s->banner.kind = -1;
    s->list.kind = -1;
    s->law = s->privilege = s->height_tenths = -1;
    uint32_t ctx = context();
    int results = read_results(&s->results);
    if (!ctx && !results)
        return 0;
    read_sequence(s);
    scan_roots(s);
    /* the party and config menus run as scene tasks 17 and 18
     * (include/scene_runtime_tasks.h:25, PartyMenuSceneTasks.c:3-7): their
     * screens are the game's own */
    if (ui_read32(SCENE_TASK_PARTY) || ui_read32(SCENE_TASK_CONFIG)) {
        s->scene_task = 1;
        s->game_layer = 1;
    }
    if (s->gil_shown)
        s->gil = (long)ui_read32(GIL);
    /* the help window (Y over a list; HelpWindowRuntime.c:99-127) */
    s->help_open = (int32_t)ui_read32(HELP_WINDOW) != -1;
    BattleUnit actor;
    int have_actor = ctx && read_unit(ui_read32(ctx + 0xc918), &actor);
    /* an AI turn (Battle_UsesAutomaticUnitCommandInput.c:7-16) shows the
     * forecast too, but nothing in it is the player's to choose */
    if (have_actor) {
        uint32_t a = actor.address;
        s->player = !(actor.enemy || actor.guest || status_bit(a, 0x1e) || status_bit(a, 0x1d) || status_bit(a, 0xa));
    }
    /* every open message, framed or list window: the player's command list
     * and the ability banner have their places, the rest (dialogue,
     * notices, the help window, prompts) is drawn as text windows */
    TextWindows windows;
    textwin_read(&windows);
    uint32_t host = ui_read32(HOST);
    int menu_id = have_actor && ui_in_main_ram(host, 0x7e8) ? (int)ui_read32(host + 0x84) : -1;
    int banner = banner_window();
    for (int i = 0; i < windows.count; i++) {
        const TextWindow *w = &windows.w[i];
        if (w->kind == TEXTWIN_LIST && w->id == menu_id && s->player)
            continue; /* read_menu */
        if (w->kind == TEXTWIN_FRAMED && w->id == banner) {
            s->banner = *w;
            continue;
        }
        s->windows[s->window_count++] = *w;
    }
    if (ctx)
        read_hud(s, ctx);
    if (results) {
        s->sub = BATTLE_RESULTS;
        return 1;
    }
    uint8_t cursor_mode = ui_read8(MAP_CURSOR);
    int cursor_live = !ui_read8(MAP_CURSOR + 3) && ui_read8(MAP_CURSOR + 4);
    s->cursor_x = (int8_t)ui_read8(MAP_CURSOR + 6);
    s->cursor_y = (int8_t)ui_read8(MAP_CURSOR + 8);
    if (have_actor) {
        s->actor = actor;
        s->actor_valid = 1;
    }
    if (read_deployment(s, 1)) {
        s->sub = BATTLE_DEPLOY;
        /* the actor card is the selected unit; the right card the unit on
         * the cursor's tile, when the cursor is up */
        s->actor_valid = s->roster_selected >= 0;
        if (s->actor_valid)
            s->actor = s->roster[s->roster_selected];
        s->target_valid = cursor_mode == 1 && cursor_live &&
            unit_at(s->cursor_x, s->cursor_y, s->actor_valid ? s->actor.address : 0, &s->target);
    } else if (s->player && menu_id >= 0 && read_menu(s, host, &windows)) {
        s->sub = BATTLE_MENU;
    } else if (s->player && cursor_mode == 4 && confirm_hits() && read_forecast(s)) {
        /* Battle_RunAbilityTargetConfirmation.c:137-198 */
        s->sub = BATTLE_CONFIRM;
        s->targets_cycle = 1;
        /* B is refused after a Mix pick (Battle_RunAbilityTargetConfirmation.c:230-256) */
        s->can_back = ui_read8(RESULT + 8) != 4;
        s->target_valid = read_unit(slot_unit(ui_read8(UWIN + 0x18)), &s->target);
    } else if (s->player && ctx && ui_read32(ctx + 0xc920)) {
        /* BattleContext +0xc920 directionCursor: set while the actor's facing
         * is picked (Battle_RunUnitDirectionSelection.c:58-146,
         * Battle_RunAbilityDirectionSelection.c:80): d-pad turns, A
         * confirms, B backs out when the Cancel panel is not dimmed */
        s->sub = BATTLE_FACING;
        s->facing_cancel = panel_live(MSG_CANCEL_PANEL);
    } else if (s->player && cursor_mode == 1 && cursor_live && panel_shown(MSG_CANCEL_PANEL)) {
        /* Battle_RunUnitMovementSelection.c:107, Battle_RunAbilityTargetTileSelection.c:56 */
        s->sub = BATTLE_TILE;
        uint32_t code = ui_read32(RESULT);
        s->tile_ability = code < 0x10000000 ? (int)code : 0;
        s->target_valid = unit_at(s->cursor_x, s->cursor_y, s->actor.address, &s->target);
    } else if ((s->player || !have_actor) && cursor_mode == 1 && cursor_live) {
        /* the cursor takes the d-pad outside tile selection: the script's
         * free look (battle.md section 1 "Free cursor"), the unit under it */
        s->sub = BATTLE_FREE;
        s->target_valid = unit_at(s->cursor_x, s->cursor_y, s->actor_valid ? s->actor.address : 0, &s->target);
    } else {
        /* nothing to choose on the map (an AI's turn, actions playing out,
         * a prompt or banner over the battle): the cards are the game's
         * face windows, the forecast the AI's */
        s->sub = BATTLE_WATCH;
        memset(&s->actor, 0, sizeof s->actor);
        s->actor_valid = 0;
        read_face_windows(s);
        if (read_forecast(s) && !s->target_valid)
            s->target_valid = read_unit(slot_unit(ui_read8(UWIN + 0x18)), &s->target);
    }
    return 1;
}

int battle_read_unit(uint32_t unit, BattleUnit *u)
{
    return read_unit(unit, u);
}

int battle_read_dispatch_strip(BattleSnapshot *s)
{
    memset(s, 0, sizeof *s);
    s->roster_selected = -1;
    return read_deployment(s, 2);
}
