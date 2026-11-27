#include "types.h"
extern void WorldMap_UnloadArea(void *w);
extern void WorldMap_Exit(void *w, s32 n);
extern void Overlay_UnloadCurrent(void);
extern void Auction_ReleaseSharedDataTables(void);
extern s32 Scene_GetSubmode(void);
extern void Scene_RequestChangeAndYieldForever(void *w, s32 n);
void WorldMap_ExitAndRequestScene(void *w, s32 n)
{
    s32 r;
    WorldMap_UnloadArea(w);
    WorldMap_Exit(w, n);
    Overlay_UnloadCurrent();
    switch (n) {
    case 3:
    case 8:
    case 9:
        Auction_ReleaseSharedDataTables();
        break;
    case 2:
        r = Scene_GetSubmode();
        if (r == 2 || r == 5) break;
        Auction_ReleaseSharedDataTables();
        break;
    }
    Scene_RequestChangeAndYieldForever(w, n);
}
