#include "types.h"
typedef struct { u32 baseAddress, sizeBytes, freeRegions, allocatedRegions; } PaletteHeapDescriptor;
typedef struct { u32 pad[2]; u32 startAddress, sizeBytes; } PaletteHeapRegion;
extern struct { PaletteHeapDescriptor *textureHeap; PaletteHeapDescriptor *paletteHeap; } gGraphicsHeapRuntimeState;
extern u8 gHeapEntryPools[];
extern void DList_FreeAllToPool(void *, void *);
extern PaletteHeapRegion *Pool_AllocEntryThunk(void *, u32, u32);
extern void DList_Append(PaletteHeapRegion *, void *);
void PaletteHeap_FreeAll(void) {
    PaletteHeapDescriptor *heap = gGraphicsHeapRuntimeState.paletteHeap;
    PaletteHeapRegion *freeRegion;
    DList_FreeAllToPool(&heap->freeRegions, gHeapEntryPools);
    DList_FreeAllToPool(&heap->allocatedRegions, gHeapEntryPools);
    freeRegion = Pool_AllocEntryThunk(gHeapEntryPools, 6, 0x14);
    freeRegion->startAddress = heap->baseAddress;
    freeRegion->sizeBytes = heap->sizeBytes;
    DList_Append(freeRegion, &heap->freeRegions);
}
