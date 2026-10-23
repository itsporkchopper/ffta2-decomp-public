#include "types.h"
#pragma opt_strength_reduction off

extern void func_02009650(u8 *, u8 *, u32);

void func_02085b60(u8 *dst, u8 *src, s32 a, s32 b, u8 size, s32 count, u32 pal)
{
    s32 i = 0;
    if (a + 1 == b - 2) {
        func_02009650(src, dst, size);
        return;
    }
    if (a != 0 || b != 2) {
        return;
    }
    goto cond;
body:
    {
        u32 v = src[i];
        u32 p0 = v & 3;
        u32 p1 = (v >> 2) & 3;
        u32 p2 = (v >> 4) & 3;
        u32 p3 = (v >> 6) & 3;
        if (p0 != 0) p0 += (pal << 2);
        if (p1 != 0) p1 += (pal << 2);
        if (p2 != 0) p2 += (pal << 2);
        if (p3 != 0) p3 += (pal << 2);
        dst[i * 2] = p0 | (p1 << 4);
        dst[i * 2 + 1] = p2 | (p3 << 4);
        i++;
    }
cond:
    if (i < count) goto body;
}
