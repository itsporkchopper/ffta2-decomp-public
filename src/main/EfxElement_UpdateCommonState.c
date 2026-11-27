#include "types.h"
typedef struct { s32 x, y, z, w; } V4;
typedef struct { u8 pad0[0x40]; u16 evaluationModulus; u8 pad1[2]; u8 elementKind; u8 pad2[2]; u8 wrapEvaluationIndex; } EfxElementEvaluationResourceView;
typedef struct { u8 pad[0x10]; EfxElementEvaluationResourceView *compoundKey; } EfxElementUpdateNodeKeyView;
typedef struct {
    u8 b0; u8 f0 : 1; u8 refreshTransformSnapshot : 1; u8 trackSourceElementPosition : 1; u8 pad0[0x10 - 2]; EfxElementEvaluationResourceView *elementResource; u8 pad0b[0x1c - 0x14]; u32 initialContextCounter;
    s32 accumulator, wholeAccumulator, evaluationIndex, evaluationUpdateCount, evaluationLifetimeLimit, f34, f38, f3c;
    V4 localPosition; u8 pad1[0x90 - 0x50]; V4 positionDelta, positionDeltaStep, positionDeltaStepChange, baseRotation, rotationStep;
    u8 pad2[0x130 - 0xe0]; u8 primaryTransformMatrixPrefix[0x30]; V4 primaryTransformTranslationRow; V4 secondaryTransformMatrix[4];
    u8 pad3[0x1d8 - 0x1b0 - 0x10 + 0x10]; s32 f1d8, f1dc, f1e0; u16 transformResourceId; u8 pad4[0x1ec - 0x1e6];
    u8 *sourceElement; void *sourceNodeKey; u16 sourceNodeResourceId; u16 sourceNodeCommandEntryId;
} EfxElementCommonUpdateView;
extern u32 *gEfxCurrentNodeContext;
extern void EfxNode_ProcessActivationSlots(s32 activationMode, void *elementState);
extern void EfxElement_Release(void *element, void *node);
extern s32 FX_ModS32(s32 dividend, u32 divisor);
extern s32 Curve_EvaluateChannel(void *channel, s32 evaluationIndex);
extern s32 FX_Div(s32 numerator, s32 denominator);
extern void Vec3_AddTo(V4 *destination, V4 *addend);
extern void Vec3_MultiplyFx32InPlace(V4 *vector, s32 factorFx12);
extern void Vec3_DivideFx32InPlace(V4 *vector, s32 divisorFx12);
extern void EfxElement_UpdatePositionHistory(void *element);
extern u8 *EfxTransform_Find(void *compoundKey, u32 resourceId);
extern void MI_CpuCopy8(void *source, void *destination, u32 byteCount);
extern u8 *EfxNode_Find(void *compoundKey, s32 commandEntryId, s32 resourceId);
extern s32 EfxNode_ContainsElement(void *node, void *targetElement);

s32 EfxElement_UpdateCommonState(EfxElementCommonUpdateView *element, EfxElementUpdateNodeKeyView *node, s32 evaluationIncrementFx12)
{
    s32 m7, r4, r8, integrationCount, r10, fv, t;
    u8 *transform;
    V4 verticalPositionDelta;
    EfxElementEvaluationResourceView *elementResource;
    if (element->initialContextCounter == *gEfxCurrentNodeContext) return 0;
    element->accumulator += evaluationIncrementFx12;
    if (element->accumulator & 0x80000000) {
        element->accumulator = evaluationIncrementFx12;
        element->evaluationIndex = 0;
    }
    if (element->evaluationLifetimeLimit != 0 && element->accumulator > (element->evaluationLifetimeLimit << 12)) {
        EfxNode_ProcessActivationSlots(3, element);
        EfxElement_Release(element, node);
        return 0;
    }
    integrationCount = (element->accumulator >> 12) - element->evaluationIndex;
    if (integrationCount <= 0) return 0;
    element->evaluationUpdateCount++;
    element->wholeAccumulator = element->accumulator >> 12;
    elementResource = element->elementResource;
    if (elementResource->wrapEvaluationIndex != 0 && elementResource->evaluationModulus != 0) {
        element->evaluationIndex = FX_ModS32(element->wholeAccumulator, elementResource->evaluationModulus);
    } else {
        element->evaluationIndex = element->wholeAccumulator;
    }
    if (element->elementResource->elementKind >= 0xa0) return integrationCount;
    m7 = element->f34 * Curve_EvaluateChannel(element->elementResource, element->evaluationIndex);
    r4 = m7 >> 12;
    r8 = element->f3c + Curve_EvaluateChannel((u8 *)element->elementResource + 0x20, element->evaluationIndex);
    fv = element->f38 + Curve_EvaluateChannel((u8 *)element->elementResource + 0x10, element->evaluationIndex);
    element->f1d8 = r4;
    element->f1e0 = r8;
    element->f1dc = fv;
    verticalPositionDelta.x = 0;
    r10 = (m7 >> 12) - r8;
    verticalPositionDelta.y = FX_Div(fv, -0xa000);
    r8 = 0;
    verticalPositionDelta.z = r8;
    goto cond;
body:
        if (r4 == 0) {
            Vec3_AddTo(&element->positionDelta, &element->positionDeltaStep);
        } else {
            Vec3_MultiplyFx32InPlace(&element->positionDelta, r10);
            Vec3_AddTo(&element->positionDelta, &element->positionDeltaStep);
            Vec3_DivideFx32InPlace(&element->positionDelta, r4);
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
            MI_CpuCopy8(transform, element->primaryTransformMatrixPrefix, 0x30);
            MI_CpuCopy8(transform + 0x40, element->secondaryTransformMatrix, 0x40);
        }
    }
    if (element->trackSourceElementPosition) {
        u8 *sourceNode = EfxNode_Find(element->sourceNodeKey, element->sourceNodeCommandEntryId, element->sourceNodeResourceId);
        if (sourceNode != 0) {
            if (EfxNode_ContainsElement(sourceNode, element->sourceElement) == 1) {
                element->primaryTransformTranslationRow = *(V4 *)(element->sourceElement + 0x50);
                element->secondaryTransformMatrix[3] = *(V4 *)(element->sourceElement + 0x50);
            }
        }
    }
    if (element->elementResource->elementKind == 0) {
        EfxElement_UpdatePositionHistory(element);
        EfxNode_ProcessActivationSlots(2, element);
    }
    return integrationCount;
}
