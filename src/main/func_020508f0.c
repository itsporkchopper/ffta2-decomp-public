#include "types.h"
#pragma opt_common_subs off

typedef struct A {
    s32 w0;
    s16 h4;
    s16 h6;
    u8 b8;
    u8 b9;
    u16 ha;
    u16 hc;
    u8 be;
    u8 bf;
} A;
typedef struct T {
    u8 pad0[6];
    u8 b6;
    u8 pad7[9];
    u8 b10;
    u8 b11;
    u8 pad12[0x38 - 0x12];
    u32 w38;
} T;
typedef struct R { u16 h0, h2, h4, h6; } R;

extern const u8 data_0211c39c[];
extern T *func_020a370c(const void *p);
extern R *func_020a38e8(T *t, s32 i);
extern s32 func_020a37dc(T *t, s32 z);
extern s32 func_020a4e88(s32 v);
extern s32 _s32_div_f(s32 a, s32 b);

#define REG(a) (*(vu32 *)(a))
static inline void G3_TexImageParam(u32 fmt, u32 gen, u32 s, u32 t, u32 rep, u32 flip, u32 pl0, u32 addr)
{ REG(0x40004a8) = (addr >> 3) | (fmt << 26) | (gen << 30) | (s << 20) | (t << 23) | (rep << 16) | (flip << 18) | (pl0 << 29); }
static inline void G3_TexPlttBase(u32 addr, u32 fmt) { REG(0x40004ac) = addr >> (4 - (fmt == 2)); }
static inline void G3_PolygonAttr(u32 light, u32 mode, u32 cull, u32 id, u32 alpha, u32 misc)
{ REG(0x40004a4) = light | (mode << 4) | (cull << 6) | misc | (id << 24) | (alpha << 16); }
static inline void G3_Color(u32 c) { REG(0x4000480) = c; }
static inline void G3_MtxMode(u32 m) { REG(0x4000440) = m; }
static inline void G3_PushMtx(void) { REG(0x4000444) = 0; }
static inline void G3_PopMtx(s32 n) { REG(0x4000448) = n; }
static inline void G3_Translate(s32 x, s32 y, s32 z) { REG(0x4000470) = x; REG(0x4000470) = y; REG(0x4000470) = z; }
static inline void G3_Begin(u32 p) { REG(0x4000500) = p; }
static inline void G3_End(void) { REG(0x4000504) = 0; }
static inline void G3_TexCoord(s32 s, s32 t) { REG(0x4000488) = ((u32)(u16)(s16)(t >> 8) << 16) | (u32)(u16)(s16)(s >> 8); }
static inline void G3_Vtx(s16 x, s16 y, s16 z) { REG(0x400048c) = (u32)(u16)x | ((u32)(u16)y << 16); REG(0x400048c) = (u32)(u16)z; }

#define W(a, v) (*(vu32 *)(a) = (v))
#define PK(v) ((u32)(u16)((s32)((v) << 8) >> 16))

void func_020508f0(A *a)
{
    u32 n = a->b8;
    s32 m;
    s32 vx, vy, vw;
    T *t;
    R *r;
    u32 x0, y0, w, h;
    u32 xe, ys, ye, xs;
    s32 t1, c, u, ya, yb;
    u32 k, ang, p9, q, d;

    if (n == 0) return;
    W(0x40004a4, 0x1f00c0);
    W(0x4000444, 0);
    vy = a->h6;
    vx = a->h4;
    vw = a->w0;
    W(0x4000470, vx);
    W(0x4000470, vy + 9);
    W(0x4000470, vw);
    W(0x4000480, 0x7fff);
    m = n - 0x12;
    t = func_020a370c(data_0211c39c);
    if (t != 0) {
        r = func_020a38e8(t, 0x26);
        x0 = r ? r->h0 : 0;
        y0 = r ? r->h2 : 0;
        w = r ? r->h4 : 0;
        h = r ? r->h6 : 0;
        W(0x40004a8, (t->w38 >> 3) | ((u32)t->b6 << 26) | (t->b10 << 20) | (t->b11 << 23) | 0x20000000);
        xs = x0 << 12;
        xe = (x0 + w) << 12;
        ys = y0 << 12;
        ye = (y0 + h) << 12;
        k = (t->b6 == 2) ? 1 : 0;
        ang = func_020a37dc(t, 0);
        W(0x40004ac, ang >> (4 - k));
        t1 = (s16)(4 - (w >> 1));
        c = (s16)(-2 - h);
        u = (s16)(w + t1);
        G3_Begin(1);
        G3_TexCoord(xs, ys);
        G3_Vtx(t1, c, 0);
        G3_TexCoord(xs, ye);
        G3_Vtx(t1, -2, 0);
        G3_TexCoord(xe, ye);
        G3_Vtx(u, -2, 0);
        G3_TexCoord(xe, ys);
        G3_Vtx(u, c, 0);
        G3_End();
        G3_Begin(1);
        ya = (s16)(m + h + 2);
        yb = (s16)(ya - h);
        G3_TexCoord(xs, ye - 0x800);
        G3_Vtx(t1, yb, 0);
        G3_TexCoord(xs, ys - 0x800);
        G3_Vtx(t1, ya, 0);
        G3_TexCoord(xe, ys - 0x800);
        G3_Vtx(u, ya, 0);
        G3_TexCoord(xe, ye - 0x800);
        G3_Vtx(u, yb, 0);
        G3_End();
    }
    W(0x40004a8, 0x20000000);
    W(0x4000480, func_020a4e88(a->be));
    W(0x4000500, 1);
    G3_Vtx(0, 0, -80);
    G3_Vtx(0, m, -80);
    G3_Vtx(8, m, -80);
    G3_Vtx(8, 0, -80);
    W(0x4000504, 0);
    p9 = a->b9;
    q = a->ha;
    d = _s32_div_f(p9 * m, q);
    if (a->hc >= (s32)(q - p9)) {
        ya = m - d;
    } else {
        ya = _s32_div_f(a->hc * m, q);
    }
    W(0x4000470, 0);
    W(0x4000470, (u16)ya);
    W(0x4000470, 0);
    W(0x40004a4, 0x1f00c0);
    W(0x4000480, func_020a4e88(a->bf));
    W(0x4000500, 1);
    G3_Vtx(0, 0, 0);
    G3_Vtx(0, d, 0);
    G3_Vtx(8, d, 0);
    G3_Vtx(8, 0, 0);
    W(0x4000504, 0);
    G3_PopMtx(1);
}
