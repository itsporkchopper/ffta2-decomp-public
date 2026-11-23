#include "types.h"
#pragma opt_propagation off
#pragma opt_common_subs off
#pragma opt_loop_invariants off
#pragma opt_lifetimes off
extern s32 func_020b5424(s32 a, s32 b);
extern s32 func_02090384(void *buf, u8 x, u8 y);
extern s32 func_02011d18(s32 v);
extern s32 func_020428e0(s32 h, void *buf);
extern s32 func_020449c0(u8 *out, s32 a, s32 x, s32 y, s32 dx, s32 dy, s32 range, s32 thr, s32 ang, u8 ua, u8 ub);
s32 func_02045218(s32 out, s32 a, s32 x, s32 y, s8 tx, s8 ty, s32 e, s32 f) {
    s32 dx;
    s32 dy;
    s32 b;
    s32 t;
    s32 yy;
    s32 n;
    u32 cell[3];
    s32 h;
    u8 uy;
    u8 ux;
    b = out;
    yy = y;
    n = 0;
    out = a;
    h = func_020b5424(out, 0x45);
    uy = (u8)yy;
    ux = (u8)x;
    if (func_02090384(cell, ux, uy) == 0) return n;
    dx = (s8)((u32)tx - (u32)x);
    dy = (s8)((u32)ty - (u32)yy);
    t = func_02011d18(dx);
    if (t < func_02011d18(dy)) dx = 0;
    else dy = 0;
    if (dx != 0) dx = (s8)(dx / func_02011d18(dx));
    if (dy != 0) dy = (s8)(dy / func_02011d18(dy));
    t = (s32)((u32)x + (u32)dx);
    yy = (s32)((u32)yy + (u32)dy);
    x = func_020428e0(h, cell);
    y = (s32)((u32)yy << 24);
    n += (u32)func_020449c0(b == 0 ? 0 : (u8 *)b, a, (s8)t, y >> 24, dx, dy, e, f, x, ux, uy);
    n += (u32)func_020449c0(b == 0 ? 0 : (u8 *)((u32)b + (u32)n * 2u), a, (s8)((u32)t + (u32)dy), (s8)((u32)yy + (u32)dx), dx, dy, e, f, x, ux, uy);
    return n + (u32)func_020449c0(b == 0 ? 0 : (u8 *)((u32)b + (u32)n * 2u), a, (s8)((u32)t - (u32)dy), (s8)((u32)yy - (u32)dx), dx, dy, e, f, x, ux, uy);
}
