#include "types.h"
typedef struct { u32 baseAddress, sizeBytes, freeRegions, allocatedRegions; } N;
typedef struct { u32 pad[2]; u32 startAddress, sizeBytes; } R;
extern struct { N *textureHeap; N *paletteHeap; } gGraphicsHeapRuntimeState;
extern u8 gHeapEntryPools[];
extern void DList_FreeAllToPool(void *, void *);
extern R *Pool_AllocEntryThunk(void *, u32, u32);
extern void DList_Append(R *, void *);
void TextureHeap_FreeAll(void) {
    N *heap = gGraphicsHeapRuntimeState.textureHeap;
    R *freeRegion;
    DList_FreeAllToPool(&heap->freeRegions, gHeapEntryPools);
    DList_FreeAllToPool(&heap->allocatedRegions, gHeapEntryPools);
    freeRegion = Pool_AllocEntryThunk(gHeapEntryPools, 6, 0x14);
    freeRegion->startAddress = heap->baseAddress;
    freeRegion->sizeBytes = heap->sizeBytes;
    DList_Append(freeRegion, &heap->freeRegions);
}
