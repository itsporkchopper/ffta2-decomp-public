#include "types.h"
extern void func_02090140(u8 *w, u8 *h);
extern s32 func_02045218(u8 *out, s32 a, s32 x, s32 y, s8 tx, s8 ty, s32 e, s32 f, s32 w, s32 h);
extern s8 data_02119bcc[];
extern s8 data_02119bcd[];
#pragma opt_strength_reduction off
s32 func_0204540c(u8 *out, s32 a, s32 x, s32 y, s32 e, s32 f) {
    u8 sz[2];
    s32 n;
    u32 i;
    s8 sx = x;
    s8 sy = y;
    s32 dx, dy;
    func_02090140(&sz[1], &sz[0]);
    n = 0;
    i = 0;
    goto cond;
body:
    dx = data_02119bcc[i * 2];
    dy = data_02119bcd[i * 2];
    { s32 tx = x + dx; s32 ty = y + dy; n += func_02045218(out == 0 ? 0 : out + n * 2, a, sx, sy, tx, ty, e, f, sz[1], sz[0]); }
    i++;
cond:
    if (i < 4) goto body;
    return n;
}
