#include "types.h"

extern u32 data_02128014;
extern s32 Efx_GetHandleStatus(u32);

BOOL EfxPool_IsSharedHandleReady(void)
{
    return Efx_GetHandleStatus(data_02128014) == 2;
}
