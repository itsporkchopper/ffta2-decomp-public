#include "scene_runtime_tasks.h"
#include "ui_texture_cache.h"
extern const char gSceneWindowGaugeTextureReleaseNameStorage[];
extern const char gSceneBattleStatusTextureReleaseNameStorage[];
extern s32 Scene_GetSubmode(void);
extern void UiWindow_UpdateSharedImageTextureBindings(s32 enabled);
extern void UiTexture_ReleaseSharedPixelPool(void);
extern UiTextureCacheEntry *UiTexture_FindByName(s32 textureNameAddress);
extern void UiTexture_Release(UiTextureCacheEntry *texture);
extern void HelpWindow_ReleaseResourceAllocation(void);

void Scene_ReleaseSharedWindowTextures(void)
{
    SceneRuntimeTaskControl *g = &gSceneRuntimeTaskAndSharedTextureControlStorage;
    if (Scene_GetSubmode() == 8 || g->sharedWindowTexturesAllocated == 0) {
        return;
    }
    UiWindow_UpdateSharedImageTextureBindings(0);
    UiTexture_ReleaseSharedPixelPool();
    UiTexture_Release(UiTexture_FindByName((s32)gSceneWindowGaugeTextureReleaseNameStorage));
    UiTexture_Release(UiTexture_FindByName((s32)gSceneBattleStatusTextureReleaseNameStorage));
    HelpWindow_ReleaseResourceAllocation();
    g->sharedWindowTexturesAllocated = 0;
}
