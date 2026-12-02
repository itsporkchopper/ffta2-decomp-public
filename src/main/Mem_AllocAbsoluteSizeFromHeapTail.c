#include "types.h"

extern s32 Mem_AllocFromHeap(s32, s32, s32, s32);

s32 Mem_AllocAbsoluteSizeFromHeapTail(s32 heapId, s32 n)
{
    return Mem_AllocFromHeap(heapId, n >= 0 ? n : -n, 6, 0);
}
