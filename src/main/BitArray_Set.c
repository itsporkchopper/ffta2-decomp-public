#include "types.h"

void BitArray_Set(u8 *p, u32 i, s32 v)
{
    u8 m;
    if (p == 0) return;
    m = 1 << (i & 7);
    p[i >> 3] &= m ^ -1;
    if (v != 0) {
        p[i >> 3] |= m;
    }
}
