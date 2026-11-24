#include "types.h"

extern u32 EfxPool_CreateLoadRequest(u32, u32, u32);
extern void DualScreen3D_SetEffectStatus(u32);
extern void DualScreen3D_SetEffectResourceId(u32);

s32 Efx_RequestMagicResource(u32 a, u32 b)
{
    if ((s32)a >= 0x152 && (s32)a <= 0x152 + 0xc) {
        DualScreen3D_SetEffectStatus(2);
        DualScreen3D_SetEffectResourceId((u16)a);
        return -1;
    }
    return EfxPool_CreateLoadRequest(3, a, b);
}
