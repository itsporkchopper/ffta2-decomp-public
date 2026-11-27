#include "types.h"

extern void Map_BuildLayerRenderState(void *, void *);
extern void Map_ConfigureTextureImageParameters(void *, void *, s32);
extern void Map_SetGeometryPaletteSource(void *, void *, u32);
extern void Map_SubmitLayerQuad(void *, void *, void *, void *, void *);
extern BOOL Map_IntersectsViewportRectangle(void *, void *);

typedef struct { s16 a, b, c, d; } Rect;
typedef struct { u8 p[12]; } E12;
typedef struct { u8 hdr[0x10]; E12 e[1]; } TB;
typedef struct { u8 hdr[0x10]; u32 e[1]; } TC;
typedef struct { u8 b0; u8 p1[3]; u32 f4, f8, fc; } Opt;
typedef struct { s32 f0; u8 p4[0xc]; s32 f10; u8 p14[0x1c]; u32 f30; } P;
typedef struct { s16 x, y, z; } T6;
typedef struct { s32 x, y, z; } T12;
typedef struct { T6 h[4]; u16 g[4]; T12 v[4]; } A;
typedef struct { u8 p0[0x24]; u8 y[8]; s32 f2c; u16 f30; u16 f32; } X;
typedef struct { s16 a, b; u8 p[2]; s16 c, d; s16 e; } Q;
typedef struct {
    s16 c0, c2, c4;
    struct { s16 x, y, p, q, r, s; } pt[4];
} Dummy;

typedef struct {
    s16 f0, f2, f4;
    s16 f6, f8;
    u8 pad[0x18 - 0xa];
    s16 f18, f1a;
    u8 pad2[0x32 - 0x1c];
    u8 f32, f33, f34, f35, f36, f37;
    u16 f38_0 : 1;
    u16 f38_1 : 8;
    u16 pad3a;
} Ent;

typedef struct {
    u8 pad0[0x10];
    s32 f10;
    u16 f14;
    u16 f16;
    u8 pad18[0x2c - 0x18];
    u8 f2c;
    u8 pad2d;
    u16 cnt[(0xa8 - 0x2e) / 2];
    s32 flag : 1;
    s32 pada8 : 31;
    u32 fac;
    u32 pad_b0;
    u32 fb4;
    u8 padb8[0xc0 - 0xb8];
    u16 fc0;
    u8 padc2[4];
    u8 fc6[10];
    u8 *fd0;
    u8 padd4[4];
    u8 *fd8;
    u8 *fdc;
} O;

s32 Map_DrawLayerQuadsIndividually(O *a)
{
    A A_;
    P P_;
    X X_;
    Opt opt;
    Rect rect;
    TB *tabB;
    TC *tabC;
    u8 *base;
    u16 *g;
    Ent *e;
    s16 r7;
    u16 n;
    s32 j, mx;
    s32 m;
    T12 *vp;
    T6 *hp;
    T12 *s;
    Opt *op;
    P *pp;
    s32 i;

    base = a->fd0;
    tabB = (TB *)a->fd8;
    tabC = (TC *)a->fdc;
    mx = 0;
    if (base == 0 || tabB == 0 || tabC == 0) return 0;
    op = &opt;
    pp = &P_;
    opt.b0 = 0x1f;
    opt.f4 = 1;
    opt.f8 = a->fac;
    opt.fc = a->flag ? 0x8000 : 0;
    Map_BuildLayerRenderState(&X_, a);
    i = 0;
    *(u32 *)((u8 *)&P_ + 0x10) = 1;
    *(u32 *)((u8 *)&P_ + 0x1c) = i;
    *(u32 *)((u8 *)&P_ + 0x20) = i;
    P_.f0 = a->fac;
    n = X_.f30;
    e = (Ent *)(base + 0xc + a->f16 * 0x3c);
    goto outer_cond;
outer_body:
    Map_ConfigureTextureImageParameters(pp, &tabB->e[e->f32], *(s32 *)((u8 *)a + 0xb4));
    Map_SetGeometryPaletteSource(pp, &tabC->e[e->f33], a->fc0);
    j = 0;
    goto inner_cond;
inner_body:
    {
        BOOL vis;
        u8 k = e->f36;
        if (a->fc6[k / 8] & (1 << (k % 8))) {
            vis = 0;
            goto done;
        }
        if (a->f14 != 0 || a->f10 < 0x1000) {
            vis = 1;
            goto done;
        }
        rect.a = e->f0;
        rect.b = e->f2;
        rect.c = e->f18;
        rect.d = e->f1a;
        if (a->f14 != 0) goto one;
        if (Map_IntersectsViewportRectangle(a, &rect) == 0) {
            vis = 0;
            goto done;
        }
    one:
        vis = 1;
    done:
        if (vis) {
            s32 q;
            s = (T12 *)e;
            hp = A_.h;
            vp = A_.v;
            opt.b0 = e->f34;
            switch (e->f35) {
            case 0: r7 = e->f4 + 0x68; break;
            case 1: r7 = e->f4 + 0x48; break;
            case 2: r7 = 0x890; break;
            case 3: r7 = 0x20; break;
            }
            m = 0;
            goto mcond;
        mbody:
            ((u16 *)((u8 *)&A_ + 0x18))[m] = n;
            vp->x = ((s16 *)s)[3] * 4096;
            vp->y = ((s16 *)s)[4] * 4096;
            vp->z = 0x1000;
            hp->x = ((s16 *)s)[0];
            hp->y = ((s16 *)s)[1];
            hp->z = r7;
            m++;
            vp++;
            hp++;
            s++;
        mcond:
            if (m < 4) goto mbody;
            q = e->f37;
            X_.f2c = q;
            if (q > mx) mx = q;
            op->f4 = (e->f38_1 % 4) + 1;
            Map_SubmitLayerQuad(&A_, &P_, &X_, X_.y, op);
        }
    }
    j++;
    e++;
inner_cond:
    if (j < a->cnt[i]) goto inner_body;
    i++;
outer_cond:
    if (i < a->f2c) goto outer_body;
    return mx;
}
