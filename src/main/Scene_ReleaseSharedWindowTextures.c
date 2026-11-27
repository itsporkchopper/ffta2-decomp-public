#include "types.h"

typedef struct { u8 pad[0x60]; s32 f60; } G;
extern G gSceneRuntimeTaskAndSharedTextureControlStorage;
extern const char gSceneWindowGaugeTextureReleaseNameStorage[];
extern const char gSceneBattleStatusTextureReleaseNameStorage[];
extern s32 Scene_GetSubmode(void);
extern void UiWindow_UpdateSharedImageTextureBindings(s32 a);
extern void UiTexture_ReleaseSharedPixelPool(void);
extern void UiTexture_FindByName(const char *s);
extern void UiTexture_Release(void);
extern void HelpWindow_ReleaseResourceAllocation(void);

void Scene_ReleaseSharedWindowTextures(void)
{
    G *g = &gSceneRuntimeTaskAndSharedTextureControlStorage;
    if (Scene_GetSubmode() == 8 || g->f60 == 0) {
        return;
    }
    UiWindow_UpdateSharedImageTextureBindings(0);
    UiTexture_ReleaseSharedPixelPool();
    UiTexture_FindByName(gSceneWindowGaugeTextureReleaseNameStorage);
    UiTexture_Release();
    UiTexture_FindByName(gSceneBattleStatusTextureReleaseNameStorage);
    UiTexture_Release();
    HelpWindow_ReleaseResourceAllocation();
    g->f60 = 0;
}
