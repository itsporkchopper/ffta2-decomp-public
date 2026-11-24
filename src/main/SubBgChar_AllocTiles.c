#pragma opt_propagation off
#include "types.h"
typedef struct { u32 a, b, c, d, e; } E;
extern E gSubBgCharacterHeaps[];
extern u8 gHeapEntryPools[];

extern u32 Heap_AllocHead(E *, u32, void *, u32);
extern u32 FX_DivS32(u32, u32);
u16 SubBgChar_AllocTiles(u32 i, u32 n) {
    u32 r = Heap_AllocHead(&gSubBgCharacterHeaps[i], n << 5, gHeapEntryPools, 3);
    return FX_DivS32(r - gSubBgCharacterHeaps[i].a, 0x20);
}
