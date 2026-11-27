#include "types.h"
extern struct { u8 pad[0x28]; u32 f28; u32 f2c; u32 padx[3]; u32 f3c; u32 f40; } gResourceHeaps;
extern u8 gResourceHeapEntryPools[];
extern u8 gResourceHeapAllocatedRegionFreeList[];
extern u8 gResourceHeapAllocatedRegionUsedListAndId[];
extern void DList_FreeAllToPool(void *, void *);
extern void Mem_FreeThunk(u32);
void ResourceHeap_ReleaseAllocatedRegion(void)
{
    DList_FreeAllToPool(gResourceHeapAllocatedRegionFreeList, gResourceHeapEntryPools);
    DList_FreeAllToPool(gResourceHeapAllocatedRegionUsedListAndId, gResourceHeapEntryPools);
    if (gResourceHeaps.f3c == 0) return;
    Mem_FreeThunk(gResourceHeaps.f3c);
    gResourceHeaps.f3c = 0;
}
