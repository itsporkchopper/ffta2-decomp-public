#include "types.h"
extern void Heap_AllocById(s32 heapIndex, s32 sizeBytes);
void Auction_AllocateSpriteTexture(s32 x) { Heap_AllocById(13, x); }
