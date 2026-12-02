#include "types.h"
#include "efx_node.h"
extern void EfxElement_UpdateSpriteCurvesAndTransform(EfxSpriteElement *element);
s32 EfxElement_UpdateSprite(EfxSpriteElement *element, struct EfxNode *node, s32 evaluationIncrementFx12) {
    s32 integrationCount = EfxElement_UpdateCommonState(&element->base, node, evaluationIncrementFx12);
    if (integrationCount == 0) return integrationCount;
    if (((EfxSpriteElementResource *)element->base.elementResource)->frameFromTick) {
        element->playback.entryProgress = element->playback.entryProgress + (evaluationIncrementFx12 >> 12);
    }
    EfxElement_UpdateSpriteCurvesAndTransform(element);
    return integrationCount;
}
