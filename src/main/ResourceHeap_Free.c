#include "types.h"
extern u8 gResourceHeaps[];
extern u8 gResourceHeapEntryPools[];
extern s32 Heap_FreeAddress(void *, u32, void *, s32);
s32 ResourceHeap_Free(u32 heapId, u32 address)
{
    if (heapId == 4) {
        return Heap_FreeAddress(gResourceHeaps + heapId * 0x14, address, gResourceHeapEntryPools, 3);
    } else {
        return Heap_FreeAddress(gResourceHeaps + heapId * 0x14, address, gResourceHeapEntryPools, 4);
    }
}
