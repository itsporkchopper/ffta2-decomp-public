#pragma opt_loop_invariants off
#pragma opt_lifetimes off
#pragma opt_rotateloops off
#pragma opt_optimizecontrolflow off
#include "types.h"

typedef struct M { s32 m[12]; } M;
typedef struct Kf {
    u32 c : 5;
    u32 b : 4;
    u32 a : 5;
    u32 pad : 9;
    u32 f23 : 1;
    u32 f24 : 1;
} Kf;
typedef struct K {
    Kf f0;
    float f4;
    float f8;
    s16 h0c;
    s16 h0e;
    s16 h10;
    s16 h12;
    s16 h14;
    s16 h16;
    u8 pad18[4];
    float f1c;
    u32 f20;
    u16 h24;
    u16 h26;
    float f28;
    u8 pad2c[8];
    u16 h34;
    u16 pad36;
    u16 h38;
} K;
typedef struct S4 {
    u32 f0;
    float f4;
} S4;
typedef struct P0 {
    u8 b0;
    u8 pad1;
    u16 h2;
    u16 h4;
} P0;
typedef struct N {
    K *k;
    u32 pad4[2];
    u16 *pal;
    void *f10;
    void (*cb)(M *, void *, void *);
    u8 pad18[8];
    u8 b20;
    u8 b21;
    u16 h22;
    s16 h24;
    s16 h26;
    s16 h28;
    s16 h2a;
    struct N *next;
    u8 pad30[4];
    struct N *child;
} N;
typedef struct Self {
    P0 *f0;
    S4 *f4;
} Self;
typedef struct C {
    P0 *p0;
    K *k;
    N *n;
    float t;
    u32 f10;
    s32 f14;
    u16 col;
    u16 pad;
    u32 f1c;
} C;

extern const volatile s16 gFxSinCosFirstQuadrantView[];
extern double fmod(double, double);
extern K *Graphics_GetDisplayResourceNode(S4 *, u32);
extern P0 *Graphics_GetDisplayResourceEntry(P0 *, u32);
extern void MTX_Identity43_(M *);
extern void MTX_Scale43_(M *, s32, s32, s32);
extern void MTX_RotZ43_(M *, s32, s32);
extern void MTX_Concat43(M *, M *, M *);
extern s32 FX_Div(s32, s32);
extern s32 Color_GetWeightedGrayLevel(u32);
extern s32 GraphicsTransferQueue_ContainsTransfer(void *, void *);
extern void TransferQueue_Push(s32, void *, void *, u32);

#define FX(e) ((s32)(((e) > 0.0f) ? (0.5f + 4096.0f * (e)) : (4096.0f * (e) - 0.5f)))

#define FXM(a, b) ((s32)(((s64)(a) * (b) + 0x800) >> 12))
static inline s32 fxm(s32 a, s32 b)
{
    return (s32)(((s64)a * b + 0x800) >> 12);
}

