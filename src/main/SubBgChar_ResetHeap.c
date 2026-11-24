#include "types.h"
typedef struct { u32 a, b, c, d, e; } E;
extern E gSubBgCharacterHeaps[];
extern u8 gHeapEntryPools[];

extern void Heap_ResetDescriptor(E *, void *);
void SubBgChar_ResetHeap(u32 i) {
    Heap_ResetDescriptor(&gSubBgCharacterHeaps[i], gHeapEntryPools);
}
