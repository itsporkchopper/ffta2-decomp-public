#include "types.h"
#include "efx_element.h"
extern void EfxElement_UpdateDualScreen3DState(EfxDualScreen3DElement *);
s32 EfxElement_UpdateDualScreen3D(EfxDualScreen3DElement *element, struct EfxNode *node, s32 evaluationIncrementFx12)
{
    s32 commonStateResult = EfxElement_UpdateCommonState(&element->base, node, evaluationIncrementFx12);
    if (commonStateResult == 0) return commonStateResult;
    EfxElement_UpdateDualScreen3DState(element);
    return commonStateResult;
}
