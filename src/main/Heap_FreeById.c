#include "types.h"
typedef struct { u32 a, b, c, d, e; } E;
extern E gHeaps[];
extern u8 gHeapEntryPools[];
extern u32 Scene_GetCurrentId(void);
extern u32 Heap_FreeAddress(E *, u32, void *, u32);
u32 Heap_FreeById(s32 i, u32 *p) {
    u32 r;
    if (Scene_GetCurrentId() == 9 && i == 1) {
        i = 8;
    }
    if (i < 8) {
        r = Heap_FreeAddress(&gHeaps[i], *p, gHeapEntryPools, 4);
    } else if (i < 13) {
        r = Heap_FreeAddress(&gHeaps[i], *p, gHeapEntryPools, 3);
    } else {
        r = Heap_FreeAddress(&gHeaps[i], *p, gHeapEntryPools, 6);
    }
    if (r != 0) {
        *p = -1;
    }
    return r;
}
