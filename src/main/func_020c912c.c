#include "types.h"
#pragma opt_common_subs off
extern u32 func_020b5424(u32 id, u32 k);
extern s32 func_0205cc84(u32 a, s32 b, s32 c);
extern u8 *func_020c2910(u8 *s, s32 a, s32 b);
extern s32 func_02011d18(s32 v);
extern void func_020c4200(u8 *s, s32 k, u32 n);
extern void func_020c41a4(u8 *s, s32 i, u8 *r, u8 *q);
extern s32 func_020c61e4(u8 *s, s32 a, s32 b);
extern s32 func_020c610c(u8 *s, s32 a, s32 b, u8 *c, u8 *d);
s32 func_020c912c(u8 *self, u32 id, u8 *out)
{
    s32 ys;
    u8 *e;
    s32 dy;
    u8 *base;
    u8 pr[2];
    s32 r;
    s32 i;
    s32 fy;
    u32 yy;
    u32 xb;
    s32 dx;
    s32 fx;
    s32 x;
    s32 y;
    u16 *cnt;
    if ((*(u32 *)(self + 0x11008) & 2) == 0 || out == 0) return 0;
    base = self + 0x80 + *(s32 *)(self + 0x74) * 0x802;
    *(u16 *)(base + 0x800) = 0;
    pr[1] = func_020b5424(id, 0x2e);
    pr[0] = func_020b5424(id, 0x2f);
    y = 0;
    goto cy;
by:
    {
        yy = y & 0xff;
        x = 0;
        cnt = (u16 *)(base + 0x800);
        ys = (s8)yy;
        goto cx;
    bx:
        xb = x & 0xff;
        if (func_0205cc84(*(u32 *)self, (s8)xb, ys) != 0) {
            e = func_020c2910(self, x & 0xff, yy);
            dx = func_02011d18(pr[1] - x);
            dy = func_02011d18(pr[0] - y);
            dx += dy;
            if (dx > 0xff) dx = 0xff;
            e[2] = dx;
            ((u16 *)base)[((u16 *)base)[0x400]++] = self[8] * yy + (x & 0xff);
        }
        x++;
    cx:
        if (x < self[8]) goto bx;
    }
    y++;
cy:
    if (y < self[9]) goto by;
    if (*(u16 *)(base + 0x800) == 0) return 0;
    func_020c4200(self, 7, 0);
    fx = 0xff;
    fy = 0xff;
    i = 0;
    cnt = (u16 *)(base + 0x800);
    goto cd;
bd:
    func_020c41a4(self, i, &pr[1], &pr[0]);
    r = func_020c61e4(self, pr[1], pr[0]);
    switch (r) {
    case 0:
        out[0] = pr[1];
        out[1] = pr[0];
        return 1;
    case 1:
        fx = pr[1];
        fy = pr[0];
        break;
    case 2:
        if (fx == 0xff) return 0;
        break;
    }
    i++;
cd:
    if (i >= *cnt) goto ex;
    if (fx == 0xff) goto bd;
ex:
    if (fx == 0xff) return 0;
    return func_020c610c(self, fx, fy, out, out + 1);
}
