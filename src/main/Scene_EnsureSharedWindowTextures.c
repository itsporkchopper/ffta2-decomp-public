#include "types.h"

typedef struct { u8 pad[0x60]; s32 f60; } G;
extern G gSceneRuntimeTaskAndSharedTextureControlStorage;
extern const char gSceneWindowGaugeTextureLoadNameStorage[];
extern const char gSceneBattleStatusTextureLoadNameStorage[];
extern s32 Scene_GetSubmode(void);
extern void UiTexture_EnsureSharedPixelPool(s32 a);
extern void UiTexture_GetOrLoad(s32 a, const char *s, s32 b, s32 c);
extern void HelpWindow_EnsureResourceAllocation(void);

void Scene_EnsureSharedWindowTextures(void)
{
    G *g = &gSceneRuntimeTaskAndSharedTextureControlStorage;
    if (Scene_GetSubmode() == 8) {
        return;
    }
    if (g->f60 != 0) {
        return;
    }
    UiTexture_EnsureSharedPixelPool(2);
    UiTexture_GetOrLoad(0, gSceneWindowGaugeTextureLoadNameStorage, 3, 0);
    UiTexture_GetOrLoad(0, gSceneBattleStatusTextureLoadNameStorage, 3, 0);
    HelpWindow_EnsureResourceAllocation();
    g->f60 = 1;
}
