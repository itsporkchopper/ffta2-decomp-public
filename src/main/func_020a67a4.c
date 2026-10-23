#include "types.h"
typedef struct { s16 x; s16 y; u8 f4; u8 f5; u8 f6; u8 f7; u8 f8; u8 f9; u8 fa; u8 fb; u8 fc; u8 fd; u16 fe; } Ent;
typedef struct { u8 n; u8 p[3]; Ent *tab; } Grp;
typedef struct { u32 w; u16 h; u16 pad; } Out;
typedef struct { u8 p[0x1c0]; s32 f1c0; } G;
extern G data_02130510;
extern u32 func_02086658(u32 a, u32 b);
extern s32 func_020a6348(u32 v);
extern s32 func_020a6420(u32 v);
extern void func_020a64fc(Out *o);
//PRAGMA
void func_020a67a4(Grp *g, s32 x, s32 y, s32 fl)
{
//DECL
    u32 i;
    Out o;
    Ent *e;
    Ent *t0;
    u32 v4;
    s32 A, w, Y, X, yy, d;
    float t, sc, yf;
//ENDDECL
    i = 0;
    goto cond;
body:
    t0 = g->tab;
    e = &t0[i];
    v4 = func_02086658(e->fb, e->fc);
    A = func_020a6348(v4);
    w = func_020a6420(v4);
    yy = (s16)(e->y + (w >> 1));
    yf = (float)yy;
    sc = (float)data_02130510.f1c0;
    sc = sc / 4096.0f;
    t = yf * sc;
    t = t - (float)yy;
    d = (s32)t;
    Y = (s16)(y + ((e->y - (w >> 1)) + (s16)d));
    X = (s16)(x + (*(s16 *)((u8 *)t0 + (i << 4)) - (A >> 1)));
    if (Y <= 0x100) {
        o.w = (Y & 0xff) | (fl << 25) | v4 | (((u32)(X << 23)) >> 7) | 0x300;
        o.h = e->fe | 0x400 | (e->fd << 12);
        func_020a64fc(&o);
    }
    i++;
cond:
    if (i < g->n) goto body;
}
