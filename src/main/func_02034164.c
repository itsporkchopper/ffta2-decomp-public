#include "types.h"
#pragma opt_common_subs off

typedef struct { s32 x, y, z, w; } V4;
typedef struct { s32 x, y, z; } P3;
typedef struct { s16 x, y, z; } S3;
typedef struct { s32 a, b; u8 c, d, e; } R;
typedef struct {
    s32 f0; u8 f4; u8 p5[7];
    s32 fc, f10, f14, f18, f1c, f20, f24, f28, f2c, f30;
} T;
typedef struct {
    u8 p0[0x10]; s32 f10, f14; u8 p18[0x28 - 0x18]; s32 f28; u8 p2c[0x30 - 0x2c];
    u8 pad30[0x8]; s32 *f38; u8 col[4];
    u16 f40; u8 f42; u8 p43; s32 f44;
    u16 flags; u8 p4a[2]; s32 f4c, f50;
} S;
typedef struct {
    u8 p0[0x40]; u32 f40, f44, f48, f4c, f50, f54, f58, f5c; u8 p60[0xc]; u8 f6c;
    u8 p6d[0x80 - 0x6d];
} E;

extern const s16 data_02114774[];

extern E *func_0203407c(void *o, u32 idx, s32 mode);
extern u8 func_ov000_01ffcf68();
extern void func_ov000_01ffea18(void *o, void *a, void *b);
extern void func_ov000_01ffeb28(void *o, void *a, void *b);
extern void func_0203412c(void *o, void *e, void *r);
extern s16 *func_ov000_01ffb4cc();
extern s16 *func_ov000_01ffb4d8();
extern s32 *func_ov000_01ffb4e4();
extern void func_02000e98(void *m, void *v, s32 sn, s32 cs);
extern void func_02001500(void *v, void *m, void *o);
extern void func_02001ff8(void *m, s32 x, s32 y, s32 z);
extern void func_02001ec0(void *m);
extern void func_02002018(void *a, void *b, s32 x, s32 y, s32 z);
extern void func_ov000_01ffcab4(void *a, void *b, void *c, u16 col, void *pts, s32 s2c, s32 s44, s32 s4c, s32 s50, s32 z1, s32 z2, s32 one);

