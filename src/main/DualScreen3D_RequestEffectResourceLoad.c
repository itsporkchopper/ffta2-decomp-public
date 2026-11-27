#include "types.h"
extern struct { u16 h0; u16 p2; u32 f4; u32 f8; } gDualScreen3D;
extern u32 EfxPool_CreateLoadRequest(s32, u32, s32);
void DualScreen3D_RequestEffectResourceLoad(void)
{
    gDualScreen3D.f8 = EfxPool_CreateLoadRequest(3, gDualScreen3D.h0, 1);
}
