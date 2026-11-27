#include "types.h"
extern s32 EfxElement_UpdateCommonState(void *o);
extern void EfxElement_UpdateMeshCurvesAndTransform(void *o);
s32 func_02032cc0(void *o)
{
    s32 r = EfxElement_UpdateCommonState(o);
    if (r == 0) return r;
    EfxElement_UpdateMeshCurvesAndTransform(o);
    return r;
}
