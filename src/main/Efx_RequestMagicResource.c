#include "types.h"
#include "dual_screen_3d_state.h"

extern u32 EfxPool_CreateLoadRequest(u32, u32, u32);
extern void DualScreen3D_SetEffectStatus(u32);

s32 Efx_RequestMagicResource(u32 magicResourceId, u32 sequenceResourceIndex)
{
    if ((s32)magicResourceId >= 0x152 && (s32)magicResourceId <= 0x152 + 0xc) {
        DualScreen3D_SetEffectStatus(2);
        DualScreen3D_SetEffectResourceId((u16)magicResourceId);
        return -1;
    }
    return EfxPool_CreateLoadRequest(3, magicResourceId, sequenceResourceIndex);
}
