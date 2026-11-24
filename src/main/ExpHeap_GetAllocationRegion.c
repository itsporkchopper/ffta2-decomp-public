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

void ExpHeap_GetAllocationRegion(Out *o, Blk *b)
{
    o->a = (u8 *)b - (u16)((s16)(b->hdr >> 8 & 0x7f) << 16 >> 16);
    o->b = (u8 *)b->size + ((u32)b + 0x10);
}
