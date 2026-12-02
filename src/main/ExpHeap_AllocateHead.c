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
    Blk *tail;
    u32 f2c;
    u32 f30;
    u16 f34;
    u16 f36;
} Heap;

extern u32 ExpHeap_AllocateUsedBlock(void *heap, Blk *blk, u32 addr, u32 size, u32 flag);

u32 ExpHeap_AllocateHead(Heap *h, u32 size, u32 align)
{
    Blk *b;
    Blk *best;
    u32 bestSize;
    u32 bestAddr;
    BOOL first = (u16)(h->f36 & 1) == 0;

    best = 0;
    bestAddr = 0;
    bestSize = (u32)best - 1;
    for (b = h->head; b != 0; b = b->next) {
        u32 start = (u32)b + 0x10;
        u32 addr = ((align - 1) + start) & ~(align - 1);

        if (b->size >= size + (addr - start) && bestSize > b->size) {
            best = b;
            bestSize = b->size;
            bestAddr = addr;
            if (first || b->size == size) {
                break;
            }
        }
    }
    if (best == 0) {
        return 0;
    }
    return ExpHeap_AllocateUsedBlock((u8 *)h + 0x24, best, bestAddr, size, 0);
}
