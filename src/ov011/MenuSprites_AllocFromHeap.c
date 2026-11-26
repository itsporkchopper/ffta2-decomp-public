#include "types.h"
extern s32 gMenuSpritesHeapId;
extern void *Mem_AllocFromHeap(s32, s32, s32, s32);
void *MenuSprites_AllocFromHeap(s32 size) {
    s32 n, sg, k;
    k = gMenuSpritesHeapId;
    n = size; sg = size < 0 ? 0 : (n = size, 1);
    if (n < 0) n = -n;
    return Mem_AllocFromHeap(k, n, 4, sg);
}