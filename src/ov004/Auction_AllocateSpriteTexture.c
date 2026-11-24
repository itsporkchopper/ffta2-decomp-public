#include "types.h"
extern void Heap_AllocById(s32 a, s32 b);
void Auction_AllocateSpriteTexture(s32 x) { Heap_AllocById(13, x); }
