#pragma opt_strength_reduction off
#pragma opt_propagation off
#pragma opt_loop_invariants off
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

extern void func_02001ec0(M44 *);
extern Col func_ov000_01fff668(void *, s32);
extern void func_ov000_01ffeb28(Col *, Col *, Col *);
extern s32 func_0201f53c(void);
extern s32 func_020f97d8(void);
extern s32 func_0208fac0(s16 *, s16 *);
extern u8 func_ov000_01ffcf68(void);
extern void *func_ov000_01fffb84(E *, Q144 *, void *, s32);
extern s32 func_ov000_01ffeff4(void *, s32);
extern V4 func_ov000_01fff130(E *, s32);
extern void func_02002f9c(V3s *, V3s *);
extern void *func_ov000_01ffcf98(void);
extern u8 *func_ov000_01ffd03c(void);
extern void func_ov000_01ffc76c(SA *, M44 *, Quad *, u32, s32, s32, void *, u8 *, s32);
extern void func_ov000_01ffcab4(SA *, M44 *, Quad *, u32, UV *, s32, s32, s32, s32, void *, u8 *, s32);


#define NRM(p) if ((p).x != 0 || (p).y != 0 || (p).z != 0) func_02002f9c(&(p), &(p))
#define DIRV(p, hi, lo) { s16 dy = a->y[hi] - a->y[lo]; s16 dx = a->x[hi] - a->x[lo]; (p).x = dx; (p).z = 0; (p).y = dy; NRM(p); }
#define FXM(a, b) ((s32)(((s64)(a) * (b) + 0x800) >> 12))
#define FXC(v) ((s32)((v) > 0.0f ? 0.5f + 4096.0f * (v) : 4096.0f * (v) - 0.5f))

void func_020f0518(A *a)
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
    G *g;
    E *e;
    s32 h1;
    s32 n;
    s32 i;
    s32 i2;
    s32 val;
    s32 ni;
    signed long j;
    s32 vx;
    s32 vy;
    u16 v30;
    s32 v2c;
    s32 stA;
    s16 stB;
    enum { V20_MIN = (-2147483647 - 1), V20_MAX = 2147483647 } v20;

    func_02001ec0(&mtx);
    if (a->pb[0] == 0) return;
    g = a->g;
    n = g->n;
    h1 = a->h212;
    stA = (s16)((h1 - a->h210) / n * 2);
    stB = (s16)((a->h214 - h1) / n * 2);
    c68 = func_ov000_01fff668(g->col, a->f28);
    if (a->f1d0.w != 0x10101010) func_ov000_01ffeb28(&c68, &c68, &a->f1d0);
    if (c68.c.a == 0) return;
    if (func_0201f53c() == 2) {
        if (func_020f97d8() == 0) {
            func_0208fac0(&ox, &oy);
        } else {
            ox = -0x80;
            oy = -0x60;
        }
        ox = ox + 0x80;
        oy = oy + 0x60;
        ox = ox << 5;
        oy = oy << 5;
    }
    g = (G *)(u32)g;
    j = 0;
    goto cj;
