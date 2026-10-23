#include "types.h"
#pragma opt_lifetimes off
typedef struct { s32 x, y, z, w; } Vt;
typedef struct { u32 a, b; u8 c8, c9, c10, pad; } E12;
typedef struct {
    u32 f0; u8 f4; u8 p5[3]; u32 f8, fc, f10;
    s32 f14, f18, f1c, f20, f24, f28, f2c, f30;
} S;
typedef struct {
    u8 p0[0x10]; u16 h10, h12, h14, h16, h18, h1a, h1c, h1e;
    Vt *f20; u8 p1[0x170 - 0x24]; u16 *f170; u8 p2[0x188 - 0x174]; u32 f188;
    s32 a : 1; s32 b : 1; s32 c : 1; s32 d : 1;
} O;
typedef struct {
    u32 m[16];
    u8 c40[8];
    u32 pr[4][2];
    E12 e[12];
    u8 t[4];
    u8 d[4];
    u32 col[4];
    u32 q[4][4];
    u8 p1[0x164 - 0x150];
    s8 f164[4]; u8 f168[4]; u8 f16c[4];
    u8 p2[0x178 - 0x170];
    u32 g[4][2];
    u8 p3[0x1a8 - 0x198];
    u32 f1a8, f1ac;
    u8 f1b0;
    u8 f1b1_0 : 1; u8 f1b1_r : 7;
    u8 f1b2_0 : 1; u8 f1b2_r : 7;
    u8 p4;
    u32 f1b4;
    u8 f1b8_0 : 1; u8 f1b8_1 : 1; u8 f1b8_r : 6;
} I;
typedef struct { u8 p[0x204]; struct { u32 t; u8 pad[0xd4]; } e[4]; } P;
typedef struct { u8 p[0xd0]; u32 v; } Dummy;
typedef struct { u32 f0, pad, f8, fc; } G;
typedef struct {
    u32 v60[12];
    s16 h90[12];
    u32 va8[3];
    u32 vb4[9];
    s16 hd8[9];
    u32 mec[16];
    u32 m12c[9];
    S s;
} W;
extern G data_02128b8c;
extern u8 *func_021146c8(u32);
extern s32 func_02035388(O *, I *);
extern s32 func_020351ec(O *, I *);
extern u32 func_ov000_01ffcf68(void);
extern void func_020363b0(void *, void *, void *, s32);
extern void func_02036564(void *, void *, s32);
extern void func_02036590(void *, void *, void *, s32);
extern void func_020365e8(void *, void *, void *, s32);
extern void func_02036640(void *, void *, void *, s32);
extern void func_ov000_01ffc3f8(void *, void *, void *, void *, u32, void *, u32, u32);
extern void func_ov000_01ffcab4(void *, void *, void *, u32, void *, u32, u32, u32, u32, u32, u32, u32);

