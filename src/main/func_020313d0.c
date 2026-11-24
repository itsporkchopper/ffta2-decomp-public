#include "types.h"
typedef struct { s32 x, y, z, w; } V4;
typedef struct { u8 pad0[0x40]; u16 h40; u8 pad1[2]; u8 b44; u8 pad2[2]; u8 b47; } P;
typedef struct { u8 pad[0x10]; P *p10; } X;
typedef struct {
    u8 b0; u8 f0 : 1; u8 f1 : 1; u8 f2 : 1; u8 pad0[0x10 - 2]; P *p10; u8 pad0b[0x1c - 0x14]; u32 f1c;
    s32 f20, f24, f28, f2c, f30, f34, f38, f3c;
    V4 v40; u8 pad1[0x90 - 0x50]; V4 v90, va0, vb0, vc0, vd0;
    u8 pad2[0x130 - 0xe0]; u8 b130[0x30]; V4 v160; V4 m170[4];
    u8 pad3[0x1d8 - 0x1b0 - 0x10 + 0x10]; s32 f1d8, f1dc, f1e0; u16 h1e4; u8 pad4[0x1ec - 0x1e6];
    u8 *f1ec; void *f1f0; u16 h1f4; u16 h1f6;
} Q;
extern u32 *data_02128b80;
extern void EfxNode_ProcessActivationSlots(s32 a, void *o);
extern void EfxElement_Release(void *o, void *x);
extern s32 FX_ModS32(s32 a, u32 b);
extern s32 Curve_EvaluateChannel(void *a, s32 b);
extern s32 FX_Div(s32 a, s32 b);
extern void Vec3_AddTo(V4 *a, V4 *b);
extern void func_ov000_01ffe444(V4 *a, s32 b);
extern void func_ov000_01ffe49c(V4 *a, s32 b);
extern void EfxElement_UpdatePositionHistory(void *o);
extern u8 *EfxTransform_Find(void *h, u32 i);
extern void MI_CpuCopy8(void *a, void *b, u32 n);
extern u8 *EfxNode_Find(void *a, s32 b, s32 c);
extern s32 EfxNode_ContainsElement(void *a, void *b);

s32 func_020313d0(Q *o, X *x, s32 dt)
{
    s32 m7, r4, r8, n, r10, fv, t;
    u8 *p;
    V4 s;
    P *pp;
    if (o->f1c == *data_02128b80) return 0;
    o->f20 += dt;
    if (o->f20 & 0x80000000) {
        o->f20 = dt;
        o->f28 = 0;
    }
    if (o->f30 != 0 && o->f20 > (o->f30 << 12)) {
        EfxNode_ProcessActivationSlots(3, o);
        EfxElement_Release(o, x);
        return 0;
    }
    n = (o->f20 >> 12) - o->f28;
    if (n <= 0) return 0;
    o->f2c++;
    o->f24 = o->f20 >> 12;
    pp = o->p10;
    if (pp->b47 != 0 && pp->h40 != 0) {
        o->f28 = FX_ModS32(o->f24, pp->h40);
    } else {
        o->f28 = o->f24;
    }
    if (o->p10->b44 >= 0xa0) return n;
    m7 = o->f34 * Curve_EvaluateChannel(o->p10, o->f28);
    r4 = m7 >> 12;
    r8 = o->f3c + Curve_EvaluateChannel((u8 *)o->p10 + 0x20, o->f28);
    fv = o->f38 + Curve_EvaluateChannel((u8 *)o->p10 + 0x10, o->f28);
    o->f1d8 = r4;
    o->f1e0 = r8;
    o->f1dc = fv;
    s.x = 0;
    r10 = (m7 >> 12) - r8;
    s.y = FX_Div(fv, -0xa000);
    r8 = 0;
    s.z = r8;
    goto cond;
body:
        if (r4 == 0) {
            Vec3_AddTo(&o->v90, &o->va0);
        } else {
            func_ov000_01ffe444(&o->v90, r10);
            Vec3_AddTo(&o->v90, &o->va0);
            func_ov000_01ffe49c(&o->v90, r4);
            Vec3_AddTo(&o->v90, &s);
        }
        Vec3_AddTo(&o->v40, &o->v90);
        Vec3_AddTo(&o->va0, &o->vb0);
        Vec3_AddTo(&o->vc0, &o->vd0);
        r8++;
        o->vc0.x = (u16)o->vc0.x;
        o->vc0.y = (u16)o->vc0.y;
        o->vc0.z = (u16)o->vc0.z;
cond:
    if (r8 < n) goto body;
    if (o->f1) {
        p = EfxTransform_Find(x->p10, o->h1e4);
        if (p != 0) {
            MI_CpuCopy8(p, o->b130, 0x30);
            MI_CpuCopy8(p + 0x40, o->m170, 0x40);
        }
    }
    if (o->f2) {
        u8 *r = EfxNode_Find(o->f1f0, o->h1f6, o->h1f4);
        if (r != 0) {
            if (EfxNode_ContainsElement(r, o->f1ec) == 1) {
                o->v160 = *(V4 *)(o->f1ec + 0x50);
                o->m170[3] = *(V4 *)(o->f1ec + 0x50);
            }
        }
    }
    if (o->p10->b44 == 0) {
        EfxElement_UpdatePositionHistory(o);
        EfxNode_ProcessActivationSlots(2, o);
    }
    return n;
}
