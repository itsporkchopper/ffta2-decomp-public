#include "types.h"
typedef struct { s16 x; s16 y; u8 f4; u8 f5; u8 f6; u8 f7; u8 f8; u8 f9; u8 fa; u8 fb; u8 fc; u8 fd; u16 fe; } Ent;
typedef struct { u8 n; u8 p[3]; Ent *tab; } Grp;
typedef struct { u32 w; u16 h; u16 pad; } Out;
typedef struct { u8 p[0x1b8]; s32 f1b8; } G;
extern G gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix;
extern u32 Oam_PackShapeAndSize(u32 a, u32 b);
extern s32 ObjShapeSize_GetWidth(u32 v);
extern s32 ObjShapeSize_GetHeight(u32 v);
extern void MenuGraphics_AppendSubOamEntry(Out *o);
#pragma opt_strength_reduction off
#pragma opt_propagation off
void MenuGraphics_DrawSubSpritesWithFixedPointYScale(Grp *g, s32 x, s32 y, s32 fl)
{
    u32 i;
    Ent *e;
    u32 v6;
    s32 r7;
    s32 w;
    s32 q;
    s32 Y;
    s32 a;
    s32 b;
    s32 nw;
    s32 gg;
    Out o;
    i = 0;
    goto cond;
body:
    e = &g->tab[i];
    v6 = Oam_PackShapeAndSize(e->fb, e->fc);
    r7 = ObjShapeSize_GetWidth(v6);
    w = ObjShapeSize_GetHeight(v6);
    gg = gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.f1b8;
    nw = -w;
    a = e->y * gg;
    b = w * gg;
    q = a + b / 2;
    Y = (s16)(y + (nw + q / 4096));
    if (i == 0 && gg != 0x2000) Y = (s16)(Y + 1);
    if (Y <= 0x100) {
        u32 fd = e->fd;
        u32 B = 0x400 | e->fe;
        u32 C = (x + (e->x - (r7 >> 1))) << 23;
        o.w = v6 | ((Y & 0xff) | (fl << 25)) | (C >> 7) | 0x300;
        o.h = B | (fd << 12);
        MenuGraphics_AppendSubOamEntry(&o);
    }
    i++;
cond:
    if (i < g->n) goto body;
}
