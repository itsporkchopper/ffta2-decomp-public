#include "types.h"
typedef struct { u32 a, b, c, d, e; } E;
extern E gSubBgCharacterHeaps[];
extern u8 gHeapEntryPools[];

extern u32 func_020864ac(E *, u32, void *, u32);
u32 func_020a2120(u32 i, u32 n) {
    return func_020864ac(&gSubBgCharacterHeaps[i], n, gHeapEntryPools, 3);
}
