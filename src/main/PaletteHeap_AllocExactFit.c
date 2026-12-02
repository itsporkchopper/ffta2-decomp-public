#include "types.h"
typedef struct { u32 pad[2]; u32 f8, fc; } N;
typedef struct { u32 pad[2]; u32 startAddress, sizeBytes; } PaletteHeapRegion;
extern struct { N *textureHeap; N *paletteHeap; } gGraphicsHeapRuntimeState;
extern u8 gHeapEntryPools[];
extern N *Heap_FindExactFreeRegion(N *, u32);
extern PaletteHeapRegion *Pool_AllocEntryThunk(void *, u32, u32);
extern void DList_Append(PaletteHeapRegion *, void *);
extern void DList_Remove(N *, void *);
extern void Pool_FreeEntry(void *, N *);
extern void Graphics_RecordUntrackedPaletteAllocation(u32);
u32 PaletteHeap_AllocExactFit(u32 sizeBytes) {
    PaletteHeapRegion *allocatedRegion;
    N *heap = gGraphicsHeapRuntimeState.paletteHeap;
    N *freeRegion = Heap_FindExactFreeRegion(heap, sizeBytes);
    if (freeRegion != 0) {
        allocatedRegion = Pool_AllocEntryThunk(gHeapEntryPools, 6, 0x14);
        allocatedRegion->startAddress = freeRegion->f8;
        allocatedRegion->sizeBytes = sizeBytes;
        DList_Append(allocatedRegion, &heap->fc);
        freeRegion->f8 = freeRegion->f8 + allocatedRegion->sizeBytes;
        freeRegion->fc = freeRegion->fc - allocatedRegion->sizeBytes;
        if (freeRegion->fc == 0) {
            DList_Remove(freeRegion, &heap->f8);
            Pool_FreeEntry(gHeapEntryPools, freeRegion);
        }
        Graphics_RecordUntrackedPaletteAllocation(allocatedRegion->startAddress);
        return allocatedRegion->startAddress;
    }
    return -1;
}
