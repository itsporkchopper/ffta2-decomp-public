#include "types.h"

extern struct {
    u32 w0;
    u32 w4;
    u32 w8;
    u32 wc;
} data_02128014;
extern u32 EfxPool_CreateLoadRequest(u32, u32, u32);

void EfxPool_BeginSharedEfxLoad(s32 a)
{
    if (data_02128014.w8 != 0) {
        return;
    }
    if (a >= 8) {
        return;
    }
    data_02128014.w8 = EfxPool_CreateLoadRequest(8, a, 1);
}
