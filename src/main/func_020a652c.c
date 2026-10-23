#include "types.h"
typedef struct { s16 x; s16 y; u8 f4; u8 f5; u8 f6; u8 f7; u8 f8; u8 f9; u8 fa; u8 fb; u8 fc; u8 fd; u16 fe; } Ent;
typedef struct { u8 n; u8 p[3]; Ent *tab; } Grp;
typedef struct { u32 w; u16 h; u16 pad; } Out;
extern u32 func_02086658(u32 a, u32 b);
extern u32 func_02086644(u32 a, u32 b, u32 c, u32 d);
extern void func_020a64fc(Out *o);
#pragma opt_strength_reduction off
void func_020a652c(Grp *g, s32 x, s32 y0, s32 fl0, u8 a, s8 b0)
{
    volatile s32 y = y0;
    volatile s32 fl = fl0;
    volatile s32 b = b0;
    Out o;
    u32 i;
    i = 0;
    goto cond;
body:
    {
        Ent *e = &g->tab[i];
        u32 v8 = func_02086658(e->fb, e->fc);
        u32 u9 = e->fd;
        s32 X, Y;
        if (b != -1) u9 = b;
        if (fl != -1) {
            X = (s16)(e->x + x);
            Y = (s16)(e->y + y);
            if (Y > 0x100) goto next;
            o.w = (Y & 0xff) | (fl << 25) | v8 | (((u32)(X << 23)) >> 7) | 0x100;
            o.h = e->fe | (a << 10) | (u9 << 12);
        } else {
            u32 r = func_02086644(e->f4, e->f6, e->f7, e->f8);
            Y = (s16)(e->y + y);
            X = (s16)(e->x + x);
            if (Y > 0x100) goto next;
            if (r == 0x100 || r == 0x300) {
                o.w = r | ((Y & 0xff) | 0x8000000 | v8 | (((u32)(X << 23)) >> 7));
            } else {
                o.w = r | (v8 | (Y & 0xff) | (((u32)(X << 23)) >> 7));
            }
            o.h = e->fe | (a << 10) | (u9 << 12);
        }
        func_020a64fc(&o);
    }
next:
    i++;
cond:
    if (i < g->n) goto body;
}
