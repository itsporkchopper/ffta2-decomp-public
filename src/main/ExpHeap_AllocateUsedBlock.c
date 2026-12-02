#include "types.h"

typedef struct {
    u32 start;
    u32 end;
} Range;

typedef struct {
    u8 *head;
    u8 *tail;
} L2;

typedef struct {
    u16 group : 8;
    u16 align : 7;
    u16 flag : 1;
} Attr;

typedef struct {
    u16 group : 8;
    u16 align : 7;
    u16 flag : 1;
} Attr2;

typedef struct {
    u16 magic;
    u16 attr;
    u32 size;
    u32 prev;
    u32 next;
} Blk;

typedef struct {
    u8 pad[8];
    L2 used;
    u16 groupId;
} Heap;

extern void ExpHeap_GetAllocationRegion(Range *r, void *blk);
extern void *ExpHeap_RemoveBlock(L2 *l, void *blk);
extern Blk *ExpHeap_InitBlock(Range *r, u16 magic);
extern void *ExpHeap_InsertBlockAfter(L2 *l, void *n, void *after);
extern void MIi_CpuClear32(u32 a, u32 b, u32 c);

u32 ExpHeap_AllocateUsedBlock(Heap *heap, void *blk, u32 addr, u32 size, u16 flag)
{
    Range lo;
    Range hi;
    Range mid;
    void *afterBlock;
    Blk *usedBlock;
    u32 gap;
    u32 e;
    u32 groupId;
    u32 headerStart;

    ExpHeap_GetAllocationRegion(&lo, blk);
    headerStart = addr - 0x10;
    hi.end = lo.end;
    lo.end = headerStart;
    hi.start = size + addr;
    afterBlock = ExpHeap_RemoveBlock((L2 *)heap, blk);
    if (lo.end - lo.start >= 0x14) {
        afterBlock = ExpHeap_InsertBlockAfter((L2 *)heap, ExpHeap_InitBlock(&lo, 0x4652), afterBlock);
    } else {
        lo.end = lo.start;
    }
    if (hi.end - hi.start >= 0x14) {
        ExpHeap_InsertBlockAfter((L2 *)heap, ExpHeap_InitBlock(&hi, 0x4652), afterBlock);
    } else {
        hi.start = hi.end;
    }
    gap = hi.start - lo.end;
    if ((u8)*(u32 *)((u8 *)heap - 4) & 1) {
        MIi_CpuClear32(0, lo.end, gap);
    }
    mid.start = headerStart;
    mid.end = hi.start;
    usedBlock = ExpHeap_InitBlock(&mid, 0x5544);
    usedBlock->attr &= ~0x8000;
    usedBlock->attr |= (flag & 1) << 15;
    e = lo.end;
    usedBlock->attr &= ~0x7f00;
    usedBlock->attr |= (((u16)((u32)usedBlock - e)) & 0x7f) << 8;
    groupId = heap->groupId & 0xff;
    usedBlock->attr &= ~0xff;
    usedBlock->attr |= groupId;
    ExpHeap_InsertBlockAfter((L2 *)((u8 *)heap + 8), usedBlock, *(void **)((u8 *)heap + 0xc));
    return addr;
}
