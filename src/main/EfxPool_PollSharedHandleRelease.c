#include "types.h"

extern u32 data_02128014;
extern s32 Efx_GetHandleStatus(u32);

BOOL EfxPool_PollSharedHandleRelease(void)
{
    if (data_02128014 == 0) {
        return 1;
    }
    if (Efx_GetHandleStatus(data_02128014) != 5) {
        return 0;
    }
    data_02128014 = 0;
    return 1;
}
