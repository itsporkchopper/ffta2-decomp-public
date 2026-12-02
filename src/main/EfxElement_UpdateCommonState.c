#include "efx_transform_attachment.h"
#include "efx_element.h"
#include "efx_node.h"
extern void EfxElement_Release(EfxElement *element, EfxNode *node);
extern s32 FX_ModS32(s32 dividend, u32 divisor);
extern s32 Curve_EvaluateChannel(void *channel, s32 evaluationIndex);
extern s32 FX_Div(s32 numerator, s32 denominator);
extern void Vec3_AddTo(EfxElementVec4 *destination, EfxElementVec4 *addend);
extern void Vec3_MultiplyFx32InPlace(EfxElementVec4 *vector, s32 factorFx12);
extern void Vec3_DivideFx32InPlace(EfxElementVec4 *vector, s32 divisorFx12);
extern void EfxElement_UpdatePositionHistory(EfxElement *element);
extern void MI_CpuCopy8(void *source, void *destination, u32 byteCount);
extern EfxNode *EfxNode_Find(s32 compoundKey, s32 commandEntryId, s32 resourceId);
extern s32 EfxNode_ContainsElement(EfxNode *node, EfxElement *targetElement);

s32 EfxElement_UpdateCommonState(EfxElement *element, EfxNode *node, s32 evaluationIncrementFx12)
{
    s32 motionChannel0Product, motionChannel0, r8, integrationCount, deltaFactorFx12, motionChannel1, t;
    EfxTransformAttachmentState *transform;
    EfxElementVec4 verticalPositionDelta;
    EfxElementResource *elementResource;
    if (element->creationContextStamp == gEfxCurrentNodeContext->elapsedTicks) return 0;
    element->evaluationAccumulatorFx12 += evaluationIncrementFx12;
    if (element->evaluationAccumulatorFx12 & 0x80000000) {
        element->evaluationAccumulatorFx12 = evaluationIncrementFx12;
        element->evaluationIndex = 0;
    }
    if (element->lifetimeTicks != 0 && element->evaluationAccumulatorFx12 > (element->lifetimeTicks << 12)) {
        EfxNode_ProcessActivationSlots(3, element);
        EfxElement_Release(element, node);
        return 0;
    }
    integrationCount = (element->evaluationAccumulatorFx12 >> 12) - element->evaluationIndex;
    if (integrationCount <= 0) return 0;
    element->evaluationUpdateCount++;
    element->wholeEvaluationAccumulator = element->evaluationAccumulatorFx12 >> 12;
    elementResource = element->elementResource;
    if (elementResource->wrapEvaluationIndex != 0 && elementResource->evaluationModulus != 0) {
        element->evaluationIndex = FX_ModS32(element->wholeEvaluationAccumulator, elementResource->evaluationModulus);
    } else {
        element->evaluationIndex = element->wholeEvaluationAccumulator;
    }
    if (element->elementResource->kind >= 0xa0) return integrationCount;
    motionChannel0Product = element->motionValue0 * Curve_EvaluateChannel(&element->elementResource->motionChannel0, element->evaluationIndex);
    motionChannel0 = motionChannel0Product >> 12;
    r8 = element->motionValue2 + Curve_EvaluateChannel(&element->elementResource->motionChannel2, element->evaluationIndex);
    motionChannel1 = element->motionValue1 + Curve_EvaluateChannel(&element->elementResource->motionChannel1, element->evaluationIndex);
    element->motionChannel0 = motionChannel0;
    element->motionChannel2 = r8;
    element->motionChannel1 = motionChannel1;
    verticalPositionDelta.x = 0;
    deltaFactorFx12 = (motionChannel0Product >> 12) - r8;
    verticalPositionDelta.y = FX_Div(motionChannel1, -0xa000);
    r8 = 0;
    verticalPositionDelta.z = r8;
    goto cond;
body:
        if (motionChannel0 == 0) {
            Vec3_AddTo(&element->positionDelta, &element->positionDeltaStep);
        } else {
            Vec3_MultiplyFx32InPlace(&element->positionDelta, deltaFactorFx12);
            Vec3_AddTo(&element->positionDelta, &element->positionDeltaStep);
            Vec3_DivideFx32InPlace(&element->positionDelta, motionChannel0);
            Vec3_AddTo(&element->positionDelta, &verticalPositionDelta);
        }
        Vec3_AddTo(&element->localPosition, &element->positionDelta);
        Vec3_AddTo(&element->positionDeltaStep, &element->positionDeltaStepChange);
        Vec3_AddTo(&element->baseRotation, &element->rotationStep);
        r8++;
        element->baseRotation.x = (u16)element->baseRotation.x;
        element->baseRotation.y = (u16)element->baseRotation.y;
        element->baseRotation.z = (u16)element->baseRotation.z;
cond:
    if (r8 < integrationCount) goto body;
    if (element->refreshTransformSnapshot) {
        transform = EfxTransform_Find(node->compoundKey, element->transformResourceId);
        if (transform != 0) {
            MI_CpuCopy8(&transform->scaledMatrix, element->transformMatrices, 0x30);
            MI_CpuCopy8(&transform->unscaledMatrix, &element->transformMatrices[1], 0x40);
        }
    }
    if (element->trackSourceElement) {
        EfxNode *sourceNode = EfxNode_Find(element->sourceNodeKey, element->sourceNodeCommandEntryId, element->sourceNodeResourceId);
        if (sourceNode != 0) {
            if (EfxNode_ContainsElement(sourceNode, element->sourceElement) == 1) {
                element->transformMatrices[0].rows[3] = element->sourceElement->currentPosition;
                element->transformMatrices[1].rows[3] = element->sourceElement->currentPosition;
            }
        }
    }
    if (element->elementResource->kind == 0) {
        EfxElement_UpdatePositionHistory(element);
        EfxNode_ProcessActivationSlots(2, element);
    }
    return integrationCount;
}
