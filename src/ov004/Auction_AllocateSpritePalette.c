#include "types.h"
extern void Heap_AllocById(s32 heapIndex, s32 sizeBytes);
void Auction_AllocateSpritePalette(s32 x) { Heap_AllocById(14, x); }
