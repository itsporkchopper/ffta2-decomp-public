#include "types.h"

typedef struct Blk {
    u16 magic;
    u16 attr;
    u32 size;
    struct Blk *prev;
    struct Blk *next;
} Blk;

typedef struct {
    u8 pad[0x24];
    Blk *head;
} Heap;

extern u32 func_02011d18(u32 x);

u32 func_0201af68(Heap *h, u32 x)
{
    u32 align = func_02011d18(x);
    u32 best = 0;
    u32 bestOff = best - 1;
    Blk *b;

    for (b = h->head; b != 0; b = b->next) {
        u32 start = (u32)b + 0x10;
        u32 addr = ((align - 1) + start) & ~(align - 1);
        u32 end = b->size + start;

        if (addr < end) {
            u32 avail = end - addr;
            u32 off = addr - start;

            if (best < avail || (best == avail && bestOff > off)) {
                best = avail;
                bestOff = off;
            }
        }
    }
    return best;
}
