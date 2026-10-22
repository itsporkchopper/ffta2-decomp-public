#include "types.h"

extern s32 func_020f5e4c(u32 id);

#pragma opt_strength_reduction off
u32 func_ov007_02141b2c(u8 *s, s32 flag)
{
    s32 best = 400;
    s32 lim, cur, i, v;
    u8 *b;

    if (s == 0) return 0xffff;
    cur = func_020f5e4c(*(u16 *)(s + 0x86));
    if (cur == 0xffff) {
        if (flag != 0) cur = 0x200;
        else cur = 0xffff - 0x10000;
    }
    if (flag != 0) lim = 0;
    else lim = 0x200;
    i = 0;
    b = s + 0x88;
    goto cond;
body:
    v = func_020f5e4c(*(u16 *)(b + i * 4));
    if (v == 0xffff) goto next;
    if (flag != 0) {
        if (v >= cur) goto next;
        if ((u32)v <= (u32)lim) goto next;
    } else {
        if (v <= cur) goto next;
        if ((u32)v >= (u32)lim) goto next;
    }
    lim = v;
    best = i;
next:
    i++;
cond:
    if (i < 400) goto body;
    if (best != 400) return *(u16 *)(s + 0x88 + best * 4);
    if (flag != 0) return *(u16 *)(s + 0x88 + *(u16 *)(s + 0x6ca) * 4);
    return *(u16 *)(s + 0x88 + *(u16 *)(s + 0x6c8) * 4);
}
