#include "types.h"

typedef struct EfxEmissionVectorCarrier { u32 x, y, z, d; } EfxEmissionVectorCarrier;
typedef struct EfxEmissionNodeResourceAccessView {
    u8 pad0[0x30]; u8 p30[0x10]; u8 p40[0x10]; u8 p50[0x10];
    u8 pad1[0xd8 - 0x60]; u8 positionDeltaStepCurve[0x34]; u8 positionDeltaStepChangeCurve[0x34]; u8 baseRotationCurve[0x34]; u8 rotationStepCurve[0x34]; u8 baseScaleCurve[0x34]; u8 p1dc[0x88];
    u8 activeInsertionMode : 2;
    u8 h264 : 2;
    u8 x264 : 2;
    u8 g264 : 2;
    u8 pad2[0x276 - 0x265]; u8 useEmissionIndexRotationOffset : 1;
} EfxEmissionNodeResourceAccessView;
typedef struct EfxEmissionElementLinkView { u8 pad[0x14]; struct EfxEmissionElementLinkView *previousElement; struct EfxEmissionElementLinkView *nextElement; } EfxEmissionElementLinkView;
typedef struct EfxEmissionNodeAccessView {
    u8 pad0[0x18]; s32 emittedElementCount; u8 pad1[0x24 - 0x1c]; s32 wholeAccumulator; u8 pad2[0x8c - 0x28];
    EfxEmissionVectorCarrier positionDeltaStep, positionDeltaStepChange, baseRotation, rotationStep, baseScale; s32 colorModulationRgba, fe0, fe4, fe8; EfxEmissionNodeResourceAccessView *nodeResource; u8 pad3[0xf8 - 0xf0];
    EfxEmissionElementLinkView *activeHead; EfxEmissionElementLinkView *freeHead; EfxEmissionElementLinkView *activeTail; u8 pad4[0x11c - 0x104]; EfxEmissionVectorCarrier emissionDirection;
} EfxEmissionNodeAccessView;
typedef struct EfxEmissionSourcePositionAccessView { u8 pad0[0x24]; s32 wholeAccumulator; u8 pad1[0x50 - 0x28]; EfxEmissionVectorCarrier currentPosition; u8 previousPosition[0x10]; } EfxEmissionSourcePositionAccessView;

extern void Vec3_SubtractInPlace(EfxEmissionVectorCarrier *vectorInOut, u8 *subtrahend);
extern s32 Rand_NextBelowForEffects(s32 exclusiveUpperBound);
extern s32 Curve_EvaluateChannel(u8 *channelDescriptor, s32 evaluationIndex);
extern void Curve_EvaluateVector(EfxEmissionVectorCarrier *vectorOut, u8 *vectorCurveDescriptor, s32 evaluationIndex);
extern void Vec3_MultiplyIntegerInPlace(EfxEmissionVectorCarrier *vectorInOut, s32 integerMultiplier);
extern void Vec3_AddTo(EfxEmissionVectorCarrier *vectorInOut, EfxEmissionVectorCarrier *addend);
extern s32 Curve_EvaluateColorChannels(u8 *colorCurveGroup, s32 evaluationIndex);
extern void EfxNode_EvaluateEmissionState(EfxEmissionNodeAccessView *node, s32 emissionInputFx12, EfxEmissionSourcePositionAccessView *sourceElement);
extern void EfxNode_ApplySourceElementState(EfxEmissionNodeAccessView *node, EfxEmissionSourcePositionAccessView *sourceElement);
extern void EfxElement_InitializeByKind(EfxEmissionElementLinkView *element, EfxEmissionNodeAccessView *nodeContext, s32 emissionInputFx12);

