#include "types.h"
typedef struct { u32 pad[2]; u32 f8, fc; } N;
typedef struct { u32 pad[2]; u32 f8, fc; } R;
extern struct { N *a; N *b; } data_0212f048;
extern u8 gHeapEntryPools[];
extern N *Heap_FindRegionByAddress(N *, u32);
extern R *Pool_AllocEntryThunk(void *, u32, u32);
extern void Heap_InsertFreeRegion(R *, void *, void *);
extern void DList_Remove(N *, void *);
extern void Pool_FreeEntry(void *, N *);
u32 PaletteHeap_Free(N *p) {
    N *g = data_0212f048.b;
    N *e = Heap_FindRegionByAddress(p, g->fc);
    R *r;
    if (e == 0) {
        return 0;
    }
    r = Pool_AllocEntryThunk(gHeapEntryPools, 6, 0x14);
    r->f8 = e->f8;
    r->fc = e->fc;
    Heap_InsertFreeRegion(r, &g->f8, gHeapEntryPools);
    DList_Remove(e, &g->fc);
    Pool_FreeEntry(gHeapEntryPools, e);
    return 1;
}
