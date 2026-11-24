#include "types.h"

extern s32 Mem_AllocFromHeap(s32, s32, s32, s32);

s32 Mem_AllocSigned(s32 heapId, s32 signedSize)
{
    s32 fromFront;
    s32 size = signedSize;
    fromFront = signedSize < 0 ? 0 : (size = signedSize, 1);
    if (size < 0) size = -size;
    return Mem_AllocFromHeap(heapId, size, 6, fromFront);
}
