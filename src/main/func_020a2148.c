#pragma opt_propagation off
#include "types.h"
typedef struct { u32 a, b, c, d, e; } E;
extern E gSubBgCharacterHeaps[];
extern u8 gHeapEntryPools[];

extern u32 func_020864ac(E *, u32, void *, u32);
extern u32 FX_DivS32(u32, u32);
u16 func_020a2148(u32 i, u32 n) {
    u32 r = func_020864ac(&gSubBgCharacterHeaps[i], n << 5, gHeapEntryPools, 3);
    return FX_DivS32(r - gSubBgCharacterHeaps[i].a, 0x20);
}
