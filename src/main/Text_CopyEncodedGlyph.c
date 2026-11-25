#include "types.h"
#pragma opt_lifetimes off
#pragma opt_propagation off
#pragma opt_propagation off
extern void MI_CpuFill8(void *, u32, u32);
extern void MI_CpuCopy8(void *, void *, u32);
void Text_CopyEncodedGlyph(u32 idx, u8 *dst, u32 n, u8 *tab)
{
    u32 b0;
    s32 v;
    u32 off;
    u32 post;
    u32 pre;
    u32 len;
    u32 lo;
    u32 hi;
    s32 b1;
    if (idx == 0) {
        MI_CpuFill8(dst, 0, n);
        return;
    }
    MI_CpuCopy8(&tab[(u16)((u8)idx - 1) * 4 + 2], &v, 4);
    b0 = tab[v];
    b1 = (tab + v)[1];
    hi = (b1 >> 4) & 0xf;
    lo = b1 & 0xf;
    len = (u8)(b0 - 4);
    if (hi == 0xf && lo == 0xf) {
        MI_CpuFill8(dst, 0, n);
        return;
    }
    off = v + 4;
    pre = hi << 2;
    post = lo << 2;
    if (pre != 0) {
        MI_CpuFill8(dst, 0, pre);
        dst += pre;
    }
    MI_CpuCopy8(tab + off, dst, len);
    if (post != 0) {
        MI_CpuFill8(dst + len, 0, post);
    }
}
