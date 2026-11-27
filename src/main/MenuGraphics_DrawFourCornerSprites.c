#include "types.h"
typedef struct { s16 x; s16 y; u8 f4; u8 f5; u8 f6; u8 f7; u8 f8; u8 f9; u8 fa; u8 fb; u8 fc; u8 fd; u16 fe; } Ent;
typedef struct { u8 n; u8 p[3]; Ent *tab; } Grp;
typedef struct { u32 w; u16 h; u16 pad; } Out;
typedef struct { u8 p[0x1b8]; s32 f1b8; } G;
extern G gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix;
extern char abs_04001050[];
extern u32 Oam_PackShapeAndSize(u32 a, u32 b);
extern void MenuGraphics_AppendSubOamEntry(Out *o);
extern void G2x_SetBlendAlpha_(s32 a, s32 b, s32 c, s32 d, s32 e);
#pragma opt_lifetimes off
void MenuGraphics_DrawFourCornerSprites(Grp *g, s32 x0, s32 y0, s32 fl0, u8 a)
{
    Ent *e;
    u32 v5;
    s32 m;
    s32 fl;
    s32 y;
    s32 x;
    s16 kk;
    Out o;
    fl = fl0; y = y0; x = x0;
    e = g->tab;
    v5 = Oam_PackShapeAndSize(e->fb, e->fc);
    kk = ((gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.f1b8 - 0x1000) << 5) / 4096;
    {
        u32 fe = e->fe;
        u32 C = (e->x + x - 0x41 - kk) << 23;
        u32 fd = e->fd;
        o.w = v5 | (((e->y + y - kk) & 0xff) | 0x400 | 0x2000000) | (C >> 7) | 0x300;
        o.h = ((fl << 10) | fe) | (fd << 12);
    }
    m = 0;
    MenuGraphics_AppendSubOamEntry(&o);
    {
        u32 fd = e->fd;
        u32 D = ((u32)((e->x + x + kk) << 23)) >> 7;
        u32 fe = e->fe;
        o.w = (((e->y + y - kk) & 0xff) | 0x400 | 0xa000000) | v5 | D | 0x300;
        o.h = (fd << 12) | ((fl << 10) | fe);
    }
    MenuGraphics_AppendSubOamEntry(&o);
    if (y != 0x7c) m = 1;
    {
        u32 fd = e->fd;
        u32 fe = e->fe;
        u32 yl = (e->y + y + 0x3f + kk) & 0xff;
        u32 C = (e->x + x + kk - m) << 23;
        u32 B = fe | (fl << 10);
        u32 D = C >> 7;
        u32 W = v5 | (yl | 0x400 | 0x4000000) | D | 0x300;
        o.w = W;
        o.h = B | (fd << 12);
    }
    MenuGraphics_AppendSubOamEntry(&o);
    {
        u32 fd = e->fd;
        u32 fe = e->fe;
        u32 C = (e->x + x - 0x41 - kk + m) << 23;
        u32 W = v5 | (((e->y + y + 0x3f + kk) & 0xff) | 0x400 | 0xc000000) | (C >> 7) | 0x300;
        o.w = W;
        o.h = (fd << 12) | ((fl << 10) | fe);
    }
    MenuGraphics_AppendSubOamEntry(&o);
    G2x_SetBlendAlpha_((s32)abs_04001050, 0, 1, a, 0x10 - a);
}