s32 func_02034164(void *obj, S *s, s32 mode)
{
    s32 v[16];
    R r;
    T ta;
    s32 ma[16];
    S3 pa[4];
    P3 pta[4];
    s32 v3[3];
    s32 m[9];
    T tb;
    s32 mb[16];
    S3 pb[4];
    P3 ptb[4];
    u8 col[4];
    s32 s2c;
    s32 f28;
    s32 f24;
    E *e;
    u8 cnt;
    s32 i;

    f28 = 0;
    f24 = 0;
    e = func_0203407c(obj, s->f40, mode);
    if (e == 0) return 0;
    s2c = func_ov000_01ffcf68();
    if (((u32)s->flags << 23) >> 31 == 1) {
        cnt = 0;
        for (;;) {
            if (e->f6c & 2) break;
            e = (E *)((u8 *)e + 0x80);
            if (e->f6c & 1) break;
            cnt = cnt + 1;
        }
        if (cnt == 3) {
            f28 = 1;
        } else if (cnt == 1) {
            f24 = 1;
        }
        e = func_0203407c(obj, s->f40, mode);
        if (f28 != 0) {
            if (e->f40 <= 0x100 && e->f44 <= 0x100 && e->f50 >= 0xf00 && e->f54 >= 0xf00) {
            } else {
                f28 = 0;
            }
        } else if (f24 != 0) {
            f24 = 0;
        }
    }
top:
    func_ov000_01ffea18(&v[0], e, (u8 *)s + 0x30);
    func_ov000_01ffea18(&v[4], (u8 *)e + 0x10, (u8 *)s + 0x30);
    func_ov000_01ffea18(&v[8], (u8 *)e + 0x20, (u8 *)s + 0x30);
    func_ov000_01ffea18(&v[12], (u8 *)e + 0x30, (u8 *)s + 0x30);
    if (((u32)s->flags << 27) >> 31 || ((u32)s->flags << 26) >> 31) {
        if (((u32)s->flags << 27) >> 31) {
            v[(0) * 4] = -v[(0) * 4]; v[(1) * 4] = -v[(1) * 4]; v[(2) * 4] = -v[(2) * 4]; v[(3) * 4] = -v[(3) * 4];
        }
        if (((u32)s->flags << 26) >> 31) {
            v[(0) * 4 + 1] = -v[(0) * 4 + 1]; v[(1) * 4 + 1] = -v[(1) * 4 + 1]; v[(2) * 4 + 1] = -v[(2) * 4 + 1]; v[(3) * 4 + 1] = -v[(3) * 4 + 1];
        }
    }
    func_ov000_01ffeb28(col, (u8 *)e + 0x60, (u8 *)s + 0x3c);
    if (col[3] <= 1) return 1;
    func_0203412c(obj, e, &r);
    if (((u32)s->flags << 31) >> 31) {
        s16 *r7 = func_ov000_01ffb4cc();
        s16 *r8 = func_ov000_01ffb4d8();
        s32 *axis = func_ov000_01ffb4e4();
        s64 sx, sy;
        s32 ang, a, b;
        ta.f0 = 0;
        ta.f10 = 0;
        ta.f24 = 0;
        ta.f4 = 0x1f;
        ta.f14 = r.d - 3;
        ta.f18 = r.e - 3;
        ta.f1c = 3;
        ta.f20 = 3;
        ta.f28 = r.a;
        ta.fc = r.c;
        ta.f2c = r.c;
        ta.f30 = r.b;
        ang = (u16)s->f28 >> 4;
        func_02000e98(m, axis, data_02114774[ang * 2], data_02114774[ang * 2 + 1]);
        sx = -0x1000;
        sy = -0x1000;
        for (i = 0; i < 4; i++) {
            s32 ax, ay, x0, y0, z0;
            if (f28 != 0) {
                ax = (s32)(((s64)(v[(i) * 4] - v[(0) * 4] / 2) * s->f10 + 0x800) >> 12);
                ay = (s32)(((s64)(v[(i) * 4 + 1] - v[(0) * 4 + 1] / 2) * s->f14 + 0x800) >> 12);
            } else if (f24 != 0) {
                ax = (s32)(((s64)(v[(i) * 4] - v[(0) * 4] / 2) * s->f10 + 0x800) >> 12);
                ay = (s32)(((s64)v[(i) * 4 + 1] * s->f14 + 0x800) >> 12);
            } else {
                ax = (s32)(((s64)v[(i) * 4] * s->f10 + 0x800) >> 12);
                ay = (s32)(((s64)v[(i) * 4 + 1] * s->f14 + 0x800) >> 12);
            }
            x0 = (s16)(((s64)r7[0] * ax + 0x800) >> 12);
            v3[0] = x0;
            y0 = (s16)(((s64)r7[1] * ax + 0x800) >> 12);
            v3[1] = y0;
            z0 = (s16)(((s64)r7[2] * ax + 0x800) >> 12);
            v3[2] = z0;
            v3[0] = x0 + (s16)(((s64)r8[0] * ay + 0x800) >> 12);
            v3[1] = y0 + (s16)(((s64)r8[1] * ay + 0x800) >> 12);
            v3[2] = z0 + (s16)(((s64)r8[2] * ay + 0x800) >> 12);
            func_02001500(v3, m, v3);
            pa[i].x = v3[0];
            pa[i].y = v3[1];
            pa[i].z = v3[2];
            pa[i].x = (s16)(((s64)pa[i].x * sx + 0x800) >> 12);
            pa[i].y = (s16)(((s64)pa[i].y * sy + 0x800) >> 12);
        }
        if (f28 != 0) {
            func_02001ff8(ma, 0x2000, 0x2000, 0x1000);
        } else if (f24 != 0) {
            func_02001ff8(ma, 0x2000, 0x1000, 0x1000);
        } else {
            func_02001ec0(ma);
        }
        ma[12] = s->f38[12];
        ma[13] = s->f38[13];
        ma[14] = s->f38[14];
        a = 0;
        b = 0;
        if (f28 != 0) {
            a = 1;
            b = 1;
        } else if (f24 != 0) {
            a = 1;
        }
        a = r.d + a;
        b = r.e + b;
        pta[0].x = e->f40 << a;
        pta[0].y = e->f44 << b;
        pta[1].x = e->f48 << a;
        pta[1].y = e->f4c << b;
        pta[2].x = e->f50 << a;
        pta[2].y = e->f54 << b;
        pta[3].x = e->f58 << a;
        pta[3].y = e->f5c << b;
        ta.f4 = col[3];
        if (((u32)s->flags << 25) >> 31 == 1) ma[14] = 0x14000;
        func_ov000_01ffcab4(&ta, ma, pa, col[0] | (col[1] << 5) | (col[2] << 10), pta, s2c, s->f44, s->f4c, s->f50, 0, 0, 1);
    } else {
        s32 a, b;
        s32 d = r.d, ee = r.e, cc = r.c;
        tb.f4 = 0x1f;
        tb.f0 = 0;
        tb.fc = cc;
        tb.f10 = 0;
        tb.f14 = d - 3;
        tb.f18 = ee - 3;
        tb.f1c = 3;
        tb.f20 = 3;
        tb.f24 = 0;
        tb.f28 = r.a;
        tb.f2c = cc;
        tb.f30 = r.b;
        if (f28 != 0) {
            for (i = 0; i < 4; i++) {
                pb[i].x = v[(i) * 4] - v[(0) * 4] / 2;
                pb[i].y = v[(i) * 4 + 1] - v[(0) * 4 + 1] / 2;
                pb[i].z = v[(i) * 4 + 2];
            }
        } else if (f24 != 0) {
            for (i = 0; i < 4; i++) {
                pb[i].x = v[(i) * 4] - v[(0) * 4] / 2;
                pb[i].y = v[(i) * 4 + 1];
                pb[i].z = v[(i) * 4 + 2];
            }
        } else {
            for (i = 0; i < 4; i++) {
                pb[i].x = v[(i) * 4];
                pb[i].y = v[(i) * 4 + 1];
                pb[i].z = v[(i) * 4 + 2];
            }
        }
        mb[0] = s->f38[0];
        mb[1] = s->f38[1];
        mb[3] = 0;
        mb[2] = s->f38[2];
        mb[4] = s->f38[4];
        mb[5] = s->f38[5];
        mb[7] = 0;
        mb[6] = s->f38[6];
        mb[8] = s->f38[8];
        mb[9] = s->f38[9];
        mb[10] = s->f38[10];
        mb[11] = 0;
        mb[12] = s->f38[12];
        mb[13] = s->f38[13];
        mb[14] = s->f38[14];
        mb[15] = 0x1000;
        if (f28 != 0) {
            func_02002018(mb, mb, 0x2000, 0x2000, 0x1000);
        } else if (f24 != 0) {
            func_02002018(mb, mb, 0x2000, 0x1000, 0x1000);
        }
        a = 0;
        b = 0;
        if (f28 != 0) {
            a = 1;
            b = 1;
        } else if (f24 != 0) {
            a = 1;
        }
        a = d + a;
        b = r.e + b;
        ptb[0].x = e->f40 << a;
        ptb[0].y = e->f44 << b;
        ptb[1].x = e->f48 << a;
        ptb[1].y = e->f4c << b;
        ptb[2].x = e->f50 << a;
        ptb[2].y = e->f54 << b;
        ptb[3].x = e->f58 << a;
        ptb[3].y = e->f5c << b;
        if (((u32)s->flags << 24) >> 31 == 1) {
            ptb[0].x = e->f58 << d;
            ptb[1].x = e->f50 << d;
            ptb[2].x = e->f48 << d;
            ptb[3].x = e->f40 << d;
        }
        tb.f4 = col[3];
        if (((u32)s->flags << 25) >> 31 == 1) mb[14] = 0x14000;
        func_ov000_01ffcab4(&tb, mb, pb, col[0] | (col[1] << 5) | (col[2] << 10), ptb, s2c, s->f44, s->f4c, s->f50, 0, 0, 1);
    }
    if (f28 == 0 && f24 == 0) {
        if (!(e->f6c & 2)) {
            e = (E *)((u8 *)e + 0x80);
            if (!(e->f6c & 1)) goto top;
        }
    }
    return 1;
}
