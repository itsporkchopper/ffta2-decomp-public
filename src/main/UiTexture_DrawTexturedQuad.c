#include "types.h"
typedef struct { s32 f0; s32 f4; s16 f8; s16 fa; s16 fc; s16 fe; u16 f10; u16 f12; u16 f14; u16 f16; u16 f18; u8 f1a; u8 f1b; u8 f1c; u8 f1d; } S;
typedef struct { u8 pad0[6]; u8 f6; u8 pad1[5]; u16 fc; u8 pad2[2]; u8 f10; u8 f11; u16 f12; u8 pad3[0x24]; u32 f38; } O;
typedef struct { u8 pad[0x34]; s32 f34; s32 f38; u8 f3c; u8 f3d; u8 f3e; u8 f3f; } P;
extern u32 UiTexture_GetPaletteAddress(O *, s32);

static inline void G3_TexImageParam(u32 fmt, u32 gen, u32 s, u32 t, u32 rep, u32 flip, u32 pl0, u32 addr)
{ *(vu32 *)0x40004a8 = (addr >> 3) | (fmt << 26) | (gen << 30) | (s << 20) | (t << 23) | (rep << 16) | (flip << 18) | (pl0 << 29); }
static inline void G3_PolygonAttr(u32 light, u32 mode, u32 cull, u32 id, u32 alpha, u32 misc)
{ *(vu32 *)0x40004a4 = light | (mode << 4) | (cull << 6) | misc | (id << 24) | (alpha << 16); }
static inline void G3_TexCoord(s32 s, s32 t)
{
    s32 a = s >> 8;
    a = (s16)a;
    *(vu32 *)0x4000488 = (u32)(u16)a | ((u32)(u16)(s16)(t >> 8) << 16);
}
static inline void G3_Vtx(s16 x, s16 y, s16 z) { *(vu32 *)0x400048c = (u32)(u16)x | ((u32)(u16)y << 16); *(vu32 *)0x400048c = (u32)(u16)z; }
static inline void G3_Translate(s32 x, s32 y, s32 z) { *(vu32 *)0x04000470 = x; *(vu32 *)0x04000470 = y; *(vu32 *)0x04000470 = z; }
void UiTexture_DrawTexturedQuad(O *o, S *s, P *p, s32 flag) {
    s32 cg;
    u32 v;
    u32 f6;
    u32 h12;
    s32 ys;
    s32 cc;
    s16 fc;
    s32 cb;
    s32 xb;
    u8 b;
    s32 y0;
    s32 x1;
    s32 cr;
    s32 xc;
    s32 x0;
    s32 col;
    s32 yt;
    s16 fe;
    s32 xa;
    enum { SEARCH_W32_MIN = (-2147483647 - 1), SEARCH_W32_MAX = 2147483647 } y1;
    s32 a;
    if (o == 0) {
        return;
    }
    if ((o->fc & 4) == 0) {
        return;
    }
    a = s->f1b;
    b = s->f1c;
    if (p != 0) {
        if (flag != 0) {
            p->f3e = (p->f3c * a) >> 7;
            p->f3f = (p->f3d * b) >> 7;
        }
        b = p->f3f;
    }
    fe = s->fe;
    x0 = s->f10;
    xa = x0 << 12;
    y0 = s->f12;
    x1 = s->f10 + s->f14;
    y1 = s->f12 + s->f16;
    ys = y0 << 12;
    fc = s->fc;
    xb = x1 << 12;
    yt = y1 << 12;
    xc = xb;
    if ((o->fc & 0x8000) != 0) {
        xc = xa - 0x800;
        xa = xb - 0x800;
        xb = xc;
    }
    G3_TexImageParam(o->f6, 0, o->f10, o->f11, 0, 0, 1, o->f38);
    f6 = o->f6;
    h12 = o->f12;
    v = UiTexture_GetPaletteAddress(o, s->f0);
    v = s->f1d * h12 + v;
    *(vu32 *)0x040004ac = v >> (4 - (f6 == 2));
    G3_PolygonAttr(0, 0, 3, s->f1a, s->f1b, 0);
    *(vu32 *)0x04000440 = 1;
    *(vu32 *)0x04000444 = 0;
    if (p != 0) {
        G3_Translate(s->f8, s->fa, (s32)(0u - ((u32)p->f34 - (u32)s->f4)));
        p->f34 = (s32)((u32)p->f34 - 100u);
        p->f38 = (s32)((u32)p->f38 + 1u);
    } else {
        G3_Translate(s->f8, s->fa, (s32)(0u - (u32)s->f4));
    }
    *(vu32 *)0x0400046c = 0x1000;
    *(vu32 *)0x0400046c = 0x1000;
    *(vu32 *)0x0400046c = 0x1000;
    *(vu32 *)0x04000500 = 1;
    col = s->f18;
    cg = ((col & 0x3e0) >> 5) * b;
    cr = (col & 0x1f) * b;
    cb = ((col & 0x7c00) >> 10) * b;
    cr = cr / 31;
    cg = cg / 31;
    cb = cb / 31;
    cc = (u8)cr | ((u8)cg << 5) | ((u8)cb << 10);
    cc = (u16)cc;
    *(vu32 *)0x04000480 = cc;
    G3_TexCoord(xa, ys);
    G3_Vtx(0, 0, 0);
    G3_TexCoord(xa, yt);
    G3_Vtx(0, fe, 0);
    G3_TexCoord(xb, yt);
    G3_Vtx(fc, fe, 0);
    G3_TexCoord(xc, ys);
    G3_Vtx(fc, 0, 0);
    *(vu32 *)0x04000504 = 0;
    *(vu32 *)0x04000448 = 1;
}
