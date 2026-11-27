#include "types.h"

extern struct {
    u8 pad[0x14];
    u32 w14;
    u8 b18;
    u8 b19;
} gEfxPoolSharedMagicResourceHandle;
extern s32 Efx_GetHandleStatus(u32);
extern s32 Efx_IsHandleSequenceActive(u32);
extern void Efx_RequestCurrentHandleReleaseAndReset(void);

u32 Efx_PollCurrentPlaybackComplete(void)
{
    if (gEfxPoolSharedMagicResourceHandle.w14 == 0) {
        return 0;
    }
    if (gEfxPoolSharedMagicResourceHandle.b18 == 1) {
        return 1;
    }
    if (Efx_GetHandleStatus(gEfxPoolSharedMagicResourceHandle.w14) == 5) {
        Efx_RequestCurrentHandleReleaseAndReset();
        return 1;
    }
    if (gEfxPoolSharedMagicResourceHandle.b19 != 0) {
        if (Efx_IsHandleSequenceActive(gEfxPoolSharedMagicResourceHandle.w14) == 0) {
            return 1;
        }
    }
    return 0;
}
