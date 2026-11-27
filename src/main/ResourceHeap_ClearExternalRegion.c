#include "types.h"
extern struct { u8 pad[0x28]; u32 f28; u32 f2c; u32 f3c; u32 f40; } gResourceHeaps;
extern u8 gResourceHeapEntryPools[];
extern u8 gResourceHeapExternalRegionFreeList[];
extern u8 gResourceHeapExternalRegionUsedList[];
extern void DList_FreeAllToPool(void *, void *);
void ResourceHeap_ClearExternalRegion(void)
{
    DList_FreeAllToPool(gResourceHeapExternalRegionFreeList, gResourceHeapEntryPools);
    DList_FreeAllToPool(gResourceHeapExternalRegionUsedList, gResourceHeapEntryPools);
    gResourceHeaps.f28 = 0;
    gResourceHeaps.f2c = 0;
}
