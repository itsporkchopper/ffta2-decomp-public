#pragma opt_strength_reduction off
#pragma opt_lifetimes off
#pragma opt_common_subs off
#pragma always_inline on
#include "types.h"
typedef struct { s16 x, y, z; } V3s;
typedef struct { s16 b, a; } Pt;
typedef struct { s32 x, y, z; } V3;
typedef struct { u8 r, g, b, a; } Col;
typedef struct { u32 w0, w4; u8 b8, b9, b10; } Q144;
typedef struct {
    s32 f0;
    u8 alpha;
    u8 pad5[3];
    s32 f8;
    s32 fc, f10, f14, f18, f1c, f20, f24, f28, f2c, f30;
} S150;
typedef struct { s32 w[14]; } R;
typedef struct { V3s v[4]; } Quad;

extern void func_02001ec0(void *);
extern u32 func_ov000_01fff668(void *, u32);
extern void func_ov000_01ffeb28(void *, void *, void *);
extern s32 func_0201f53c();
extern s32 func_020f97d8();
extern void func_0208fac0(s16 *, s16 *);
extern s32 func_ov000_01ffcf68();
extern s32 func_ov000_01fffb84(void *, void *, u32, u32);
extern s32 func_ov000_01ffeff4(void *, u32);
extern void func_ov000_01fff130(V3 *, void *, u32);
extern void func_02002f9c(V3s *, V3s *);
extern s32 func_ov000_01ffcf98();
extern s32 func_ov000_01ffd03c();
extern void func_ov000_01ffc76c(S150 *, void *, Quad *, u32, s32, s32, s32, s32, s32);
extern void func_ov000_01ffcab4(S150 *, void *, Quad *, u32, s32 *, s32, s32, s32, s32, s32, s32, s32);

typedef struct {
    u8 b0;
    u8 p1[0xf];
    u8 *g;
    u8 p14[0x14];
    s32 f28;
    u8 p2c[0x1d0 - 0x2c];
    u32 f1d0;
    u8 p1d4[0x200 - 0x1d4];
    s32 f200;
    u8 p204[0x20c - 0x204];
    s32 f20c;
    u8 p210[0x428 - 0x210];
    s16 C[0x20];
    s16 D[0x20];
} A;

#define S16(a, o) (*(s16 *)((u8 *)(a) + (o)))
#define CC(a, i) ((a)->C[i])
#define DD(a, i) ((a)->D[i])

static inline s32 fxm(s32 a, s32 b)
{
    return (s32)(((s64)a * b + 0x800) >> 12);
}

static inline void norm(V3s *p, V3s *s)
{
    if (p->x != 0 || p->y != 0 || p->z != 0) func_02002f9c(p, p);
}

static inline void mkquad(A *a, u8 *g, s32 i, s32 val, Pt *o, Quad *q)
{
    V3s p0, p1, p2, p3, p4;
    s32 t1, t2, t3, t4;
    if (i == 0) {
        p0.x = 0; p0.y = 0; p0.z = 0;
    } else {
        p0.x = CC(a, i) - CC(a, i - 1);
        p0.z = 0;
        p0.y = DD(a, i) - DD(a, i - 1);
        norm(&p0, &p0);
    }
    p1.x = CC(a, i + 1) - CC(a, i);
    p1.z = 0;
    p1.y = DD(a, i + 1) - DD(a, i);
    norm(&p1, &p1);
    if (i == g[0x2b8] - 2) {
        p2.x = 0; p2.y = 0; p2.z = 0;
    } else {
        p2.x = CC(a, i + 2) - CC(a, i + 1);
        p2.z = 0;
        p2.y = DD(a, i + 2) - DD(a, i + 1);
        norm(&p2, &p2);
    }
    p3.z = 0;
    p3.x = p0.x + p1.x;
    p3.y = p0.y + p1.y;
    norm(&p3, &p3);
    p4.z = 0;
    p4.x = p1.x + p2.x;
    p4.y = p1.y + p2.y;
    norm(&p4, &p4);
    t1 = fxm(val, p3.y);
    q->v[0].x = CC(a, i) - t1 - o->b;
    t2 = fxm(val, p3.x);
    q->v[0].y = o->a + (DD(a, i) + t2);
    q->v[0].z = 0;
    t3 = fxm(val, p4.y);
    q->v[1].x = CC(a, i) + t1 - o->b;
    q->v[1].y = o->a + (DD(a, i) - t2);
    q->v[1].z = 0;
    q->v[2].x = CC(a, i + 1) - t3 - o->b;
    t4 = fxm(val, p4.x);
    q->v[2].z = 0;
    q->v[2].y = o->a + (DD(a, i + 1) + t4);
    q->v[3].x = CC(a, i + 1) + t3 - o->b;
    q->v[3].y = o->a + (DD(a, i + 1) - t4);
    q->v[3].z = 0;
}

static inline s32 fxr(float v)
{
    if (v > 0.0f) v = 0.5f + 4096.0f * v;
    else v = 4096.0f * v - 0.5f;
    return (s32)v;
}

