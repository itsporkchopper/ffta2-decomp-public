#include "types.h"
#pragma opt_lifetimes off
#pragma opt_common_subs off
#pragma opt_strength_reduction off
#pragma opt_loop_invariants off
typedef struct { s32 x, y, z, w; } Vt;
typedef struct { u32 a, b; u8 c8, c9, c10, pad; } E12;
typedef struct {
    u32 f0; u8 f4; u8 p5[3]; u32 f8, fc, f10;
    s32 f14, f18, f1c, f20, f24, f28, f2c, f30;
} S;
typedef struct {
    u8 p0[0x10]; u16 h10, h12, h14, h16, h18, h1a, h1c, h1e;
    Vt *f20; u8 p1[0x170 - 0x24]; u16 *f170; u8 p2[0x188 - 0x174]; u8 *f188;
    s32 a : 1; s32 b : 1; s32 c : 1; s32 d : 1;
} O;
typedef struct {
    u32 m[16];
    u8 c40[8];
    s32 pr[4][2];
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
    u8 f1b1_r : 7; u8 f1b1_7 : 1;
    u8 f1b2_0 : 1; u8 f1b2_r : 7;
    u8 p4;
    u32 f1b4;
    u8 f1b8_0 : 1; u8 f1b8_1 : 1; u8 f1b8_r : 6;
} I;
typedef struct { u32 t; u8 pad[0xd4]; } E;
typedef struct { u8 p[0x204]; E e[4]; } P;
typedef struct { u32 f0, pad, f8, fc; } G;
typedef struct {
    u32 tmp[2];
    s32 v60[12];
    s16 h90[12];
    s32 va8[3];
    s32 vb4[9];
    s16 hd8[9];
    s32 mec[16];
    s32 m12c[9];
    S s;
} W;
extern G data_02128b8c;
extern u8 *RenderScratch_GetBuffer(u32);
extern s32 Efx_PrepareInterpolatedMeshAttributes(O *, I *);
extern s32 Efx_PrepareUnblendedMeshAttributes(O *, I *);
extern u8 Graphics_AdvancePolygonId(void);
extern void Color_ModulateRgbaArray(void *, void *, void *, s32);
extern void Array_CopySwappedPairs32(void *, void *, s32);
extern void Efx_TransformScaledUTextureCoordinates(void *, void *, void *, s32);
extern void Efx_TransformAndSwapScaledUTextureCoordinates(void *, void *, void *, s32);
extern void Efx_ScaleAndBiasTextureCoordinates(void *, void *, void *, s32);
extern void Graphics_QueueMapRelativeTexturedTriangle(S *, s32 *, s32 *, s16 *, u16, s32 *, u32, u32);
extern void Graphics_QueueTexturedFourVertexPrimitive(S *, s32 *, s16 *, u16, s32 *, u32, u32, u32, u32, u32, u32, u32);

static inline void setg(u32 a, u32 c, u32 b) { data_02128b8c.f0 = a; data_02128b8c.f8 = b; data_02128b8c.fc = c; }

static inline s32 fxm(s32 a, s32 b) { s64 t = (s64)a * b; return (s32)((t + 0x800) >> 12); }

