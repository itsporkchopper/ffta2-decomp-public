#include "types.h"
typedef struct { s32 x, y, z; } Vec;
typedef struct { s32 m[16]; } M44;
extern s16 data_02114774[];
extern u8 data_02131bec[];
extern void MTX_RotX44_(M44 *, s32, s32);
extern void MTX_RotY44_(M44 *, s32, s32);
extern void MTX_RotZ44_(M44 *, s32, s32);
extern void MTX_Identity44_(void *);
extern void MTX_TransApply44(void *, void *, s32, s32, s32);
extern void MTX_Concat44(M44 *, void *, void *);
extern void MTX_ScaleApply44(void *, void *, s32, s32, s32);
#pragma opt_propagation off
void func_020f999c(Vec s, Vec r, Vec t)
{
    M44 mx, my, mz;
    s32 y = r.y;
    s32 z = r.z;
    s32 a = ((s32)(u16)r.x >> 4) * 2;
    s32 b, c;
    s32 cs, sn;
    cs = data_02114774[a + 1]; sn = data_02114774[a];
    MTX_RotX44_(&mx, sn, cs);
    b = ((s32)(u16)y >> 4) * 2;
    cs = data_02114774[b + 1]; sn = data_02114774[b];
    MTX_RotY44_(&my, sn, cs);
    c = ((s32)(u16)z >> 4) * 2;
    cs = data_02114774[c + 1]; sn = data_02114774[c];
    MTX_RotZ44_(&mz, sn, cs);
    MTX_Identity44_(data_02131bec);
    MTX_TransApply44(data_02131bec, data_02131bec, s.x, s.y, s.z);
    MTX_Concat44(&mx, data_02131bec, data_02131bec);
    MTX_Concat44(&my, data_02131bec, data_02131bec);
    MTX_Concat44(&mz, data_02131bec, data_02131bec);
    { u8 *p = data_02131bec; MTX_ScaleApply44(p, p, t.x, t.y, t.z); }
}
