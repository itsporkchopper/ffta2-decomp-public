#include "types.h"
#pragma opt_strength_reduction off
#pragma opt_common_subs off

typedef struct { s32 x, y, z, w; } V4;
typedef struct { s32 x, y, z; } P3;
typedef struct { s16 x, y, z; } S3;
typedef struct { u32 a, b; u8 c, d, e; } R;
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
typedef struct { u16 b0 : 1; u16 rest : 15; } Flags;

typedef struct {
    u8 p0[0x40]; u32 f40, f44, f48, f4c, f50, f54, f58, f5c; u8 p60[0xc]; u8 f6c;
    u8 p6d[0x80 - 0x6d];
} E;

extern const volatile s16 gFxSinCosFirstQuadrantView[];

extern E *Efx_GetSpriteFrameByIndex(void *o, s32 idx, s32 mode);
extern u8 Graphics_AdvancePolygonId(void);
extern void Vec3_AddXYKeepFirstZ(void *o, void *a, void *b);
extern void Color_MultiplyRgbaBytes(void *o, void *a, void *b);
extern void Efx_GetSpriteFrameTextureInfo(void *o, void *e, void *r);
extern s16 *Graphics_GetNormalizedFirstColumn(void);
extern s16 *Graphics_GetNormalizedSecondColumn(void);
extern s32 *Graphics_GetNormalizedThirdColumn(void);
extern void MTX_RotAxis33(void *m, void *v, s32 sn, s32 cs);
extern void MTX_MultVec33(void *v, void *m, void *o);
extern void MTX_Scale44_(void *m, s32 x, s32 y, s32 z);
extern void MTX_Identity44_(void *m);
extern void MTX_ScaleApply44(void *a, void *b, s32 x, s32 y, s32 z);
extern void Graphics_QueueTexturedFourVertexPrimitive(void *a, void *b, void *c, u16 col, void *pts, s32 s2c, s32 s44, s32 s4c, s32 s50, s32 z1, s32 z2, s32 one);

static inline s32 fxm(s32 a, s32 b)
{
    return (s32)(((s64)a * b + 0x800) >> 12);
}

