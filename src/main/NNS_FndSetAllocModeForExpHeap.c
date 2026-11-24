#include "types.h"
typedef struct { u8 pad[0x36]; u16 flag; } Heap;
u32 NNS_FndSetAllocModeForExpHeap(Heap *h, u32 v)
{
    u32 old = h->flag & 1;
    h->flag &= ~1;
    h->flag |= v & 1;
    return old;
}