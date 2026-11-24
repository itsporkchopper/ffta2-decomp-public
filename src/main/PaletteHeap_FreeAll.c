#include "types.h"
typedef struct { u32 f0, f4, f8, fc; } N;
typedef struct { u32 pad[2]; u32 f8, fc; } R;
extern struct { N *a; N *b; } data_0212f048;
extern u8 gHeapEntryPools[];
extern void DList_FreeAllToPool(void *, void *);
extern R *Pool_AllocEntryThunk(void *, u32, u32);
extern void DList_Append(R *, void *);
void PaletteHeap_FreeAll(void) {
    N *g = data_0212f048.b;
    R *r;
    DList_FreeAllToPool(&g->f8, gHeapEntryPools);
    DList_FreeAllToPool(&g->fc, gHeapEntryPools);
    r = Pool_AllocEntryThunk(gHeapEntryPools, 6, 0x14);
    r->f8 = g->f0;
    r->fc = g->f4;
    DList_Append(r, &g->f8);
}
