#include "types.h"

extern struct {
    u32 w0;
    u32 w4;
    u32 w8;
    u32 wc;
} gEfxPoolSharedMagicResourceHandle;
extern u32 EfxPool_CreateLoadRequest(u32, u32, u32);

void EfxPool_BeginSharedEfxLoad(s32 a)
{
    if (gEfxPoolSharedMagicResourceHandle.w8 != 0) {
        return;
    }
    if (a >= 8) {
        return;
    }
    gEfxPoolSharedMagicResourceHandle.w8 = EfxPool_CreateLoadRequest(8, a, 1);
}
