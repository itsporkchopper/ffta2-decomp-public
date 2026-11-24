#include "types.h"
extern struct { u32 *a; u32 *b; } data_0212f048;
extern u8 gHeapEntryPools[];
extern void Heap_ResetDescriptor(u32 *, void *);
void func_020a25c8(void) {
    Heap_ResetDescriptor(data_0212f048.b, gHeapEntryPools);
}
