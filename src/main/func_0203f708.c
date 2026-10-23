#include "types.h"
typedef struct { s16 x, y, w, h; } Ent;
typedef struct { s32 n; Ent e[1]; } Rec;
typedef struct { s16 x, y, z; } V3;
typedef struct {
    s32 f64; u8 b68; u8 p68[3]; s32 f6c, f70, f74, f78, f7c, f80, f84, f88, f8c, f90, f94;
} D;
typedef struct {
    s32 slots[2];
    u16 col[4];
    s16 pts[12];
    s32 v[4][3];
    D d;
} L;
typedef struct { u8 pad[0x10]; u8 *f10; u8 p1[8]; struct Obj *f18; u16 f1c; } Obj;
typedef struct { u8 pad[0x10]; u8 *f10; } Obj2;
typedef struct {
    Obj *f0; Rec *f4; u8 *f8; u8 p0[0x1c]; u8 *f10_unused;
} X;
extern const s16 data_02114774[];
extern void func_020052ec(s32 a, s32 b, s32 c);
extern s32 func_02047600(s32 a);
extern s32 func_020476b4(s32 a);
extern void func_ov000_01ffb8bc(void *d, s32 a, void *pts, void *col, void *v, s32 h);

typedef struct {
    struct { u8 pad[0x10]; u8 *f10; } *f0;
    Rec *f4;
    u8 *f8;
    u8 *fc;
    u8 *f10;
    u8 p0[0x36 - 0x14];
    u16 f36;
} XX;

