#include "types.h"
typedef struct { u32 a, b, c, d, e; } E;
extern E gSubBgCharacterHeaps[];
extern u8 gHeapEntryPools[];

extern u32 func_020865d0(E *, u32, void *, u32);
u32 func_020a21c8(u32 i, u32 n) {
    return func_020865d0(&gSubBgCharacterHeaps[i], gSubBgCharacterHeaps[i].a + (n << 5), gHeapEntryPools, 3);
}
