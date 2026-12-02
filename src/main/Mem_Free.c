#include "types.h"

extern u32 NNS_FndFindContainHeap(u32 addr);
extern void NNS_FndFreeToExpHeap(u32 heap, u32 memBlock);

void Mem_Free(u32 ptr)
{
    if (ptr == 0) {
        return;
    }
    NNS_FndFreeToExpHeap(NNS_FndFindContainHeap(ptr), ptr);
}
