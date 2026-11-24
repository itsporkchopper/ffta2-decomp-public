#include "types.h"

extern s32 Mem_AllocFromHeap(u32, s32, u32, u32);

s32 Mem_AllocHeap5(s32 signedSize)
{
    u32 fromFront;
    s32 size = signedSize;
    fromFront = signedSize < 0 ? 0 : (size = signedSize, 1);
    if (size < 0) size = -size;
    return Mem_AllocFromHeap(5, size, 4, fromFront);
}
