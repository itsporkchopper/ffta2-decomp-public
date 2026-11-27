#include "types.h"
#pragma opt_lifetimes off
#pragma opt_strength_reduction off
#pragma opt_common_subs off

extern void Map_BuildLayerRenderState(void *, void *);
extern void Map_ConfigureTextureImageParameters(void *, void *, s32);
extern void Map_SetGeometryPaletteSource(void *, void *, u32);
extern BOOL Map_IntersectsViewportRectangle(void *, void *);

typedef struct { s16 a, b, c, d; } Rect;
typedef struct { u8 p[12]; } E12;
typedef struct { u8 hdr[0x10]; E12 e[1]; } TB;
typedef struct { u8 hdr[0x10]; u32 e[1]; } TC;
typedef struct { s16 x, y, z; } T6;
typedef struct { s32 x, y, z; } T12;
typedef struct { T6 h[4]; u16 g[4]; T12 v[4]; } A;
typedef struct { u8 p0[0x30]; u16 f30; u16 f32; } X;

typedef struct {
    s16 f0, f2;
    u8 pad[0x18 - 4];
    s16 f18, f1a;
    u8 pad2[0x32 - 0x1c];
    u8 f32, f33, f34, f35, f36, f37;
    u16 f38;
    u16 f3a;
} Ent;

typedef struct {
    u8 pad0[0x10];
    s32 f10;
    u16 f14;
    u8 pad16[2];
    u8 f18;
    u8 pad19;
    u16 cnt[(0xa8 - 0x1a) / 2];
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

static inline u32 pack(s32 hv, s32 lv) { s16 h = hv >> 8; s16 l = lv >> 8; return (u16)l | ((u16)h << 16); }
s32 Map_DrawBatchedLayerQuads(O *a)
{
    A A_;
    X X_;
    Rect rect;
    TB *tabB;
    TC *tabC;
    Ent *e;
    T6 *hb;
    T12 *vb;
    u16 n;
    u16 *g;
    s32 j, prev, i;
    s32 m, m2, t;
    T12 *vp;
    T6 *hp;
    Ent *s;
    u32 hc;

    e = (Ent *)a->fd0;
    tabB = (TB *)a->fd8;
    tabC = (TC *)a->fdc;
    hb = A_.h;
    vb = A_.v;
    if (e == 0 || tabB == 0 || tabC == 0) return 0;
    Map_BuildLayerRenderState(&X_, a);
    n = X_.f30;
    { u32 v2 = a->flag ? 0x8000 : 0; u32 v1 = (a->fac << 4) | 0xc0; *(vu32 *)0x40004a4 = (v2 | v1) | 0x1f0000 | 0x1000000; }
    prev = 0;
    *(vu32 *)0x4000444 = 0;
    *(vu32 *)0x400046c = 0x1000;
    *(vu32 *)0x400046c = 0x1000;
    *(vu32 *)0x400046c = 0x80000;
    e = (Ent *)((u8 *)e + 0xc);
    Map_ConfigureTextureImageParameters((void *)prev, &tabB->e[e->f32], *(s32 *)((u8 *)a + 0xb4));
    Map_SetGeometryPaletteSource(0, &tabC->e[e->f33], a->fc0);
    i = 0;
    goto outer_cond;
outer_body:
    if (i > 0) {
        t = e->f37;
        *(vu32 *)0x4000470 = 0;
        *(vu32 *)0x4000470 = 0;
        *(vu32 *)0x4000470 = t - prev;
        prev = e->f37;
    }
    *(vu32 *)0x4000500 = 1;
    *(vu32 *)0x4000480 = X_.f30;
    j = 0;
    goto inner_cond;
inner_body:
    g = A_.g;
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
            s = e;
            hp = A_.h;
            vp = A_.v;
            m = 0;
            goto mcond;
        mbody:
            g[m] = n;
            vp->x = ((s16 *)s)[3] << 12;
            vp->y = ((s16 *)s)[4] << 12;
            vp->z = 0x1000;
            hp->x = ((s16 *)s)[0];
            hp->y = ((s16 *)s)[1];
            m++;
            vp++;
            hp++;
            s = (Ent *)((u8 *)s + 12);
        mcond:
            if (m < 4) goto mbody;
            m2 = 0;
            goto ccond;
        cbody:
            *(vu32 *)0x4000488 = pack(vb[m2].y, vb[m2].x);
            hc = e->f3a;
            *(vu32 *)0x400048c = *(u16 *)((u8 *)hb + m2 * 6) | (*(u16 *)((u8 *)hb + m2 * 6 + 2) << 16);
            *(vu32 *)0x400048c = hc;
            m2++;
        ccond:
            if (m2 < 4) goto cbody;
        }
    }
    j++;
    e++;
inner_cond:
    if (j < a->cnt[i]) goto inner_body;
    *(vu32 *)0x4000504 = 0;
    i++;
outer_cond:
    if (i < a->f18) goto outer_body;
    *(vu32 *)0x4000448 = 1;
    return 0;
}