void EfxNode_EmitElement(EfxEmissionNodeAccessView *node, s32 emissionInputFx12, EfxEmissionSourcePositionAccessView *sourceElement)
{
    EfxEmissionElementLinkView *element;
    s32 wholeEmissionInput;
    EfxEmissionNodeResourceAccessView *nodeResource = node->nodeResource;
    s32 packedColorSample;
    EfxEmissionVectorCarrier indexedRotationOffset, positionDeltaStepSample, positionDeltaStepChangeSample, baseRotationSample, rotationStepSample, baseScaleSample;
    volatile s32 volatileColorSample;

    if (nodeResource == 0 || node->freeHead == 0) return;
    if (nodeResource->g264 == 3 || nodeResource->h264 == 2) {
        if (sourceElement != 0) {
            if (sourceElement->wholeAccumulator == 0) return;
            node->emissionDirection = sourceElement->currentPosition;
            Vec3_SubtractInPlace(&node->emissionDirection, sourceElement->previousPosition);
        } else {
            if (node->wholeAccumulator == 0) return;
        }
    }
    EfxNode_EvaluateEmissionState(node, emissionInputFx12, sourceElement);
    node->emittedElementCount++;
    element = node->freeHead;
    {
        EfxEmissionElementLinkView *nextFreeElement = element->nextElement;
        if (nextFreeElement != 0) nextFreeElement->previousElement = 0;
        node->freeHead = nextFreeElement;
    }
    if (node->nodeResource->activeInsertionMode == 2 && Rand_NextBelowForEffects(2) == 0) {
        if (node->activeTail != 0) node->activeTail->nextElement = element;
        element->previousElement = node->activeTail;
        element->nextElement = 0;
        node->activeTail = element;
        if (node->activeHead == 0) node->activeHead = element;
    } else {
        if (node->activeHead != 0) node->activeHead->previousElement = element;
        element->previousElement = 0;
        element->nextElement = node->activeHead;
        node->activeHead = element;
        if (node->activeTail == 0) node->activeTail = element;
    }
    wholeEmissionInput = emissionInputFx12 >> 12;
    node->fe0 = Curve_EvaluateChannel(nodeResource->p30, wholeEmissionInput);
    node->fe4 = Curve_EvaluateChannel(nodeResource->p40, wholeEmissionInput);
    node->fe8 = Curve_EvaluateChannel(nodeResource->p50, wholeEmissionInput);
    Curve_EvaluateVector(&positionDeltaStepSample, nodeResource->positionDeltaStepCurve, wholeEmissionInput);
    node->positionDeltaStep = positionDeltaStepSample;
    Curve_EvaluateVector(&positionDeltaStepChangeSample, nodeResource->positionDeltaStepChangeCurve, wholeEmissionInput);
    node->positionDeltaStepChange = positionDeltaStepChangeSample;
    Curve_EvaluateVector(&baseRotationSample, nodeResource->baseRotationCurve, wholeEmissionInput);
    node->baseRotation = baseRotationSample;
    if (nodeResource->useEmissionIndexRotationOffset) {
        Curve_EvaluateVector(&indexedRotationOffset, nodeResource->rotationStepCurve, wholeEmissionInput);
        Vec3_MultiplyIntegerInPlace(&indexedRotationOffset, node->emittedElementCount - 1);
        Vec3_AddTo(&node->baseRotation, &indexedRotationOffset);
        node->rotationStep.x = 0;
        node->rotationStep.y = 0;
        node->rotationStep.z = 0;
    } else {
        Curve_EvaluateVector(&rotationStepSample, nodeResource->rotationStepCurve, wholeEmissionInput);
        node->rotationStep = rotationStepSample;
    }
    Curve_EvaluateVector(&baseScaleSample, nodeResource->baseScaleCurve, wholeEmissionInput);
    node->baseScale = baseScaleSample;
    packedColorSample = Curve_EvaluateColorChannels(nodeResource->p1dc, wholeEmissionInput);
    volatileColorSample = packedColorSample;
    node->colorModulationRgba = packedColorSample;
    if (sourceElement != 0) EfxNode_ApplySourceElementState(node, sourceElement);
    EfxElement_InitializeByKind(element, node, emissionInputFx12);
}
