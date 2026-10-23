#include "types.h"
extern s32 func_020b5424(s32 a, s32 b);
extern s32 func_02090384(void *buf, s32 x, s32 y);
extern s32 func_02011d18(s32 v);
extern s32 func_020428e0(s32 h, void *buf);
extern s32 func_020449c0(u8 *out, s32 a, s32 x, s32 y, s32 dx, s32 dy, s32 range, s32 thr, s32 ang, s32 ua, s32 ub);
#pragma opt_lifetimes off
s32 func_02045218(u8 *out, s32 a, s32 x, s32 y, s8 tx, s8 ty, s32 e, s32 f) {
    s32 h;
    s32 uy;
    s32 dx, dy;
    u8 *o = out;
    s32 xx = x;
    s32 ux;
    s32 ang;
    u32 cell[3];
    s32 py = y;
    s32 px;
    s32 n = 0;
    h = func_020b5424(a, 0x45);
    uy = (u8)y;
    ux = (u8)x;
    if (func_02090384(cell, ux, uy) == 0) return n;
    dx = (s8)(tx - xx);
    dy = (s8)(ty - py);
    if (func_02011d18(dx) < func_02011d18(dy)) dx = 0;
    else dy = 0;
    if (dx != 0) dx = (s8)(dx / func_02011d18(dx));
    if (dy != 0) dy = (s8)(dy / func_02011d18(dy));
    px = xx + dx;
    py = py + dy;
    ang = func_020428e0(h, cell);
    n += func_020449c0(o == 0 ? 0 : o + n * 2, a, (s8)px, (s8)py, dx, dy, e, f, ang, ux, uy);
    n += func_020449c0(o == 0 ? 0 : o + n * 2, a, (s8)(px + dy), (s8)(py + dx), dx, dy, e, f, ang, ux, uy);
    return n + func_020449c0(o == 0 ? 0 : o + n * 2, a, (s8)(px - dy), (s8)(py - dx), dx, dy, e, f, ang, ux, uy);
}
