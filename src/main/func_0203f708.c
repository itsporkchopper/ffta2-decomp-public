#include "types.h"
typedef struct { s16 x, y, w, h; } Ent;
typedef struct { s32 n; Ent e[1]; } Rec;
typedef struct { s16 x, y, z; } V3;
typedef struct {
    s32 f64; u8 b68; u8 p68[3]; s32 f6c, f70, f74, f78, f7c, f80, f84, f88, f8c, f90, f94;
} D;
typedef struct {
    struct { u8 pad[0x10]; u8 *f10; } *f0;
    Rec *f4;
    u8 *f8;
    u8 *fc;
    u8 *f10;
    u8 p0[0x36 - 0x14];
    u16 f36;
} XX;
extern const s16 data_02114774[8192];
extern void func_020052ec(s32 a, s32 b);
extern s32 func_0203f6f0(s32 a);
extern s32 func_0203f6fc(s32 a);
extern void func_ov000_01ffb8bc(void *d, s32 a, void *pts, void *col, void *v, s32 h);

s32 func_0203f708(XX *x, s32 p1, s32 p2, V3 *v, u32 flags, u16 f44, u8 f3e, s32 tx0, s32 ty0,
                  s32 scx, s32 scy, u16 rot, s32 pz, s16 *tab, s32 zz0, s32 scz)
{
    D d;
    s32 vv[4][3];
    s16 pts[12];
    u16 col[4];
    s32 f2;
    s32 h;
    s32 ang;
    s32 sy;
    s32 ty;
    s32 z;
    u8 *r2;
    s32 k2;
    s32 off;
    s32 z0;
    s32 sc;
    s32 tx;
    s32 f4;
    s32 cnt;
    s32 i;
    Ent *en;
    s32 w;
    s32 sx;
    s32 xo;
    s32 yo;
    s32 q;
    s32 t;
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
        s32 c = (s16)(*(volatile u16 *)&f44 & 0x1f);
        s32 c1 = c, c2 = c;
        if (c < 0) c = 0;
        if (c1 < 0) c1 = 0;
        if (c2 < 0) c2 = 0;
        col[3] = c | (c1 << 5) | (c2 << 10);
        col[2] = col[3];
        col[1] = col[3];
        col[0] = col[3];
    } else {
        {
            u16 cc = *(volatile u16 *)&f44;
            col[3] = cc;
            col[2] = cc;
            col[1] = cc;
            col[0] = cc;
        }
    }
    sx = ((s16 *)x->f8)[5];
    sy = ((s16 *)x->f8)[6];
    f2 = flags & 2;
    if (f2) { s32 m1 = -1; sx = sx * m1; }
    f4 = flags & 4;
    if (f4) { s32 m1 = -1; sy = sy * m1; }
    if (flags & 0x200000) { s32 m1 = -1; sx = sx * m1; }
    if (flags & 0x400000) { s32 m1 = -1; sy = sy * m1; }
    if (flags & 0x800000) {
        s32 tmp = sx;
        sx = sy;
        sy = tmp;
    }
    z0 = 0;
    *(vu32 *)0x4000444 = z0;
    *(vu32 *)0x4000470 = v->x + sx;
    *(vu32 *)0x4000470 = v->y + 8 + sy;
    *(vu32 *)0x4000470 = (u32)zz0 << 7;
    ty = ty0;
    tx = tx0;
    ang = rot;
    if (f2) {
        tx = (s32)((u32)tx * (u32)(z0 - 1));
        ang = (u16)(0x10000 - ang);
    }
    if (f4) {
        s32 m2 = -1;
        ang = (u16)(0x10000 - ang);
        ty = (s32)((u32)ty * (u32)m2);
    }
    i = (ang >> 4) * 2;
    *(vu32 *)0x4000470 = tx;
    *(vu32 *)0x4000470 = ty;
    *(vu32 *)0x4000470 = 0;
    func_020052ec(data_02114774[i], data_02114774[i + 1]);
    *(vu32 *)0x400046c = scx;
    *(vu32 *)0x400046c = scy;
    *(vu32 *)0x400046c = scz;
    *(vu32 *)0x4000470 = 0u - (u32)tx;
    *(vu32 *)0x4000470 = 0u - (u32)ty;
    *(vu32 *)0x4000470 = 0;
    switch (x->f0->f10[3]) {
    case 0:
        d.f70 = 1;
        d.f88 = 0;
        break;
    case 1:
        d.f70 = 6;
        d.f88 = 0;
        break;
    case 2:
        d.f70 = 4;
        d.f88 = 1;
        break;
    }
    q = 0;
    k2 = 0;
    d.f64 = q;
    vv[2][2] = k2;
    vv[0][2] = k2;
    if (flags & 0x40000) q = 1;
    d.f6c = q;
    d.b68 = sc;
    d.f90 = d.f70;
    d.f74 = 1;
    d.f94 = p1;
    d.f80 = 3;
    off = 0;
    d.f84 = off;
    cnt = x->f4->n;
    if (flags & 0x40) cnt = 1;
    vv[3][2] = k2;
    z = (s16)(v->z + ((s16 *)x->f8)[2]);
    vv[1][2] = k2;
    if (cnt > 0) {
        u32 byte_off;
        byte_off = k2;
        do {
        en = (Ent *)((u8 *)x->f4 + 4 + byte_off);
        d.f8c = (s32)(x->f10 + off);
        d.f78 = func_0203f6f0(en->w);
        d.f7c = func_0203f6fc(en->h);
        w = (s32)((u32)(s32)en->w << 12);
        h = (s32)((u32)(s32)en->h << 12);
        if (t & 2) {
            w -= 0x1000;
            xo = 1 - (en->x + en->w);
            vv[0][0] = w;
            vv[1][0] = w;
            vv[2][0] = -0x1000;
            vv[3][0] = -0x1000;
        } else {
            xo = en->x;
            vv[0][0] = 0;
            vv[1][0] = 0;
            vv[2][0] = w;
            vv[3][0] = w;
        }
        if (t & 4) {
            h -= 0x1000;
            yo = 1 - (en->y + en->h);
            vv[0][1] = h;
            vv[3][1] = h;
            vv[1][1] = -0x1000;
            vv[2][1] = -0x1000;
        } else {
            yo = en->y;
            vv[1][1] = h;
            vv[2][1] = h;
            vv[0][1] = 0;
            vv[3][1] = 0;
        }
        if (pz != 0 && k2 > 0) {
            s32 ix = 0;
            switch (k2 - 1) {
            case 0:
                if (t & 2) ix = 1;
                break;
            case 1:
                if ((t & 2) == 0) ix = 1;
                break;
            case 2:
                ix = (t & 2) ? 3 : 2;
                break;
            case 3:
                ix = (t & 2) ? 2 : 3;
                break;
            }
            z = (s16)(((s16 *)x->f8)[2] + tab[ix]);
        }
        if (pz == 0 && k2 != 0) {
            d.f84 = 2;
        }
        {
            s16 yb = yo + en->h;
            s16 xb = xo + en->w;
            pts[1] = (s16)yo;
            pts[10] = (s16)yo;
            pts[4] = yb;
            pts[7] = yb;
            pts[6] = xb;
            pts[9] = xb;
            pts[0] = (s16)xo;
            pts[3] = (s16)xo;
            pts[11] = z;
            pts[8] = pts[11];
            pts[5] = pts[11];
            pts[2] = pts[11];
        }
        off = (s32)((u32)off + (u32)(en->w * en->h));
        func_ov000_01ffb8bc(&d, 0, pts, col, vv, p2);
        k2++;
        byte_off += 8u;
        } while (k2 < cnt);
    }
    p2 = (s32)((u32)p2 + 1);
    *(vu32 *)0x4000448 = 1;
    if (p2 > 0x14) p2 = 0x11;
    return p2;
}
