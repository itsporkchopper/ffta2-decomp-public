#include "types.h"
extern void Heap_AllocById(s32 a, s32 b);
void Auction_AllocateSpritePalette(s32 x) { Heap_AllocById(14, x); }
