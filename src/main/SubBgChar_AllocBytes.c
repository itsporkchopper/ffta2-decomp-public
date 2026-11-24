#include "types.h"
typedef struct { u32 a, b, c, d, e; } E;
extern E gSubBgCharacterHeaps[];
extern u8 gHeapEntryPools[];

extern u32 Heap_AllocHead(E *, u32, void *, u32);
u32 SubBgChar_AllocBytes(u32 i, u32 n) {
    return Heap_AllocHead(&gSubBgCharacterHeaps[i], n, gHeapEntryPools, 3);
}
