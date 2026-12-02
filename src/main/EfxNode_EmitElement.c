#include "types.h"

#include "efx_node.h"

extern void Vec3_SubtractInPlace(EfxElementVec4 *vectorInOut, EfxElementVec4 *subtrahend);
extern s32 Rand_NextBelowForEffects(s32 exclusiveUpperBound);
extern s32 Curve_EvaluateChannel(void *channelDescriptor, s32 evaluationIndex);
extern void Vec3_MultiplyIntegerInPlace(EfxElementVec4 *vectorInOut, s32 integerMultiplier);
extern void Vec3_AddTo(EfxElementVec4 *vectorInOut, EfxElementVec4 *addend);
extern s32 Curve_EvaluateColorChannels(void *colorCurveGroup, s32 evaluationIndex);
extern void EfxNode_EvaluateEmissionState(EfxNode *node, s32 emissionInputFx12, EfxElement *sourceElement);
extern void EfxNode_ApplySourceElementState(EfxNode *node, EfxElement *sourceElement);
extern void EfxElement_InitializeByKind(EfxElement *element, EfxNode *nodeContext, s32 emissionInputFx12);

void EfxNode_EmitElement(EfxNode *node, s32 emissionInputFx12, EfxElement *sourceElement)
{
    EfxElement *element;
    s32 wholeEmissionInput;
    EfxNodeResource *nodeResource = node->nodeResource;
    s32 packedColorSample;
    EfxElementVec4 indexedRotationOffset, positionDeltaStepSample, positionDeltaStepChangeSample, baseRotationSample, rotationStepSample, baseScaleSample;
    volatile s32 volatileColorSample;

    if (nodeResource == 0 || node->freeHead == 0) return;
    if (nodeResource->basisMode == 3 || nodeResource->rotationMode == 2) {
        if (sourceElement != 0) {
            if (sourceElement->wholeEvaluationAccumulator == 0) return;
            node->emissionDirection = sourceElement->currentPosition;
            Vec3_SubtractInPlace(&node->emissionDirection, &sourceElement->previousPosition);
        } else {
            if (node->wholeEmissionAccumulator == 0) return;
        }
    }
    EfxNode_EvaluateEmissionState(node, emissionInputFx12, sourceElement);
    node->emittedElementCount++;
    element = node->freeHead;
    {
        EfxElement *nextFreeElement = element->next;
        if (nextFreeElement != 0) nextFreeElement->prev = 0;
        node->freeHead = nextFreeElement;
    }
    if (node->nodeResource->elementOrderMode == 2 && Rand_NextBelowForEffects(2) == 0) {
        if (node->activeTail != 0) node->activeTail->next = element;
        element->prev = node->activeTail;
        element->next = 0;
        node->activeTail = element;
        if (node->activeHead == 0) node->activeHead = element;
    } else {
        if (node->activeHead != 0) node->activeHead->prev = element;
        element->prev = 0;
        element->next = node->activeHead;
        node->activeHead = element;
        if (node->activeTail == 0) node->activeTail = element;
    }
    wholeEmissionInput = emissionInputFx12 >> 12;
    node->motionValue0 = Curve_EvaluateChannel(&nodeResource->elementMotionValue0, wholeEmissionInput);
    node->motionValue1 = Curve_EvaluateChannel(&nodeResource->elementMotionValue1, wholeEmissionInput);
    node->motionValue2 = Curve_EvaluateChannel(&nodeResource->elementMotionValue2, wholeEmissionInput);
    positionDeltaStepSample = Curve_EvaluateVector(&nodeResource->positionDeltaStep, wholeEmissionInput);
    node->positionDeltaStep = positionDeltaStepSample;
    positionDeltaStepChangeSample = Curve_EvaluateVector(&nodeResource->positionDeltaStepChange, wholeEmissionInput);
    node->positionDeltaStepChange = positionDeltaStepChangeSample;
    baseRotationSample = Curve_EvaluateVector(&nodeResource->baseRotation, wholeEmissionInput);
    node->baseRotation = baseRotationSample;
    if (nodeResource->rotationStepByEmissionIndex) {
        indexedRotationOffset = Curve_EvaluateVector(&nodeResource->rotationStep, wholeEmissionInput);
        Vec3_MultiplyIntegerInPlace(&indexedRotationOffset, node->emittedElementCount - 1);
        Vec3_AddTo(&node->baseRotation, &indexedRotationOffset);
        node->rotationStep.x = 0;
        node->rotationStep.y = 0;
        node->rotationStep.z = 0;
    } else {
        rotationStepSample = Curve_EvaluateVector(&nodeResource->rotationStep, wholeEmissionInput);
        node->rotationStep = rotationStepSample;
    }
    baseScaleSample = Curve_EvaluateVector(&nodeResource->baseScale, wholeEmissionInput);
    node->baseScale = baseScaleSample;
    packedColorSample = Curve_EvaluateColorChannels(&nodeResource->colorModulation, wholeEmissionInput);
    volatileColorSample = packedColorSample;
    node->colorModulation.rgba = packedColorSample;
    if (sourceElement != 0) EfxNode_ApplySourceElementState(node, sourceElement);
    EfxElement_InitializeByKind(element, node, emissionInputFx12);
}
