#include "types.h"

typedef struct {
    u8 pad[0xc];
    void (*cb)(s32);
} Self;

extern u8 *gTitle;

extern void UiObj_RequestDestroy(u32 a);
extern s32 UiObj_TestRegistryAbsence(u32 a);
extern void Task_Kill(u32 a);
extern void MenuGraphics_ReleaseSubBgPalette(void *a, s32 b);
extern void MenuGraphics_ReleaseSubBgCharacters(void *a, s32 b, s32 c);
extern void MenuGraphics_ReleaseSubBgTilemap(void *a, s32 b, s32 c);
extern void Efx_ReleaseSceneRuntimeResources(void);
extern void Scene_ReleaseUiResources(void);
extern void UiResource_FreeLoadedData(u32 a);
extern void UiTexture_ReleaseAll(void);
extern void UiResource_ReleaseAllLoadRequests(void);
extern void Scene_NoopUiCleanup(void);
extern void SndPlayer_FadeVolume(u32 a, s32 b, s32 c);
extern void SndPlayer_UnloadArchive(u32 a);
extern void Mem_Free(void *a);
extern void GraphicsHeap_Shutdown(void);

#define Q (gTitle)
#define W32(o) (*(s32 *)(Q + (o)))
#define WAITH(o) { u32 h = W32(o); for (;;) { if (UiObj_TestRegistryAbsence(h)) break; ((Self *)self)->cb(1); } }

void Title_Shutdown(u8 *self)
{
    s32 i;

    UiObj_RequestDestroy(W32(0x1c));
    UiObj_RequestDestroy(W32(0x20));
    UiObj_RequestDestroy(W32(0x24));
    UiObj_RequestDestroy(W32(0x28));
    UiObj_RequestDestroy(W32(0x2c));
    WAITH(0x1c);
    WAITH(0x20);
    WAITH(0x24);
    WAITH(0x28);
    WAITH(0x2c);
    i = 0;
    goto cond;
body:
    Task_Kill(((u32 *)Q)[i]);
    i++;
cond:
    if (i < 6) goto body;
    MenuGraphics_ReleaseSubBgPalette(Q + 0x30, 1);
    MenuGraphics_ReleaseSubBgCharacters(Q + 0x54, 0, 1);
    MenuGraphics_ReleaseSubBgCharacters(Q + 0x78, 2, 1);
    MenuGraphics_ReleaseSubBgTilemap(Q + 0x9c, 0, 1);
    MenuGraphics_ReleaseSubBgTilemap(Q + 0xc4, 2, 1);
    Efx_ReleaseSceneRuntimeResources();
    Scene_ReleaseUiResources();
    UiResource_FreeLoadedData(W32(0x18));
    UiTexture_ReleaseAll();
    UiResource_ReleaseAllLoadRequests();
    Scene_NoopUiCleanup();
    SndPlayer_FadeVolume(W32(0x10c), 2, 0);
    ((Self *)self)->cb(2);
    SndPlayer_UnloadArchive(W32(0x10c));
    Mem_Free(Q);
    GraphicsHeap_Shutdown();
}
