#include "types.h"

extern struct {
    u8 pad[0x14];
    u32 w14;
    u8 b18;
    u8 b19;
} gEfxPoolSharedMagicResourceHandle;
extern struct {
    u8 pad[0x80];
    u32 w80;
} gEfxPoolResourceHeapOverrideIds;
extern s32 Efx_IsSequenceSelectorSupported(u32, u32, u32);
extern u32 Efx_StartHandleSequence(u32, u32);

u32 Efx_StartCurrentResourceSequence(u32 x)
{
    if (Efx_IsSequenceSelectorSupported(gEfxPoolResourceHeapOverrideIds.w80, gEfxPoolSharedMagicResourceHandle.w14, x) == 0) {
        return 0;
    }
    gEfxPoolSharedMagicResourceHandle.b19 = x;
    return Efx_StartHandleSequence(gEfxPoolSharedMagicResourceHandle.w14, x);
}
