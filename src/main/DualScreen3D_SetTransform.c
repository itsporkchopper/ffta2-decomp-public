#include "types.h"
typedef struct { s32 x, y, z; } Vec;
typedef struct { s32 m[16]; } M44;
extern s16 gFxSinCosFirstQuadrantView[];
extern u8 gDualScreen3DRenderState[];
extern void MTX_RotX44_(M44 *, s32, s32);
extern void MTX_RotY44_(M44 *, s32, s32);
extern void MTX_RotZ44_(M44 *, s32, s32);
extern void MTX_Identity44_(void *);
extern void MTX_TransApply44(void *, void *, s32, s32, s32);
extern void MTX_Concat44(M44 *, void *, void *);
extern void MTX_ScaleApply44(void *, void *, s32, s32, s32);
#pragma opt_propagation off
void DualScreen3D_SetTransform(Vec s, Vec r, Vec t)
{
    M44 mx, my, mz;
    s32 y = r.y;
    s32 z = r.z;
    s32 a = ((s32)(u16)r.x >> 4) * 2;
    s32 b, c;
    s32 cs, sn;
    cs = gFxSinCosFirstQuadrantView[a + 1]; sn = gFxSinCosFirstQuadrantView[a];
    MTX_RotX44_(&mx, sn, cs);
    b = ((s32)(u16)y >> 4) * 2;
    cs = gFxSinCosFirstQuadrantView[b + 1]; sn = gFxSinCosFirstQuadrantView[b];
    MTX_RotY44_(&my, sn, cs);
    c = ((s32)(u16)z >> 4) * 2;
    cs = gFxSinCosFirstQuadrantView[c + 1]; sn = gFxSinCosFirstQuadrantView[c];
    MTX_RotZ44_(&mz, sn, cs);
    MTX_Identity44_(gDualScreen3DRenderState);
    MTX_TransApply44(gDualScreen3DRenderState, gDualScreen3DRenderState, s.x, s.y, s.z);
    MTX_Concat44(&mx, gDualScreen3DRenderState, gDualScreen3DRenderState);
    MTX_Concat44(&my, gDualScreen3DRenderState, gDualScreen3DRenderState);
    MTX_Concat44(&mz, gDualScreen3DRenderState, gDualScreen3DRenderState);
    { u8 *p = gDualScreen3DRenderState; MTX_ScaleApply44(p, p, t.x, t.y, t.z); }
}
