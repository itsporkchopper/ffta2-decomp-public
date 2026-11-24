#include "types.h"

typedef struct N { u32 f0; struct N *next; u32 startAddress; u32 sizeBytes; } N;
typedef struct L { u32 baseAddress; u32 sizeBytes; N *freeRegions; } L;

N *Heap_FindFreeRegion(L *heap, u32 sizeBytes)
{
    N *freeRegion = heap->freeRegions;
    goto cond;
body:
    if (sizeBytes <= freeRegion->sizeBytes) {
        return freeRegion;
    }
    freeRegion = freeRegion->next;
cond:
    if (freeRegion != 0) goto body;
    return 0;
}
