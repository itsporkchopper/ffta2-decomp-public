#include "types.h"
#pragma opt_propagation off
#pragma opt_loop_invariants off
#pragma opt_strength_reduction off
#pragma opt_lifetimes off

extern void MI_CpuCopy8(u8 *, u8 *, u32);

void Graphics_ConvertIndexedPixelData(u8 *dst, u8 *src, s32 a, s32 b, u8 size, s32 count, u32 pal)
{
    s32 i;
    s32 cc = count;
    u32 pp = pal;
    u32 v;
    u32 p0;
    u32 p2;
    u32 p1;
    u32 p3;
    s32 k;
    if (a + 1 == b - 2) {
        MI_CpuCopy8(src, dst, size);
        return;
    }
    if (a != 0 || b != 2) {
        return;
    }
    i = 0;
    goto cond;
body:
    v = src[i];
    p0 = v & 3;
    p1 = (v >> 2) & 3;
    p2 = (v >> 4) & 3;
    p3 = (v >> 6) & 3;
    if (p0 != 0) p0 += (pp << 2);
    if (p1 != 0) p1 += (pp << 2);
    if (p2 != 0) p2 += (pp << 2);
    if (p3 != 0) p3 += (pp << 2);
    k = i << 1;
    dst[k] = p0 | (p1 << 4);
    dst[k + 1] = p2 | (p3 << 4);
    i++;
cond:
    if (i < cc) goto body;
}
