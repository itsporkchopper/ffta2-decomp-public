#include "types.h"

extern struct {
    u8 pad[0x80];
    u32 w80;
} gEfxPoolResourceHeapOverrideIds;
extern struct {
    u8 pad[0x14];
    u32 w14;
} data_02128014;
extern s32 Efx_GetHandleStatus(u32);

u32 Efx_IsCurrentResourceReady(void)
{
    if (gEfxPoolResourceHeapOverrideIds.w80 == 0) {
        return 1;
    }
    return Efx_GetHandleStatus(data_02128014.w14) == 2;
}
