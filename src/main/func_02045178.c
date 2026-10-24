#include "types.h"
extern s32 func_02045088(u8 *out, s32 a, s32 x, s32 y, s8 ax, s8 ay, s32 thr);
extern s8 data_02119bcc[];
extern s8 data_02119bcd[];
#pragma opt_strength_reduction off
s32 func_02045178(u8 *out, s32 a, s32 x, s32 y, s32 thr) {
    s32 dx, dy;
    u32 i;
    s32 n;
    i = n = 0;
    goto cond;
body:
    dx = data_02119bcc[i * 2];
    dy = data_02119bcd[i * 2];
    n += func_02045088(out == 0 ? 0 : out + n * 2, a, x, y, x + dx, y + dy, thr);
    i++;
cond:
    if (i < 4) goto body;
    return n;
}
