#include "types.h"

#include "efx_node.h"

extern void EfxNode_EvaluateSingleDirectionEmission(EfxNode *node, s32 evaluationInputFx12);
extern void EfxNode_EvaluatePlanarRadialEmission(EfxNode *node, s32 evaluationInputFx12);
extern void EfxNode_EvaluateSpatialRadialEmission(EfxNode *node, s32 emissionInputFx12);
extern void EfxNode_EvaluateBoxEmission(EfxNode *node, s32 evaluationInputFx12);
extern void EfxNode_EvaluateCylindricalEmission(EfxNode *node, s32 emissionInputFx12);
extern void EfxNode_EvaluateRandomAngleRadialEmission(EfxNode *node, s32 emissionInputFx12);
extern void EfxNode_EvaluateDiscreteRadialEmission(EfxNode *node, s32 evaluationInputFx12);
extern void EfxNode_EvaluatePointTableEmission(EfxNode *node, s32 evaluationInputFx12);

void EfxNode_EvaluateEmissionState(EfxNode *node, s32 evaluationInput, EfxElement *sourceElement)
{
    if (node->nodeResource == 0) return;
    switch (node->nodeResource->emitterKind) {
    case 0:
        node->emissionPosition.x = 0;
        node->emissionPosition.y = 0;
        node->emissionPosition.z = 0;
        node->positionDelta.x = 0;
        node->positionDelta.y = 0;
        node->positionDelta.z = 0;
        break;
    case 1: EfxNode_EvaluateSingleDirectionEmission(node, evaluationInput); break;
    case 2: EfxNode_EvaluatePlanarRadialEmission(node, evaluationInput); break;
    case 3: EfxNode_EvaluateSpatialRadialEmission(node, evaluationInput); break;
    case 4: EfxNode_EvaluateBoxEmission(node, evaluationInput); break;
    case 5: EfxNode_EvaluateCylindricalEmission(node, evaluationInput); break;
    case 6: EfxNode_EvaluateRandomAngleRadialEmission(node, evaluationInput); break;
    case 7: EfxNode_EvaluateDiscreteRadialEmission(node, evaluationInput); break;
    case EFX_NODE_EMITTER_POINT_TABLE: EfxNode_EvaluatePointTableEmission(node, evaluationInput); break;
    }
    if (sourceElement == 0) return;
    switch (node->nodeResource->transformBindingMode) {
    case 0:
    L0:
        node->emissionPosition.x += sourceElement->currentPosition.x;
        node->emissionPosition.y += sourceElement->currentPosition.y;
        node->emissionPosition.z += sourceElement->currentPosition.z;
        return;
    case 2:
        if (node->nodeResource->transformResourceId != ((EfxNodeResource *)sourceElement->nodeResource)->transformResourceId) goto L0;
        node->emissionPosition.x += sourceElement->localPosition.x;
        node->emissionPosition.y += sourceElement->localPosition.y;
        node->emissionPosition.z += sourceElement->localPosition.z;
        return;
    case 7:
        node->emissionPosition.x += sourceElement->localPosition.x;
        node->emissionPosition.y += sourceElement->localPosition.y;
        node->emissionPosition.z += sourceElement->localPosition.z;
        return;
    }
}
