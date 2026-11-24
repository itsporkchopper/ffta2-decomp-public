#include "types.h"
extern u8 gResourceHeaps[];
extern u8 gResourceHeapEntryPools[];
extern u32 gResourceHeapIds[];
extern void Heap_ResetDescriptor(void *, void *);
void ResourceHeap_ResetById(u32 heapId)
{
    u32 descriptorOffset = heapId * 0x14;
    Heap_ResetDescriptor(gResourceHeaps + descriptorOffset, gResourceHeapEntryPools);
    *(u32 *)((u8 *)gResourceHeapIds + descriptorOffset) = heapId;
}
