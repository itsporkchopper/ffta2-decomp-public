#include "types.h"

typedef struct {
    u8 *a;
    u8 *b;
} Out;

typedef struct {
    u8 pad0[2];
    u16 hdr;
    u32 size;
} Blk;

void ExpHeap_GetAllocationRegion(Out *o, Blk *blk)
{
    o->a = (u8 *)blk - (u16)((s16)(blk->hdr >> 8 & 0x7f) << 16 >> 16);
    o->b = (u8 *)blk->size + ((u32)blk + 0x10);
}
