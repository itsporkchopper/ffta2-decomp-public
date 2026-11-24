#include "types.h"

extern s32 Mem_AllocFromHeap(u32, s32, u32, u32);

s32 Mem_AllocHeap5(s32 a)
{
    u32 f;
    s32 m = a;
    f = a < 0 ? 0 : (m = a, 1);
    if (m < 0) m = -m;
    return Mem_AllocFromHeap(5, m, 4, f);
}
