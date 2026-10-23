#include "types.h"
extern void func_02009594(void *, u32, u32);
extern void func_02009650(void *, void *, u32);
void func_020845e8(u32 idx, u8 *dst, u32 n, u8 *tab)
{
    s32 v;
    s32 b1;
    u32 len, pre, post, off;
    if (idx == 0) {
        func_02009594(dst, 0, n);
        return;
    }
    func_02009650(&tab[(u16)((u8)idx - 1) * 4 + 2], &v, 4);
    b1 = (tab + v)[1];
    len = (u8)(tab[v] - 4);
    if (((b1 >> 4) & 0xf) == 0xf && (b1 & 0xf) == 0xf) {
        func_02009594(dst, 0, n);
        return;
    }
    off = v + 4;
    pre = ((b1 >> 4) & 0xf) << 2;
    post = (b1 & 0xf) << 2;
    if (pre != 0) {
        func_02009594(dst, 0, pre);
        dst += pre;
    }
    func_02009650(tab + off, dst, len);
    if (post != 0) {
        func_02009594(dst + len, 0, post);
    }
}
