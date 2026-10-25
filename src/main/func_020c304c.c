#include "types.h"
#pragma opt_lifetimes off
extern u32 func_02062228(u32 a, u32 b);
extern s32 func_02063414(u32 a, u32 b);
extern s32 func_020635d0(u32 a, s32 b);
extern u32 func_0201eb88(u32 a);
extern s32 func_020b5424(u32 a, s32 b);
extern s32 func_02011d18(s32 a);
extern u8 *func_020c2910(u32 *o, u32 x, u32 y);
void func_020c304c(u32 *o0, u32 q0)
{
    s32 dy;
    s32 y;
    u32 q;
    s32 f;
    s32 x;
    s32 v;
    s32 r;
    s32 t;
    s32 cy;
    u32 *o;
    s32 cx;
    s32 d;
    u8 *e;
    o = o0;
    q = q0;
    f = func_02062228(*o, q);
    if (f != 0) {
        if (func_02063414(*o, q) == 0) return;
    }
    if (func_020635d0(*o, 0x1d) != 0) {
        if (func_0201eb88(0) % 100 > 0x32) f ^= 1;
    }
    if (func_020635d0(*o, 0x1e) != 0) f ^= 1;
    cx = func_020b5424(q, 0x2e);
    cy = func_020b5424(q, 0x2f);
    r = func_020b5424(q, 0x34);
    if (r != 0) r++;
    y = 0;
    goto ycond;
yb:
    q = (u8)y;
    dy = y - cy;
    x = 0;
    goto xcond;
xb:
    d = func_02011d18(x - cx) + func_02011d18(dy);
    if (d > r) goto xn;
    e = func_020c2910(o, (u8)x, q);
    t = r - d;
    if (f != 0) {
        v = e[0] + t + 1;
        if (v > 0xff) v = 0xff;
        e[0] = v;
    } else {
        v = e[1] + t + 1;
        if (v > 0xff) v = 0xff;
        e[1] = v;
    }
xn:
    x++;
xcond:
    if (x < ((u8 *)o)[8]) goto xb;
    y++;
ycond:
    if (y < ((u8 *)o)[9]) goto yb;
}
