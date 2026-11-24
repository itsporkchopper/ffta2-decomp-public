#pragma opt_propagation off
#include "types.h"
typedef struct { u32 baseOffset, sizeBytes, freeRegions, allocatedRegions, heapId; } E;
extern E gSubBgCharacterHeaps[];
extern u8 gHeapEntryPools[];

extern u32 Heap_AllocHead(E *, u32, void *, u32);
extern u32 FX_DivS32(u32, u32);
u16 SubBgChar_AllocTiles(u32 bgIndex, u32 tileCount) {
    u32 byteOffset = Heap_AllocHead(&gSubBgCharacterHeaps[bgIndex], tileCount << 5, gHeapEntryPools, 3);
    return FX_DivS32(byteOffset - gSubBgCharacterHeaps[bgIndex].baseOffset, 0x20);
}
