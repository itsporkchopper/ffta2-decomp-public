#include "types.h"
typedef struct { u32 a, b, c, d, e; } E;
extern E gGraphicsHeapFreeLists[];
extern u32 Scene_GetCurrentId(void);
extern void Heap_SumRegionSizes(u32);
void GraphicsHeap_GetFreeSizeById(u32 i) {
    if (Scene_GetCurrentId() == 9 && i == 1) {
        i = 8;
    }
    Heap_SumRegionSizes(gGraphicsHeapFreeLists[i].a);
}
