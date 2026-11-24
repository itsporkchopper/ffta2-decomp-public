#include "types.h"
extern void Heap_FreeById(s32 a, void *v);
void Auction_FreeSpritePalette(const char *fmt, ...) {
    Heap_FreeById(14, &fmt);
}
