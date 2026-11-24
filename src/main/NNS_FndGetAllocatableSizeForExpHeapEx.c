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

extern u32 abs(u32 x);

u32 NNS_FndGetAllocatableSizeForExpHeapEx(Heap *h, u32 x)
{
 u32 align;
 u32 best;
 u32 bestOff;
 Blk *b;
 u32 m;
 align = abs(x);
 best = 0;
 bestOff = best - 1;
 b = h->head;
 if (b != 0) {
  m = align - 1;
  do {
   u32 start = (u32)b + 0x10;
   u32 addr = (m + start) & ~m;
   u32 end = b->size + start;
   if (addr < end) {
    u32 avail = end - addr;
    u32 off = addr - start;
    if (best < avail || (best == avail && bestOff > off)) { best = avail; bestOff = off; }
   }
   b = b->next;
  } while (b != 0);
 }
 return best;
}
