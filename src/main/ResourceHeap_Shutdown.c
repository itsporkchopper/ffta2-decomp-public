#include "types.h"
typedef struct { u32 f0; u32 f4; u32 f8; u32 fc; u32 f10; } E;
extern E gResourceHeaps[];
extern E gResourceHeapSizes[];
extern char gResourceHeapEntryPools[];
extern struct { u32 f0; u32 f4; } gResourceHeapArena;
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
        E *e = &gResourceHeaps[i];
        DList_FreeAllToPool(&e->f8, gResourceHeapEntryPools);
        DList_FreeAllToPool(&e->fc, gResourceHeapEntryPools);
        gResourceHeaps[i].f0 = 0;
        gResourceHeapSizes[i].f0 = 0;
    }
    i++;
cond:
    if (i < 5) goto body;
    ResourceHeap_ClearEntryPool();
    if (gResourceHeapArena.f0 != 0) {
        Mem_FreeThunk(gResourceHeapArena.f0);
        gResourceHeapArena.f0 = 0;
    }
    RenderScratch_Shutdown();
}
