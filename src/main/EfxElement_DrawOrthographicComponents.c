#include "types.h"
#pragma opt_lifetimes off
#pragma opt_strength_reduction off
#pragma opt_loop_invariants off
#pragma opt_propagation off

typedef struct { s32 x, y, z; } V3;
typedef struct { s32 x, y, z, w; } V16;
typedef struct { s32 m[9]; } M33;
typedef union { u32 w; u8 b[4]; } W4;
typedef struct { s16 a, b, c, d; } P4;
typedef struct {
    u32 w0;
    u8 b4[4];
    u32 w8;
    u32 wc, w10, w14, w18, w1c, w20, w24, w28, w2c, w30;
} T168;
typedef struct {
    s32 x, y;
    u8 b[4];
} T1ac;
typedef struct {
    V3 t3c[4];
    V3 t6c[4];
    M33 m9c;
    M33 mc0;
    M33 me4;
    V3 t108[4];
    V3 p138;
    M33 m144;
    T168 t168;
    u8 t19c[0x10];
    T1ac v1ac;
    V16 v1b8;
} L;
typedef struct {
    u8 pad[0x228];
    u32 lo : 5;
    u32 b5 : 1;
    u32 b6 : 1;
} G;

extern G *gEfxCurrentInstance;
extern s16 gFxSinCosFirstQuadrantView[8192];

extern W4 Curve_EvaluateColorChannels(void *, s32);
extern void Color_MultiplyRgbaBytes(void *, void *, void *);
extern void EfxElement_InitColorModulation(void *, void *, void *);
extern void MI_CpuFill8(void *, u32, u32);
extern s32 Map_HasActiveRectangleCutouts(void);
extern s32 EfxMapController_GetRectangleCutoutBuffer(void);
extern P4 *ObjBounds_GetRectangles(void *);
extern P4 *ObjBounds_GetCenteredRectangleBuffer(void);
extern u8 *EfxElementResource_GetComponentTextureData(void *, void *, void *, s32);
extern void Curve_EvaluateVector(V16 *, void *, s32);
extern s32 DualScreen3D_IsEnabled(void);
extern s32 FX_Div(s32, s32);
extern s32 Curve_EvaluateChannel(void *, s32);
extern void MTX_RotZ33_(void *, s32, s32);
extern void MTX_Scale33_(void *, s32, s32, s32);
extern void MTX_ScaleApply33(void *, void *, s32, s32, s32);
extern void MTX_Concat33(void *, void *, void *);
extern s32 MTX_Inverse33(void *, void *);
extern void VEC_Subtract(void *, void *, void *);
extern void VEC_Add(void *, void *, void *);
extern void MTX_MultVec33(void *, void *, void *);
extern void Graphics_QueueOrthographicTexturedQuad(void *, void *, void *, s32, s32, u32, void *, u32);
extern void Graphics_QueueOrthographicTexturedQuadWithRectExclusions(void *, void *, void *, s32, s32, u32, void *, u32, void *, u32);

static inline s16 SinIdx(s32 i) { return gFxSinCosFirstQuadrantView[i * 2]; }
static inline s16 CosIdx(s32 i) { return gFxSinCosFirstQuadrantView[i * 2 + 1]; }
static inline s32 AngIdx(u16 a) { return a >> 4; }
#define fxm(a, b) ((s32)(((s64)(a) * (b) + 0x800) >> 12))

