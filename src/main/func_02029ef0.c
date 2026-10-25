#include "types.h"
#define MINIT m->a[0] = 0x1000; m->a[1] = 0; m->a[2] = 0; m->a[3] = 0; m->a[4] = 0; m->a[5] = 0x1000; m->a[6] = 0; m->a[7] = 0; m->a[8] = 0; m->a[9] = 0; m->a[10] = 0x1000; m->a[11] = 0;
typedef struct { s32 x, y, z, w; } V;
typedef struct { s32 c[4]; } Row;
typedef struct { s32 a[12]; s32 x, y, z, w; s32 p0, p1; u8 fl : 1; } M;
typedef struct { u8 pad[0x3c]; u8 type; u8 sub; u8 f3e : 1; } A;
typedef struct { u8 pad[0xf0]; s32 f0f0; u8 pad2[2]; s8 f0f6; u8 f0f7; u8 f0f8; } S;
typedef struct {
    u8 pad[0x1ef]; u8 f1ef; u8 pad2[0x2c]; u8 f21c; u8 f21d;
    s16 s21e, s220, s222; u32 p224;
    u32 pad228 : 3; u32 b3 : 1; u32 b4 : 1; u32 b5 : 1;
} G;
extern G *data_021289dc;
extern V func_ov000_01fff130(A *a, s32 b);
extern s32 func_0208f200(void);
extern void func_0208a5f0(s16 *a, s16 *b, s16 *c, u8 d, u8 e);
extern void func_02092234(s16 *a, s16 *b, s16 *c, u8 d, u8 e);
extern void func_02091fe4(s16 *a, s16 *b, s16 *c, s32 d, s32 e, s32 f);
extern s32 func_020f97d8(void);
extern void func_0208fac0(s16 *a, s16 *b);
extern M *func_020f9acc(void);
extern s32 func_02029d7c(s32 a);
extern s32 func_02029dd8(s32 a);
extern s32 func_02086670(s32 a);
extern s32 func_020672ec(void);
extern double _dflt(s32 a);
extern s32 func_02017f20(double d);
extern u8 *func_0205d828(u8 *a, s32 b);
extern s32 func_0206deac(s32 a);
extern void func_0206deec(s32 a, s16 *v);
extern void func_0206df28(s32 a, s16 *v);
extern s8 func_020b6140(s32 a, s32 b);
extern void func_0205d9b0(u8 *h, u8 *a, u8 *b);
extern void func_02029d1c(s32 i, s8 *a, s8 *b);
extern void func_02026268(s32 a, u8 *b, u8 *c);
extern void func_02009594(void *p, s32 v, s32 n);
extern void func_02001ec0(void *p);