void Graphics_TraverseAnimatedDisplayNodes(Self *self, M *mat, N *node, s32 id, float t, s16 lv, void (*cb)(M *, void *, void *), u32 a204, u32 a208, u32 a20c)
{
    M m;
    C c;
    M m150;
    M m120;
    M mf0;
    M mc0;
    s32 dd;
    s32 dv[5];
    s32 pA;
    s32 pv4;
    s32 pv3;
    s32 pv2;
    s32 pv1;
    s32 pv0;
    s32 amt;
    u8 B;
    s32 pang;
    u8 pB;
    s32 pC;
    u16 *pp;
    s32 x, y, z, v3, v4, fx4, fx8;
    s32 cR, cG, cB, c2R, c2G, c2B;
    s32 pf4;
    s32 w;
    K *r4;
    K *k0;
    float d;
    s32 pf8;
    s32 db;
    s32 ang;
    s32 dr;
    s32 dg;
    s32 blend;
    K *r5;
    K *r6;
    float tt;
    s32 pc;
    enum { DY_MIN = (-2147483647 - 1), DY_MAX = 2147483647 } dy;
    enum { DX_MIN = (-2147483647 - 1), DX_MAX = 2147483647 } dx;
    float mx;
    s32 pR, pG, pBl;
    s32 ft;
    enum { TQ_MIN = (-2147483647 - 1), TQ_MAX = 2147483647 } tq;
    while (node != 0) {
    m = *mat;
    k0 = node->k;
    tt = t;
    if (k0->f0.f24) {
        S4 *s4 = self->f4;
        if (tt > s4->f4) {
            float lim = s4->f4;
            tt = (float)fmod((double)t, (double)lim);
        }
    }
    if (k0->f0.f23) {
        mx = 0;
        for (r4 = k0; ; r4 = Graphics_GetDisplayResourceNode(self->f4, r4->h34)) {
            if (r4 == 0) break;
            r5 = r4;
            for (;;) {
                if (r5 == 0) {
                    if (r4 != 0) {
                        if (!(mx >= r4->f28)) mx = r4->f28;
                    }
                    break;
                }
                if (r5->h16 == id) {
                    if (!(mx >= r4->f28)) mx = r4->f28;
                    break;
                }
                r5 = Graphics_GetDisplayResourceNode(self->f4, r5->h38);
            }
        }
        if (0.0f == mx) {
            tt = 0;
        } else if (tt > mx) {
            tt = (float)fmod((double)tt, (double)mx);
        }
    }
    for (r4 = node->k, r6 = 0; r4 != 0; r4 = Graphics_GetDisplayResourceNode(self->f4, r4->h34)) {
    for (r5 = r4; ; r5 = Graphics_GetDisplayResourceNode(self->f4, r5->h38)) {
        if (r5 == 0) {
            r5 = r4;
            break;
        }
        if (r5->h16 == id) break;
    }
    if (r5->f28 < tt) {
        if (r4->h34 != 0xffff) {
            r6 = r5;
            continue;
        }
    }
    if (r5->f28 == tt || r6 == 0) r6 = r5;
    ang = FX(r6->f1c);
    x = r6->h0c << 12;
    y = r6->h0e << 12;
    z = r6->h10 << 12;
    v3 = r6->h12 << 12;
    v4 = r6->h14 << 12;
    fx4 = FX(r6->f4);
    fx8 = FX(r6->f8);
    cR = (r6->h24 & 0x1f) << 12;
    cG = ((r6->h24 >> 5) & 0x1f) << 12;
    cB = ((r6->h24 >> 10) & 0x1f) << 12;
    amt = (((s32)r6->f0.a * lv) / 31) << 12;
    B = r6->f0.b;
    blend = r6->f0.c;
    if (B == 0) blend = 0;
    blend <<= 12;
    c2R = (r6->h26 & 0x1f) << 12;
    c2G = ((r6->h26 >> 5) & 0x1f) << 12;
    c2B = ((r6->h26 >> 10) & 0x1f) << 12;
    if (r5 != r6) {
        d = r5->f28 - r6->f28;
        if (0.0f != d) {
            w = FX((tt - r6->f28) / d);
        } else {
            w = 0x1000;
        }
        if (w > 0x1000) w = 0x1000;
        if (w < 0) w = 0;
        pang = FX(r5->f1c);
        pv0 = r5->h0c;
        pv1 = r5->h0e;
        pv2 = r5->h10;
        pv3 = r5->h12;
        pv4 = r5->h14;
        pf4 = FX(r5->f4);
        pf8 = FX(r5->f8);
        pc = r5->h24;
        pR = (pc & 0x1f) << 12;
        pG = ((pc >> 5) & 0x1f) << 12;
        pBl = ((pc >> 10) & 0x1f) << 12;
        pA = ((s32)r5->f0.a * lv) / 31;
        pB = r5->f0.b;
        pC = r5->f0.c;
        if (pB == 0) pC = 0;
        dx = (pv0 << 12) - x;
        dy = (pv1 << 12) - y;
        dv[0] = (pv2 << 12) - z;
        dv[1] = (pv3 << 12) - v3;
        dv[2] = (pv4 << 12) - v4;
        dv[3] = pf4 - fx4;
        dv[4] = pf8 - fx8;
        dr = pR - cR;
        dg = pG - cG;
        db = pBl - cB;
        x += fxm(dx, w);
        y += fxm(dy, w);
        z += fxm(dv[0], w);
        v3 += fxm(dv[1], w);
        v4 += fxm(dv[2], w);
        fx4 += fxm(dv[3], w);
        fx8 += fxm(dv[4], w);
        cR += fxm(dr, w);
        cG += fxm(dg, w);
        cB += fxm(db, w);
        tq = fxm(((r5->h26 & 0x1f) << 12) - c2R, w);
        c2R += tq;
        tq = fxm((((r5->h26 >> 5) & 0x1f) << 12) - c2G, w);
        c2G += tq;
        c2B += fxm((((r5->h26 >> 10) & 0x1f) << 12) - c2B, w);
        amt += fxm((pA << 12) - amt, w);
        blend += fxm((pC << 12) - blend, w);
        dd = pang - ang;
        if (dd > 0xb4000) ang += 0x168000;
        if (pang - ang < -0xb4000) ang -= 0x168000;
        ang += fxm(pang - ang, w);
        if (ang < 0) ang += 0x168000;
        if (ang > 0x168000) ang -= 0x168000;
        if (pB != B) B = 0;
    }
    v3 += node->h24 << 12;
    v4 += node->h26 << 12;
    x += node->h28 << 12;
    y += node->h2a << 12;
    MTX_Identity43_(&m150);
    m150.m[9] = x >> 12;
    m150.m[10] = y >> 12;
    m150.m[11] = z >> 12;
    MTX_Identity43_(&mf0);
    mf0.m[9] = v3 >> 12;
    mf0.m[10] = v4 >> 12;
    MTX_Scale43_(&m120, fx4, fx8, 0x1000);
    {
        s32 q = ((ang >> 12) * 0xffff) / 360;
        s32 idx = (u16)q >> 4;
        s32 c1 = gFxSinCosFirstQuadrantView[idx * 2 + 1];
        MTX_RotZ43_(&mc0, gFxSinCosFirstQuadrantView[idx * 2], c1);
    }
    {
        s32 a = node->b20 << 12;
        if ((node->b21 & 1) == 0) a = 0;
        if (node->b21 & 2) a >>= 1;
        amt = FX_Div(fxm(a, amt), 0x1f000);
    }
    MTX_Concat43(&m120, &mf0, &m);
    MTX_Concat43(&m, &mc0, &m);
    MTX_Concat43(&m, &m150, &m);
    MTX_Concat43(&m, mat, &m);
    c.p0 = Graphics_GetDisplayResourceEntry(self->f0, r6->f20 + node->h22);
    c.k = r6;
    c.col = (cR >> 12) | ((cG >> 12) << 5) | ((cB >> 12) << 10);
    c.n = node;
    c.f10 = a20c;
    c.t = t;
    c.f14 = amt >> 12;
    c.f1c = a204;
    if (node->pal != 0 && B != 0 && a208 != 0 && c.p0 != 0) {
        u32 i;
        s32 ent;
        s32 R, G, Bb;
        pp = (u16 *)((u8 *)self->f0 + (self->f0->h4 << 4) + (c.p0->h2 << 4));
        i = 0;
        goto c3;
    b3:
        ent = pp[i];
        G = (ent >> 5) & 0x1f;
        R = ent & 0x1f;
        Bb = (ent >> 10) & 0x1f;
        switch (B) {
        case 1: {
            ft = FXM(c2R, blend);
            ft = (ft >> 12) / 31;
            R += ft;
            ft = FXM(c2G, blend);
            ft = (ft >> 12) / 31;
            G += ft;
            ft = FXM(c2B, blend);
            ft = (ft >> 12) / 31;
            Bb += ft;
            break;
        }
        case 2: {
            ft = FXM(c2R, blend);
            ft = (ft >> 12) / 31;
            R -= ft;
            ft = FXM(c2G, blend);
            ft = (ft >> 12) / 31;
            G -= ft;
            ft = FXM(c2B, blend);
            ft = (ft >> 12) / 31;
            Bb -= ft;
            break;
        }
        case 3:
            R = (R * (fxm(c2R, blend) >> 12)) / 31;
            G = (G * (fxm(c2G, blend) >> 12)) / 31;
            Bb = (Bb * (fxm(c2B, blend) >> 12)) / 31;
            break;
        case 4: {
            s32 v = Color_GetWeightedGrayLevel((u16)((c2R >> 12) | ((c2G >> 12) << 5) | ((c2B >> 12) << 10)));
            R += (blend * ((v * (c2R >> 12)) / 31 - R)) / 31;
            G += (blend * ((v * (c2G >> 12)) / 31 - G)) / 31;
            Bb += (blend * ((v * (c2B >> 12)) / 31 - Bb)) / 31;
            break;
        }
        }
        if (R < 0) R = 0;
        if (R > 0x1f) R = 0x1f;
        if (G < 0) G = 0;
        if (G > 0x1f) G = 0x1f;
        if (Bb < 0) Bb = 0;
        if (Bb > 0x1f) Bb = 0x1f;
        node->pal[i] = R | (G << 5) | (Bb << 10);
        i = (u16)(i + 1);
    c3:
        if ((s32)i < c.p0->b0) goto b3;
        if (GraphicsTransferQueue_ContainsTransfer(node->pal, node->f10) == 0) {
            TransferQueue_Push(1, node->f10, node->pal, c.p0->b0 * 2);
        }
    }
    if (node->cb != 0) node->cb(&m, self, &c);
    else cb(&m, self, &c);
    break;
    }
    if (node->child != 0) {
        Graphics_TraverseAnimatedDisplayNodes(self, &m, node->child, id, t, (u8)(amt >> 12), cb, a204, a208, a20c);
    }
    node = node->next;
    }
}
