#include "read_clan.h"

#include <stdint.h>
#include <string.h>

#include "ram.h"

/* docs/native/views/clan-travel.md "RAM anchors" (Clan) and
 * include/menu_widget_flow.h. */
enum {
    CURRENT_SCENE = 0x02126160, SCENE_SUBMODE = 0x0212615c,
    CLAN = 0x02132400,        /* gMenuWidgetGridContentFlowObject: +0 CTRL */
    CARD = 0x021318ec,        /* gMenuGraphicsSubScreenMenuControl */
    SAVE = 0x0212b0a0,
};

/* The clan menu's roots (registry dump, stock-map-quests clan-menu
 * fixture frame 5150): the flow, its choice host and the choice request. */
static const uint32_t clan_roots[] = {
    0x0210624c, /* MenuWidget_HandleGridContentFlowMessage */
    0x02104da0, /* MenuWidget_HandleValueChoiceHostMessage */
    0x020e21d8, /* UiWindow_HandleChoiceRequest */
};

enum {
    SYSTEM_TABLES = 0x02131458,    /* gSystemDataTables {value, pending} */
    AUCTION_GROUPS = 32,           /* AuctionAssignmentGroupData x 8, 16 bytes */
    COUNTERS = 0x0211e47c,         /* s8 dispatched units, s16 at +2 quests accepted (-1 stale) */
    UNIT_SIZE = 0x11c, ROSTER = 0x80, ROSTER_UNITS = 24,
};

/* Auction_GetEffectiveAssignmentCode (its getters, as RAM reads): the
 * area's group, then the group's flags (save +0x29ec +0x6c) or byte var
 * 0xa9 + area. */
static int area_holder(uint32_t groups, int area)
{
    int group = 0;
    for (int i = 0; i < 8; i++) {
        uint32_t g = groups + 16 * (uint32_t)i;
        int hit = ui_read8(g) && ui_read8(g) == area;
        for (int k = 0; k < 5 && !hit; k++)
            hit = ui_read8(g + 8 + (uint32_t)k) && ui_read8(g + 8 + (uint32_t)k) == area;
        if (hit) {
            group = i;
            break;
        }
    }
    if (ui_read8(SAVE + 0x29ec + 0x6c + (uint32_t)group) & 3)
        return 0x20;
    return ui_read8(SAVE + 0x2794 + 0xa9 + (uint32_t)area);
}

int clan_owned_count(int item)
{
    if (item <= 0 || item > 0x27a)
        return 0;
    for (uint32_t i = 0; i < 0x27b; i++) {
        uint32_t e = SAVE + 0x1c3c + 4 * i;
        if (ui_read16(e) == item)
            return (signed char)ui_read8(e + 3);
    }
    return 0;
}

int clan_area_holder(int area)
{
    uint32_t groups = ui_read32(SYSTEM_TABLES + 8 * AUCTION_GROUPS);
    if (ui_read32(SYSTEM_TABLES + 8 * AUCTION_GROUPS + 4) || !ui_in_main_ram(groups, 16 * 8))
        return -1;
    return area_holder(groups, area);
}

void clan_card_read(ClanCard *card)
{
    memset(card, 0, sizeof *card);
    /* the name from story state 0x46 (MenuGraphicsSubScreenMenuRuntime.c:266-270) */
    if (ui_read16(SAVE + 0x2674) >= 0x46)
        for (int i = 0; i < CLAN_NAME && ui_read8(SAVE + 0x18 + (uint32_t)i); i++)
            card->name[card->name_length++] = ui_read8(SAVE + 0x18 + (uint32_t)i);
    int title = ui_read8(SAVE + 0x2668);
    card->title = title ? 7000 + title : 0;
    for (int i = 0; i < CLAN_TALENTS; i++) {
        int v = ui_read8(SAVE + 0x2664 + (uint32_t)i);
        card->talent[i] = v > 99 ? 99 : v;
    }
    card->cp = ui_read16(SAVE + 0x2660);
    card->gil = (long)ui_read32(SAVE + 0x265c);
    /* UnitRoster_CountUnits: records with a unit type (+6) */
    for (int i = 0; i < ROSTER_UNITS; i++)
        card->members += ui_read8(SAVE + ROSTER + UNIT_SIZE * (uint32_t)i + 6) != 0;
    card->dispatched = (signed char)ui_read8(COUNTERS);
    card->accepted = (short)ui_read16(COUNTERS + 2);
    uint32_t groups = ui_read32(SYSTEM_TABLES + 8 * AUCTION_GROUPS);
    if (!ui_read32(SYSTEM_TABLES + 8 * AUCTION_GROUPS + 4) && ui_in_main_ram(groups, 16 * 8)) {
        for (int a = 1; a < 0x14; a++)
            card->areas += area_holder(groups, a) == 0x20;
    } else
        card->areas = -1;
    card->completed = ui_read16(SAVE + 0x3390) & 0x1fff;
    if (card->completed > 300)
        card->completed = 300;
    card->calendar = ui_read8(SAVE + 0x40);
}

