#include "types.h"

typedef struct N { u32 f0; struct N *next; u32 startAddress; u32 sizeBytes; } N;
typedef struct L { u32 baseAddress; u32 sizeBytes; N *freeRegions; N *allocatedRegions; } L;

extern N *Heap_FindFreeRegion(L *heap, u32 sizeBytes);
extern N *Pool_AllocEntryThunk(u32 a, u32 b, u32 c);
extern void Pool_FreeEntry(u32 pool, N *n);
extern void DList_Append(N *n, N **h);
extern void DList_Remove(N *n, N **h);

s32 Heap_AllocHead(L *heap, u32 sizeBytes, u32 entryPool, u32 poolIndex)
{
    N *freeRegion;
    N *allocatedRegion;

    freeRegion = Heap_FindFreeRegion(heap, sizeBytes);
    if (freeRegion != 0) {
        allocatedRegion = Pool_AllocEntryThunk(entryPool, poolIndex, 0x14);
        allocatedRegion->startAddress = freeRegion->startAddress;
        allocatedRegion->sizeBytes = sizeBytes;
        DList_Append(allocatedRegion, &heap->allocatedRegions);
        freeRegion->startAddress = freeRegion->startAddress + allocatedRegion->sizeBytes;
        freeRegion->sizeBytes = freeRegion->sizeBytes - allocatedRegion->sizeBytes;
        if (freeRegion->sizeBytes == 0) {
            DList_Remove(freeRegion, &heap->freeRegions);
            Pool_FreeEntry(entryPool, freeRegion);
        }
        return allocatedRegion->startAddress;
    }
    return -1;
}
