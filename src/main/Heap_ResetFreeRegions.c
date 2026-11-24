#include "types.h"

typedef struct { u8 pad[8]; u32 startAddress; u32 sizeBytes; } R;

extern void DList_FreeAllToPool(void *, void *);
extern R *Pool_AllocEntryThunk(void *, u32, u32);
extern void DList_Append(void *, void *);

void Heap_ResetFreeRegions(u8 *heap, void *pool, u32 poolIndex)
{
    R *freeRegion;
    DList_FreeAllToPool(heap + 8, pool);
    DList_FreeAllToPool(heap + 0xc, pool);
    freeRegion = Pool_AllocEntryThunk(pool, poolIndex, 0x14);
    freeRegion->startAddress = *(u32 *)heap;
    freeRegion->sizeBytes = *(u32 *)(heap + 4);
    DList_Append(freeRegion, heap + 8);
}
