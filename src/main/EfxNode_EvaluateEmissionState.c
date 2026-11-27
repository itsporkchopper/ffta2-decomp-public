#include "types.h"

typedef struct E { u8 pad[0x222]; u8 k; u8 k2; u8 pad2[0x226 - 0x224]; u16 h; } E;
typedef struct S { u8 pad0[0xc]; E *nodeResource; u8 pad1[0x40 - 0x10]; s32 localPositionX, localPositionY, localPositionZ; u8 pad2[0x50 - 0x4c]; s32 currentPositionX, currentPositionY, currentPositionZ; } S;
typedef struct O { u8 pad[0x6c]; s32 emissionPositionX, emissionPositionY, emissionPositionZ, pad78, positionDeltaX, positionDeltaY, positionDeltaZ; u8 pad2[0xec - 0x88]; E *nodeResource; } O;

extern void EfxNode_EvaluateSingleDirectionEmission(O *o, s32 t);
extern void EfxNode_EvaluatePlanarRadialEmission(O *o, s32 t);
extern void EfxNode_EvaluateSpatialRadialEmission(O *o, s32 t);
extern void EfxNode_EvaluateBoxEmission(O *o, s32 t);
extern void EfxNode_EvaluateCylindricalEmission(O *o, s32 t);
extern void EfxNode_EvaluateRandomAngleRadialEmission(O *o, s32 t);
extern void EfxNode_EvaluateDiscreteRadialEmission(O *o, s32 t);
extern void EfxNode_EvaluatePointTableEmission(O *o, s32 t);

void EfxNode_EvaluateEmissionState(O *node, s32 evaluationInput, S *sourceElement)
{
    if (node->nodeResource == 0) return;
    switch (node->nodeResource->k) {
    case 0:
        node->emissionPositionX = 0;
        node->emissionPositionY = 0;
        node->emissionPositionZ = 0;
        node->positionDeltaX = 0;
        node->positionDeltaY = 0;
        node->positionDeltaZ = 0;
        break;
    case 1: EfxNode_EvaluateSingleDirectionEmission(node, evaluationInput); break;
    case 2: EfxNode_EvaluatePlanarRadialEmission(node, evaluationInput); break;
    case 3: EfxNode_EvaluateSpatialRadialEmission(node, evaluationInput); break;
    case 4: EfxNode_EvaluateBoxEmission(node, evaluationInput); break;
    case 5: EfxNode_EvaluateCylindricalEmission(node, evaluationInput); break;
    case 6: EfxNode_EvaluateRandomAngleRadialEmission(node, evaluationInput); break;
    case 7: EfxNode_EvaluateDiscreteRadialEmission(node, evaluationInput); break;
    case 8: EfxNode_EvaluatePointTableEmission(node, evaluationInput); break;
    }
    if (sourceElement == 0) return;
    switch (node->nodeResource->k2) {
    case 0:
    L0:
        node->emissionPositionX += sourceElement->currentPositionX;
        node->emissionPositionY += sourceElement->currentPositionY;
        node->emissionPositionZ += sourceElement->currentPositionZ;
        return;
    case 2:
        if (node->nodeResource->h != sourceElement->nodeResource->h) goto L0;
        node->emissionPositionX += sourceElement->localPositionX;
        node->emissionPositionY += sourceElement->localPositionY;
        node->emissionPositionZ += sourceElement->localPositionZ;
        return;
    case 7:
        node->emissionPositionX += sourceElement->localPositionX;
        node->emissionPositionY += sourceElement->localPositionY;
        node->emissionPositionZ += sourceElement->localPositionZ;
        return;
    }
}
