#include "types.h"
extern char abs_00000003[];
extern void Overlay_LoadSlot(s32 n);
extern void WorldMap_Init(void *w);
extern void WorldMap_Main(void *w);
extern void WorldMap_RunScreenFade(void *w, s32 n);
extern void WorldMap_Exit(void *w, s32 n);
extern void Overlay_UnloadCurrent(void);
extern void Auction_ReleaseSharedDataTables(void);
extern void Scene_RequestChangeAndYieldForever(void *w, s32 n);
void WorldMap_RunScene(void *w)
{
    Overlay_LoadSlot((s32)abs_00000003);
    WorldMap_Init(w);
    WorldMap_Main(w);
    WorldMap_RunScreenFade(w, 1);
    WorldMap_Exit(w, 9);
    Overlay_UnloadCurrent();
    Auction_ReleaseSharedDataTables();
    Scene_RequestChangeAndYieldForever(w, 9);
}
