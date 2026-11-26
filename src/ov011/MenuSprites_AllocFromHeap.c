#include "types.h"
extern s32 gMenuSpritesHeapId;
extern void *Mem_AllocFromHeap(s32, s32, s32, s32);
void *MenuSprites_AllocFromHeap(s32 size) {
    s32 allocationSize, sizeIsNonnegative, heapId;
    heapId = gMenuSpritesHeapId;
    allocationSize = size; sizeIsNonnegative = size < 0 ? 0 : (allocationSize = size, 1);
    if (allocationSize < 0) allocationSize = -allocationSize;
    return Mem_AllocFromHeap(heapId, allocationSize, 4, sizeIsNonnegative);
}