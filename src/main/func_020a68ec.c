#include "types.h"
typedef struct { s16 x; s16 y; u8 f4; u8 f5; u8 f6; u8 f7; u8 f8; u8 f9; u8 fa; u8 fb; u8 fc; u8 fd; u16 fe; } Ent;
typedef struct { u8 n; u8 p[3]; Ent *tab; } Grp;
typedef struct { u32 w; u16 h; u16 pad; } Out;
typedef struct { u8 p[0x1b8]; s32 f1b8; } G;
extern G data_02130510;
extern char abs_04001050[];
extern u32 func_02086658(u32 a, u32 b);
extern void func_020a64fc(Out *o);
extern void func_02004b68(s32 a, s32 b, s32 c, s32 d, s32 e);
#pragma opt_lifetimes off
void func_020a68ec(Grp *g, s32 x0, s32 y0, s32 fl0, u8 a)
{
    Ent *e;
    u32 v5;
    s32 m;
    s32 fl;
    s32 y;
    s32 x;
    s32 kk;
    Out o;
    fl = fl0; y = y0; x = x0;
    e = g->tab;
    v5 = func_02086658(e->fb, e->fc);
    kk = (((data_02130510.f1b8 - 0x1000) << 5) / 4096) << 4;
    o.w = ((e->y + y - (kk >> 16)) & 0xff) | 0x400 | 0x2000000 | v5 | (((u32)((e->x + x - 0x41 - (kk >> 16)) << 23)) >> 7) | 0x300;
    o.h = e->fe | (fl << 10) | (e->fd << 12);
    m = 0;
    func_020a64fc(&o);
    o.w = ((e->y + y - (kk >> 16)) & 0xff) | 0x400 | 0xa000000 | v5 | (((u32)((e->x + x + (kk >> 16)) << 23)) >> 7) | 0x300;
    o.h = e->fe | (fl << 10) | (e->fd << 12);
    func_020a64fc(&o);
    if (y != 0x7c) m = 1;
    o.w = ((e->y + y + 0x3f + (kk >> 16)) & 0xff) | 0x400 | 0x4000000 | v5 | (((u32)((e->x + x + (kk >> 16) - m) << 23)) >> 7) | 0x300;
    o.h = e->fe | (fl << 10) | (e->fd << 12);
    func_020a64fc(&o);
    o.w = ((e->y + y + 0x3f + (kk >> 16)) & 0xff) | 0x400 | 0xc000000 | v5 | (((u32)((e->x + x - 0x41 - (kk >> 16) + m) << 23)) >> 7) | 0x300;
    o.h = e->fe | (fl << 10) | (e->fd << 12);
    func_020a64fc(&o);
    func_02004b68((s32)abs_04001050, 0, 1, a, 0x10 - a);
}
