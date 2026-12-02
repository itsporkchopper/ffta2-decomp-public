#include "types.h"
typedef struct { u32 baseAddress, sizeBytes, freeRegions, allocatedRegions; } TextureHeapDescriptor;
typedef struct { u32 pad[2]; u32 startAddress, sizeBytes; } TextureHeapRegion;
extern struct { TextureHeapDescriptor *textureHeap; TextureHeapDescriptor *paletteHeap; } gGraphicsHeapRuntimeState;
extern u8 gHeapEntryPools[];
extern void DList_FreeAllToPool(void *, void *);
extern TextureHeapRegion *Pool_AllocEntryThunk(void *, u32, u32);
extern void DList_Append(TextureHeapRegion *, void *);
void TextureHeap_FreeAll(void) {
    TextureHeapDescriptor *heap = gGraphicsHeapRuntimeState.textureHeap;
    TextureHeapRegion *freeRegion;
    DList_FreeAllToPool(&heap->freeRegions, gHeapEntryPools);
    DList_FreeAllToPool(&heap->allocatedRegions, gHeapEntryPools);
    freeRegion = Pool_AllocEntryThunk(gHeapEntryPools, 6, 0x14);
    freeRegion->startAddress = heap->baseAddress;
    freeRegion->sizeBytes = heap->sizeBytes;
    DList_Append(freeRegion, &heap->freeRegions);
}
