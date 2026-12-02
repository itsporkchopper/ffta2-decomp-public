#include "types.h"

typedef struct N { u32 f0; struct N *next; u32 startAddress; u32 sizeBytes; } N;
typedef struct L { u32 baseAddress; u32 sizeBytes; N *freeRegions; N *allocatedRegions; } L;

extern N *Heap_FindRegionByAddress(u32 address, N *n);
extern N *Pool_AllocEntryThunk(u32 a, u32 b, u32 c);
extern void Pool_FreeEntry(u32 pool, N *n);
extern void Heap_InsertFreeRegion(N *n, N **freeList, u32 entryPool);
extern void DList_Remove(N *n, N **h);

s32 Heap_FreeAddress(L *heap, u32 address, u32 entryPool, u32 poolIndex)
{
    N *allocatedRegion;
    N *freeRegion;

    allocatedRegion = Heap_FindRegionByAddress(address, heap->allocatedRegions);
    if (allocatedRegion == 0) {
        return 0;
    }
    freeRegion = Pool_AllocEntryThunk(entryPool, poolIndex, 0x14);
    freeRegion->startAddress = allocatedRegion->startAddress;
    freeRegion->sizeBytes = allocatedRegion->sizeBytes;
    Heap_InsertFreeRegion(freeRegion, &heap->freeRegions, entryPool);
    DList_Remove(allocatedRegion, &heap->allocatedRegions);
    Pool_FreeEntry(entryPool, allocatedRegion);
    return 1;
}
