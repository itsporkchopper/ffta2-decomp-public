#include "types.h"
#pragma opt_propagation off
#pragma opt_common_subs off
#pragma opt_loop_invariants off
extern s32 func_020b5424(s32 a, s32 b);
extern s32 func_02090384(void *buf, s32 x, s32 y);
extern s32 func_02011d18(s32 v);
extern s32 func_020428e0(s32 h, void *buf);
extern s32 func_020449c0(u8 *out, s32 a, s32 x, s32 y, s32 dx, s32 dy, s32 range, s32 thr, s32 ang, s32 ua, s32 ub);
s32 func_02045218(u8 *out, s32 a, s32 x, s32 y, s8 tx, s8 ty, s32 e, s32 f) {
    s32 dx;
    s32 t;
    u32 cell[3];
    s32 h;
    s32 dy;
    s32 n = 0;
    s32 uy;
    s32 ux;
    h = func_020b5424(a, 0x45);
    uy = (u8)y;
    ux = (u8)x;
    if (func_02090384(cell, ux, uy) == 0) return n;
    dx = (s8)((u32)tx - (u32)x);
    dy = (s8)((u32)ty - (u32)y);
    t = func_02011d18(dx);
    if (t < func_02011d18(dy)) dx = 0;
    else dy = 0;
    if (dx != 0) dx = (s8)(dx / func_02011d18(dx));
    if (dy != 0) dy = (s8)(dy / func_02011d18(dy));
    t = (s32)((u32)x + (u32)dx);
    y = (s32)((u32)y + (u32)dy);
    x = func_020428e0(h, cell);
    n += (u32)func_020449c0(out == 0 ? 0 : out, a, (s8)t, (s8)y, dx, dy, e, f, x, ux, uy);
    n += (u32)func_020449c0(out == 0 ? 0 : (u8 *)((u32)out + (u32)n * 2u), a, (s8)((u32)t + (u32)dy), (s8)((u32)y + (u32)dx), dx, dy, e, f, x, ux, uy);
    return n + (u32)func_020449c0(out == 0 ? 0 : (u8 *)((u32)out + (u32)n * 2u), a, (s8)((u32)t - (u32)dy), (s8)((u32)y - (u32)dx), dx, dy, e, f, x, ux, uy);
}
