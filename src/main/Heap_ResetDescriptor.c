#include "types.h"

extern void DList_FreeAllToPool(void *, void *);

void Heap_ResetDescriptor(u8 *heap, void *pool)
{
    *(u32 *)heap = 0;
    *(u32 *)(heap + 4) = 0;
    DList_FreeAllToPool(heap + 8, pool);
    DList_FreeAllToPool(heap + 0xc, pool);
}
