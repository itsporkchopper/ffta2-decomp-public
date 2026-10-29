#include "types.h"
#pragma opt_loop_invariants off
#pragma opt_lifetimes off
extern s32 func_020bb9e0(s32 a, s32 b, void *c, s32 d);
extern u8 *func_02042724(u32 n);
extern void func_02090140(u8 *a, u8 *b);
extern void *func_0205c64c(void *arr, s32 n, s32 x, s32 y, void *o);
extern s32 func_0205cc84(void *o, s32 x, s32 y);
extern void *func_0205d774(u32 x, u32 y);
extern void func_020110d0(void *base, s32 n, s32 sz, void *cmp, s32 e);
extern s32 func_0205c594(void *a, void *b);
extern s32 func_02042658(s32 n);
extern s32 func_02011d18(s32 x);
extern u16 func_02049d5c(void);
extern void func_0201f188(void *p);

void func_0205c6bc(void *o, s32 ax, s32 ay, u8 *outx, u8 *outy)
{
    u32 tmp[12];
    u8 cols;
#define P ((s8 (*)[2])buf)
    s32 n;
    u32 x;
    u32 y;
    s32 i;
    s32 k;
    s8 dy;
    s32 first;
    s8 yy;
    s32 sum;
    s32 t;
    s32 cnt;
    u8 rows;
    s32 last;
    u8 *buf;

    cnt = func_020bb9e0(5, 0, tmp, 0xc);
    buf = func_02042724(0x800);
    func_02090140(&cols, &rows);
    n = 0;
    y = 0;
    goto cy;
by:
    dy = y - ay;
    yy = y;
    x = 0;
    goto cx;
bx:
    if (x == ax && y == ay) goto nx;
    if (func_0205c64c(tmp, cnt, x, y, o) != 0) goto nx;
    if (func_0205cc84(o, (s8)x, yy) == 0) goto nx;
    {
        void *p = func_0205d774(x, y);
        if (p != 0 && p != o) goto nx;
    }
    P[n][0] = x - ax;
    P[n][1] = dy;
    n++;
nx:
    x = (u8)(x + 1);
cx:
    if (x < cols) goto bx;
    y = (u8)(y + 1);
cy:
    if (y < rows) goto by;
    if (n <= 0) {
        *outx = ax;
        *outy = ay;
    } else {
        func_020110d0(buf, n, 2, func_0205c594, 0);
        k = func_02011d18(func_02042658(n - 1));
        if (k >= n) k = n - 1;
        sum = func_02011d18(P[k][0]) + func_02011d18(P[k][1]);
        first = -1;
        last = -1;
        i = 0;
        goto c3;
b3:
        t = func_02011d18(P[i][0]) + func_02011d18(P[i][1]);
        if (t == sum) {
            if (first < 0) first = i;
        } else if (first >= 0) {
            last = i;
            goto d3;
        }
        i++;
c3:
        if (i < n) goto b3;
d3:
        if (last < 0) last = n;
        k = first + func_02049d5c() % (last - first);
        if (k >= n) k = n - 1;
        *outx = (u32)ax + P[k][0];
        *outy = (u32)ay + P[k][1];
    }
    func_0201f188(buf);
}
