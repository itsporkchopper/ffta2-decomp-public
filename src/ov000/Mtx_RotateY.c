#include "types.h"

typedef struct { s32 m[16]; } M44;
extern s16 gFxSinCosFirstQuadrantView[];
extern void MTX_RotY44_(M44 *, s32, s32);
extern void MTX_Concat44(void *, M44 *, void *);

#pragma opt_propagation off
void Mtx_RotateY(void *p, s32 a)
{
    M44 m;
    s32 i = ((s32)(u16)a >> 4) * 2;
    s32 cs = gFxSinCosFirstQuadrantView[i + 1];
    s32 sn = gFxSinCosFirstQuadrantView[i];
    MTX_RotY44_(&m, sn, cs);
    MTX_Concat44(p, &m, p);
}
