#include "types.h"
extern s32 Efx_BeginCurrentResourceLoad(u32 a, u32 b, u32 c);
extern void func_020915f0(u32 a);
extern void func_02091624(u32 a);
extern void func_02091658(void);
extern s32 Efx_IsCurrentResourceReady(void);
extern s32 func_0208890c(void);
extern void Scene_ReleaseSharedWindowTextures(void);
s32 EventScript_OpLoadCurrentEffectResource(u8 *self, u8 *p) {
    u32 b = (Efx_BeginCurrentResourceLoad(p[2], (u16)(p[3] | (p[4] << 8)), p[5]) != 0) ? 1 : 0;
    func_020915f0((u8)b);
    func_02091624(0);
    func_02091658();
    if (Efx_IsCurrentResourceReady() != 0) return 0x10;
    if (func_0208890c() != 0) Scene_ReleaseSharedWindowTextures();
    *(void **)(self + 0x1c) = (void *)Efx_IsCurrentResourceReady;
    return 0x15;
}
