#pragma optimization_level 2
#include "types.h"

typedef struct { s16 x, y, z; } V3s;
typedef struct { s32 x, y, z; } V3;
typedef struct { s32 x, y, z, w; } V4;
typedef union { u32 w; struct { u8 r, g, b, a; } c; } Col;
typedef struct { s32 w0, w4; u8 b8, b9, b10; } Q144;
typedef struct { u32 a; u8 b; u32 c, d, e, f, g, h, i, j, k, l, m; } SA;
typedef struct { V3s v[4]; } Quad;
typedef struct { V3 v[4]; } UV;
typedef struct { s32 m[16]; } M44;

typedef struct {
    u8 p0[0x34];
    u8 col[0x44];
    u8 tr78[0x10];
    u8 type;
    u8 p89[0xb4 - 0x89];
    s32 mode;
    u8 pb8[0xd8 - 0xb8];
} E;

typedef struct {
    u8 p0[0x84];
    u8 col[0x84];
    E ent[2];
    u8 n;
    u8 p2b9;
    u8 f0 : 1;
    u8 f1 : 1;
    u8 f2 : 1;
} G;

typedef struct {
    u8 pb[0];
    u8 p1[0xf];
    G *g;
    u8 p14[0x14];
    s32 f28;
    u8 p2c[0x1d0 - 0x2c];
    Col f1d0;
    u8 p1d4[0x200 - 0x1d4];
    s32 f200;
    u8 p204[0x20c - 0x204];
    s32 f20c;
    s16 h210, h212, h214;
    u8 p216[2];
    struct { s32 x, y; } off[2];
    u8 p228[0x428 - 0x228];
    s16 x[0x20];
    s16 y[0x20];
} A;

extern void MTX_Identity44_(M44 *);
extern Col Curve_EvaluateColorChannels(void *, s32);
extern void Color_MultiplyRgbaBytes(Col *, Col *, Col *);
extern s32 Scene_GetCurrentId(void);
extern s32 DualScreen3D_IsEnabled(void);
extern s32 Map_GetViewPosition(s16 *, s16 *);
extern u8 Graphics_AdvancePolygonId(void);
extern void *EfxElementResource_GetComponentTextureData(E *, Q144 *, void *, s32);
extern s32 Curve_EvaluateChannel(void *, s32);
extern V4 Curve_EvaluateVector(E *, s32);
extern void VEC_Fx16Normalize(V3s *, V3s *);
extern void *Graphics_GetProjectionMatrix(void);
extern u8 *Graphics_GetDepthScaledViewMatrix(void);
extern void Graphics_QueueSolidFourVertexPrimitive(SA *, M44 *, Quad *, u32, s32, s32, void *, u8 *, s32);
extern void Graphics_QueueTexturedFourVertexPrimitive(SA *, M44 *, Quad *, u32, UV *, s32, s32, s32, s32, void *, u8 *, s32);

#define NRM(p) if ((p).x != 0 || (p).y != 0 || (p).z != 0) VEC_Fx16Normalize(&(p), &(p))
#define DIRV(p, hi, lo) { s16 dy = a->y[hi] - a->y[lo]; s16 dx = a->x[hi] - a->x[lo]; (p).x = dx; (p).z = 0; (p).y = dy; NRM(p); }
static inline s32 FX_Mul(s32 a, s32 b) { return (s32)(((s64)a * b + 0x800) >> 12); }
#define FXC(v) ((s32)((v) > 0.0f ? 0.5f + 4096.0f * (v) : 4096.0f * (v) - 0.5f))

