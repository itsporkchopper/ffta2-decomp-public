#include "types.h"

typedef struct { s32 m[16]; } FxMatrix44;
extern const s16 gFxSinCosTable[];
extern void MTX_RotZ44_(FxMatrix44 *, s32, s32);
extern void MTX_Concat44(void *, FxMatrix44 *, void *);

#pragma opt_propagation off
void Mtx_RotateZ(void *matrix, s32 angle)
{
    FxMatrix44 rotation;
    s32 tableIndex = ((s32)(u16)angle >> 4) * 2;
    s32 cs = gFxSinCosTable[tableIndex + 1];
    s32 sn = gFxSinCosTable[tableIndex];
    MTX_RotZ44_(&rotation, sn, cs);
    MTX_Concat44(matrix, &rotation, matrix);
}
