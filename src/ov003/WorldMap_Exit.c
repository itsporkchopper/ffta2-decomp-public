#include "types.h"

typedef struct G {
    u8 pad0[0xc0];
    void *fc0;
    void *fc4;
    void *fc8;
    void *fcc;
    void *fd0;
    void *fd4;
    void *fd8;
    u8 paddc[0x8];
    void *fe4;
    void *fe8;
    u8 padec[0x58];
    void *f144;
    void *f148;
    void *f14c;
    void *f150;
    void *f154;
    void *f158;
    void *f15c;
    u8 pad160[0x4];
    void *f164;
    void *f168;
    void *f16c;
    void *f170;
    void *f174;
    u8 pad178[0x14];
    void *f18c;
    void *f190;
    void *f194;
    void *f198;
    void *f19c;
    void *f1a0;
    void *f1a4;
    void *f1a8;
    void *f1ac;
    u8 pad1b0[0x81bc];
    void *f836c;
    void *f8370;
    u8 pad8374[0x8393-0x8374];
    u8 b8393;
} G;
typedef struct Self {
    void *pad[3];
    void (*wait)(s32);
} Self;

extern G *gWorldMap;
extern void *gUiWindowSharedHelpLayoutResource;
extern void UiObj_RequestDestroy(void *);
extern void UiTexture_Release(void *);
extern void Mem_Free(void *);
extern void UiTextPanel_ReleaseGroup(void);
extern s32 UiObj_TestRegistryAbsence(s32);
extern void WorldMap_ReleaseListedEffects(void);
extern void Task_Kill(void *);
extern void EventScript_DestroyQueueTask(void);
extern void WorldMap_DestroyAreaLabel(void);
extern void Efx_ReleaseSceneRuntimeResources(void);
extern void Scene_ReleaseUiResources(void);
extern void UiResource_FreeLoadedData(void *);
extern void UiTexture_ReleaseAll(void);
extern void UiResource_ReleaseAllLoadRequests(void);
extern void Scene_NoopUiCleanup(void);
extern void SystemData_FreeTable(s32);
extern void WorldMap_FadeOutAndUnloadMusic(Self *, s32);
extern void GraphicsHeap_Shutdown(void);

void WorldMap_Exit(Self *self)
{
    s32 r5, r6;
    UiObj_RequestDestroy(gWorldMap->f144);
    UiObj_RequestDestroy(gWorldMap->f148);
    UiObj_RequestDestroy(gWorldMap->f14c);
    UiObj_RequestDestroy(gWorldMap->f150);
    UiObj_RequestDestroy(gWorldMap->f154);
    UiObj_RequestDestroy(gWorldMap->f158);
    UiObj_RequestDestroy(gWorldMap->f15c);
    UiObj_RequestDestroy(gWorldMap->f164);
    UiObj_RequestDestroy(gWorldMap->f168);
    UiObj_RequestDestroy(gWorldMap->f16c);
    UiObj_RequestDestroy(gWorldMap->f174);
    if (gWorldMap->f170 != 0) {
        UiObj_RequestDestroy(gWorldMap->f170);
    }
    if (gWorldMap->f836c != 0) {
        UiTexture_Release(gWorldMap->f836c);
        gWorldMap->f836c = 0;
    }
    if (gWorldMap->fe8 != 0) {
        UiTexture_Release(gWorldMap->fe8);
        gWorldMap->fe8 = 0;
    }
    Mem_Free(gWorldMap->f8370);
    UiTextPanel_ReleaseGroup();
    r5 = 1;
    r6 = 0;
    for (;;) {
        if (UiObj_TestRegistryAbsence(r6) != 0) break;
        self->wait(r5);
    }
    WorldMap_ReleaseListedEffects();
    self->wait(2);
    Task_Kill(gWorldMap->f190);
    Task_Kill(gWorldMap->f194);
    Task_Kill(gWorldMap->f198);
    Task_Kill(gWorldMap->f19c);
    Task_Kill(gWorldMap->f1a0);
    Task_Kill(gWorldMap->f1a4);
    Task_Kill(gWorldMap->f1a8);
    Task_Kill(gWorldMap->f1ac);
    EventScript_DestroyQueueTask();
    WorldMap_DestroyAreaLabel();
    gWorldMap->b8393 = 0;
    Efx_ReleaseSceneRuntimeResources();
    Scene_ReleaseUiResources();
    UiResource_FreeLoadedData(gWorldMap->f18c);
    UiResource_FreeLoadedData(gUiWindowSharedHelpLayoutResource);
    gUiWindowSharedHelpLayoutResource = 0;
    UiTexture_ReleaseAll();
    UiResource_ReleaseAllLoadRequests();
    Scene_NoopUiCleanup();
    SystemData_FreeTable(8);
    SystemData_FreeTable(9);
    SystemData_FreeTable(0xb);
    SystemData_FreeTable(0xa);
    Mem_Free(gWorldMap->fc0);
    Mem_Free(gWorldMap->fc8);
    Mem_Free(gWorldMap->fcc);
    Mem_Free(gWorldMap->fd0);
    Mem_Free(gWorldMap->fd4);
    Mem_Free(gWorldMap->fc4);
    Mem_Free(gWorldMap->fd8);
    if (gWorldMap->fe4 != 0) {
        Mem_Free(gWorldMap->fe4);
    }
    WorldMap_FadeOutAndUnloadMusic(self, 0x10);
    Mem_Free(gWorldMap);
    gWorldMap = 0;
    GraphicsHeap_Shutdown();
}
