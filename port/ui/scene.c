#include "scene.h"

#include "ram.h"

enum {
    CURRENT_SCENE = 0x02126160, SCENE_SUBMODE = 0x0212615c, REQUESTED_SCENE = 0x0212615e,
    LOADED_OVERLAY = 0x0211c114, EVENT_MODE = 0x0212ee26, EVENT_QUEUE = 0x0212ef06,
    TITLE_READY = 0x02132e50, NAME_WINDOW = 0x021375c8,
    WORLD_MAP = 0x0213f0a0, CURRENT_WINDOW = 0x021299f0,
    BATTLE_FLAGS = 0x02129aa0, MAP_CURSOR = 0x0212f014, BATTLE_CHOICES = 0x021310fc, BATTLE_CONTROL = 0x02129a74,
    BATTLE_GROWTH = 0x02131ce8, BATTLE_UNIT_PRESENTATION = 0x02131b50, MAP_RESULT = 0x02131ce4,
    AUCTION_RUNTIME = 0x0213e0d0, BAZAAR_MESSAGE_HEAP = 0x0212ea88, PARTY_MENU = 0x02143ca0,
    SCION_RENDERING = 0x02131bbc, DUAL_SCREEN_ENABLED = 0x02131bd0, MAP_CONTROL = 0x0212eea8,
    SUB_DISPLAY_STATE = 0x02130188,
};

static int active_list(void)
{
    uint32_t window = ui_read32(CURRENT_WINDOW);
    return ui_in_main_ram(window, 0x270) && ui_read32(window + 0xc) == 2 &&
        (ui_read32(window + 0x270) & 0x14) == 0x14;
}

static UiSub map_sub(const SceneState *s)
{
    if (s->overlay != 3)
        return UI_SUB_LOADING;
    uint32_t map = ui_read32(WORLD_MAP);
    if (!ui_in_main_ram(map, 0x839c))
        return UI_SUB_LOADING;
    uint32_t button = ui_read32(map + 0x174);
    int button_visible = ui_in_main_ram(button, 0x78) && (ui_read32(button + 0x78) & 4);
    if (ui_read32(MAP_RESULT))
        return UI_SUB_RESULTS;
    if (!button_visible && active_list())
        return UI_SUB_MAP_MENU;
    if (!button_visible && s->event_queue)
        return UI_SUB_EVENT;
    return ui_read32(map + 0x839c) ? UI_SUB_AREA : UI_SUB_WORLD;
}

static int battle_input(void)
{
    uint32_t choices = ui_read32(BATTLE_CHOICES);
    if (ui_in_main_ram(choices, 0x7e0) && (ui_read32(choices + 0x7e0) & 0x8000))
        return 1;
    uint8_t mode = ui_read8(MAP_CURSOR);
    return (mode == 1 || mode == 4) && !ui_read8(MAP_CURSOR + 3) && ui_read8(MAP_CURSOR + 4);
}

static int in_battle(const SceneState *s)
{
    /* Battle intro sets these bits; the next event runtime clears them even
     * while the battle control lives on through the fade. */
    return s->scene == 2 && s->submode == 0 && ui_read32(BATTLE_CONTROL) &&
        ((ui_read32(BATTLE_FLAGS) & 0x1800) || s->event_mode == 2 || battle_input());
}

static int in_bazaar(const SceneState *s)
{
    /* Shop_RunRecipeSelectionMenu loads message group 53 in heap 5. */
    return s->scene == 2 && s->submode == 3 && s->overlay == 8 && ui_read32(BAZAAR_MESSAGE_HEAP) == 5;
}

static UiSub event_sub(const SceneState *s)
{
    if (s->submode == 4)
        return UI_SUB_QUEST_LIST;
    if (s->submode == 6)
        return UI_SUB_CLAN_MENU;
    if (ui_read32(DUAL_SCREEN_ENABLED))
        return ui_read32(SCION_RENDERING) ? UI_SUB_SCION : UI_SUB_DUAL_EFFECT;
    if (in_bazaar(s))
        return UI_SUB_BAZAAR;
    if (s->submode == 3 && s->overlay == 8)
        return UI_SUB_SHOP;
    if (s->event_mode == 7 || s->event_mode == 10 || s->event_mode == 13 ||
        ui_read32(BATTLE_GROWTH) || ui_read32(BATTLE_UNIT_PRESENTATION))
        return UI_SUB_RESULTS;
    if (in_battle(s))
        return UI_SUB_BATTLE;
    return UI_SUB_EVENT;
}

