#include "types.h"
typedef struct { s16 h0, h2; u8 pad4[7]; u8 bb, bc, bd; u16 he; } R;
typedef struct { u8 n; u8 pad[3]; R *p; } L;
typedef struct { u32 w; u16 h4; u16 h6; } T;
typedef struct { u32 f0, f4, f8, fc; u8 f10; } G;
extern G data_02131cf0;
extern T data_02131d04[];
extern u32 func_02086658(u32 a, u32 b);
extern void func_02102a2c(void);
#pragma opt_strength_reduction off
#pragma opt_loop_invariants off
u32 func_02102c24(L *l, s32 i, s32 end, s32 a3, s32 a4, u32 a5, u32 a6, s32 a7)
{
    T *tab = &data_02131d04[data_02131cf0.f10];
    u32 e = (u8)end;
    s32 k = 0;
    R *r;
    u32 v, c;
    if (end < i) {
        e = (u8)(l->n - 1);
    }
    goto cond;
body:
        r = &l->p[i];
        v = func_02086658(r->bb, r->bc);
        c = r->bd;
        if (a7 != -1) {
            c = (u8)a7;
        }
        tab[k].w = v | ((u8)(r->h2 + a4) | (a6 << 13)) | ((u32)((r->h0 + a3) << 23) >> 7);
        tab[k].h4 = r->he | (a5 << 10) | (c << 12);
        func_02102a2c();
        i++;
        k++;
cond:
    if (i <= (s32)e) goto body;
    return data_02131cf0.f10;
}
