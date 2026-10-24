#include "types.h"
extern s32 func_02045088(u8 *out, s32 a, s32 x, s32 y, s8 ax, s8 ay, s32 thr);
extern s8 data_02119bcc[];
extern s8 data_02119bcd[];
#pragma opt_strength_reduction off
s32 func_02045178(u8 *out, s32 a, s32 x, s32 y, s32 thr) {
    u8 *o;
    s32 dy;
    u32 i;
    s32 ax;
    s32 ay;
    s32 dx;
    s32 n;
    i = n = 0;
    goto cond;
body:
    dy = data_02119bcd[i * 2];
    o = out == 0 ? 0 : out + n * 2;
    dx = data_02119bcc[i * 2];
    ay = y + dy;
    ax = x + dx;
    n += func_02045088(o, a, x, y, ax, ay, thr);
    i++;
cond:
    if (i < 4) goto body;
    return n;
}