/* The sub-screens' roots (registry dumps of the clan-menu fixture with
 * rows 4-6 opened, frame 5450). */
static const uint32_t indexed_roots[] = {
    0x0210624c, /* MenuWidget_HandleGridContentFlowMessage */
    0x02135bf0, /* MenuWidget_HandleIndexedMessageHostMessage (ov007) */
    0x020e21d8, /* UiWindow_HandleChoiceRequest */
    0x020e2588, /* UiWindow_HandleMessageRequest */
};
static const uint32_t loot_roots[] = {
    0x0210624c, /* MenuWidget_HandleGridContentFlowMessage */
    0x0210c2d0, /* ItemSelect_HandleWindowEvent */
    0x0210b2c0, 0x0210ba24, 0x0210beac, /* its category, list and help panels */
};

int clan_sub_read(ClanSub *s)
{
    memset(s, 0, sizeof *s);
    if (ui_read16(CURRENT_SCENE) != 2 || ui_read16(SCENE_SUBMODE) != 6)
        return 0;
    uint32_t ctrl = ui_read32(CLAN), model = ui_read32(CLAN + 8);
    if (!ui_in_main_ram(ctrl, 0xa8) || !ui_in_main_ram(model, 0x10))
        return 0;
    int state = ui_read8(ctrl + 0x7c);
    uint32_t host = ui_read32(ctrl + 0x98);
    if (state < 6 || state > 8 || !ui_in_main_ram(host, 0x400))
        return 0;
    uint32_t handler = ui_read32(host) & ~1u;
    s->row_code = ui_read8(model);
    int flow_kind = ui_read8(model + 1);
    if (flow_kind == 2 && handler == indexed_roots[1]) {
        if (!ui_roots_only(indexed_roots, sizeof indexed_roots / sizeof *indexed_roots, indexed_roots[1]))
            return 0;
        /* variant +0x84: 0 privileges, 1 laws (menu_widget_kinds.h:708-727) */
        s->kind = ui_read8(host + 0x84) ? CLAN_SUB_LAWS : CLAN_SUB_PRIVILEGES;
        s->count = ui_read8(host + 0x85);
        s->selected = ui_read8(host + 0x86);
        if (s->count > CLAN_SUB_ROWS)
            s->count = CLAN_SUB_ROWS;
        for (int i = 0; i < s->count; i++)
            s->id[i] = ui_read8(host + 0x88 + (uint32_t)i);
        return 1;
    }
    if (flow_kind == 1 && handler == loot_roots[1]) {
        if (!ui_roots_only(loot_roots, sizeof loot_roots / sizeof *loot_roots, loot_roots[1]))
            return 0;
        /* ItemSelectWindowRuntime.c:20-36: +0x374 tabs, +0x376 the tab,
         * +0x378 rows of 0x10 {cat, offset, u16 count, first, selected, ids*} */
        s->kind = CLAN_SUB_LOOT;
        s->tab_count = ui_read8(host + 0x374);
        s->tab = ui_read8(host + 0x376);
        if (s->tab_count < 1 || s->tab_count > CLAN_LOOT_TABS || s->tab >= s->tab_count)
            return 0;
        for (int i = 0; i < s->tab_count; i++)
            s->tab_category[i] = ui_read8(host + 0x378 + 0x10 * (uint32_t)i);
        uint32_t row = host + 0x378 + 0x10 * (uint32_t)s->tab, ids = ui_read32(row + 8);
        s->count = ui_read16(row + 2);
        s->first = ui_read16(row + 4);
        s->selected = ui_read16(row + 6);
        if (s->count > CLAN_SUB_ROWS)
            s->count = CLAN_SUB_ROWS;
        if (s->count && !ui_in_main_ram(ids, 2 * (unsigned int)s->count))
            return 0;
        for (int i = 0; i < s->count; i++)
            s->id[i] = ui_read16(ids + 2 * (uint32_t)i);
        return 1;
    }
    return 0;
}

