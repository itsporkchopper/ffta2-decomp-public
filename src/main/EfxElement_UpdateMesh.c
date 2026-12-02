#include "types.h"
#include "efx_element.h"
extern void EfxElement_UpdateMeshCurvesAndTransform(EfxMeshElement *element);
s32 EfxElement_UpdateMesh(EfxMeshElement *element, struct EfxNode *node, s32 evaluationIncrementFx12)
{
    s32 commonStateResult = EfxElement_UpdateCommonState(&element->base, node, evaluationIncrementFx12);
    if (commonStateResult == 0) return commonStateResult;
    EfxElement_UpdateMeshCurvesAndTransform(element);
    return commonStateResult;
}