#pragma opt_lifetimes off
#define TAIL out->x = (s32)((u32)out->x + (u32)m->x); out->y = (s32)((u32)out->y + (u32)m->y); out->z = (s32)((u32)out->z + (u32)m->z); return 1
s32 func_02029ef0(A *a, S *self, M *m, V *out)
{
    s16 vv[4];
    s32 r7;
    s32 idx;
    s32 lr0;
    lr0 = self->f0f0;
    idx = self->f0f6;
    *out = func_ov000_01fff130(a, lr0);
    switch (a->type) {
    default:
        if (func_0208f200()) {
            s16 sx, sy, sz;
            func_0208a5f0(&sx, &sy, &sz, 7, 7);
            out->x = (s32)((u32)out->x + (u32)((sx * 4096) / 100));
            out->y = (s32)((u32)out->y - (u32)((sy * 4096) / 100));
            out->z = func_02017f20(_dflt(out->z) + 128.0 * (0.2 * _dflt(sz)));
        }
        return 1;
    case 4:
        return 1;
    case 10:
        return 1;
    case 6:
    L_6:
        if (func_020f97d8() == 0) {
            s16 sx, sy;
            func_0208fac0(&sx, &sy);
            out->x = (s32)((u32)out->x + (u32)(((sx + 0x80) * 4096) / 100));
            out->y = (s32)((u32)out->y - (u32)(((sy + 0x60) * 4096) / 100));
            out->z = 0x14000;
        }
        return 1;
    case 7:
        if (func_020f97d8() == 0) goto L_6;
        out->y = (s32)((u32)out->y + 0x1eb8u);
        return 1;
    case 8:
        if (func_020f97d8() == 0) goto L_6;
        {
            M *src = func_020f9acc();
            s32 j;
            s32 i = 0;
            s32 z = 0;
            goto C1;
        B1:
            j = z;
            goto C2;
        B2:
            ((Row *)m)[i].c[j] = ((Row *)src)[i].c[j];
            j++;
        C2:
            if (j < 4) goto B2;
            i++;
        C1:
            if (i < 4) goto B1;
            TAIL;
        }
    case 5:
    L_5:
        if (m->fl == 0 || data_021289dc->b3 == 1) {
            if (func_0208f200()) {
                u32 p = self->f0f7, q;
                s16 vx, vy, vz, tx, ty, tz;
                if (p == 0 && self->f0f8 == 0) {
                    p = data_021289dc->f21c;
                    q = data_021289dc->f21d;
                } else {
                    q = self->f0f8;
                }
                if (data_021289dc->b3 || data_021289dc->b4) {
                    func_02092234(&tx, &ty, &tz, p, q);
                    tx += data_021289dc->s21e;
                    ty += data_021289dc->s220;
                    tz += data_021289dc->s222;
                    func_02091fe4(&vx, &vy, &vz, tx, ty, tz);
                } else {
                    func_0208a5f0(&vx, &vy, &vz, p, q);
                }
                MINIT;
                m->x = (vx * 4096) / 100;
                m->y = ((-vy) * 4096) / 100;
                m->z = func_02017f20(0.2 * _dflt(vz * 128));
                m->w = 0x1000;
                m->fl = 1;
            }
        }
        TAIL;
    case 9:
        if (m->fl == 0 || data_021289dc->b3 == 1) {
            u8 n = a->sub + 1;
            if (func_0208f200()) {
                u8 p, q;
                s16 vx, vy, vz, tx, ty, tz;
                func_02026268(n, &p, &q);
                if (data_021289dc->b3 || data_021289dc->b4) {
                    func_02092234(&tx, &ty, &tz, p, q);
                    tx += data_021289dc->s21e;
                    ty += data_021289dc->s220;
                    tz += data_021289dc->s222;
                    func_02091fe4(&vx, &vy, &vz, tx, ty, tz);
                } else {
                    func_0208a5f0(&vx, &vy, &vz, p, q);
                }
                MINIT;
                m->x = (vx * 4096) / 100;
                m->y = ((-vy) * 4096) / 100;
                m->z = func_02017f20(0.2 * _dflt(vz * 128));
                m->w = 0x1000;
                m->fl = 1;
            }
        }
        TAIL;
    case 1: {
        s32 r = func_02029d7c(idx);
        if (r == -1) goto L_bd8;
        r7 = func_02086670(r);
    }
    L_5a8:
        if (m->fl == 0 || data_021289dc->b3 == 1 || a->f3e == 1) {
            if (func_0208f200()) {
                u8 *h = func_0205d828((u8 *)((u32)func_020672ec() + 0x1b8u + 0x9c00u), r7);
                u8 p, q;
                s8 q1 = 0, q0 = 0;
                s32 neg = -1;
                s32 k = func_0206deac(r7);
                if (h == 0) goto L_5;
                switch (a->sub) {
                case 0:
                    func_0206deec(r7, vv);
                    q1 = func_020b6140(r7, 0x83);
                    if ((u8)((u32)k + 0xfeu) <= 1) q1 = -q1;
                    q0 = func_020b6140(r7, 0x84);
                    break;
                case 1: {
                    func_0205d9b0(h, &p, &q);
                    func_0208a5f0(&vv[0], &vv[1], &vv[2], p, q);
                    break;
                }
                case 2:
                    func_0206df28(r7, vv);
                    q1 = func_020b6140(r7, 0x85);
                    if ((u8)((u32)k + 0xfeu) <= 1) q1 = -q1;
                    q0 = func_020b6140(r7, 0x86);
                    break;
                case 3:
                    func_0206df28(r7, vv);
                    q1 = func_020b6140(r7, 0x81);
                    if ((u8)((u32)k + 0xfeu) <= 1) q1 = -q1;
                    q0 = func_020b6140(r7, 0x82);
                    if (k == 1 || k == 3) q0 += 8;
                    break;
                case 4:
                    func_0206df28(r7, vv);
                    func_02029d1c(0, &q1, &q0);
                    q1 *= -1;
                    break;
                }
                {
                    s16 x = vv[0];
                    G *g = data_021289dc;
                    if (g->b5 == 1) q1 = -q1;
                    vv[0] = x - q1;
                    vv[1] = vv[1] - q0;
                    if (g->b3 || g->b4) {
                        s16 s30, s2e, s2c, s2a, s28, s26;
                        func_02091fe4(&s30, &s2e, &s2c, data_021289dc->s21e, data_021289dc->s220, data_021289dc->s222);
                        func_02091fe4(&s2a, &s28, &s26, 0, 0, 0);
                        s30 -= s2a;
                        s2e -= s28;
                        s2c -= s26;
                        vv[0] += s30;
                        vv[1] += s2e;
                        vv[2] += s2c;
                    }
                }
                MINIT;
                m->x = (vv[0] * 4096) / 100;
                m->y = ((-vv[1]) * 4096) / 100;
                m->z = func_02017f20(128.0 * (0.2 * _dflt(vv[2])));
                m->w = 0x1000;
            }
            m->fl = 1;
        }
        TAIL;
    case 2: {
        s32 r = func_02029dd8(idx);
        if (r == -1) goto L_bd8;
        r7 = func_02086670(r);
        goto L_5a8;
    }
    case 3:
        if (m->fl == 0) {
            u8 cnt = 0;
            s32 i;
            s32 base;
            s32 minx, maxx, miny, maxy, maxz;
            s16 sx, sy, sz;
            base = func_020672ec();
            base = (s32)((u32)base + 0x1b8u);
            i = 0;
            goto L3c;
        L3b:
            {
                u8 *h = func_0205d828((u8 *)((u32)base + 0x9c00u), func_02086670(func_02029dd8(i)));
                if (h != 0) {
                    u8 p, q;
                    func_0205d9b0(h, &p, &q);
                    func_0208a5f0(&sx, &sy, &sz, p, q);
                    if (cnt++ == 0) {
                        minx = maxx = sx;
                        miny = maxy = sy;
                        maxz = sz;
                    } else {
                        if (sx < minx) minx = sx;
                        else if (sx > maxx) maxx = sx;
                        if (sy < miny) miny = sy;
                        else if (sy > maxy) maxy = sy;
                        if (sz > maxz) maxz = sz;
                    }
                }
            }
            i++;
        L3c:
            if ((u32)i < data_021289dc->f1ef) goto L3b;
            sx = minx + (maxx - minx) / 2;
            sy = miny + (maxy - miny) / 2;
            sz = maxz;
            MINIT;
            m->x = (sx * 4096) / 100;
            m->y = ((-sy) * 4096) / 100;
            m->z = func_02017f20(0.2 * _dflt(maxz * 128));
            m->w = 0x1000;
            m->fl = 1;
        }
        TAIL;
    case 11:
        return 0;
    }
L_bd8:
    if (lr0 != 0) {
        TAIL;
    }
    func_02009594(m, 0, 0x40);
    return 0;
}
