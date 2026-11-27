#include "types.h"

extern struct {
    u32 w0;
    u32 w4;
    u32 w8;
    u32 wc;
} gEfxPoolSharedMagicResourceHandle;
extern s32 Efx_GetHandleStatus(u32);

BOOL EfxPool_IsSharedEfxLoadReady(void)
{
    if (gEfxPoolSharedMagicResourceHandle.w8 == 0) {
        return 1;
    }
    return Efx_GetHandleStatus(gEfxPoolSharedMagicResourceHandle.w8) == 2;
}
