#include "types.h"
typedef struct { u32 a, b, c, d, e; } E;
extern E gHeaps[];
extern u8 gHeapEntryPools[];
extern u32 Scene_GetCurrentId(void);
extern u32 Heap_AllocTail(E *, u32, void *, u32);
u32 GraphicsHeap_AllocTailById(s32 i, u32 n) {
    n = (n + 15) & ~15;
    if (Scene_GetCurrentId() == 9 && i == 1) {
        i = 8;
    }
    if (i < 8) {
        return Heap_AllocTail(&gHeaps[i], n, gHeapEntryPools, 4);
    } else if (i < 13) {
        return Heap_AllocTail(&gHeaps[i], n, gHeapEntryPools, 3);
    } else {
        return Heap_AllocTail(&gHeaps[i], n, gHeapEntryPools, 6);
    }
}