s32 Efx_DrawTexturedMeshResource(O *o, I *in, P *p3) {
    W w;
    s32 k;
    s32 r5;
    s32 r6;
    s32 *pr;
    s32 *uv;
    E12 *e;
    u8 (*c)[4];
    u32 *q38;
    u8 (*col)[4];
    s32 *p30;
    s32 *p2c;
    s32 i;
    u8 s24;
    s32 t;
    s32 sum;
    u8 *buf;

    if (!o->c) return 0;
    if (in->f1a8 != 0) {
        if (o->a) {
            if (Efx_PrepareInterpolatedMeshAttributes(o, in) == 0) return 0;
        } else {
            return 0;
        }
    } else {
        if (o->a) {
            if (Efx_PrepareUnblendedMeshAttributes(o, in) == 0) return 0;
        } else {
            return 0;
        }
    }
    { u32 a = o->h16; u32 sz = a * 16; sz += a * 16; sz += o->h14 * 16; sz += o->h18 * 4; sz += o->h18 * 8; sz += o->h18 * 8; sz += o->h18 * 8; buf = RenderScratch_GetBuffer(sz); }
    c = (u8 (*)[4])(buf + o->h16 * 16 + o->h16 * 16 + o->h14 * 16);
    p30 = (s32 *)((u8 *)c + o->h18 * 8);
    q38 = (u32 *)((u8 *)c + o->h18 * 4);
    p2c = (s32 *)((u8 *)p30 + o->h18 * 8);
    i = 0;
    goto cond;
body:
    s24 = 0x20;
    if (in->f1b8_0) s24 = Graphics_AdvancePolygonId();
    e = &in->e[i];
    pr = in->pr[i];
    setg(in->d[i], in->g[i][1], in->g[i][0]);
    w.s.f0 = 0;
    w.s.f4 = 0x1f;
    w.s.fc = e->c8;
    w.s.f10 = 0;
    w.s.f14 = e->c9 - 3;
    w.s.f18 = e->c10 - 3;
    { s32 off = i * 0xd8; E *pe = (E *)((u8 *)p3 + 0x204); if (((E *)((u8 *)pe + off))->t == 0) w.s.f1c = 3; else if (((E *)((u8 *)pe + off))->t == 1) w.s.f1c = 2; else if (((E *)((u8 *)pe + off))->t == 4) w.s.f1c = 1; else if (((E *)((u8 *)pe + off))->t == 5) w.s.f1c = 0; }
    w.s.f20 = 0;
    w.s.f24 = 0;
    w.s.f28 = e->a;
    w.s.f2c = e->c8;
    w.s.f30 = e->b;
    if (in->f164[i] == 0) {
        if (in->f168[i]) {
            Color_ModulateRgbaArray(in->c40, &in->col[i], q38, 1);
            k = 1;
            goto cc;
        bc: q38[k] = q38[0]; k++;
        cc: if (k < o->h18) goto bc;
            col = (u8 (*)[4])q38;
        } else {
            u32 *cp = &in->col[i];
            if (*cp == 0x10101010) {
                col = c;
            } else {
                Color_ModulateRgbaArray(c, cp, q38, o->h18);
                col = (u8 (*)[4])q38;
            }
        }
    }
    uv = p30;
    switch (in->f16c[i]) {
    case 0:
        break;
    case 1:
        Array_CopySwappedPairs32(uv, p2c, o->h1a);
        uv = p2c;
        break;
    case 2:
        Efx_TransformScaledUTextureCoordinates(uv, p2c, in->q[i], o->h1a);
        uv = p2c;
        break;
    case 3:
        Efx_TransformAndSwapScaledUTextureCoordinates(uv, p2c, in->q[i], o->h1a);
        uv = p2c;
        break;
    }
    if (in->f1b1_7) {
        if (uv == p30) {
            Efx_ScaleAndBiasTextureCoordinates(uv, p2c, pr, o->h1a);
            uv = p2c;
        } else {
            Efx_ScaleAndBiasTextureCoordinates(uv, uv, pr, o->h1a);
        }
        pr[0] = 0x800;
        pr[1] = 0x800;
    } else if (in->f1b2_0) {
        w.tmp[0] = in->f1ac;
        w.tmp[1] = in->f1ac;
        if (uv == p30) {
            Efx_ScaleAndBiasTextureCoordinates(uv, p2c, w.tmp, o->h1a);
            uv = p2c;
        } else {
            Efx_ScaleAndBiasTextureCoordinates(uv, uv, w.tmp, o->h1a);
        }
        pr[0] += 0x800;
        pr[1] += 0x800;
    }
    { u8 *tp = in->t; tp += i; t = *tp; }
    if (t == 5) {
        if (data_02128b8c.f0 != 0) {
            k = 0;
            r5 = k;
            goto ca1;
        ba1: r5 += 3; k++;
        ca1: if (k < ((volatile O *)o)->h10) goto ba1;
            k = 0;
            goto ca2;
        ba2: r5 += 4; k++;
        ca2: if (k < ((volatile O *)o)->h12) goto ba2;
        } else {
            k = 0;
            r5 = k;
            goto cb1;
        bb1: r5 += 3; k++;
        cb1: if (k < ((volatile O *)o)->h10) goto bb1;
            k = 0;
            goto cb2;
        bb2: r5 += 4; k++;
        cb2: if (k < ((volatile O *)o)->h12) goto bb2;
        }
    } else if (t == 1) {
        sum = (s32)o->f188;
        if (data_02128b8c.f0 != 0) {
            k = 0;
            r5 = 0;
            r6 = 0;
            goto cd1;
        bd1: sum++; r5 += 3; r6 += 6; k++;
        cd1: if (k < ((volatile O *)o)->h10) goto bd1;
            k = 0;
            goto cd2;
        bd2: sum++; r5 += 4; r6 += 8; k++;
        cd2: if (k < ((volatile O *)o)->h12) goto bd2;
        } else {
            k = 0;
            r5 = 0;
            r6 = 0;
            goto cc1;
        bc1: sum++; r5 += 3; r6 += 6; k++;
        cc1: if (k < ((volatile O *)o)->h10) goto bc1;
            k = 0;
            goto cc2;
        bc2: sum++; r5 += 4; r6 += 8; k++;
        cc2: if (k < ((volatile O *)o)->h12) goto bc2;
        }
    } else {
        pr[0] = fxm(pr[0], 0x29);
        pr[1] = fxm(pr[1], 0x29);
        k = 0;
        if (data_02128b8c.f0 != 0) {
            r5 = k;
            r6 = k;
            goto ct;
        bt:
            w.hd8[0] = o->f20[o->f170[r5]].x;
            w.hd8[1] = o->f20[o->f170[r5]].y;
            w.hd8[2] = o->f20[o->f170[r5]].z;
            w.hd8[3] = o->f20[o->f170[r5 + 1]].x;
            w.hd8[4] = o->f20[o->f170[r5 + 1]].y;
            w.hd8[5] = o->f20[o->f170[r5 + 1]].z;
            w.hd8[6] = o->f20[o->f170[r5 + 2]].x;
            w.hd8[7] = o->f20[o->f170[r5 + 2]].y;
            w.hd8[8] = o->f20[o->f170[r5 + 2]].z;
            /* Counts may be >=32; mwcc emits ARM register LSL, zero for counts32..255. */
            w.vb4[0] = (pr[0] + uv[r6]) << e->c9;
            w.vb4[1] = (pr[1] + uv[r6 + 1]) << e->c10;
            w.vb4[3] = (pr[0] + uv[r6 + 2]) << e->c9;
            w.vb4[4] = (pr[1] + uv[r6 + 3]) << e->c10;
            w.vb4[6] = (pr[0] + uv[r6 + 4]) << e->c9;
            w.vb4[7] = (pr[1] + uv[r6 + 5]) << e->c10;
            w.m12c[0] = in->m[0]; w.m12c[1] = in->m[1]; w.m12c[2] = in->m[2];
            w.m12c[3] = in->m[4]; w.m12c[4] = in->m[5]; w.m12c[5] = in->m[6];
            w.m12c[6] = in->m[8]; w.m12c[7] = in->m[9]; w.m12c[8] = in->m[10];
            w.va8[0] = in->m[12]; w.va8[1] = in->m[13]; w.va8[2] = in->m[14];
            w.s.f4 = col[r5][3];
            if (w.s.f4 > 1) {
                if (in->f1b8_1) w.va8[2] = 0x14000;
                Graphics_QueueMapRelativeTexturedTriangle(&w.s, w.m12c, w.va8, w.hd8,
                    (u16)(col[r5][0] | (col[r5][1] << 5) | (col[r5][2] << 10)),
                    w.vb4, s24, in->f1b4);
            }
            r5 += 3;
            r6 += 6;
            k++;
        ct:
            if (k < o->h10) goto bt;
            k = 0;
            goto cq;
        bq:
            w.h90[0] = o->f20[o->f170[r5]].x;
            w.h90[1] = o->f20[o->f170[r5]].y;
            w.h90[2] = o->f20[o->f170[r5]].z;
            w.h90[3] = o->f20[o->f170[r5 + 1]].x;
            w.h90[4] = o->f20[o->f170[r5 + 1]].y;
            w.h90[5] = o->f20[o->f170[r5 + 1]].z;
            w.h90[6] = o->f20[o->f170[r5 + 2]].x;
            w.h90[7] = o->f20[o->f170[r5 + 2]].y;
            w.h90[8] = o->f20[o->f170[r5 + 2]].z;
            { s32 j3 = r5 + 3;
            w.h90[9] = o->f20[o->f170[j3]].x;
            w.h90[10] = o->f20[o->f170[j3]].y;
            w.h90[11] = o->f20[o->f170[j3]].z; }
            w.v60[0] = (pr[0] + uv[r6]) << e->c9;
            w.v60[1] = (pr[1] + uv[r6 + 1]) << e->c10;
            w.v60[3] = (pr[0] + uv[r6 + 2]) << e->c9;
            w.v60[4] = (pr[1] + uv[r6 + 3]) << e->c10;
            w.v60[6] = (pr[0] + uv[r6 + 4]) << e->c9;
            w.v60[7] = (pr[1] + uv[r6 + 5]) << e->c10;
            w.v60[9] = (pr[0] + uv[r6 + 6]) << e->c9;
            w.v60[10] = (pr[1] + uv[r6 + 7]) << e->c10;
            w.mec[0] = in->m[0];
            w.mec[1] = in->m[1];
            w.mec[2] = in->m[2];
            w.mec[3] = 0;
            w.mec[4] = in->m[4];
            w.mec[5] = in->m[5];
            w.mec[6] = in->m[6];
            w.mec[7] = 0;
            w.mec[8] = in->m[8];
            w.mec[9] = in->m[9];
            w.mec[10] = in->m[10];
            w.mec[11] = 0;
            w.mec[12] = in->m[12];
            w.mec[13] = in->m[13];
            w.mec[14] = in->m[14];
            w.mec[15] = 0x1000;
            w.s.f4 = col[r5][3];
            if (w.s.f4 > 1) {
                if (in->f1b8_1) w.mec[14] = 0x14000;
                Graphics_QueueTexturedFourVertexPrimitive(&w.s, w.mec, w.h90,
                    (u16)(col[r5][0] | (col[r5][1] << 5) | (col[r5][2] << 10)),
                    w.v60, s24, in->f1b4, 0, 0, 0, 0, 1);
            }
            r5 += 4;
            r6 += 8;
            k++;
        cq:
            if (k < o->h12) goto bq;
        } else {
            r5 = k;
            r6 = k;
            goto cs3;
        bs3:
            t = col[r5][3];
            sum = col[r5 + 2][3] + (t + col[r5 + 1][3]);
            if (sum / 3 != 0) {
                w.s.f4 = t;
                w.m12c[0] = in->m[0]; w.m12c[1] = in->m[1]; w.m12c[2] = in->m[2];
                w.m12c[3] = in->m[4]; w.m12c[4] = in->m[5]; w.m12c[5] = in->m[6];
                w.m12c[6] = in->m[8]; w.m12c[7] = in->m[9]; w.m12c[8] = in->m[10];
            }
            r5 += 3;
            r6 += 6;
            k++;
        cs3:
            if (k < o->h10) goto bs3;
            k = 0;
            goto cs4;
        bs4:
            sum = col[r5][3] + col[r5 + 1][3] + col[r5 + 2][3] + col[r5 + 3][3];
            sum >>= 2;
            if (sum != 0) {
                w.m12c[0] = in->m[0]; w.m12c[1] = in->m[1]; w.m12c[2] = in->m[2];
                w.m12c[3] = in->m[4]; w.m12c[4] = in->m[5]; w.m12c[5] = in->m[6];
                w.m12c[6] = in->m[8]; w.m12c[7] = in->m[9]; w.m12c[8] = in->m[10];
                w.s.f4 = sum;
            }
            r5 += 4;
            r6 += 8;
            k++;
        cs4:
            if (k < o->h12) goto bs4;
        }
    }
    i++;
cond:
    if (i < in->f1b0) goto body;
    return 1;
}
