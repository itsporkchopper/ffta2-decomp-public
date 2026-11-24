#include "types.h"

typedef struct {
    u8 *start;
    u8 *end;
} Range;

typedef struct {
    u16 magic;
    u16 attr;
    u32 size;
    u32 prev;
    u32 next;
} Blk;

Blk *ExpHeap_InitBlock(Range *r, u16 magic)
{
    Blk *b = (Blk *)r->start;

    b->magic = magic;
    b->attr = 0;
    b->size = (u32)(r->end - ((u8 *)b + 0x10));
    b->prev = 0;
    b->next = 0;
    return b;
}
