#include "types.h"
extern s32 func_02045088(u8 *out, s32 a, s32 x, s32 y, s8 ax, s8 ay, s32 thr);
extern s8 data_02119bcc[];
extern s8 data_02119bcd[];
#pragma opt_strength_reduction off
#pragma opt_propagation off
s32 func_02045178(u8 *out, s32 a, s32 x, s32 y, s32 thr) {
    u8 *o;
    s32 dx, dy;
    s8 ax, ay;
    u32 i;
    s32 n;
    s32 th;
    i = n = 0;
    th = thr;
    goto cond;
body:
    o = out == 0 ? 0 : out + n * 2;
    dx = data_02119bcc[i * 2];
    ax = x + dx;
    dy = data_02119bcd[i * 2];
    ay = y + dy;
    n += func_02045088(o, a, x, y, ax, ay, th);
    i++;
cond:
    if (i < 4) goto body;
    return n;
}
