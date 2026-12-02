#include "types.h"
#include "efx_element.h"
extern void EfxElement_RefreshTransformedPosition(EfxOrthographicElement *element);
s32 EfxElement_UpdateWithTransformedPosition(EfxOrthographicElement *element, struct EfxNode *node, s32 evaluationIncrementFx12)
{
    s32 commonStateResult = EfxElement_UpdateCommonState(&element->base, node, evaluationIncrementFx12);
    if (commonStateResult == 0) return commonStateResult;
    EfxElement_RefreshTransformedPosition(element);
    return commonStateResult;
}
