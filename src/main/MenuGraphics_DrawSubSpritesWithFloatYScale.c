#include "types.h"
typedef struct { s16 x; s16 y; u8 f4; u8 f5; u8 f6; u8 f7; u8 f8; u8 f9; u8 fa; u8 fb; u8 fc; u8 fd; u16 fe; } Ent;
typedef struct { u8 n; u8 p[3]; Ent *tab; } Grp;
typedef struct { u32 w; u16 h; u16 pad; } Out;
typedef struct { u8 p[0x1c0]; s32 f1c0; } G;
extern G gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix;
extern u32 Oam_PackShapeAndSize(u32 a, u32 b);
extern s32 ObjShapeSize_GetWidth(u32 v);
extern s32 ObjShapeSize_GetHeight(u32 v);
extern void MenuGraphics_AppendSubOamEntry(Out *o);
#pragma opt_strength_reduction off
#pragma opt_propagation off
void MenuGraphics_DrawSubSpritesWithFloatYScale(Grp *g, s16 x, s16 y, u8 fl)
{
    u32 v4;
    u32 off;
    Ent *t0;
    u32 i;
    Ent *e;
    s32 y0;
    float yf;
    s32 A;
    s32 w;
    s32 yy;
    s32 d;
    s32 Y;
    s32 X;
    Out o;
    i = 0;
    goto cond;
body:
    t0 = g->tab;
    off = i << 4;
    e = &t0[i];
    v4 = Oam_PackShapeAndSize(e->fb, e->fc);
    A = ObjShapeSize_GetWidth(v4);
    w = ObjShapeSize_GetHeight(v4);
    y0 = e->y;
    yy = (s16)(y0 + (w >> 1));
    yf = (float)yy;
    yf = yf * ((float)gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.f1c0 / 4096.0f);
    d = (s32)(yf - (float)yy);
    X = (s16)((u32)x + (u32)(*(s16 *)((u8 *)t0 + off) - (A >> 1)));
    Y = (s16)((u32)y + (u32)((y0 - (w >> 1)) + (s16)d));
    if (Y <= 0x100) {
        u32 fd = e->fd;
        u32 fe = e->fe;
        u32 C = (u32)X << 23;
        u32 D = C >> 7;
        o.w = ((Y & 0xff) | ((u32)fl << 25)) | v4 | D | 0x300;
        o.h = (0x400 | fe) | (fd << 12);
        MenuGraphics_AppendSubOamEntry(&o);
    }
    i++;
cond:
    if (i < g->n) goto body;
}
