#include "types.h"

extern u8 data_0212199c[];
extern void *FndHeap_FindDeepestContainingHeap(void *l, u32 addr);

void *NNS_FndFindContainHeap(u32 addr)
{
    return FndHeap_FindDeepestContainingHeap(data_0212199c, addr);
}
