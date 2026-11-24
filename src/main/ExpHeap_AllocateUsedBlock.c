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
    u16 grp;
} Heap;

extern void ExpHeap_GetAllocationRegion(Range *r, void *blk);
extern void *ExpHeap_RemoveBlock(L2 *l, void *blk);
extern Blk *ExpHeap_InitBlock(Range *r, u16 magic);
extern void *ExpHeap_InsertBlockAfter(L2 *l, void *n, void *after);
extern void MIi_CpuClear32(u32 a, u32 b, u32 c);

u32 ExpHeap_AllocateUsedBlock(Heap *h, void *blk, u32 addr, u32 size, u16 flag)
{
    Range lo;
    Range hi;
    Range mid;
    void *p;
    Blk *b;
    u32 gap;
    u32 e;
    u32 g;
    u32 r5;

    ExpHeap_GetAllocationRegion(&lo, blk);
    r5 = addr - 0x10;
    hi.end = lo.end;
    lo.end = r5;
    hi.start = size + addr;
    p = ExpHeap_RemoveBlock((L2 *)h, blk);
    if (lo.end - lo.start >= 0x14) {
        p = ExpHeap_InsertBlockAfter((L2 *)h, ExpHeap_InitBlock(&lo, 0x4652), p);
    } else {
        lo.end = lo.start;
    }
    if (hi.end - hi.start >= 0x14) {
        ExpHeap_InsertBlockAfter((L2 *)h, ExpHeap_InitBlock(&hi, 0x4652), p);
    } else {
        hi.start = hi.end;
    }
    gap = hi.start - lo.end;
    if ((u8)*(u32 *)((u8 *)h - 4) & 1) {
        MIi_CpuClear32(0, lo.end, gap);
    }
    mid.start = r5;
    mid.end = hi.start;
    b = ExpHeap_InitBlock(&mid, 0x5544);
    b->attr &= ~0x8000;
    b->attr |= (flag & 1) << 15;
    e = lo.end;
    b->attr &= ~0x7f00;
    b->attr |= (((u16)((u32)b - e)) & 0x7f) << 8;
    g = h->grp & 0xff;
    b->attr &= ~0xff;
    b->attr |= g;
    ExpHeap_InsertBlockAfter((L2 *)((u8 *)h + 8), b, *(void **)((u8 *)h + 0xc));
    return addr;
}