s32 Efx_DrawSpriteResourceFrame(void *obj, S *s, s32 mode)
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
    s32 flipx;

    f28 = 0;
    f24 = 0;
    e = Efx_GetSpriteFrameByIndex(obj, s->f40, mode);
    if (e == 0) return 0;
    s2c = Graphics_AdvancePolygonId();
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
        e = Efx_GetSpriteFrameByIndex(obj, s->f40, mode);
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
    Vec3_AddXYKeepFirstZ(&v[0], e, (u8 *)s + 0x30);
    Vec3_AddXYKeepFirstZ(&v[4], (u8 *)e + 0x10, (u8 *)s + 0x30);
    Vec3_AddXYKeepFirstZ(&v[8], (u8 *)e + 0x20, (u8 *)s + 0x30);
    Vec3_AddXYKeepFirstZ(&v[12], (u8 *)e + 0x30, (u8 *)s + 0x30);
    flipx = ((u32)s->flags << 27) >> 31;
    if (flipx || ((u32)s->flags << 26) >> 31) {
        if (flipx) {
            v[0] = (s32)(0u - (u32)v[0]); v[4] = (s32)(0u - (u32)v[4]); v[8] = (s32)(0u - (u32)v[8]); v[12] = (s32)(0u - (u32)v[12]);
        }
        if (((u32)s->flags << 26) >> 31) {
            v[1] = (s32)(0u - (u32)v[1]); v[5] = (s32)(0u - (u32)v[5]); v[9] = (s32)(0u - (u32)v[9]); v[13] = (s32)(0u - (u32)v[13]);
        }
    }
    Color_MultiplyRgbaBytes(col, (u8 *)e + 0x60, (u8 *)s + 0x3c);
    if (col[3] <= 1) goto done;
    Efx_GetSpriteFrameTextureInfo(obj, e, &r);
    if (((Flags *)&s->flags)->b0) {
        s16 *r7 = Graphics_GetNormalizedFirstColumn();
        s16 *r8 = Graphics_GetNormalizedSecondColumn();
        s32 *axis = Graphics_GetNormalizedThirdColumn();
        s64 sx, sy;
        s32 ang, a, b, sa, sb;
        s32 cs;
        s32 j;
        ta.f0 = 0;
        ta.f4 = 0x1f;
        ta.fc = r.c;
        ta.f10 = 0;
        ta.f14 = r.d - 3;
        ta.f18 = r.e - 3;
        ta.f1c = 3;
        ta.f20 = 3;
        ta.f24 = 0;
        ta.f28 = r.a;
        ta.f2c = r.c;
        ta.f30 = r.b;
        ang = (u16)s->f28 >> 4;
        ang <<= 1;
        cs = gFxSinCosFirstQuadrantView[ang + 1];
        MTX_RotAxis33(m, axis, gFxSinCosFirstQuadrantView[ang], cs);
        sx = -0x1000;
        sy = -0x1000;
        j = 0;
        goto rotate_cond;
rotate_body:
        {
            s32 ax, ay, x0, y0, z0;
            s32 k;
            if (f28 != 0) {
                ax = fxm(((s32)((u32)((V4 *)&v[0])[j].x - (u32)(v[0] / 2))), s->f10);
                ay = fxm(((s32)((u32)((V4 *)&v[1])[j].x - (u32)(v[1] / 2))), s->f14);
            } else if (f24 != 0) {
                ax = fxm(((s32)((u32)((V4 *)&v[0])[j].x - (u32)(v[0] / 2))), s->f10);
                ay = fxm(((V4 *)&v[1])[j].x, s->f14);
            } else {
                ax = fxm(((V4 *)&v[0])[j].x, s->f10);
                ay = fxm(((V4 *)&v[1])[j].x, s->f14);
            }
            x0 = v3[0] = (s16)(((s64)r7[0] * ax + 0x800) >> 12);
            y0 = v3[1] = (s16)(((s64)r7[1] * ax + 0x800) >> 12);
            z0 = v3[2] = (s16)(((s64)r7[2] * ax + 0x800) >> 12);
            v3[0] = x0 + (s16)(((s64)r8[0] * ay + 0x800) >> 12);
            v3[1] = y0 + (s16)(((s64)r8[1] * ay + 0x800) >> 12);
            v3[2] = z0 + (s16)(((s64)r8[2] * ay + 0x800) >> 12);
            MTX_MultVec33(v3, m, v3);
            k = j * 6;
            *(s16 *)((u8 *)&pa[0].x + k) = v3[0];
            *(s16 *)((u8 *)&pa[0].y + k) = v3[1];
            ((S3 *)&pa[0].z)[j].x = v3[2];
            ((S3 *)&pa[0].x)[j].x = (s16)(((s64)((S3 *)&pa[0].x)[j].x * sx + 0x800) >> 12);
            ((S3 *)&pa[0].y)[j].x = (s16)(((s64)((S3 *)&pa[0].y)[j].x * sy + 0x800) >> 12);
        }
        j++;
rotate_cond:
        if (j < 4) goto rotate_body;
        if (f28 != 0) {
            MTX_Scale44_(ma, 0x2000, 0x2000, 0x1000);
        } else if (f24 != 0) {
            MTX_Scale44_(ma, 0x2000, 0x1000, 0x1000);
        } else {
            MTX_Identity44_(ma);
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
        sa = r.d;
        sa += a;
        pta[0].x = e->f40 << sa;
        sb = r.e + b;
        pta[0].y = e->f44 << sb;
        pta[1].x = e->f48 << sa;
        pta[1].y = e->f4c << sb;
        pta[2].x = e->f50 << sa;
        pta[2].y = e->f54 << sb;
        pta[3].x = e->f58 << sa;
        pta[3].y = e->f5c << sb;
        ta.f4 = col[3];
        if (((u32)s->flags << 25) >> 31 == 1) ma[14] = 0x14000;
        Graphics_QueueTexturedFourVertexPrimitive(&ta, ma, pa, col[0] | (col[1] << 5) | (col[2] << 10), pta, s2c, s->f44, s->f4c, s->f50, 0, 0, 1);
    } else {
        s32 a, b, sa, sb;
        s32 kk;
        s32 i;
        tb.f0 = 0;
        tb.f4 = 0x1f;
        tb.fc = r.c;
        tb.f10 = 0;
        tb.f14 = r.d - 3;
        tb.f18 = r.e - 3;
        tb.f1c = 3;
        tb.f20 = 3;
        tb.f24 = 0;
        tb.f28 = r.a;
        tb.f2c = r.c;
        tb.f30 = r.b;
        i = 0;
        if (f28 != 0) {
            goto both_cond;
both_body:
            {
                kk = i * 6;
                *(s16 *)((u8 *)&pb[0].x + kk) = (s32)((u32)((V4 *)&v[0])[i].x - (u32)(v[0] / 2));
                *(s16 *)((u8 *)&pb[0].y + kk) = (s32)((u32)((V4 *)&v[1])[i].x - (u32)(v[1] / 2));
                *(s16 *)((u8 *)&pb[0].z + kk) = ((V4 *)&v[2])[i].x;
            }
            i++;
both_cond:
            if (i < 4) goto both_body;
        } else if (f24 != 0) {
            goto x_cond;
x_body:
            {
                kk = i * 6;
                *(s16 *)((u8 *)&pb[0].x + kk) = (s32)((u32)((V4 *)&v[0])[i].x - (u32)(v[0] / 2));
                *(s16 *)((u8 *)&pb[0].y + kk) = ((V4 *)&v[1])[i].x;
                *(s16 *)((u8 *)&pb[0].z + kk) = ((V4 *)&v[2])[i].x;
            }
            i++;
x_cond:
            if (i < 4) goto x_body;
        } else {
            goto plain_cond;
plain_body:
            {
                kk = i * 6;
                *(s16 *)((u8 *)&pb[0].x + kk) = ((V4 *)&v[0])[i].x;
                *(s16 *)((u8 *)&pb[0].y + kk) = ((V4 *)&v[1])[i].x;
                *(s16 *)((u8 *)&pb[0].z + kk) = ((V4 *)&v[2])[i].x;
            }
            i++;
plain_cond:
            if (i < 4) goto plain_body;
        }
        mb[0] = s->f38[0];
        mb[1] = s->f38[1];
        mb[2] = s->f38[2];
        mb[3] = 0;
        mb[4] = s->f38[4];
        mb[5] = s->f38[5];
        mb[6] = s->f38[6];
        mb[7] = 0;
        mb[8] = s->f38[8];
        mb[9] = s->f38[9];
        mb[10] = s->f38[10];
        mb[11] = 0;
        mb[12] = s->f38[12];
        mb[13] = s->f38[13];
        mb[14] = s->f38[14];
        mb[15] = 0x1000;
        if (f28 != 0) {
            MTX_ScaleApply44(mb, mb, 0x2000, 0x2000, 0x1000);
        } else if (f24 != 0) {
            MTX_ScaleApply44(mb, mb, 0x2000, 0x1000, 0x1000);
        }
        a = 0;
        b = 0;
        if (f28 != 0) {
            a = 1;
            b = 1;
        } else if (f24 != 0) {
            a = 1;
        }
        sa = r.d;
        sa += a;
        ptb[0].x = e->f40 << sa;
        sb = r.e + b;
        ptb[0].y = e->f44 << sb;
        ptb[1].x = e->f48 << sa;
        ptb[1].y = e->f4c << sb;
        ptb[2].x = e->f50 << sa;
        ptb[2].y = e->f54 << sb;
        ptb[3].x = e->f58 << sa;
        ptb[3].y = e->f5c << sb;
        if (((u32)s->flags << 24) >> 31 == 1) {
            ptb[0].x = e->f58 << r.d;
            ptb[1].x = e->f50 << r.d;
            ptb[2].x = e->f48 << r.d;
            ptb[3].x = e->f40 << r.d;
        }
        tb.f4 = col[3];
        if (((u32)s->flags << 25) >> 31 == 1) mb[14] = 0x14000;
        Graphics_QueueTexturedFourVertexPrimitive(&tb, mb, pb, col[0] | (col[1] << 5) | (col[2] << 10), ptb, s2c, s->f44, s->f4c, s->f50, 0, 0, 1);
    }
    if (f28 == 0 && f24 == 0) {
        if (!(e->f6c & 2)) {
            e = (E *)((u8 *)e + 0x80);
            if (!(e->f6c & 1)) goto top;
        }
    }
done:
    return 1;
}
