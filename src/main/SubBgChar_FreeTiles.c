#include "types.h"
typedef struct { u32 baseOffset, sizeBytes, freeRegions, allocatedRegions, heapId; } E;
extern E gSubBgCharacterHeaps[];
extern u8 gHeapEntryPools[];

extern u32 Heap_FreeAddress(E *, u32, void *, u32);
u32 SubBgChar_FreeTiles(u32 bgIndex, u32 tileIndex) {
    return Heap_FreeAddress(&gSubBgCharacterHeaps[bgIndex], gSubBgCharacterHeaps[bgIndex].baseOffset + (tileIndex << 5), gHeapEntryPools, 3);
}
