/* Which scene the game is presenting, for the one-screen views. Salvaged
 * from the paused widescreen-redesign classifier (port/runtime/layout_game.c
 * there), which extends main's. */
#ifndef PORT_UI_SCENE_H
#define PORT_UI_SCENE_H

typedef enum {
    UI_FAMILY_SHELL, UI_FAMILY_STORY, UI_FAMILY_TRAVEL, UI_FAMILY_CLAN,
    UI_FAMILY_PARTY, UI_FAMILY_COMMERCE, UI_FAMILY_BATTLE, UI_FAMILY_COUNT,
} UiFamily;

typedef enum {
    UI_SUB_BOOT, UI_SUB_TITLE, UI_SUB_NAME, UI_SUB_LOADING, UI_SUB_SAVE, UI_SUB_CREDITS, UI_SUB_MENU,
    UI_SUB_EVENT, UI_SUB_DUAL_EFFECT,
    UI_SUB_WORLD, UI_SUB_AREA, UI_SUB_MAP_MENU,
    UI_SUB_CLAN_MENU, UI_SUB_QUEST_LIST,
    UI_SUB_PARTY,
    UI_SUB_SHOP, UI_SUB_BAZAAR, UI_SUB_AUCTION, UI_SUB_AUCTION_BID,
    UI_SUB_BATTLE, UI_SUB_RESULTS, UI_SUB_SCION, UI_SUB_MINI_MAP,
    UI_SUB_UNKNOWN, UI_SUB_COUNT,
} UiSub;

typedef struct {
    unsigned int scene, submode, requested, overlay, event_mode, event_queue;
    UiFamily family;
    UiSub sub;
    int top_engine;
} SceneState;

SceneState scene_read(void);
/* A battle-or-town map is loaded and drawing (Map_IsLoaded's state). */
int scene_map_loaded(const SceneState *scene);
const char *scene_sub_name(UiSub sub);
UiFamily scene_family(UiSub sub);

#endif
