#include "types.h"

typedef struct { u8 pad[8]; u32 f8; u32 fc; } R;

extern void DList_FreeAllToPool(void *, void *);
extern R *Pool_AllocEntryThunk(void *, u32, u32);
extern void DList_Append(void *, void *);

void Heap_ResetFreeRegions(u8 *o, void *pool, u32 idx)
{
    R *r;
    DList_FreeAllToPool(o + 8, pool);
    DList_FreeAllToPool(o + 0xc, pool);
    r = Pool_AllocEntryThunk(pool, idx, 0x14);
    r->f8 = *(u32 *)o;
    r->fc = *(u32 *)(o + 4);
    DList_Append(r, o + 8);
}
