#pragma opt_propagation off
#include "types.h"

typedef struct {
    u8 *start;
    u8 *end;
} Range;

typedef struct {
    u32 f0;
    u32 f4;
    u32 f8;
    u32 fc;
    u32 f10;
    u32 f14;
    u32 start;
    u32 end;
    u32 f20;
    u32 freeBlockHead;
    u32 freeBlockTail;
    u32 f2c;
    u32 f30;
    u16 f34;
    u16 f36;
} Obj;

extern void NNSi_FndInitHeapHead(Obj *heapHead, u32 signature, u32 start, u32 end, u16 group);
extern u8 *ExpHeap_InitBlock(Range *r, u16 magic);

Obj *ExpHeap_Init(Obj *heapHead, u32 end, u16 group)
{
    Range r;
    u32 z;

    NNSi_FndInitHeapHead(heapHead, 0x45585048, (u32)heapHead + 0x38, end, group);
    z = 0;
    heapHead->f34 = z;
    z &= ~1;
    heapHead->f36 = z;
    r.start = (u8 *)heapHead->start;
    r.end = (u8 *)heapHead->end;
    heapHead->freeBlockHead = (u32)ExpHeap_InitBlock(&r, 0x4652);
    heapHead->freeBlockTail = heapHead->freeBlockHead;
    heapHead->f2c = 0;
    heapHead->f30 = 0;
    return heapHead;
}
