#include "efx_transform_attachment.h"
#pragma opt_propagation off

#include "efx_node.h"

extern void EfxElement_UpdateByKind(EfxElement *, EfxNode *, s32);
extern u32 EfxNode_GetSourceTransformId(EfxNode *);
extern void Mtx_SetCurrent(void *);
extern void Mtx_TransformPoint(void *, void *);
extern void Vec3_SubtractInPlace(void *, void *);
extern float _fflt(s32);
extern s32 Curve_EvaluateLinearIntegerChannel(EfxCurve *, s32);
extern void EfxNode_EmitElement(EfxNode *, s32, EfxElement *);

u32 EfxNode_Update(EfxNode *node, s32 increment)
{
    EfxElement *element;
    EfxElement *nextElement;
    EfxElementVec4 evaluatedVector;
    EfxElementVec4 vectorDifference;
    EfxElement *nullSourceElement; s32 emissionLoopIndex, base;
    u32 transformResourceId;
    u8 transformBindingMode;
    EfxElement *sourceElement;

    if (node->nodeResource == 0) return 0;
    element = node->activeHead;
    if (element == 0) goto after;
    goto cond;
body:
    nextElement = element->next;
    EfxElement_UpdateByKind(element, node, increment);
    element = nextElement;
cond:
    if (element != 0) goto body;
after:
    if (node->suppressNewEmission != 0) { u32 hasActiveElements; hasActiveElements = node->activeHead == 0 ? 0 : (hasActiveElements = 0, 1); return hasActiveElements; }
    if (node->emissionLifetimeTicks != 0 && node->emissionAccumulatorFx12 >= (node->emissionLifetimeTicks << 12)) { u32 hasActiveElements; hasActiveElements = node->activeHead == 0 ? 0 : (hasActiveElements = 0, 1); return hasActiveElements; }
    node->emissionAccumulatorFx12 += increment;
    if (node->emissionAccumulatorFx12 & 0x80000000) {
        node->emissionAccumulatorFx12 = increment;
        node->emissionCheckAccumulatorFx12 = 0;
    }
    increment = node->emissionAccumulatorFx12 >> 12;
    node->wholeEmissionAccumulator = increment;
    if (node->nodeResource->basisMode == 3 || node->nodeResource->rotationMode == 2) {
        evaluatedVector = Curve_EvaluateVector(&node->nodeResource->emissionPosition, node->wholeEmissionAccumulator);
        transformBindingMode = node->nodeResource->transformBindingMode;
        switch (transformBindingMode) {
        case 2:
        case 5:
            transformResourceId = node->nodeResource->transformResourceId;
        chk:
            if (transformResourceId != 0) {
                EfxTransformAttachmentState *attachmentTransform = EfxTransform_Find(node->compoundKey, transformResourceId);
                if (attachmentTransform != 0) {
                    Mtx_SetCurrent(&attachmentTransform->scaledMatrix);
                    Mtx_TransformPoint(&evaluatedVector, &evaluatedVector);
                }
            }
            break;
        case 7:
            transformResourceId = EfxNode_GetSourceTransformId(node);
            goto chk;
        default:
            break;
        }
        if (node->wholeEmissionAccumulator != 0) {
            *(s64 *)&vectorDifference = *(s64 *)&evaluatedVector;
            Vec3_SubtractInPlace(&vectorDifference, &node->previousEmissionPositionSample);
            if (0.0f != _fflt(vectorDifference.x) || 0.0f != _fflt(vectorDifference.y) || 0.0f != _fflt(vectorDifference.z)) {
                *(s64 *)&node->emissionDirection = *(s64 *)&vectorDifference;
                *(s64 *)&node->previousEmissionPositionSample = *(s64 *)&evaluatedVector;
            }
        } else {
            sourceElement = node->sourceElement;
            if (sourceElement != 0) {
                *(s64 *)&vectorDifference = *(s64 *)&sourceElement->currentPosition;
                Vec3_SubtractInPlace(&vectorDifference, &node->sourceElement->previousPosition);
                *(s64 *)&node->emissionDirection = *(s64 *)&vectorDifference;
            } else {
                node->emissionDirection.x = 0;
                node->emissionDirection.y = 0;
            }
            node->previousEmissionPositionSample = evaluatedVector;
            node->basisReference.x = 0;
            node->basisReference.y = 0x1000;
            node->basisReference.z = 0;
        }
    }
    if (node->sourceElement != 0) { u32 hasActiveElements; hasActiveElements = node->activeHead == 0 ? 0 : (hasActiveElements = 0, 1); return hasActiveElements; }
    base = node->emissionAccumulatorFx12;
    if (Curve_EvaluateLinearIntegerChannel(&node->nodeResource->emissionInterval, increment) > (base - node->emissionCheckAccumulatorFx12) >> 12) return 1;
    node->emissionCheckAccumulatorFx12 = base;
    base = Curve_EvaluateLinearIntegerChannel(&node->nodeResource->emissionCount, increment);
    emissionLoopIndex = 0;
    nullSourceElement = 0;
    goto c2;
b2:
    EfxNode_EmitElement(node, node->emissionAccumulatorFx12, nullSourceElement);
    emissionLoopIndex++;
c2:
    if (emissionLoopIndex < base) goto b2;
    return 1;
}
