#include "types.h"

typedef struct St {
    u32 p[0x27a];
} St;
typedef struct Glob {
    u32 a;
    u32 b;
    St *s;
} Glob;

extern Glob gAuction;
extern u32 gUiWindowSharedHelpLayoutResource;
extern void Auction_ReleaseMainGraphics(void);
extern void Auction_ReleaseAuxGraphics(void);
extern void UiTextPanel_ReleaseGroup(void);
extern int UiObj_TestRegistryAbsence(int);
extern void Task_Kill(u32);
extern void Sound_UnloadCommonBanks(int);
extern void Efx_ReleaseSceneRuntimeResources(void);
extern void Scene_ReleaseUiResources(void);
extern void UiResource_FreeLoadedData(u32);
extern void UiTexture_ReleaseAll(void);
extern void UiResource_ReleaseAllLoadRequests(void);
extern void Scene_NoopUiCleanup(void);
extern void ScriptVm_Destroy(void);
extern void Mem_Free();
extern void GraphicsHeap_Shutdown(void);

void Auction_ReleaseRuntimeResources(u32 *arg)
{
    Auction_ReleaseMainGraphics();
    Auction_ReleaseAuxGraphics();
    UiTextPanel_ReleaseGroup();
    for (;;) {
        if (UiObj_TestRegistryAbsence(0) != 0) break;
        ((void (*)(int))arg[3])(1);
    }
    Task_Kill(gAuction.s->p[0]);
    Task_Kill(gAuction.s->p[1]);
    Task_Kill(gAuction.s->p[2]);
    Task_Kill(gAuction.s->p[3]);
    Task_Kill(gAuction.s->p[4]);
    Task_Kill(gAuction.s->p[5]);
    Task_Kill(gAuction.s->p[6]);
    Task_Kill(gAuction.s->p[7]);
    Sound_UnloadCommonBanks(8);
    Efx_ReleaseSceneRuntimeResources();
    Scene_ReleaseUiResources();
    UiResource_FreeLoadedData(gAuction.s->p[9]);
    UiResource_FreeLoadedData(gAuction.s->p[10]);
    UiResource_FreeLoadedData(gAuction.s->p[11]);
    UiResource_FreeLoadedData(gUiWindowSharedHelpLayoutResource);
    gUiWindowSharedHelpLayoutResource = 0;
    UiTexture_ReleaseAll();
    UiResource_ReleaseAllLoadRequests();
    Scene_NoopUiCleanup();
    if (gAuction.s->p[0x17] != 0) {
        ScriptVm_Destroy();
        Mem_Free();
        gAuction.s->p[0x17] = 0;
    }
    Mem_Free(gAuction.s->p[0x266]);
    Mem_Free((u32)gAuction.s);
    gAuction.s = 0;
    GraphicsHeap_Shutdown();
}