static UiSub identify(const SceneState *s)
{
    if (s->overlay == 12 && ui_read32(NAME_WINDOW))
        return UI_SUB_NAME;
    switch (s->scene) {
    case 0: return UI_SUB_BOOT;
    case 1: return UI_SUB_LOADING;
    case 2: return event_sub(s);
    case 3: {
        uint32_t party = ui_read32(PARTY_MENU);
        return ui_in_main_ram(party, 0x624) && ui_in_main_ram(ui_read32(party), 12) ? UI_SUB_PARTY : UI_SUB_MENU;
    }
    case 4: return map_sub(s);
    case 5:
        /* Overlay 4 routes the bidding field to engine A on the top screen;
         * the retire dialog restores the normal screen order. */
        return s->overlay == 4 && s->top_engine == 0 && ui_in_main_ram(ui_read32(AUCTION_RUNTIME), 0x96f)
            ? UI_SUB_AUCTION_BID : UI_SUB_AUCTION;
    case 6: return UI_SUB_MINI_MAP;
    case 7: return UI_SUB_EVENT;
    case 8: return UI_SUB_SAVE;
    case 9: return ui_read8(TITLE_READY) ? UI_SUB_TITLE : UI_SUB_BOOT;
    case 10: return UI_SUB_CREDITS;
    default:
        return s->requested != 0xffff && (s->requested & 0x8000) ? UI_SUB_LOADING : UI_SUB_UNKNOWN;
    }
}

int scene_map_loaded(const SceneState *s)
{
    /* the party menu's lineup is a map too (resource 0x1772, party.md);
     * submode 4, the pub, keeps its room loaded under the quest lists */
    int party = s->scene == 3 && s->sub == UI_SUB_PARTY;
    if (!party && (s->scene != 2 || (s->submode != 0 && s->submode != 2 && s->submode != 3 && s->submode != 4)))
        return 0;
    /* the Scion effect: the map draws until the screens are black and the
     * scene's tasks paused (DualScreen3DRuntime.c:231-235, the sub display
     * state 8), then the effect's own 3D (from :252) */
    if (ui_read32(DUAL_SCREEN_ENABLED) && (ui_read32(SCION_RENDERING) || ui_read32(SUB_DISPLAY_STATE) == 8))
        return 0;
    uint32_t map = ui_read32(MAP_CONTROL);
    /* Map_IsLoaded and Map_DrawLayers gate on this load state and flag. */
    return ui_in_main_ram(map, 0x0c) && ui_read16(map) == 0x10 && (ui_read32(map + 0x0c) & 1);
}

UiFamily scene_family(UiSub sub)
{
    switch (sub) {
    case UI_SUB_EVENT: case UI_SUB_DUAL_EFFECT: return UI_FAMILY_STORY;
    case UI_SUB_WORLD: case UI_SUB_AREA: case UI_SUB_MAP_MENU: return UI_FAMILY_TRAVEL;
    case UI_SUB_CLAN_MENU: case UI_SUB_QUEST_LIST: return UI_FAMILY_CLAN;
    case UI_SUB_PARTY: return UI_FAMILY_PARTY;
    case UI_SUB_SHOP: case UI_SUB_BAZAAR: case UI_SUB_AUCTION: case UI_SUB_AUCTION_BID: return UI_FAMILY_COMMERCE;
    case UI_SUB_BATTLE: case UI_SUB_RESULTS: case UI_SUB_SCION: case UI_SUB_MINI_MAP: return UI_FAMILY_BATTLE;
    default: return UI_FAMILY_SHELL;
    }
}

SceneState scene_read(void)
{
    SceneState s = {
        ui_read16(CURRENT_SCENE), ui_read16(SCENE_SUBMODE), ui_read16(REQUESTED_SCENE),
        ui_read32(LOADED_OVERLAY), ui_read8(EVENT_MODE), ui_read8(EVENT_QUEUE),
    };
    s.top_engine = ui_top_engine();
    s.sub = identify(&s);
    s.family = scene_family(s.sub);
    return s;
}

static const char *const names[UI_SUB_COUNT] = {
    [UI_SUB_BOOT] = "boot", [UI_SUB_TITLE] = "title", [UI_SUB_NAME] = "name entry",
    [UI_SUB_LOADING] = "loading", [UI_SUB_SAVE] = "save", [UI_SUB_CREDITS] = "credits",
    [UI_SUB_MENU] = "menu", [UI_SUB_EVENT] = "event", [UI_SUB_DUAL_EFFECT] = "dual-screen effect",
    [UI_SUB_WORLD] = "world map", [UI_SUB_AREA] = "area map", [UI_SUB_MAP_MENU] = "map menu",
    [UI_SUB_CLAN_MENU] = "clan menu", [UI_SUB_QUEST_LIST] = "quest list", [UI_SUB_PARTY] = "party",
    [UI_SUB_SHOP] = "shop", [UI_SUB_BAZAAR] = "bazaar", [UI_SUB_AUCTION] = "auction",
    [UI_SUB_AUCTION_BID] = "auction bidding", [UI_SUB_BATTLE] = "battle", [UI_SUB_RESULTS] = "results",
    [UI_SUB_SCION] = "Scion", [UI_SUB_MINI_MAP] = "mini map", [UI_SUB_UNKNOWN] = "unknown",
};

const char *scene_sub_name(UiSub sub)
{
    return sub >= 0 && sub < UI_SUB_COUNT && names[sub] ? names[sub] : "unknown";
}