bj:
    e = &g->ent[j];
    if (g->f1) v20 = 0x20;
    else v20 = func_ov000_01ffcf68();
    c64 = func_ov000_01fff668(e->col, a->f28);
    if (c68.w != 0x10101010) func_ov000_01ffeb28(&c64, &c64, &c68);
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
        if (pa[3].x != 0 || pa[3].y != 0 || pa[3].z != 0) func_02002f9c(&pa[3], &pa[3]);
        pa[4].z = 0;
        pa[4].x = pa[1].x + pa[2].x;
        pa[4].y = pa[1].y + pa[2].y;
        if (pa[4].x != 0 || pa[4].y != 0 || pa[4].z != 0) func_02002f9c(&pa[4], &pa[4]);
        q.v[1].y = oy + (a->y[i] - FXM(val, pa[3].x));
        q.v[1].x = a->x[i] + FXM(val, pa[3].y) - ox;
        q.v[0].x = a->x[i] - FXM(val, pa[3].y) - ox;
        q.v[0].y = oy + (a->y[i] + FXM(val, pa[3].x));
        q.v[0].z = 0;
        ni = i + 1;
        q.v[1].z = q.v[0].z;
        q.v[2].z = q.v[1].z;
        q.v[2].x = a->x[ni] - FXM(val, pa[4].y) - ox;
        q.v[2].y = oy + (a->y[ni] + FXM(val, pa[4].x));
        q.v[3].x = a->x[ni] + FXM(val, pa[4].y) - ox;
        q.v[3].y = oy + (a->y[ni] - FXM(val, pa[4].x));
        q.v[3].z = 0;
        if (g->f0) mtx.m[14] = 0x14000;
        else mtx.m[14] = a->f200;
        func_ov000_01ffc76c(&s, &mtx, &q, v30, v20, a->f20c, func_ov000_01ffcf98(), func_ov000_01ffd03c(), 2);
        i++;
    c5:
        if (i < g->n - 1) goto b5;
        break;
    }
    case 2: {
        if (func_ov000_01fffb84(e, &q144, 0, a->f28) == 0) goto nj;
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
            v2c = FXM((1 << (q144.b9 + 12)) / (g->n - 1), func_ov000_01ffeff4(e->tr78, a->f28));
        } else {
            v2c = (1 << (q144.b9 + 12)) / (g->n - 1);
        }
        f1 = 0.01f * (float)(1 << q144.b9);
        f2 = 0.01f * (float)(1 << q144.b10);
        v8c = func_ov000_01fff130(e, a->f28);
        vx = v8c.x;
        v8c.x = FXM(vx, FXC(f1));
        vy = v8c.y;
        v8c.y = FXM(vy, FXC(f2));
        v8c.x = v8c.x + a->off[j].x;
        i2 = 0;
        v8c.y = v8c.y + a->off[j].y;
        uv.v[3].y = uv.v[1].y = 1 << (q144.b10 + (12 + v8c.y));
        uv.v[3].y = uv.v[1].y = 1 << (q144.b10 + (12 + v8c.y));
        uv.v[2].y = uv.v[0].y = v8c.y;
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
        if (pb[3].x != 0 || pb[3].y != 0 || pb[3].z != 0) func_02002f9c(&pb[3], &pb[3]);
        pb[4].z = 0;
        pb[4].x = pb[1].x + pb[2].x;
        pb[4].y = pb[1].y + pb[2].y;
        if (pb[4].x != 0 || pb[4].y != 0 || pb[4].z != 0) func_02002f9c(&pb[4], &pb[4]);
        q.v[0].x = a->x[i2] - FXM(val, pb[3].y) - ox;
        ni = i2 + 1;
        q.v[0].y = oy + (a->y[i2] + FXM(val, pb[3].x));
        q.v[1].z = 0;
        q.v[0].z = 0;
        q.v[1].x = a->x[i2] + FXM(val, pb[3].y) - ox;
        q.v[1].y = oy + (a->y[i2] - FXM(val, pb[3].x));
        q.v[2].x = a->x[ni] - FXM(val, pb[4].y) - ox;
        uv.v[1].x = uv.v[0].x = v2c * i2 - v8c.x;
        uv.v[3].x = uv.v[2].x = v2c * ni - v8c.x;
        q.v[3].y = oy + (a->y[ni] - FXM(val, pb[4].x));
        q.v[2].y = oy + (a->y[ni] + FXM(val, pb[4].x));
        q.v[2].z = q.v[1].z;
        q.v[3].x = a->x[ni] + FXM(val, pb[4].y) - ox;
        q.v[3].z = q.v[2].z;
        if (g->f0) mtx.m[14] = 0x14000;
        else mtx.m[14] = a->f200;
        func_ov000_01ffcab4(&s, &mtx, &q, v30, &uv, v20, a->f20c, 0, 0, func_ov000_01ffcf98(), func_ov000_01ffd03c(), 2);
        i2++;
    c2:
        if (i2 < g->n - 1) goto lb2;
        break;
    }
    }
nj:
    j++;
cj:
    if (j < 2) goto bj;
}