enum {
    MINI_STATE = 0x02136200,     /* gWorldMapMiniRuntimeState (ov006) -> 0x5d8 heap */
    MINI_MODE = 0x02136100,      /* gWorldMapMiniReturnSceneSubmode: 6 Territory, 2 auction lineup */
    MINI_SELECTED = 0x021318a6,  /* gAuctionSelectedAreaId */
    LOADED_OVERLAY = 0x0211c114,
};
/* registry dumps of the Territory fixture (clan/territory.script) */
static const uint32_t territory_roots[] = {
    0x02133038, /* WorldMapMini_HandleBaseWindowMessage */
    0x0213365c, /* WorldMapMini_HandleAreaMapMessage */
    0x021330c4, /* WorldMapMini_HandleAreaInfoWindowMessage */
};

int clan_territory_read(ClanTerritory *t)
{
    memset(t, 0, sizeof *t);
    if (ui_read16(CURRENT_SCENE) != 6 || ui_read32(LOADED_OVERLAY) != 6 || ui_read16(MINI_MODE) != 6)
        return 0;
    uint32_t st = ui_read32(MINI_STATE);
    if (!ui_in_main_ram(st, 0x5d8))
        return 0;
    if (!ui_roots_only(territory_roots, sizeof territory_roots / sizeof *territory_roots, territory_roots[1]))
        return 0;
    t->sel = (signed char)ui_read8(MINI_SELECTED);
    t->hovered = (int)ui_read32(st + 0x24c);
    t->owner = t->sel > 0 && t->sel < 0x14 ? ui_read8(SAVE + 0x2794 + 0xa9 + (uint32_t)t->sel) : 0;
    t->info_message = ui_read16(st + 0x5d4);
    uint32_t cursor = ui_read32(st + 0x2c);
    if (ui_in_main_ram(cursor, 0x48)) {
        t->cursor_x = (int)ui_read32(cursor + 0x40);
        t->cursor_y = (int)ui_read32(cursor + 0x44);
    }
    return 1;
}

int clan_row_message(const ClanSnapshot *s, int i)
{
    if (i < 0 || i >= s->count)
        return 0;
    /* code 2 (Clan Territory) reads "???" while disabled */
    return s->code[i] == 2 && !s->enabled[i] ? 17078 : 17071 + s->code[i];
}

int clan_read(ClanSnapshot *s)
{
    memset(s, 0, sizeof *s);
    if (ui_read16(CURRENT_SCENE) != 2 || ui_read16(SCENE_SUBMODE) != 6)
        return 0;
    uint32_t ctrl = ui_read32(CLAN);
    if (!ui_in_main_ram(ctrl, 0xa8))
        return 0;
    s->flow_state = ui_read8(ctrl + 0x7c);
    uint32_t host = ui_read32(ctrl + 0x94);
    if ((s->flow_state != 3 && s->flow_state != 4) || !ui_in_main_ram(host, 0x90))
        return 0;
    if (!ui_roots_only(clan_roots, sizeof clan_roots / sizeof *clan_roots, clan_roots[0]))
        return 0;
    /* MenuWidgetGridContentChoiceList at CTRL+0x84: count, {enabled, code} x 7 */
    s->count = ui_read8(ctrl + 0x84);
    if (s->count > CLAN_CHOICES)
        s->count = CLAN_CHOICES;
    for (int i = 0; i < s->count; i++) {
        s->enabled[i] = ui_read8(ctrl + 0x85 + 2 * (uint32_t)i) != 0;
        s->code[i] = ui_read8(ctrl + 0x86 + 2 * (uint32_t)i);
    }
    /* the host's choice request (+0x8c), UiWindow_GetRequestChoiceIndex.c:3-8 */
    uint32_t request = ui_read32(host + 0x8c);
    s->cursor = ui_in_main_ram(request, 0x100) && ui_read8(request + 0x80) == 0x81 ? ui_read16(request + 0xfa) : 0;
    s->card_shown = ui_read32(CARD + 0xc) == 1 && ui_read32(CARD + 0x10) == 0;
    s->calendar = ui_read8(SAVE + 0x40);
    s->gil = (long)ui_read32(SAVE + 0x265c);
    s->cp = ui_read16(SAVE + 0x2660);
    return 1;
}
