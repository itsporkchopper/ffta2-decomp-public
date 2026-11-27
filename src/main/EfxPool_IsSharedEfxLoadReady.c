#include "types.h"

extern struct {
    u32 w0;
    u32 w4;
    u32 w8;
    u32 wc;
} data_02128014;
extern s32 Efx_GetHandleStatus(u32);

BOOL EfxPool_IsSharedEfxLoadReady(void)
{
    if (data_02128014.w8 == 0) {
        return 1;
    }
    return Efx_GetHandleStatus(data_02128014.w8) == 2;
}