void EfxElement_DrawOrthographicComponents(u8 *self0)
{
    L l;
    W4 c1;
    W4 c2;
    u8 n28;
    u32 col24;
    u32 b20;
    s32 flag;
    s32 off;
    u8 *self = self0;
    P4 *p;
    u8 *c;
    s32 j;
    P4 *q;
    s32 o34;
    s32 i;
    u8 *r;
    s32 ang;
    s32 idx;
    s32 time;
    W4 *color;
    s32 vx;
    s32 vy;
    s32 cs;
    s32 sn;
    s32 pp;

    if (self[0] == 0) return;
    c = *(u8 **)(self + 0x10);
    time = *(s32 *)(self + 0x28);
    b20 = c[0x3ac];
    c1 = Curve_EvaluateColorChannels(c + 0x50, time);
    color = &c1;
    if (*(u32 *)(self + 0x1d0) != 0x10101010) {
        Color_MultiplyRgbaBytes(color, color, self + 0x1d0);
    }
    if (c1.b[3] == 0) return;
    EfxElement_InitColorModulation(self, self + 0x50, &c2);
    if (c2.w != 0x10101010) {
        Color_MultiplyRgbaBytes(&c1, &c1, &c2);
    }
    if (c1.b[3] == 0) return;
    MI_CpuFill8(&l.t168, 0, 0x34);
    MI_CpuFill8(l.t108, 0, 0x30);
    if (Map_HasActiveRectangleCutouts() != 0 && EfxMapController_GetRectangleCutoutBuffer() != 0) {
        flag = 1;
    } else {
        flag = 0;
    }
    i = 0;
    goto cond;
body:
    if (flag != 0) {
        if (b20 - 2 <= 1) {
            flag = 0;
        } else {
            p = ObjBounds_GetRectangles(&n28);
            q = ObjBounds_GetCenteredRectangleBuffer();
            j = 0;
            goto c1;
        b1:
            {
                s32 a = p[j].a;
                P4 *to = &q[j];
                P4 *from = &p[j];
                q[j].a = a - 0x80;
                to->b = from->b - 0x60;
                to->c = from->c - 0x80;
                to->d = from->d - 0x60;
            }
            j++;
        c1:
            if (j < n28) goto b1;
            if (n28 == 0) flag = 0;
        }
    }
    off = i * 0xd8;
    switch ((c + off)[0x274]) {
    case 0:
        goto next;
    case 5:
        l.t168.w0 = 0;
        l.t168.wc = 0;
        break;
    case 1:
        return;
    case 2: {
        u32 fmt;
        r = EfxElementResource_GetComponentTextureData(c + 0x1ec + off, &l.v1ac, 0, *(s32 *)(self + 0x28));
        if (r == 0) goto next;
        l.t168.w0 = 0;
        fmt = l.v1ac.b[0];
        l.t168.wc = fmt;
        l.t168.w10 = 0;
        l.t168.w14 = l.v1ac.b[1] - 3;
        l.t168.w18 = l.v1ac.b[2] - 3;
        {
            s32 sel = *(s32 *)((s32)c + 0x2a0 + off);
            if (sel == 0) l.t168.w1c = 3;
            else if (sel == 1) l.t168.w1c = 2;
            else if (sel == 4) l.t168.w1c = 1;
            else if (sel == 5) l.t168.w1c = 0;
        }
        {
            u32 a;
            u32 b;
            l.t168.w20 = 0;
            l.t168.w24 = 0;
            l.t168.w28 = l.v1ac.x;
            l.t168.w2c = fmt;
            l.t168.w30 = l.v1ac.y;
            a = l.v1ac.b[2] + 12;
            a = 1 << a;
            b = l.v1ac.b[1] + 12;
            b = 1 << b;
            l.t108[0].x = 0;
            l.t108[0].y = 0;
            l.t108[1].x = 0;
            l.t108[1].y = a;
            l.t108[2].x = b;
            l.t108[2].y = a;
            l.t108[3].x = b;
            l.t108[3].y = 0;
        }
        break;
    }
    case 3: {
        u32 fmt;
        r = EfxElementResource_GetComponentTextureData(c + 0x1ec + off, &l.v1ac, l.t19c + 0, *(s32 *)(self + 0x28));
        if (r == 0) goto next;
        l.t168.w0 = 0;
        fmt = l.v1ac.b[0];
        l.t168.wc = fmt;
        l.t168.w10 = 0;
        l.t168.w14 = l.v1ac.b[1] - 3;
        l.t168.w18 = l.v1ac.b[2] - 3;
        {
            s32 sel = *(s32 *)((s32)c + 0x2a0 + off);
            if (sel == 0) l.t168.w1c = 3;
            else if (sel == 1) l.t168.w1c = 2;
            else if (sel == 4) l.t168.w1c = 1;
            else if (sel == 5) l.t168.w1c = 0;
        }
        {
            s32 a;
            s32 b;
            l.t168.w20 = 0;
            l.t168.w24 = 0;
            l.t168.w28 = l.v1ac.x;
            l.t168.w2c = fmt;
            l.t168.w30 = l.v1ac.y;
            a = l.v1ac.b[1] + 12;
            a = 1 << a;
            l.t108[0].x = fxm(*(s32 *)(r + 0x40), a);
            b = l.v1ac.b[2] + 12;
            b = 1 << b;
            l.t108[0].y = fxm(*(s32 *)(r + 0x44), b);
            l.t108[1].x = fxm(*(s32 *)(r + 0x48), a);
            l.t108[1].y = fxm(*(s32 *)(r + 0x4c), b);
            l.t108[2].x = fxm(*(s32 *)(r + 0x50), a);
            l.t108[2].y = fxm(*(s32 *)(r + 0x54), b);
            l.t108[3].x = fxm(*(s32 *)(r + 0x58), a);
            l.t108[3].y = fxm(*(s32 *)(r + 0x5c), b);
        }
        break;
    }
    case 4:
        break;
    }
    o34 = i * 0x34;
    Curve_EvaluateVector(&l.v1b8, c + 0x94 + o34, *(s32 *)(self + 0x28));
    if (DualScreen3D_IsEnabled() != 0) {
        l.p138.x = l.v1b8.x >> 8;
        l.p138.y = l.v1b8.y >> 8;
    } else {
        l.p138.x = FX_Div(l.v1b8.x, 0xa000);
        l.p138.y = FX_Div(l.v1b8.y, 0xa000);
    }
    l.p138.z = l.v1b8.z;
    if (flag != 0) {
        j = 0;
        goto c2;
    b2:
        {
            P4 *to = &q[j];
            q[j].a = q[j].a - (l.p138.x >> 4);
            to->b = to->b + (l.p138.y >> 4);
            to->c = to->c - (l.p138.x >> 4);
            to->d = to->d + (l.p138.y >> 4);
        }
        j++;
    c2:
        if (j < n28) goto b2;
    }
    if (flag != 0) goto flagset;
    if (gEfxCurrentInstance != 0 && (gEfxCurrentInstance->b5 == 1 || gEfxCurrentInstance->b6 == 1)) {
        ang = Curve_EvaluateChannel(c + 0xfc + i * 16, *(s32 *)(self + 0x28));
        l.v1b8.z = ang;
        if (gEfxCurrentInstance->b5 == 1 && gEfxCurrentInstance->b6 == 1) {
            idx = AngIdx(ang);
            cs = CosIdx(idx); sn = SinIdx(idx); MTX_RotZ33_(&l.m9c, sn, cs);
            Curve_EvaluateVector(&l.v1b8, c + 0x11c + o34, *(s32 *)(self + 0x28));
            MTX_Scale33_(&l.m144, (s32)(0u - (u32)l.v1b8.x), (s32)(0u - (u32)l.v1b8.y), l.v1b8.z);
        } else if (gEfxCurrentInstance->b5 == 1) {
            ang = (s32)(0u - (u32)l.v1b8.z);
            idx = AngIdx(ang);
            l.v1b8.z = ang;
            cs = CosIdx(idx); sn = SinIdx(idx); MTX_RotZ33_(&l.m9c, sn, cs);
            Curve_EvaluateVector(&l.v1b8, c + 0x11c + o34, *(s32 *)(self + 0x28));
            MTX_Scale33_(&l.m144, (s32)(0u - (u32)l.v1b8.x), l.v1b8.y, l.v1b8.z);
        } else if (gEfxCurrentInstance->b6 == 1) {
            ang = (s32)(0u - (u32)l.v1b8.z);
            idx = AngIdx(ang);
            l.v1b8.z = ang;
            cs = CosIdx(idx); sn = SinIdx(idx); MTX_RotZ33_(&l.m9c, sn, cs);
            Curve_EvaluateVector(&l.v1b8, c + 0x11c + o34, *(s32 *)(self + 0x28));
            MTX_Scale33_(&l.m144, l.v1b8.x, (s32)(0u - (u32)l.v1b8.y), l.v1b8.z);
        }
        MTX_Concat33(&l.m144, &l.m9c, &l.m144);
    } else {
        ang = Curve_EvaluateChannel(c + 0xfc + i * 16, *(s32 *)(self + 0x28));
        idx = AngIdx(ang);
        l.v1b8.z = ang;
        cs = CosIdx(idx); sn = SinIdx(idx); MTX_RotZ33_(&l.m144, sn, cs);
        Curve_EvaluateVector(&l.v1b8, c + 0x11c + o34, *(s32 *)(self + 0x28));
        MTX_ScaleApply33(&l.m144, &l.m144, l.v1b8.x, l.v1b8.y, l.v1b8.z);
    }
    goto after;
flagset:
    Curve_EvaluateVector(&l.v1b8, c + 0x11c + o34, *(s32 *)(self + 0x28));
    MTX_Scale33_(&l.m144, l.v1b8.x, l.v1b8.y, l.v1b8.z);
    if (gEfxCurrentInstance != 0 && gEfxCurrentInstance->b5 == 1) {
        MTX_ScaleApply33(&l.m144, &l.m144, -0x1000, 0x1000, 0x1000);
    }
    j = 0;
    goto c3;
b3:
    p = &q[j];
    if (l.v1b8.x != 0) {
        p->a = FX_Div((s32)((u32)(s32)p->a << 12), l.v1b8.x) >> 12;
        p->c = FX_Div((s32)((u32)(s32)p->c << 12), l.v1b8.x) >> 12;
    }
    if (l.v1b8.y != 0) {
        p->b = FX_Div((s32)((u32)(s32)p->b << 12), l.v1b8.y) >> 12;
        p->d = FX_Div((s32)((u32)(s32)p->d << 12), l.v1b8.y) >> 12;
    }
    j++;
c3:
    if (j < n28) goto b3;
after:
    c2 = Curve_EvaluateColorChannels(c + 0x220 + off, *(s32 *)(self + 0x28));
    color = &c2;
    if (c1.w != 0x10101010) {
        Color_MultiplyRgbaBytes(color, color, &c1);
    }
    col24 = (u16)(c2.b[0] | (c2.b[1] << 5) | (c2.b[2] << 10));
    if (c2.b[3] == 0) return;
    l.t168.b4[0] = c2.b[3];
    if (flag != 0) {
        { s32 tm = *(s32 *)(self + 0x28); s32 a = Curve_EvaluateChannel(c + 0xfc + i * 16, tm); ang = a; }
        idx = (u16)((u16)ang * (u32)-1);
        idx = AngIdx(idx);
        cs = CosIdx(idx); sn = SinIdx(idx); MTX_RotZ33_(&l.me4, sn, cs);
        MTX_Inverse33(&l.me4, &l.mc0);
        { s32 tm = *(s32 *)(self + 0x28); Curve_EvaluateVector(&l.v1b8, c + 0x184 + o34, tm); }
        VEC_Subtract(&l.t108[1], &l.t108[0], &l.t6c[0]);
        VEC_Subtract(&l.t108[3], &l.t108[0], &l.t6c[1]);
        vx = l.v1b8.x;
        l.t6c[0].x = fxm(l.t6c[0].x, vx);
        vy = l.v1b8.y;
        l.t6c[0].y = fxm(l.t6c[0].y, vy);
        l.t6c[1].x = fxm(l.t6c[1].x, vx);
        pp = fxm(l.t6c[1].y, vy);
        l.t6c[1].y = pp;
        VEC_Add(&l.t108[0], &l.t6c[0], &l.t108[1]);
        VEC_Add(&l.t108[1], &l.t6c[1], &l.t108[2]);
        VEC_Add(&l.t108[0], &l.t6c[1], &l.t108[3]);
        if (ang != 0) {
            V3 *pa;
            V3 *pb;
            VEC_Subtract(&l.t108[0], &l.t108[2], &l.t6c[0]);
            l.t6c[0].x = l.t6c[0].x >> 1;
            l.t6c[0].y = l.t6c[0].y >> 1;
            VEC_Subtract(&l.t108[1], &l.t108[3], &l.t6c[1]);
            l.t6c[1].x = l.t6c[1].x >> 1;
            l.t6c[1].y = l.t6c[1].y >> 1;
            VEC_Subtract(&l.t108[2], &l.t108[0], &l.t6c[2]);
            l.t6c[2].x = l.t6c[2].x >> 1;
            l.t6c[2].y = l.t6c[2].y >> 1;
            VEC_Subtract(&l.t108[3], &l.t108[1], &l.t6c[3]);
            l.t6c[3].x = l.t6c[3].x >> 1;
            l.t6c[3].y = l.t6c[3].y >> 1;
            j = 0;
            pa = l.t6c;
            pb = l.t3c;
            goto c4;
        b4:
            MTX_MultVec33(&pa[j], &l.me4, &pb[j]);
            VEC_Subtract(&pa[j], &pb[j], &pa[j]);
            MTX_MultVec33(&pa[j], &l.mc0, &pa[j]);
            VEC_Add(&l.t108[j], &pa[j], &l.t108[j]);
            j++;
        c4:
            if (j < 4) goto b4;
        }
    } else {
        Curve_EvaluateVector(&l.v1b8, c + 0x184 + o34, *(s32 *)(self + 0x28));
        vy = l.v1b8.y;
        l.t108[1].y = fxm(l.t108[1].y, vy);
        vx = l.v1b8.x;
        l.t108[2].x = fxm(l.t108[2].x, vx);
        l.t108[2].y = fxm(l.t108[2].y, vy);
        l.t108[3].x = fxm(l.t108[3].x, vx);
    }
    {
        float fa = 0.01f * (float)(1 << l.v1ac.b[1]);
        float fb = 0.01f * (float)(1 << l.v1ac.b[2]);
        float v;
        s32 xs;
        s32 xx;
        Curve_EvaluateVector(&l.v1b8, c + 0x1ec + off, *(s32 *)(self + 0x28));
        xx = l.v1b8.x;
        if (fa > 0.0f) v = 0.5f + 4096.0f * fa;
        else v = 4096.0f * fa - 0.5f;
        l.v1b8.x = fxm(xx, (s32)v);
        xs = l.v1b8.y;
        if (fb > 0.0f) v = 0.5f + 4096.0f * fb;
        else v = 4096.0f * fb - 0.5f;
        l.v1b8.y = fxm(xs, (s32)v);
        xs = l.v1b8.x = (s32)((u32)l.v1b8.x + (u32)*(s32 *)(self + 0x24c + i * 8));
        ang = l.v1b8.y = (s32)((u32)l.v1b8.y + (u32)*(s32 *)(self + 0x250 + i * 8));
        j = 0;
        goto c5;
    b5:
        l.t108[j].x = (s32)((u32)l.t108[j].x - (u32)xs);
        l.t108[j].y += (u32)ang;
        j++;
    c5:
        if (j < 4) goto b5;
    }
    if (flag == 0) {
        Graphics_QueueOrthographicTexturedQuad(&l.t168, &l.m144, &l.p138, 0x1000, 0x1000, col24, l.t108, b20);
    } else {
        Graphics_QueueOrthographicTexturedQuadWithRectExclusions(&l.t168, &l.m144, &l.p138, 0x1000, 0x1000, col24, l.t108, b20, q, n28);
    }
next:
    i++;
cond:
    if (i < 2) goto body;
}
