#include "types.h"

extern s32 Mem_AllocFromHeap(s32, s32, s32, s32);

s32 Mem_AllocSigned(s32 a, s32 n)
{
    s32 f;
    s32 m = n;
    f = n < 0 ? 0 : (m = n, 1);
    if (m < 0) m = -m;
    return Mem_AllocFromHeap(a, m, 6, f);
}
