#include "types.h"
extern s32 func_02091608();
extern void func_02026024(void);
extern void func_02091624(u32 a);
extern void func_02091658(void);
extern s32 func_0208890c(void);
extern void Scene_EnsureSharedWindowTextures(void);
extern void Scene_FinishSharedWindowTextureRebinding(void);
s32 EventScript_OpReleaseCurrentEffectResource(u8 *self) {
    if (func_02091608() == 0) return 0x10;
    func_02026024();
    func_02091608(0);
    func_02091624(0);
    func_02091658();
    if (func_0208890c() == 0) return 0x10;
    Scene_EnsureSharedWindowTextures();
    *(void **)(self + 0x1c) = (void *)Scene_FinishSharedWindowTextureRebinding;
    return 0x15;
}
