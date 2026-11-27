#include "types.h"
typedef struct { u32 w[4]; } V16;
typedef struct { u32 w[16]; } M64;
typedef struct { s32 x, y, z; } V12;
typedef struct {
    u8 p0[0x14]; u16 h14, h16, h18;
    u8 p1[0x24 - 0x1a]; u32 f24, f28, f2c;
} O;
typedef struct {
    u8 p0[0x30]; V16 v30; V16 v40;
    u8 p1[0x1b1 - 0x50]; u8 m : 3;
} I;
typedef struct {
    V16 v0, v10;
    M64 m20;
    V16 v60, v70;
    V12 v80; s32 pad;
    M64 m90;
} L;
extern u8 gEfxMeshFacingReferenceMatrix[];
extern V16 gEfxMeshFacingReferencePosition;
extern u8 *RenderScratch_GetBuffer(u32);
extern void Mtx_SetCurrent(void *);
extern void Mtx_TransformPoint(void *, void *);
extern void Vec3_SubtractInPlace(void *, void *);
extern void Mtx_BuildBasisFromZDirection(void *, void *, void *);
extern void Mtx_RotateY(void *, u32);
extern void MTX_Identity44_(void *);
extern s32 FX_Atan2Idx();
extern void Color_ModulateRgbaArray(void *, void *, void *, s32);
extern void MI_CpuCopy8(void *, void *, u32);

s32 Efx_PrepareUnblendedMeshAttributes(O *o, I *in) {
    L l;
    u8 *b; u8 *a; u8 *c;
    a = RenderScratch_GetBuffer(o->h16 * 16 + o->h16 * 16 + o->h18 * 8 + o->h14 * 16 + o->h18 * 16);
    b = a + o->h16 * 16 + o->h16 * 16 + o->h14 * 16;
    c = b + o->h18 * 8;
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
    Color_ModulateRgbaArray((void *)o->f28, &in->v40, b, o->h18);
    MI_CpuCopy8((void *)o->f2c, c, o->h18 << 3);
    MI_CpuCopy8((void *)o->f24, a, o->h16 << 4);
    return 1;
}
