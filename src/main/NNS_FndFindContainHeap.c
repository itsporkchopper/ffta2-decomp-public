#include "types.h"

extern u8 gFndHeapRootList[];
extern void *FndHeap_FindDeepestContainingHeap(void *heapList, u32 addr);

void *NNS_FndFindContainHeap(u32 addr)
{
    return FndHeap_FindDeepestContainingHeap(gFndHeapRootList, addr);
}
