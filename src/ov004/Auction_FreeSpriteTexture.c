#include "types.h"
extern void Heap_FreeById(s32 heapIndex, void *address);
void Auction_FreeSpriteTexture(const char *fmt, ...) {
    Heap_FreeById(13, &fmt);
}
