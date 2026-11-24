#include "types.h"

extern u32 ExpHeap_AllocateHead(void *h, u32 size, u32 align);
extern u32 ExpHeap_AllocateTail(void *h, u32 size, u32 align);

u32 NNS_FndAllocFromExpHeapEx(void *heap, u32 sizeBytes, s32 alignment)
{
    if (sizeBytes == 0) {
        sizeBytes = 1;
    }
    sizeBytes = (sizeBytes + 3) & ~3;
    if (alignment >= 0) {
        return ExpHeap_AllocateHead(heap, sizeBytes, alignment);
    }
    return ExpHeap_AllocateTail(heap, sizeBytes, -alignment);
}
