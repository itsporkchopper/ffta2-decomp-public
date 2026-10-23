#include "types.h"
#pragma opt_lifetimes off
#pragma opt_propagation off
#pragma opt_propagation off
extern void func_02009594(void *, u32, u32);
extern void func_02009650(void *, void *, u32);
void func_020845e8(u32 idx, u8 *dst, u32 n, u8 *tab)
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
        func_02009594(dst, 0, n);
        return;
    }
    func_02009650(&tab[(u16)((u8)idx - 1) * 4 + 2], &v, 4);
    b0 = tab[v];
    b1 = (tab + v)[1];
    hi = (b1 >> 4) & 0xf;
    lo = b1 & 0xf;
    len = (u8)(b0 - 4);
    if (hi == 0xf && lo == 0xf) {
        func_02009594(dst, 0, n);
        return;
    }
    off = v + 4;
    pre = hi << 2;
    post = lo << 2;
    if (pre != 0) {
        func_02009594(dst, 0, pre);
        dst += pre;
    }
    func_02009650(tab + off, dst, len);
    if (post != 0) {
        func_02009594(dst + len, 0, post);
    }
}
