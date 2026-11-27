#include "types.h"

extern u32 gEfxPoolSharedMagicResourceHandle;
extern s32 Efx_GetHandleStatus(u32);

BOOL EfxPool_IsSharedHandleReady(void)
{
    return Efx_GetHandleStatus(gEfxPoolSharedMagicResourceHandle) == 2;
}
