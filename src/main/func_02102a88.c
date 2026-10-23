#include "types.h"
typedef struct { s16 h0, h2; u8 b4, b5, b6, b7, b8, b9, ba; u8 bb, bc, bd; u16 he; } R;
typedef struct { u8 n; u8 pad[3]; R *p; } L;
typedef struct { u32 w; u16 h4; u16 h6; } T;
typedef struct { u32 f0, f4, f8, fc; s8 f10; } G;
extern G data_02131cf0;
extern T data_02131d04[];
extern u32 func_02086658(u32 a, u32 b);
extern u32 func_02086644(u32 a, u32 b, u32 c, u32 d);
extern void func_02102a2c(void);
#pragma opt_strength_reduction off
#pragma opt_loop_invariants off
u32 func_02102a88(s32 a, L *l, s32 dx, s32 dy, u32 a5, u32 a6, s32 a7, u32 a8)
{
    T *tab;
    u8 n = 0;
    R *r;
    u32 v, c, type, hh;
    s32 x, y;
    if (a < 0) {
        a = data_02131cf0.f10;
    }
    tab = &data_02131d04[a];
    goto cond;
body:
    r = &l->p[n];
    v = func_02086658(r->bb, r->bc);
    c = r->bd;
    type = func_02086644(r->b4, r->b6, r->b7, r->b8);
    if (a7 != -1) {
        c = (u8)a7;
    }
    y = r->h2 + dy;
    hh = r->he;
    x = r->h0 + dx;
    switch (type) {
    case 0x100:
    case 0x300:
        if (a8 == 3) {
            tab[n].w = type | (v | ((u8)y | (a8 << 10)) | ((u32)(x << 23) >> 7));
        } else {
            tab[n].w = type | (v | (((u8)y | (a6 << 13)) | (a8 << 10)) | ((u32)(x << 23) >> 7));
        }
        break;
    default:
        if (a8 == 3) {
            tab[n].w = type | (v | ((u8)y | (a8 << 10)) | ((u32)(x << 23) >> 7));
        } else {
            tab[n].w = type | (v | (((u8)y | (a6 << 13)) | (a8 << 10)) | ((u32)(x << 23) >> 7));
        }
    }
    tab[n].h4 = hh | (a5 << 10) | (c << 12);
    func_02102a2c();
    n++;
cond:
    if (n < l->n) goto body;
    return (u8)a;
}
