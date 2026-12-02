#include "types.h"

typedef struct {
    u8 pad0[0x18];
    u32 f18;
    u32 f1c;
    u8 pad20[4];
    u32 f24;
    u32 f28;
    u32 f2c;
} H;

extern void NNSi_FndInitHeapHead(H *heapHead, u32 sig, void *heapStart, u32 heapEnd, u32 options);

H *FrmHeap_Init(H *start, u32 heapEnd, u32 b)
{
    NNSi_FndInitHeapHead(start, 0x46524d48, (u8 *)start + 0x30, heapEnd, b);
    start->f24 = start->f18;
    start->f28 = start->f1c;
    start->f2c = 0;
    return start;
}
