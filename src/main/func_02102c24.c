#include "types.h"
typedef struct { s16 h0, h2; u8 pad4[7]; u8 bb, bc, bd; u16 he; } R;
typedef struct { u8 n; u8 pad[3]; R *p; } L;
typedef struct { u32 w; u16 h4; u16 h6; } T;
typedef struct { u32 f0, f4, f8, fc; u8 f10; } G;
extern G gMenuGraphicsControl;
extern T gSubOamBuffer[];
extern u32 Oam_PackShapeAndSize(u32 a, u32 b);
extern void func_02102a2c(void);
#pragma opt_strength_reduction off
#pragma opt_loop_invariants off
u32 func_02102c24(L *l, s32 i, s32 end, u8 a3, u8 a4, u8 a5, u32 a6, s32 a7)
{
    s32 x, y;
    s32 k;
    T *tab = &gSubOamBuffer[gMenuGraphicsControl.f10];
    u8 e;
    R *r;
    u32 v, c, hh;
    e = end;
    if (end < i) {
        e = l->n - 1;
    }
    k = 0;
    goto cond;
body:
        r = &l->p[i];
        v = Oam_PackShapeAndSize(r->bb, r->bc);
        c = r->bd;
        if (a7 != -1) {
            c = (u8)a7;
        }
        y = r->h2 + a4;
        hh = r->he;
        x = r->h0 + a3;
        tab[k].w = v | ((u8)y | (a6 << 13)) | ((u32)(x << 23) >> 7);
        tab[k].h4 = hh | (a5 << 10) | (c << 12);
        func_02102a2c();
        i++;
        k++;
cond:
    if (i <= e) goto body;
    return gMenuGraphicsControl.f10;
}
