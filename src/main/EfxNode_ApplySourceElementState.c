#include "types.h"
#include "efx_node.h"

extern void Color_MultiplyRgbaBytes(u8 *out, u8 *b, u8 *c);

void EfxNode_ApplySourceElementState(EfxNode *node, EfxElement *sourceElement)
{
    if (sourceElement == 0) return;
    if (node->nodeResource->addSourcePositionAndSteps) {
        node->positionDelta.x += sourceElement->positionDelta.x;
        node->positionDelta.y += sourceElement->positionDelta.y;
        node->positionDelta.z += sourceElement->positionDelta.z;
        node->positionDeltaStep.x += sourceElement->positionDeltaStep.x;
        node->positionDeltaStep.y += sourceElement->positionDeltaStep.y;
        node->positionDeltaStep.z += sourceElement->positionDeltaStep.z;
        node->positionDeltaStepChange.x += sourceElement->positionDeltaStepChange.x;
        node->positionDeltaStepChange.y += sourceElement->positionDeltaStepChange.y;
        node->positionDeltaStepChange.z += sourceElement->positionDeltaStepChange.z;
    }
    if (node->nodeResource->applySourceMotionValues) {
        node->motionValue0 = (node->motionValue0 * sourceElement->motionChannel0) >> 12;
        node->motionValue1 += sourceElement->motionChannel1;
        node->motionValue2 += sourceElement->motionChannel2;
    }
    if (node->nodeResource->addSourceRotationAndSteps) {
        node->baseRotation.x += sourceElement->rotation.x;
        node->baseRotation.y += sourceElement->rotation.y;
        node->baseRotation.z += sourceElement->rotation.z;
        node->rotationStep.x += sourceElement->rotationStep.x;
        node->rotationStep.y += sourceElement->rotationStep.y;
        node->rotationStep.z += sourceElement->rotationStep.z;
    }
    if (node->nodeResource->multiplySourceScale) {
        node->baseScale.x = (node->baseScale.x * sourceElement->scale.x) >> 12;
        node->baseScale.y = (node->baseScale.y * sourceElement->scale.y) >> 12;
        node->baseScale.z = (node->baseScale.z * sourceElement->scale.z) >> 12;
    }
    if (node->nodeResource->multiplySourceColor) Color_MultiplyRgbaBytes(node->colorModulation.channels, node->colorModulation.channels, sourceElement->colorModulation.channels);
}
