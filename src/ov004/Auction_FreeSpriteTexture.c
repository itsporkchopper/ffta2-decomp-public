#include "types.h"
extern void Heap_FreeById(s32 a, void *v);
void Auction_FreeSpriteTexture(const char *fmt, ...) {
    Heap_FreeById(13, &fmt);
}
