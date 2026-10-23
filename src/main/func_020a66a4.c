#include "types.h"
typedef struct { s16 x; s16 y; u8 f4; u8 f5; u8 f6; u8 f7; u8 f8; u8 f9; u8 fa; u8 fb; u8 fc; u8 fd; u16 fe; } Ent;
typedef struct { u8 n; u8 p[3]; Ent *tab; } Grp;
typedef struct { u32 w; u16 h; u16 pad; } Out;
typedef struct { u8 p[0x1b8]; s32 f1b8; } G;
extern G data_02130510;
extern u32 func_02086658(u32 a, u32 b);
extern s32 func_020a6348(u32 v);
extern s32 func_020a6420(u32 v);
extern void func_020a64fc(Out *o);
#pragma opt_strength_reduction off
void func_020a66a4(Grp *g, s32 x, s32 y, s32 fl)
{
//DECL
    Out o;
    u32 i;
    s32 r7, w, q, Y;
    s32 a, b, nw, gg;
    u32 v6;
    Ent *e;
//ENDDECL
    i = 0;
    goto cond;
body:
    e = &g->tab[i];
    v6 = func_02086658(e->fb, e->fc);
    r7 = func_020a6348(v6);
    w = func_020a6420(v6);
    gg = data_02130510.f1b8;
    nw = -w;
    a = e->y * gg;
    b = w * gg;
    q = a + b / 2;
    Y = (s16)(y + (nw + q / 4096));
    if (i == 0 && gg != 0x2000) Y = (s16)(Y + 1);
    if (Y <= 0x100) {
        o.w = (Y & 0xff) | (fl << 25) | v6 | (((u32)((x + (e->x - (r7 >> 1))) << 23)) >> 7) | 0x300;
        o.h = e->fe | 0x400 | (e->fd << 12);
        func_020a64fc(&o);
    }
    i++;
cond:
    if (i < g->n) goto body;
}