void EfxElement_DrawRibbonSegments(A *a)
{
    SA s;
    Q144 q144;
    Quad q;
    UV uv;
    M44 mtx;
    V3s pa[5];
    V4 v8c;
    V3s pb[5];
    Col c68;
    Col c64;
    s16 ox;
    s16 oy;
    float f1;
    float f2;
    E *e;
    s32 h1;
    s32 n;
    s32 i;
    s32 i2;
    G *g;
    s16 val;
    s32 j;
    u16 v30;
    s32 v2c;
    s16 stA;
    s16 stB;
    s32 v20;

    MTX_Identity44_(&mtx);
    if (a->pb[0] == 0) return;
    g = a->g;
    n = g->n;
    h1 = a->h212;
    stA = (s16)((h1 - a->h210) / n * 2);
    stB = (s16)((a->h214 - h1) / n * 2);
    c68 = Curve_EvaluateColorChannels(g->col, a->f28);
    if (a->f1d0.w != 0x10101010) Color_MultiplyRgbaBytes(&c68, &c68, &a->f1d0);
    if (c68.c.a == 0) return;
    if (Scene_GetCurrentId() == 2) {
        if (DualScreen3D_IsEnabled() == 0) {
            Map_GetViewPosition(&ox, &oy);
        } else {
            ox = -0x80;
            oy = -0x60;
        }
        ox = ox + 0x80;
        oy = oy + 0x60;
        ox = ox << 5;
        oy = oy << 5;
    }
    j = 0;
    goto cj;
bj:
    e = &g->ent[j];
    if (g->f1) v20 = 0x20;
    else v20 = Graphics_AdvancePolygonId();
    c64 = Curve_EvaluateColorChannels(e->col, a->f28);
    if (c68.w != 0x10101010) Color_MultiplyRgbaBytes(&c64, &c64, &c68);
    v30 = (u16)(c64.c.r | (c64.c.g << 5) | (c64.c.b << 10));
    if (c64.c.a <= 1) goto nj;
    s.b = c64.c.a;
    switch (e->type) {
    case 5: {
        i = 0;
        goto c5;
    b5:
        if (i < g->n / 2) val = (s16)(stA * i + a->h210);
        else val = (s16)(stB * (i - g->n / 2) + a->h212);
        if (i == 0) {
            pa[0].x = 0;
            pa[0].y = 0;
            pa[0].z = 0;
        } else {
            DIRV(pa[0], i, i - 1);
        }
        DIRV(pa[1], i + 1U, i);
        if (i == g->n - 2) {
            pa[2].x = 0;
            pa[2].y = 0;
            pa[2].z = 0;
        } else {
            DIRV(pa[2], i + 2, i + 1U);
        }
        pa[3].z = 0;
        pa[3].x = pa[0].x + pa[1].x;
        pa[3].y = pa[0].y + pa[1].y;
        if (pa[3].x != 0 || pa[3].y != 0 || pa[3].z != 0) VEC_Fx16Normalize(&pa[3], &pa[3]);
        pa[4].z = 0;
        pa[4].x = pa[1].x + pa[2].x;
        pa[4].y = pa[1].y + pa[2].y;
        if (pa[4].x != 0 || pa[4].y != 0 || pa[4].z != 0) VEC_Fx16Normalize(&pa[4], &pa[4]);
        q.v[0].x = a->x[i] - FX_Mul(val, pa[3].y) - ox;
        q.v[0].y = oy + (a->y[i] + FX_Mul(val, pa[3].x));
        q.v[0].z = 0;
        q.v[1].x = a->x[i] + FX_Mul(val, pa[3].y) - ox;
        q.v[1].y = oy + (a->y[i] - FX_Mul(val, pa[3].x));
        q.v[1].z = 0;
        q.v[2].x = a->x[i + 1] - FX_Mul(val, pa[4].y) - ox;
        q.v[2].y = oy + (a->y[i + 1] + FX_Mul(val, pa[4].x));
        q.v[2].z = 0;
        q.v[3].x = a->x[i + 1] + FX_Mul(val, pa[4].y) - ox;
        q.v[3].y = oy + (a->y[i + 1] - FX_Mul(val, pa[4].x));
        q.v[3].z = 0;
        if (g->f0) mtx.m[14] = 0x14000;
        else mtx.m[14] = a->f200;
        Graphics_QueueSolidFourVertexPrimitive(&s, &mtx, &q, v30, v20, a->f20c, Graphics_GetProjectionMatrix(), Graphics_GetDepthScaledViewMatrix(), 2);
        i++;
    c5:
        if (!(i < g->n - 1)) break;
        goto b5;
    }
    case 2: {
        if (EfxElementResource_GetComponentTextureData(e, &q144, 0, a->f28) == 0) goto nj;
        s.a = 0;
        s.d = q144.b8;
        s.e = 0;
        s.f = q144.b9 - 3;
        s.g = q144.b10 - 3;
        if (e->mode == 0) s.h = 3;
        else if (e->mode == 1) s.h = 2;
        else if (e->mode == 4) s.h = 1;
        else if (e->mode == 5) s.h = 0;
        s.i = 0;
        s.j = 0;
        s.k = q144.w0;
        s.l = q144.b8;
        s.m = q144.w4;
        if (g->f2 == 1) {
            v2c = FX_Mul((1 << (q144.b9 + 12)) / (g->n - 1), Curve_EvaluateChannel(e->tr78, a->f28));
        } else {
            v2c = (1 << (q144.b9 + 12)) / (g->n - 1);
        }
        f1 = 0.01f * (float)(1 << q144.b9);
        f2 = 0.01f * (float)(1 << q144.b10);
        v8c = Curve_EvaluateVector(e, a->f28);
        v8c.x = FX_Mul(v8c.x, FXC(f1));
        v8c.y = FX_Mul(v8c.y, FXC(f2));
        v8c.x += a->off[j].x;
        v8c.y += a->off[j].y;
        uv.v[0].y = v8c.y;
        uv.v[1].y = 1 << (q144.b10 + 12 + v8c.y);
        uv.v[2].y = v8c.y;
        uv.v[3].y = 1 << (q144.b10 + 12 + v8c.y);
        i2 = 0;
        goto c2;
    lb2:
        if (i2 < g->n / 2) val = (s16)(stA * i2 + a->h210);
        else val = (s16)(stB * (i2 - g->n / 2) + a->h212);
        if (i2 == 0) {
            pb[0].x = 0;
            pb[0].y = 0;
            pb[0].z = 0;
        } else {
            DIRV(pb[0], i2, i2 - 1);
        }
        DIRV(pb[1], i2 + 1U, i2);
        if (i2 == g->n - 2) {
            pb[2].x = 0;
            pb[2].y = 0;
            pb[2].z = 0;
        } else {
            DIRV(pb[2], i2 + 2, i2 + 1U);
        }
        pb[3].z = 0;
        pb[3].x = pb[0].x + pb[1].x;
        pb[3].y = pb[0].y + pb[1].y;
        if (pb[3].x != 0 || pb[3].y != 0 || pb[3].z != 0) VEC_Fx16Normalize(&pb[3], &pb[3]);
        pb[4].z = 0;
        pb[4].x = pb[1].x + pb[2].x;
        pb[4].y = pb[1].y + pb[2].y;
        if (pb[4].x != 0 || pb[4].y != 0 || pb[4].z != 0) VEC_Fx16Normalize(&pb[4], &pb[4]);
        q.v[0].x = a->x[i2] - FX_Mul(val, pb[3].y) - ox;
        q.v[0].y = oy + (a->y[i2] + FX_Mul(val, pb[3].x));
        q.v[0].z = 0;
        q.v[1].x = a->x[i2] + FX_Mul(val, pb[3].y) - ox;
        q.v[1].y = oy + (a->y[i2] - FX_Mul(val, pb[3].x));
        q.v[1].z = 0;
        q.v[2].x = a->x[i2 + 1] - FX_Mul(val, pb[4].y) - ox;
        q.v[2].y = oy + (a->y[i2 + 1] + FX_Mul(val, pb[4].x));
        q.v[2].z = 0;
        q.v[3].x = a->x[i2 + 1] + FX_Mul(val, pb[4].y) - ox;
        q.v[3].y = oy + (a->y[i2 + 1] - FX_Mul(val, pb[4].x));
        q.v[3].z = 0;
        uv.v[0].x = v2c * i2 - v8c.x;
        uv.v[1].x = v2c * i2 - v8c.x;
        uv.v[2].x = v2c * (i2 + 1) - v8c.x;
        uv.v[3].x = v2c * (i2 + 1) - v8c.x;
        if (g->f0) mtx.m[14] = 0x14000;
        else mtx.m[14] = a->f200;
        Graphics_QueueTexturedFourVertexPrimitive(&s, &mtx, &q, v30, &uv, v20, a->f20c, 0, 0, Graphics_GetProjectionMatrix(), Graphics_GetDepthScaledViewMatrix(), 2);
        i2++;
    c2:
        if (!(i2 < g->n - 1)) break;
        goto lb2;
    }
    }
nj:
    j++;
cj:
    if (j < 2) goto bj;
}
