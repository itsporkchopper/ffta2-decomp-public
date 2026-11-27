#include "types.h"
extern s32 EfxElement_UpdateCommonState(void *o);
extern void EfxElement_UpdateMeshCurvesAndTransform(void *o);
s32 EfxElement_UpdateMesh(void *o)
{
    s32 r = EfxElement_UpdateCommonState(o);
    if (r == 0) return r;
    EfxElement_UpdateMeshCurvesAndTransform(o);
    return r;
}
