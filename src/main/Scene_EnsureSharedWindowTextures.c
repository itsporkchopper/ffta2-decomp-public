#include "scene_runtime_tasks.h"

extern const char gSceneWindowGaugeTextureLoadNameStorage[];
extern const char gSceneBattleStatusTextureLoadNameStorage[];
extern s32 Scene_GetSubmode(void);
extern void UiTexture_EnsureSharedPixelPool(s32 a);
extern void UiTexture_GetOrLoad(s32 a, const char *name, s32 b, s32 c);
extern void HelpWindow_EnsureResourceAllocation(void);

void Scene_EnsureSharedWindowTextures(void)
{
    SceneRuntimeTaskControl *g = &gSceneRuntimeTaskAndSharedTextureControlStorage;
    if (Scene_GetSubmode() == 8) {
        return;
    }
    if (g->sharedWindowTexturesAllocated != 0) {
        return;
    }
    UiTexture_EnsureSharedPixelPool(2);
    UiTexture_GetOrLoad(0, gSceneWindowGaugeTextureLoadNameStorage, 3, 0);
    UiTexture_GetOrLoad(0, gSceneBattleStatusTextureLoadNameStorage, 3, 0);
    HelpWindow_EnsureResourceAllocation();
    g->sharedWindowTexturesAllocated = 1;
}
