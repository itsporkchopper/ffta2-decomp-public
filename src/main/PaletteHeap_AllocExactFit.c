#include "types.h"
typedef struct { u32 pad[2]; u32 f8, fc; } N;
typedef struct { u32 pad[2]; u32 f8, fc; } R;
extern struct { N *a; N *b; } data_0212f048;
extern u8 gHeapEntryPools[];
extern N *Heap_FindExactFreeRegion(N *, u32);
extern R *Pool_AllocEntryThunk(void *, u32, u32);
extern void DList_Append(R *, void *);
extern void DList_Remove(N *, void *);
extern void Pool_FreeEntry(void *, N *);
extern void func_02087ce0(u32);
u32 PaletteHeap_AllocExactFit(u32 n) {
    R *r;
    N *g = data_0212f048.b;
    N *e = Heap_FindExactFreeRegion(g, n);
    if (e != 0) {
        r = Pool_AllocEntryThunk(gHeapEntryPools, 6, 0x14);
        r->f8 = e->f8;
        r->fc = n;
        DList_Append(r, &g->fc);
        e->f8 = e->f8 + r->fc;
        e->fc = e->fc - r->fc;
        if (e->fc == 0) {
            DList_Remove(e, &g->f8);
            Pool_FreeEntry(gHeapEntryPools, e);
        }
        func_02087ce0(r->f8);
        return r->f8;
    }
    return -1;
}
