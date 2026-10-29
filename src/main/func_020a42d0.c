#include "types.h"
typedef struct { s32 f0; s32 f4; s16 f8; s16 fa; s16 fc; s16 fe; u16 f10; u16 f12; u16 f14; u16 f16; u16 f18; u8 f1a; u8 f1b; u8 f1c; u8 f1d; } S;
typedef struct { u8 pad0[6]; u8 f6; u8 pad1[5]; u16 fc; u8 pad2[2]; u8 f10; u8 f11; u16 f12; u8 pad3[0x24]; u32 f38; } O;
typedef struct { u8 pad[0x34]; s32 f34; s32 f38; u8 f3c; u8 f3d; u8 f3e; u8 f3f; } P;
extern s32 func_020a37dc(O *, s32);
#pragma opt_common_subs off
static inline void G3_TexImageParam(u32 fmt, u32 gen, u32 s, u32 t, u32 rep, u32 flip, u32 pl0, u32 addr)
{ *(vu32 *)0x40004a8 = (addr >> 3) | (fmt << 26) | (gen << 30) | (s << 20) | (t << 23) | (rep << 16) | (flip << 18) | (pl0 << 29); }
static inline void G3_PolygonAttr(u32 light, u32 mode, u32 cull, u32 id, u32 alpha, u32 misc)
{ *(vu32 *)0x40004a4 = light | (mode << 4) | (cull << 6) | misc | (id << 24) | (alpha << 16); }
static inline void G3_Translate(s32 x, s32 y, s32 z) { *(vu32 *)0x04000470 = x; *(vu32 *)0x04000470 = y; *(vu32 *)0x04000470 = z; }
void func_020a42d0(O *o, S *s, P *p, s32 flag) {
    s32 cg;
    s32 v;
    u32 f6;
    u16 vC;
    s32 cc;
    s32 fc;
    s32 cb;
    u32 h12;
    s32 xb;
    s32 b;
    u16 vD;
    enum { SEARCH_W18_MIN = (-2147483647 - 1), SEARCH_W18_MAX = 2147483647 } y0;
    s32 x1;
    u16 vE;
    s32 cr;
    s32 xc;
    u16 vA;
    u32 v2;
    u32 v4;
    s32 x0;
    s32 col;
    s32 fe;
    s32 xa;
    u32 v3;
    u32 t3;
    enum { SEARCH_W32_MIN = (-2147483647 - 1), SEARCH_W32_MAX = 2147483647 } y1;
    u32 v1;
    u16 vB;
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
    y0 = s->f12;
    y1 = s->f12 + s->f16;
    x0 = s->f10;
    x1 = s->f10 + s->f14;
    y0 = y0 << 12;
    fe = s->fe;
    fc = s->fc;
    xb = x1 << 12;
    y1 = y1 << 12;
    xc = xb;
    xa = x0 << 12;
    if ((o->fc & 0x8000) != 0) {
        xc = xa - 0x800;
        xa = xb - 0x800;
        xb = xc;
    }
    G3_TexImageParam(o->f6, 0, o->f10, o->f11, 0, 0, 1, o->f38);
    f6 = o->f6;
    h12 = o->f12;
    v = func_020a37dc(o, s->f0);
    *(vu32 *)0x040004ac = (s->f1d * h12 + v) >> (4 - (f6 == 2 ? 1 : 0));
    *(vu32 *)0x040004a4 = ((u32)s->f1a << 24) | 0xc0 | (s->f1b << 16);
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
    vB = (u16)((s32)((u32)y0 << 8) >> 16);
    vA = (u16)((s32)((u32)xa << 8) >> 16);
    vD = (u16)((s32)((u32)y1 << 8) >> 16);
    vC = (u16)((s32)((u32)xb << 8) >> 16);
    t3 = vC | ((u32)vD << 16);
    vE = (u16)((s32)((u32)xc << 8) >> 16);
    v2 = vA | ((u32)vD << 16);
    v4 = vE | ((u32)vB << 16);
    v1 = vA | ((u32)vB << 16);
    cr = cr / 31;
    cg = cg / 31;
    cb = cb / 31;
    cc = (u16)((u8)cr | ((u8)cg << 5) | ((u8)cb << 10));
    *(vu32 *)0x04000480 = cc;
    *(vu32 *)0x04000488 = v1;
    *(vu32 *)0x0400048c = 0;
    *(vu32 *)0x0400048c = 0;
    *(vu32 *)0x04000488 = v2;
    *(vu32 *)0x0400048c = (u32)(u16)fe << 16;
    *(vu32 *)0x0400048c = 0;
    *(vu32 *)0x04000488 = t3;
    *(vu32 *)0x0400048c = (u16)fc | ((u32)(u16)fe << 16);
    *(vu32 *)0x0400048c = 0;
    *(vu32 *)0x04000488 = v4;
    *(vu32 *)0x0400048c = (u16)fc;
    *(vu32 *)0x0400048c = 0;
    *(vu32 *)0x04000504 = 0;
    *(vu32 *)0x04000448 = 1;
}
