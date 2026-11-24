#include "types.h"
typedef struct { u32 f0; u32 f4; u32 freeRegions; u32 allocatedRegions; u32 f10; } E;
extern E gResourceHeaps[];
extern E gResourceHeapSizes[];
extern char gResourceHeapEntryPools[];
extern struct { u32 baseAddress; u32 remainingBytes; } gResourceHeapArena;
extern void DList_FreeAllToPool(void *a, void *b);
extern void ResourceHeap_ClearEntryPool(void);
extern void Mem_FreeThunk(u32 a);
extern void RenderScratch_Shutdown(void);
void ResourceHeap_Shutdown(void)
{
    u8 i = 0;
    goto cond;
body:
    if (i != 4) {
        E *heap = &gResourceHeaps[i];
        DList_FreeAllToPool(&heap->freeRegions, gResourceHeapEntryPools);
        DList_FreeAllToPool(&heap->allocatedRegions, gResourceHeapEntryPools);
        gResourceHeaps[i].f0 = 0;
        gResourceHeapSizes[i].f0 = 0;
    }
    i++;
cond:
    if (i < 5) goto body;
    ResourceHeap_ClearEntryPool();
    if (gResourceHeapArena.baseAddress != 0) {
        Mem_FreeThunk(gResourceHeapArena.baseAddress);
        gResourceHeapArena.baseAddress = 0;
    }
    RenderScratch_Shutdown();
}
