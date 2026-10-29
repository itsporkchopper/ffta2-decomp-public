#include "types.h"
#pragma opt_propagation off
#pragma opt_common_subs off
#define R(a) (*(vu32 *)(a))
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
static inline void G3_TexCoord(s32 s, s32 t) { REG(0x4000488) = (u32)(u16)(s16)(s >> 8) | ((u32)(u16)(s16)(t >> 8) << 16); }
static inline void G3_Vtx(s16 x, s16 y, s16 z) { REG(0x400048c) = (u32)(u16)x | ((u32)(u16)y << 16); REG(0x400048c) = (u32)(u16)z; }


extern u8 data_0211c390[];
extern struct { u16 a; u16 b; } data_021299e0;
extern const s16 data_02114774[8192];
extern u8 *func_020a370c(void *p);
extern u16 *func_020a38e8(u8 *p, s32 n);
extern s32 func_020a37dc(u8 *p, s32 n);

typedef struct { u8 p0[0x10]; s16 f10; s16 f12; u16 f14; } O;

void func_0204f6c0(O *o, s32 a1, s32 a2)
{
    u8 *g;
    u16 *t;
    s32 x;
    s32 y;
    s32 z;
    s32 w;
    u32 c;
    s32 off;
    s32 sn;
    s32 ang;
    s32 v;
    u32 b6;
    u32 c10;
    u32 a11;
    u32 w38;
    u32 h12;
    u32 r;
    u32 S0, T0, S1, T1;
    s32 tx;
    s32 ty;

    g = func_020a370c(data_0211c390);
    t = func_020a38e8(g, 2);
    x = (t ? t[0] : 0) << 12;
    y = (t ? t[1] : 0) << 12;
    z = (t ? t[2] : 0) << 12;
    w = t ? t[3] : 0;
    c10 = g[0x10];
    w38 = *(u32 *)(g + 0x38);
    b6 = g[6];
    a11 = g[0x11];
    h12 = *(u16 *)(g + 0x12);
    r = h12 + func_020a37dc(g, 0);
    off = 0;
    c = off;
    G3_TexImageParam(b6, 0, c10, a11, 0, 0, 1, w38);
    R(0x40004a4) = 0x1f00c0;
    G3_TexPlttBase(r, b6);
    R(0x4000480) = 0x7fff;
    R(0x4000444) = 0;
    if (a1 != 0) off = 0x40;
    if (a2 == 1 || a2 == 3) c = 0x14;
    else c = (u8)(c + off);
    data_021299e0.b += 0x7d0;
    ang = data_021299e0.b;
    sn = data_02114774[(ang >> 4) * 2];
    v = (s32)(((s64)(sn + 0x1000) * 0x1800 + 0x800) >> 12);
    tx = c + (o->f10 + ((s32)o->f14 - off - 0x14) / 2) - (z >> 13);
    ty = o->f12 + 0x32 + ((v >> 12) & 0xff);
    R(0x4000470) = tx;
    R(0x4000470) = ty;
    R(0x4000470) = 0x800 - 0x990;
    R(0x4000500) = 1;
    S0 = (u16)(s16)(x >> 8);
    T0 = (u16)(s16)(y >> 8);
    S1 = (u16)(s16)((x + z) >> 8);
    T1 = (u16)(s16)((y + (w << 12)) >> 8);
    R(0x4000488) = S0 | (T0 << 16);
    G3_Vtx(0, 0, 0);
    R(0x4000488) = S0 | (T1 << 16);
    G3_Vtx(0, 16, 0);
    R(0x4000488) = S1 | (T1 << 16);
    G3_Vtx(16, 16, 0);
    R(0x4000488) = S1 | (T0 << 16);
    G3_Vtx(16, 0, 0);
    R(0x4000504) = 0;
    R(0x4000448) = 1;
}
