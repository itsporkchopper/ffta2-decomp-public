#include "types.h"
extern void WorldMap_UnloadArea(void *w);
extern void WorldMap_Exit(void *w, s32 n);
extern void Overlay_UnloadCurrent(void);
extern void Auction_ReleaseSharedDataTables(void);
extern s32 Scene_GetSubmode(void);
extern void Scene_RequestChangeAndYieldForever(void *w, s32 n);
void WorldMap_ExitAndRequestScene(void *task, s32 sceneSelector)
{
    s32 submode;
    WorldMap_UnloadArea(task);
    WorldMap_Exit(task, sceneSelector);
    Overlay_UnloadCurrent();
    switch (sceneSelector) {
    case 3:
    case 8:
    case 9:
        Auction_ReleaseSharedDataTables();
        break;
    case 2:
        submode = Scene_GetSubmode();
        if (submode == 2 || submode == 5) break;
        Auction_ReleaseSharedDataTables();
        break;
    }
    Scene_RequestChangeAndYieldForever(task, sceneSelector);
}
