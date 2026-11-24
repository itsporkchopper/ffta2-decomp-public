#include "types.h"
extern u8 gResourceHeaps[];
extern u8 gResourceHeapEntryPools[];
extern s32 Heap_FreeAddress(void *, u32, void *, s32);
s32 ResourceHeap_Free(u32 a, u32 b)
{
    if (a == 4) {
        return Heap_FreeAddress(gResourceHeaps + a * 0x14, b, gResourceHeapEntryPools, 3);
    } else {
        return Heap_FreeAddress(gResourceHeaps + a * 0x14, b, gResourceHeapEntryPools, 4);
    }
}