#pragma opt_propagation off
s32 func_0203f708(XX *x, s32 p1, s32 p2, V3 *v, u32 flags, u16 f44, u8 f3e, s32 f38, s32 f39,
                  s32 f30, s32 f34, u16 f3c, s32 pz, s16 *tab, s32 lr, s32 ip)
{
    L s;
    vu32 *gx;
    u8 *r2;
    u8 *rec8;
    s32 t, sc, ang, i, off, n, z, xo, yo, w, vw, vh, zz, k2;
    s16 xb, yb;
    Rec *rec;
    Ent *en;
    s32 sx, sy, tx, ty, z0;
    if (x->f36 & 4) return p2;
    if (x->f4 == 0 || x->f8 == 0) return p2;
    if (x->f0 == 0) return p2;
    r2 = x->f0->f10;
    if (r2 == 0) return p2;
    if (x->f8[0] == 6) return p2;
    t = (flags & x->f8[6] & 1) | ((flags ^ x->f8[6]) & 6);
    if ((t & 1) == 0) return p2;
    sc = ((0x1f - r2[2]) * f3e) / 0x1f;
    if (sc > 0x1f) sc = 0x1f;
    if (sc < 0) sc = 0;
    if (sc == 0) return p2;
    if (flags & 0x2000000) {
        s32 c = (s16)(f44 & 0x1f);
        s32 c1 = c, c2 = c;
        if (c < 0) c = 0;
        if (c1 < 0) c1 = 0;
        if (c2 < 0) c2 = 0;
        s.col[3] = c | (c1 << 5) | (c2 << 10);
        s.col[2] = s.col[3];
        s.col[1] = s.col[3];
        s.col[0] = s.col[3];
    } else {
        s.col[3] = f44;
        s.col[2] = f44;
        s.col[1] = f44;
        s.col[0] = f44;
    }
    sx = ((s16 *)x->f8)[5];
    sy = ((s16 *)x->f8)[6];
    if (flags & 2) { s32 m1 = -1; sx = sx * m1; }
    if (flags & 4) { s32 m1 = -1; sy = sy * m1; }
    if (flags & 0x200000) { s32 m1 = -1; sx = sx * m1; }
    if (flags & 0x400000) { s32 m1 = -1; sy = sy * m1; }
    if (flags & 0x800000) {
        s32 tmp = sx;
        sx = sy;
        sy = tmp;
    }
    gx = (vu32 *)0x4000444;
    z0 = 0;
    gx[0] = z0;
    gx[11] = v->x + sx;
    gx[11] = v->y + 8 + sy;
    gx[11] = lr << 7;
    tx = f30;
    ty = f34;
    ang = f3c;
    if (flags & 2) {
        tx = tx * (z0 - 1);
        ang = (u16)(0x10000 - ang);
    }
    if (flags & 4) {
        s32 m2 = -1;
        ty = ty * m2;
        ang = (u16)(0x10000 - ang);
    }
    i = (ang >> 4) * 2;
    *(vu32 *)0x4000470 = tx;
    *(vu32 *)0x4000470 = ty;
    *(vu32 *)0x4000470 = 0;
    func_020052ec(data_02114774[i], data_02114774[i + 1], 0);
    gx = (vu32 *)0x400046c;
    gx[0] = f38;
    gx[0] = f39;
    gx[0] = ip;
    gx[1] = -tx;
    gx[1] = -ty;
    gx[1] = 0;
    {
        Rec *rc = x->f4;
        s32 cnt;
        s.d.f80 = 3;
        switch (x->f0->f10[3]) {
        case 0:
            s.d.f70 = 1;
            s.d.f88 = 0;
            break;
        case 1:
            s.d.f70 = 6;
            s.d.f88 = 0;
            break;
        case 2:
            s.d.f70 = 4;
            s.d.f88 = 1;
            break;
        }
        s.d.f90 = s.d.f70;
        s.d.f64 = 0;
        t = 0;
        if (flags & 0x40000) t = 1;
        s.d.f6c = t;
        s.d.b68 = sc;
        s.d.f74 = 1;
        s.d.f84 = 0;
        s.d.f94 = p1;
        off = 0;
        k2 = 0;
        cnt = rc->n;
        if (flags & 0x40) cnt = 1;
        z = v->z + ((s16 *)x->f8)[2];
        if (cnt > 0) do {
        en = (Ent *)((u8 *)x->f4 + 4 + k2 * 8);
        s.d.f8c = (s32)(x->f10 + off);
        off += en->w * en->h;
        s.d.f78 = func_02047600(en->w);
        s.d.f7c = func_020476b4(en->h);
        w = en->w;
        vw = w << 12;
        vh = en->h << 12;
        if (flags & 2) {
            s.v[0][0] = vw - 0x1000;
            s.v[1][0] = vw - 0x1000;
            s.v[2][0] = -0x1000;
            s.v[3][0] = -0x1000;
            xo = 1 - (en->x + w);
        } else {
            s.v[0][0] = 0;
            s.v[1][0] = 0;
            s.v[2][0] = vw;
            s.v[3][0] = vw;
            xo = en->x;
        }
        if (flags & 4) {
            s.v[0][1] = vh - 0x1000;
            s.v[3][1] = vh - 0x1000;
            s.v[1][1] = -0x1000;
            s.v[2][1] = -0x1000;
            yo = 1 - (en->y + en->h);
        } else {
            s.v[1][1] = vh;
            s.v[2][1] = vh;
            s.v[0][1] = 0;
            s.v[3][1] = 0;
            yo = en->y;
        }
        yb = yo + en->h;
        xb = xo + en->w;
        if (pz != 0 && k2 > 0) {
            s32 ix = 0;
            switch (k2 - 1) {
            case 0:
                if (flags & 2) ix = 1;
                break;
            case 1:
                if ((flags & 2) == 0) ix = 1;
                break;
            case 2:
                ix = (flags & 2) ? 3 : 2;
                break;
            case 3:
                ix = (flags & 2) ? 2 : 3;
                break;
            }
            z = ((s16 *)tab)[ix] + ((s16 *)x->f8)[2];
        }
        if (pz == 0 && k2 != 0) {
            s.d.f84 = 2;
        }
        s.pts[11] = z;
        s.pts[6] = xb;
        s.pts[9] = xb;
        zz = s.pts[11];
        s.pts[0] = (s16)xo;
        s.pts[3] = (s16)xo;
        s.pts[1] = (s16)yo;
        s.pts[10] = (s16)yo;
        s.pts[4] = yb;
        s.pts[7] = yb;
        s.pts[8] = zz;
        s.pts[5] = zz;
        s.pts[2] = zz;
        func_ov000_01ffb8bc(&s.d, 0, s.pts, s.col, s.v, p2);
        k2++;
        } while (k2 < cnt);
    }
    *(vu32 *)0x4000448 = 1;
    p2 = p2 + 1;
    if (p2 > 0x14) p2 = 0x11;
    return p2;
}
