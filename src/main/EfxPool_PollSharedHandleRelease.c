#include "types.h"

extern u32 gEfxPoolSharedMagicResourceHandle;
extern s32 Efx_GetHandleStatus(u32);

BOOL EfxPool_PollSharedHandleRelease(void)
{
    if (gEfxPoolSharedMagicResourceHandle == 0) {
        return 1;
    }
    if (Efx_GetHandleStatus(gEfxPoolSharedMagicResourceHandle) != 5) {
        return 0;
    }
    gEfxPoolSharedMagicResourceHandle = 0;
    return 1;
}
