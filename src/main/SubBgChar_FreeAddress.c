#include "types.h"
typedef struct { u32 a, b, c, d, e; } E;
extern E gSubBgCharacterHeaps[];
extern u8 gHeapEntryPools[];

extern u32 Heap_FreeAddress(E *, u32, void *, u32);
u32 SubBgChar_FreeAddress(u32 i, u32 n) {
    if (n == -1) {
        return 0;
    }
    return Heap_FreeAddress(&gSubBgCharacterHeaps[i], n, gHeapEntryPools, 3);
}
