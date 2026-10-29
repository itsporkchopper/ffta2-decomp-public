#include "types.h"
extern s32 func_020bb9e0(s32 a, s32 b, void *c, s32 d);
extern u32 func_020b5424(void *o, s32 k);
extern void *func_0205c64c(void *arr, s32 n, s32 x, s32 y, void *o);
extern s32 func_0205cc84(void *o, s32 x, s32 y);
extern void *func_0205d774(u32 x, u32 y);
extern s32 func_02011d18(s32 x);
extern const s8 data_02119ca8[];

void func_0205c904(void *p, void *o, u32 px, u32 py, u8 *outx, u8 *outy)
{
    u32 tmp[12];
    s32 cnt;
    s8 cx, cy;
    const s8 *t;
    s32 best;
    s32 j;
    u32 k;
    s8 nx, ny;
    s32 d;

    *(volatile u8 *)outx = px;
    *outy = py;
    cnt = func_020bb9e0(5, 0, tmp, 0xc);
    cx = (u8)func_020b5424(p, 0x2e);
    cy = (u8)func_020b5424(p, 0x2f);
    best = 0xffff;
    t = data_02119ca8;
    j = 0;
    goto cj;
bj:
    k = 0;
    goto ck;
bk:
    nx = (u8)(t[0] + cx);
    ny = (u8)(t[1] + cy);
    if (func_0205cc84(o, nx, ny) == 0) goto nk;
    if (func_0205c64c(tmp, cnt, (u8)nx, (u8)ny, o) != 0) goto nk;
    {
        void *q = func_0205d774(px, py);
        if (q != 0 && q != o) goto nk;
    }
    d = (s32)((u32)func_02011d18(nx - px) + (u32)func_02011d18(ny - py));
    if (best > d) {
        best = d;
        *outx = nx;
        *outy = ny;
    }
nk:
    k++;
    t += 2;
ck:
    if (k < 6) goto bk;
    if (*outx != px || *outy != py) return;
    j++;
cj:
    if (j < 2) goto bj;
}
