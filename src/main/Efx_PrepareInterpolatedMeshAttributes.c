#include "types.h"
typedef struct { u32 w[4]; } V16;
typedef struct { u32 w[16]; } M64;
typedef struct { s32 x, y, z; } V12;
typedef struct {
    u8 p0[0x14]; u16 h14, h16, h18;
    u8 p1[0x20 - 0x1a]; u32 f20, f24, f28, f2c;
} O;
typedef struct {
    u8 p[0x20]; u32 f20, f24, f28, f2c;
} O2;
typedef struct {
    u8 p0[0x30]; V16 v30; u8 v40[4];
      O2 *f44;
    u8 p2[0x1ac - 0x48]; s32 f1ac;
    u8 p3[0x1b1 - 0x1b0]; u8 m : 3; u8 pb : 1; u8 b4 : 1; u8 b5 : 1; u8 b6 : 1;
} I;
typedef struct {
    V16 v0, v10;
    M64 m20;
    V16 v60, v70;
    V12 v80; s32 pad;
    M64 m90;
    M64 sv;
} L;
typedef struct { u8 pad[0x350]; u8 *f350; } G;
extern G gEfxDrawControlCode;
extern M64 gGraphicsCachedCombinedTransformMatrix;
extern u8 gEfxMeshFacingReferenceMatrix[];
extern V16 gEfxMeshFacingReferencePosition;
extern u8 *RenderScratch_GetBuffer(u32);
extern void Mtx_SetCurrent(void *);
extern void Mtx_TransformPoint(void *, void *);
extern void Graphics_SetCurrentTransformMatrix(void *);
extern void Vec3_SubtractInPlace(void *, void *);
extern void Mtx_BuildBasisFromZDirection(void *, void *, void *);
extern void Mtx_RotateY(void *, u32);
extern void Vec3_WeightedSumXYZArrayFx32(void *, void *, void *, s32, s32, s32);
extern void MTX_Identity44_(void *);
extern s32 FX_Atan2Idx();
extern void MTX_Concat44(void *, void *, void *);
extern void Color_ModulateRgbaArray(void *, void *, void *, s32);
extern void Color_InterpolateRgbaArray(void *, void *, void *, s32, s32);
extern void Array_InterpolateWordPairs(void *, void *, void *, s32, s32);
extern void Efx_PrepareInterpolatedMeshDirections(void *, void *, void *, s32, s32);
extern void MI_CpuCopy8(void *, void *, u32);

s32 Efx_PrepareInterpolatedMeshAttributes(O *o, I *in) {
    L l;
    u8 *a, *b, *c, *d;
    O2 *p;
    s32 iw, w;
    w = in->f1ac;
    iw = 0x1000 - w;
    p = in->f44;
    a = RenderScratch_GetBuffer(o->h18 * 8 + (o->h16 << 5) + o->h14 * 16 + o->h18 * 16);
    b = a + o->h16 * 16 + o->h16 * 16;
    c = b + o->h14 * 16;
    d = c + o->h18 * 8;
    gEfxDrawControlCode.f350 = b;
    l.sv = gGraphicsCachedCombinedTransformMatrix;
    switch (in->m) {
    case 4:
        l.v80.x = 0;
        l.v80.y = 0x1000;
        l.v80.z = 0;
        Mtx_SetCurrent(gEfxMeshFacingReferenceMatrix);
        l.v70 = in->v30;
        Mtx_TransformPoint(&l.v70, &l.v70);
        l.v60 = gEfxMeshFacingReferencePosition;
        Vec3_SubtractInPlace(&l.v60, &l.v70);
        Mtx_BuildBasisFromZDirection(&l.m90, &l.v60, &l.v80);
        break;
    case 5:
        Mtx_SetCurrent(gEfxMeshFacingReferenceMatrix);
        l.v10 = in->v30;
        Mtx_TransformPoint(&l.v10, &l.v10);
        l.v0 = gEfxMeshFacingReferencePosition;
        Vec3_SubtractInPlace(&l.v0, &l.v10);
        l.v0.w[1] = FX_Atan2Idx(l.v0.w[0], l.v0.w[2]);
        MTX_Identity44_(&l.m20);
        Mtx_RotateY(&l.m20, l.v0.w[1]);
        break;
    case 0: case 1: case 2: case 3:
        break;
    }
    MTX_Concat44(in, &gGraphicsCachedCombinedTransformMatrix, &gGraphicsCachedCombinedTransformMatrix);
    Vec3_WeightedSumXYZArrayFx32(b, (void *)o->f20, (void *)p->f20, iw, w, o->h14);
    Graphics_SetCurrentTransformMatrix(&gGraphicsCachedCombinedTransformMatrix);
    gGraphicsCachedCombinedTransformMatrix = l.sv;
    if (in->b4) {
        Color_ModulateRgbaArray((void *)o->f28, in->v40, c, o->h18);
    } else {
        Color_InterpolateRgbaArray((void *)o->f28, (void *)p->f28, c, o->h18, iw);
        Color_ModulateRgbaArray(c, in->v40, c, o->h18);
    }
    if (in->b5) {
        MI_CpuCopy8((void *)o->f2c, d, o->h18 << 3);
    } else {
        Array_InterpolateWordPairs((void *)o->f2c, (void *)p->f2c, d, o->h18, iw);
    }
    if (in->b6) {
        MI_CpuCopy8((void *)o->f24, a, o->h16 << 4);
    } else {
        Efx_PrepareInterpolatedMeshDirections((void *)o->f24, (void *)p->f24, a, o->h16, iw);
    }
    return 1;
}
