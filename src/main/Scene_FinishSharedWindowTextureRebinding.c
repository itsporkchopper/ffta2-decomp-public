#include "types.h"

typedef struct { u8 pad[0x60]; s32 f60; } G;
extern G gSceneRuntimeTaskAndSharedTextureControlStorage;
extern s32 Scene_GetSubmode(void);
extern s32 UiResource_AreLoadsComplete(void);
extern void UiWindow_UpdateSharedImageTextureBindings(s32 a);

s32 Scene_FinishSharedWindowTextureRebinding(void)
{
    G *g = &gSceneRuntimeTaskAndSharedTextureControlStorage;
    if (Scene_GetSubmode() == 8) {
        return 1;
    }
    if (g->f60 == 0) {
        return 1;
    }
    if (UiResource_AreLoadsComplete() == 0) {
        return 0;
    }
    UiWindow_UpdateSharedImageTextureBindings(1);
    return 1;
}
