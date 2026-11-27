#include "types.h"
typedef struct { s16 x; s16 y; u8 f4; u8 f5; u8 f6; u8 f7; u8 f8; u8 f9; u8 fa; u8 fb; u8 fc; u8 fd; u16 fe; } Ent;
typedef struct { u8 n; u8 p[3]; Ent *tab; } Grp;
typedef struct { u32 w; u16 h; u16 pad; } Out;
extern u32 Oam_PackShapeAndSize(u32 a, u32 b);
extern u32 Oam_PackTransformFlags(u32 a, u32 b, u32 c, u32 d);
extern void MenuGraphics_AppendSubOamEntry(Out *o);
#pragma opt_strength_reduction off
#pragma opt_lifetimes off
void MenuGraphics_DrawSubSpriteGroup(Grp *g, s16 x, s16 y, s8 fl, u8 a, s8 b)
{
    u32 i;
    Out o;
    Ent *e;
    u32 v8;
    u32 u9;
    s32 X;
    s32 Y;
    u32 r;
    u32 hh;
    i = 0;
    goto cond;
body:
    e = &g->tab[i];
    v8 = Oam_PackShapeAndSize(e->fb, e->fc);
    u9 = e->fd;
    if (*(s8 *)&b != -1) u9 = *(s8 *)&b;
    if (fl != -1) {
        X = (s16)((u32)(s32)e->x + (u32)x);
        Y = (s16)((u32)(s32)e->y + (u32)y);
        if (Y > 0x100) goto next;
        { u32 xx = ((u32)X << 23) >> 7; u32 ww = (Y & 0xff) | ((u32)fl << 25) | v8 | xx; u16 h2 = e->fe; o.w = ww | 0x100; o.h = h2 | (*(u8 *)&a << 10) | (u9 << 12); }
    } else {
        r = Oam_PackTransformFlags(e->f4, e->f6, e->f7, e->f8);
        X = (s16)((u32)(s32)e->x + (u32)x);
        Y = (s16)((u32)(s32)e->y + (u32)y);
        if (Y > 0x100) goto next;
        hh = e->fe;
        if (r == 0x100 || r == 0x300) {
            o.w = r | (v8 | ((Y & 0xff) | 0x8000000) | (((u32)X << 23) >> 7));
        } else {
            o.w = r | (v8 | (Y & 0xff) | (((u32)X << 23) >> 7));
        }
        o.h = hh | (*(u8 *)&a << 10) | (u9 << 12);
    }
    MenuGraphics_AppendSubOamEntry(&o);
next:
    i++;
cond:
    if (i < g->n) goto body;
}
