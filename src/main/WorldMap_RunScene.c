#include "types.h"
extern char abs_00000003[];
extern void Overlay_LoadSlot(s32 n);
extern void WorldMap_Init(void *w);
extern void WorldMap_Main(void *w);
extern void func_020cab04(void *w, s32 n);
extern void WorldMap_Exit(void *w, s32 n);
extern void Overlay_UnloadCurrent(void);
extern void func_020f65b8(void);
extern void Scene_RequestChangeAndYieldForever(void *w, s32 n);
void WorldMap_RunScene(void *w)
{
    Overlay_LoadSlot((s32)abs_00000003);
    WorldMap_Init(w);
    WorldMap_Main(w);
    func_020cab04(w, 1);
    WorldMap_Exit(w, 9);
    Overlay_UnloadCurrent();
    func_020f65b8();
    Scene_RequestChangeAndYieldForever(w, 9);
}
