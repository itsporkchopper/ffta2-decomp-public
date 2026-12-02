#include "types.h"
typedef struct { u32 pad[2]; u32 f8, fc; } N;
typedef struct { u32 pad[2]; u32 startAddress, sizeBytes; } TextureHeapRegion;
extern struct { N *textureHeap; N *paletteHeap; } gGraphicsHeapRuntimeState;
extern u8 gHeapEntryPools[];
extern N *Heap_FindRegionByAddress(N *, u32);
extern TextureHeapRegion *Pool_AllocEntryThunk(void *, u32, u32);
extern void Heap_InsertFreeRegion(TextureHeapRegion *, void *, void *);
extern void DList_Remove(N *, void *);
extern void Pool_FreeEntry(void *, N *);
u32 TextureHeap_Free(N *address) {
    N *heap = gGraphicsHeapRuntimeState.textureHeap;
    N *allocatedRegion = Heap_FindRegionByAddress(address, heap->fc);
    TextureHeapRegion *freeRegion;
    if (allocatedRegion == 0) {
        return 0;
    }
    freeRegion = Pool_AllocEntryThunk(gHeapEntryPools, 6, 0x14);
    freeRegion->startAddress = allocatedRegion->f8;
    freeRegion->sizeBytes = allocatedRegion->fc;
    Heap_InsertFreeRegion(freeRegion, &heap->f8, gHeapEntryPools);
    DList_Remove(allocatedRegion, &heap->fc);
    Pool_FreeEntry(gHeapEntryPools, allocatedRegion);
    return 1;
}
