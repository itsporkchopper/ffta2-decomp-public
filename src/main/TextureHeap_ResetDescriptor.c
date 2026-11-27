#include "types.h"
extern struct { u32 *a; } gGraphicsHeapRuntimeState;
extern u8 gHeapEntryPools[];
extern void Heap_ResetDescriptor(u32 *, void *);
void TextureHeap_ResetDescriptor(void) {
    Heap_ResetDescriptor(gGraphicsHeapRuntimeState.a, gHeapEntryPools);
}
