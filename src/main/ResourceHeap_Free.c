#include "types.h"
extern u8 gResourceHeaps[];
extern u8 gResourceHeapEntryPools[];
extern s32 func_020865d0(void *, u32, void *, s32);
s32 ResourceHeap_Free(u32 a, u32 b)
{
    if (a == 4) {
        return func_020865d0(gResourceHeaps + a * 0x14, b, gResourceHeapEntryPools, 3);
    } else {
        return func_020865d0(gResourceHeaps + a * 0x14, b, gResourceHeapEntryPools, 4);
    }
}
