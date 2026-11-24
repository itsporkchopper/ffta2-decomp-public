#include "types.h"

extern void DList_FreeAllToPool(void *, void *);

void Heap_ResetDescriptor(u8 *o, void *pool)
{
    *(u32 *)o = 0;
    *(u32 *)(o + 4) = 0;
    DList_FreeAllToPool(o + 8, pool);
    DList_FreeAllToPool(o + 0xc, pool);
}
