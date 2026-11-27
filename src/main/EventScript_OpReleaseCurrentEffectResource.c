#include "types.h"
extern s32 func_02091608();
extern void Efx_RequestCurrentHandleReleaseAndReset(void);
extern void EventScript_SetSelectionCount(u32 a);
extern void EventScript_ClearSelectionValues(void);
extern s32 func_0208890c(void);
extern void Scene_EnsureSharedWindowTextures(void);
extern void Scene_FinishSharedWindowTextureRebinding(void);
s32 EventScript_OpReleaseCurrentEffectResource(u8 *self) {
    if (func_02091608() == 0) return 0x10;
    Efx_RequestCurrentHandleReleaseAndReset();
    func_02091608(0);
    EventScript_SetSelectionCount(0);
    EventScript_ClearSelectionValues();
    if (func_0208890c() == 0) return 0x10;
    Scene_EnsureSharedWindowTextures();
    *(void **)(self + 0x1c) = (void *)Scene_FinishSharedWindowTextureRebinding;
    return 0x15;
}
