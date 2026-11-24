#include "types.h"

typedef struct { s32 m[16]; } M44;
extern s16 data_02114774[];
extern void MTX_RotZ44_(M44 *, s32, s32);
extern void MTX_Concat44(void *, M44 *, void *);

#pragma opt_propagation off
void func_ov000_01ffd414(void *p, s32 a)
{
    M44 m;
    s32 i = ((s32)(u16)a >> 4) * 2;
    s32 cs = data_02114774[i + 1];
    s32 sn = data_02114774[i];
    MTX_RotZ44_(&m, sn, cs);
    MTX_Concat44(p, &m, p);
}
