#include "types.h"
extern struct { u32 *a; } data_0212f048;
extern u8 gHeapEntryPools[];
extern void Heap_ResetDescriptor(u32 *, void *);
void TextureHeap_ResetDescriptor(void) {
    Heap_ResetDescriptor(data_0212f048.a, gHeapEntryPools);
}
