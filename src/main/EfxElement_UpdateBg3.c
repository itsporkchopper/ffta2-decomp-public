#include "types.h"
#include "efx_element.h"

extern void EfxElement_EvaluateBg3Curves(EfxBg3Element *element);

s32 EfxElement_UpdateBg3(EfxBg3Element *element, struct EfxNode *node, s32 evaluationIncrementFx12)
{
    s32 commonStateResult = EfxElement_UpdateCommonState(&element->base, node, evaluationIncrementFx12);
    if (commonStateResult == 0) return commonStateResult;
    EfxElement_EvaluateBg3Curves(element);
    return commonStateResult;
}
