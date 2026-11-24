#include "types.h"
extern u8 gResourceHeaps[];
extern u8 gResourceHeapEntryPools[];
extern s32 Heap_AllocTail(void *, u32, void *, s32);
s32 ResourceHeap_AllocTail(u32 heapId, u32 sizeBytes)
{
    s32 address;
    if (sizeBytes == 0) return 0;
    if (sizeBytes & 3) sizeBytes += 4 - (sizeBytes & 3);
    if (heapId == 4) {
        address = Heap_AllocTail(gResourceHeaps + heapId * 0x14, sizeBytes, gResourceHeapEntryPools, 3);
    } else {
        address = Heap_AllocTail(gResourceHeaps + heapId * 0x14, sizeBytes, gResourceHeapEntryPools, 4);
    }
    if (address == -1) address = 0;
    return address;
}
