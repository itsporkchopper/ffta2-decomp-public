#include "types.h"
extern void Heap_FreeById(s32 heapIndex, void *address);
void Auction_FreeSpritePalette(const char *fmt, ...) {
    Heap_FreeById(14, &fmt);
}
