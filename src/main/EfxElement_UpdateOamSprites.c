#include "types.h"
#include "efx_element.h"

extern void EfxElement_UpdateOamSpriteCurves(EfxOamSpriteElement *element);

s32 EfxElement_UpdateOamSprites(EfxOamSpriteElement *element, struct EfxNode *node, s32 evaluationIncrementFx12)
{
    s32 commonStateResult = EfxElement_UpdateCommonState(&element->base, node, evaluationIncrementFx12);
    if (commonStateResult == 0) {
        return commonStateResult;
    }
    EfxElement_UpdateOamSpriteCurves(element);
    return commonStateResult;
}