s32 func_02035660(O *o, I *in, P *p3) {
    W w;
    u8 *buf, *c, *col, *q38;
    u32 *r10, *p30, *p2c;
    u32 s24;
    s32 i, k, r5, r6, t, sum;
    E12 *e;
    u32 *pr;
    if (!o->c) return 0;
    if (in->f1a8 != 0) {
        if (o->a) {
            if (func_02035388(o, in) == 0) return 0;
        } else {
            return 0;
        }
    } else {
        if (o->a) {
            if (func_020351ec(o, in) == 0) return 0;
        } else {
            return 0;
        }
    }
    buf = func_021146c8(o->h16 * 16 + o->h16 * 16 + o->h14 * 16 + o->h18 * 4 + o->h18 * 8 + o->h18 * 8 + o->h18 * 8);
    c = buf + o->h16 * 16 + o->h16 * 16 + o->h14 * 16;
    p30 = (u32 *)(c + o->h18 * 8);
    q38 = c + o->h18 * 4;
    p2c = p30 + o->h18 * 2;
    i = 0;
    goto cond;
body:
    s24 = 0x20;
    if (in->f1b8_0) s24 = func_ov000_01ffcf68();
    e = &in->e[i];
    pr = in->pr[i];
    data_02128b8c.f0 = in->d[i];
    data_02128b8c.f8 = in->g[i][0];
    data_02128b8c.fc = in->g[i][1];
    w.s.f4 = 0x1f;
    w.s.f0 = 0;
    w.s.f10 = 0;
    w.s.f8 = e->c8;
    w.s.f14 = e->c9 - 3;
    w.s.f18 = e->c10 - 3;
    if (p3->e[i].t == 0) w.s.f1c = 3;
    else if (p3->e[i].t == 1) w.s.f1c = 2;
    else if (p3->e[i].t == 4) w.s.f1c = 1;
    else if (p3->e[i].t == 5) w.s.f1c = 0;
    w.s.f20 = 0;
    w.s.f24 = 0;
    w.s.f28 = e->a;
    w.s.f2c = e->c8;
    w.s.f30 = e->b;
    if (in->f164[i] == 0) {
        if (in->f168[i]) {
            func_020363b0(in->c40, &in->col[i], q38, 1);
            for (k = 1; k < o->h18; k++) q38[k * 4] = q38[0];
            col = q38;
        } else if (in->col[i] == 0x10101010) {
            col = (u8 *)buf;
        } else {
            func_020363b0(c, &in->col[i], q38, o->h18);
            col = q38;
        }
    }
    r10 = p30;
    switch (in->f16c[i]) {
    case 1:
        func_02036564(r10, p2c, o->h1a);
        r10 = p2c;
        break;
    case 2:
        func_02036590(r10, p2c, in->q[i], o->h1a);
        r10 = p2c;
        break;
    case 3:
        func_020365e8(r10, p2c, in->q[i], o->h1a);
        r10 = p2c;
        break;
    }
    if (in->f1b1_0) {
        if (r10 == p30) {
            func_02036640(r10, p2c, pr, o->h1a);
            r10 = p2c;
        } else {
            func_02036640(r10, r10, pr, o->h1a);
        }
        pr[0] = 0x800;
        pr[1] = 0x800;
    } else if (in->f1b2_0) {
        u32 tmp[2];
        tmp[0] = in->f1ac;
        tmp[1] = in->f1ac;
        if (r10 == p30) {
            func_02036640(r10, p2c, tmp, o->h1a);
            r10 = p2c;
        } else {
            func_02036640(r10, r10, tmp, o->h1a);
        }
        pr[0] += 0x800;
        pr[1] += 0x800;
    }
    t = in->t[i];
    k = 0;
    if (t == 5) {
        r5 = 0;
        if (data_02128b8c.f0 == 0) {
            for (; k < ((volatile O *)o)->h10; k++) r5 += 3;
            for (k = 0; k < ((volatile O *)o)->h12; k++) r5 += 4;
        } else {
            for (; k < ((volatile O *)o)->h10; k++) r5 += 3;
            for (k = 0; k < ((volatile O *)o)->h12; k++) r5 += 4;
        }
    } else if (t == 1) {
        u32 x = o->f188;
        r5 = 0;
        if (data_02128b8c.f0 == 0) {
            r6 = 0;
            for (; k < ((volatile O *)o)->h10; k++) { x++; r5 += 3; r6 += 6; }
            for (k = 0; k < ((volatile O *)o)->h12; k++) { x++; r5 += 4; r6 += 8; }
        } else {
            r6 = 0;
            for (; k < ((volatile O *)o)->h10; k++) { x++; r5 += 3; r6 += 6; }
            for (k = 0; k < ((volatile O *)o)->h12; k++) { x++; r5 += 4; r6 += 8; }
        }
    } else {
        pr[0] = (s32)(((s64)(s32)pr[0] * 0x29 + 0x800) >> 12);
        pr[1] = (s32)(((s64)(s32)pr[1] * 0x29 + 0x800) >> 12);
        r5 = 0;
        r6 = 0;
        if (data_02128b8c.f0 != 0) {
            for (; k < o->h10; k++) {
                s32 j;
                for (j = 0; j < 3; j++) {
                    u16 ix = o->f170[r5 + j];
                    w.hd8[j * 3 + 0] = o->f20[ix].x;
                    w.hd8[j * 3 + 1] = o->f20[ix].y;
                    w.hd8[j * 3 + 2] = o->f20[ix].z;
                }
                for (j = 0; j < 3; j++) {
                    w.vb4[j * 3 + 0] = (pr[0] + r10[r6 + j * 2]) << e->c9;
                    w.vb4[j * 3 + 1] = (pr[1] + r10[r6 + j * 2 + 1]) << e->c10;
                }
                w.m12c[0] = in->m[0]; w.m12c[1] = in->m[1]; w.m12c[2] = in->m[2];
                w.m12c[3] = in->m[4]; w.m12c[4] = in->m[5]; w.m12c[5] = in->m[6];
                w.m12c[6] = in->m[8]; w.m12c[7] = in->m[9]; w.m12c[8] = in->m[10];
                w.va8[0] = in->m[12]; w.va8[1] = in->m[13]; w.va8[2] = in->m[14];
                w.s.f4 = col[r5 * 4 + 3];
                if (w.s.f4 > 1) {
                    if (in->f1b8_1) w.va8[2] = 0x14000;
                    func_ov000_01ffc3f8(&w.s, w.m12c, w.va8, w.hd8,
                        (u16)(col[r5 * 4] | (col[r5 * 4 + 1] << 5) | (col[r5 * 4 + 2] << 10)),
                        w.vb4, s24, in->f1b4);
                }
                r5 += 3;
                r6 += 6;
            }
            for (k = 0; k < o->h12; k++) {
                s32 j;
                for (j = 0; j < 4; j++) {
                    u16 ix = o->f170[r5 + j];
                    w.h90[j * 3 + 0] = o->f20[ix].x;
                    w.h90[j * 3 + 1] = o->f20[ix].y;
                    w.h90[j * 3 + 2] = o->f20[ix].z;
                }
                for (j = 0; j < 4; j++) {
                    w.v60[j * 3 + 0] = (pr[0] + r10[r6 + j * 2]) << e->c9;
                    w.v60[j * 3 + 1] = (pr[1] + r10[r6 + j * 2 + 1]) << e->c10;
                }
                w.mec[0] = in->m[0]; w.mec[1] = in->m[1]; w.mec[2] = in->m[2]; w.mec[3] = 0;
                w.mec[4] = in->m[4]; w.mec[5] = in->m[5]; w.mec[6] = in->m[6]; w.mec[7] = 0;
                w.mec[8] = in->m[8]; w.mec[9] = in->m[9]; w.mec[10] = in->m[10]; w.mec[11] = 0;
                w.mec[12] = in->m[12]; w.mec[13] = in->m[13]; w.mec[14] = in->m[14]; w.mec[15] = 0x1000;
                w.s.f4 = col[r5 * 4 + 3];
                if (w.s.f4 > 1) {
                    if (in->f1b8_1) w.mec[14] = 0x14000;
                    func_ov000_01ffcab4(&w.s, w.mec, w.h90,
                        (u16)(col[r5 * 4] | (col[r5 * 4 + 1] << 5) | (col[r5 * 4 + 2] << 10)),
                        w.v60, s24, in->f1b4, 0, 0, 0, 0, 1);
                }
                r5 += 4;
                r6 += 8;
            }
        } else {
            for (; k < o->h10; k++) {
                sum = col[r5 * 4 + 3] + col[(r5 + 1) * 4 + 3] + col[(r5 + 2) * 4 + 3];
                if (sum / 3 != 0) {
                    w.s.f4 = col[r5 * 4 + 3];
                    w.m12c[0] = in->m[0]; w.m12c[1] = in->m[1]; w.m12c[2] = in->m[2];
                    w.m12c[3] = in->m[4]; w.m12c[4] = in->m[5]; w.m12c[5] = in->m[6];
                    w.m12c[6] = in->m[8]; w.m12c[7] = in->m[9]; w.m12c[8] = in->m[10];
                }
                r5 += 3;
                r6 += 6;
            }
            for (k = 0; k < o->h12; k++) {
                sum = col[r5 * 4 + 3] + col[(r5 + 1) * 4 + 3] + col[(r5 + 2) * 4 + 3] + col[(r5 + 3) * 4 + 3];
                sum >>= 2;
                if (sum != 0) {
                    w.m12c[0] = in->m[0]; w.m12c[1] = in->m[1]; w.m12c[2] = in->m[2];
                    w.m12c[3] = in->m[4]; w.m12c[4] = in->m[5]; w.m12c[5] = in->m[6];
                    w.m12c[6] = in->m[8]; w.m12c[7] = in->m[9]; w.m12c[8] = in->m[10];
                    w.s.f4 = sum;
                }
                r5 += 4;
                r6 += 8;
            }
        }
    }
    i++;
cond:
    if (i < in->f1b0) goto body;
    return 1;
}
