#include "types.h"
typedef struct { u32 a, b, c, d, e; } E;
extern E gHeaps[];
extern u8 gHeapEntryPools[];
extern u32 Scene_GetCurrentId(void);
extern void Heap_ResetDescriptor(E *, void *);
void GraphicsHeap_ResetById(u32 i) {
    if (Scene_GetCurrentId() == 9 && i == 1) {
        i = 8;
    }
    Heap_ResetDescriptor(&gHeaps[i], gHeapEntryPools);
}