void func_020f0518(A *a)
{
    struct { s32 m[16]; s32 uv[12]; } geo;
    S150 s;
    u32 v30;
    Quad q;
    Q144 q144;
    Pt o;
    s32 n, h0, h1, h2, stA, stB, v20, v2c, j, i;
    V3 v8c;
    Col c60, c68, c5c, c64;
    u8 *g;
    func_02001ec0(geo.m);
    if (a->b0 == 0) return;
    g = a->g;
    n = g[0x2b8];
    h1 = S16(a, 0x212);
    h0 = S16(a, 0x210);
    stA = (s16)((h1 - h0) / n * 2);
    h2 = S16(a, 0x214);
    stB = (s16)((h2 - h1) / n * 2);
    *(u32 *)&c68 = func_ov000_01fff668(g + 0x84, a->f28);
    *(u32 *)&c60 = *(u32 *)&c68;
    if (a->f1d0 != 0x10101010) func_ov000_01ffeb28(&c68, &c68, &a->f1d0);
    if (c68.a == 0) return;
    if (func_0201f53c() == 2) {
        if (func_020f97d8() == 0) {
            func_0208fac0(&o.a, &o.b);
        } else {
            o.a = -0x80;
            o.b = -0x60;
        }
        o.a = o.a + 0x80;
        o.b = o.b + 0x60;
        o.a = o.a << 5;
        o.b = o.b << 5;
    }
    j = 0;
    goto cj;
bj: {
        u8 *e = g + 0x108 + j * 0xd8;
        if (g[0x2ba] & 2) v20 = 0x20;
        else v20 = func_ov000_01ffcf68();
        *(u32 *)&c5c = func_ov000_01fff668(e + 0x34, a->f28);
        *(u32 *)&c64 = *(u32 *)&c5c;
        if (*(u32 *)&c68 != 0x10101010) func_ov000_01ffeb28(&c64, &c64, &c68);
        v30 = (u16)(c64.r | (c64.g << 5) | (c64.b << 10));
        if (c64.a <= 1) goto nj;
        s.alpha = c64.a;
        switch (e[0x88]) {
        case 5: {
            i = 0;
            goto ca;
ba:         {
                s32 val;
                if (i < (u8)g[0x2b8] / 2) val = (s16)(S16(a, 0x210) + stA * i);
                else val = (s16)(S16(a, 0x212) + stB * (i - (u8)g[0x2b8] / 2));
                mkquad(a, g, i, val, &o, &q);
                if (g[0x2ba] & 1) geo.m[14] = 0x14000;
                else geo.m[14] = a->f200;
                {
                    s32 x6 = func_ov000_01ffcf98();
                    s32 x0 = func_ov000_01ffd03c();
                    func_ov000_01ffc76c(&s, geo.m, &q, v30, v20, a->f20c, x6, x0, 2);
                }
                i++;
            }
ca:         if (i < g[0x2b8] - 1) goto ba;
            break;
        }
        case 2: {
            s32 b, b2;
            if (func_ov000_01fffb84(e, &q144, 0, a->f28) == 0) goto nj;
            b = q144.b9;
            s.f0 = 0;
            s.f10 = 0;
            s.f14 = b - 3;
            s.f18 = q144.b10 - 3;
            s.fc = q144.b8;
            switch (*(s32 *)(e + 0xb4)) {
            case 0: s.f1c = 3; break;
            case 1: s.f1c = 2; break;
            case 4: s.f1c = 1; break;
            case 5: s.f1c = 0; break;
            }
            s.f20 = 0;
            s.f24 = 0;
            s.f28 = q144.w0;
            s.f2c = q144.b8;
            s.f30 = q144.w4;
            if ((g[0x2ba] >> 2 & 1) == 1) {
                s32 w = func_ov000_01ffeff4(e + 0x78, a->f28);
                b = q144.b9;
                v2c = fxm(((1 << (b + 12)) / (g[0x2b8] - 1)), w);
            } else {
                v2c = (1 << (b + 12)) / (g[0x2b8] - 1);
            }
            {
                float f1 = 0.01f * (float)(1 << b);
                float f2 = 0.01f * (float)(1 << q144.b10);
                s32 vx, vy, z;
                func_ov000_01fff130(&v8c, e, a->f28);
                vx = v8c.x;
                v8c.x = fxm(vx, fxr(f1));
                vy = v8c.y;
                v8c.y = fxm(vy, fxr(f2));
                v8c.x = v8c.x + *(s32 *)((u8 *)a + 0x218 + j * 8);
                v8c.y = v8c.y + *(s32 *)((u8 *)a + 0x21c + j * 8);
                z = 1 << (q144.b10 + 12 + v8c.y);
                geo.uv[4] = z;
                geo.uv[10] = z;
                geo.uv[1] = v8c.y;
                geo.uv[7] = v8c.y;
            }
            i = 0;
            goto cb;
bb:         {
                s32 val;
                if (i < (u8)g[0x2b8] / 2) val = (s16)(S16(a, 0x210) + stA * i);
                else val = (s16)(S16(a, 0x212) + stB * (i - (u8)g[0x2b8] / 2));
                mkquad(a, g, i, val, &o, &q);
                geo.uv[0] = geo.uv[3] = v2c * i - v8c.x;
                geo.uv[6] = geo.uv[9] = v2c * (i + 1) - v8c.x;
                if (g[0x2ba] & 1) geo.m[14] = 0x14000;
                else geo.m[14] = a->f200;
                {
                    s32 x6 = func_ov000_01ffcf98();
                    s32 x0 = func_ov000_01ffd03c();
                    func_ov000_01ffcab4(&s, geo.m, &q, v30, &geo.uv[0], v20, a->f20c, 0, 0, x6, x0, 2);
                }
                i++;
            }
cb:         if (i < g[0x2b8] - 1) goto bb;
            break;
        }
        }
    }
nj: j++;
cj: if (j < 2) goto bj;
}
