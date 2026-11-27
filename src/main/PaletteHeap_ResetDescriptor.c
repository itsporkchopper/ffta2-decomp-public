#include "types.h"
extern struct { u32 *a; u32 *b; } gGraphicsHeapRuntimeState;
extern u8 gHeapEntryPools[];
extern void Heap_ResetDescriptor(u32 *, void *);
void PaletteHeap_ResetDescriptor(void) {
    Heap_ResetDescriptor(gGraphicsHeapRuntimeState.b, gHeapEntryPools);
}
