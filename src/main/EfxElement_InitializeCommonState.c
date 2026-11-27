#include "types.h"
typedef struct { u32 a, b, c, d; } V4;
typedef struct { u8 pad0[0x20]; u8 sub[0x203]; u8 transformBindingMode; u8 pad1[2]; u16 transformResourceId; } EfxElementNodeResourceView;
typedef struct { u8 pad0[0x44]; u8 elementKind; u8 pad1[4]; u8 b49 : 1; u8 inheritNodeColorModulation : 1; u8 pad2[1]; u8 b4b_0 : 1; u8 b4b_1 : 1; u8 b4b_2 : 1; u8 createElementKeyedTransform : 1; } EfxElementResourceFlagsView;
typedef struct { u8 pad0[0xe]; u8 be; u8 resourceId; u32 compoundKey; } EfxElementSourceNodeIdentityView;
typedef struct { u8 pad0[4]; EfxElementSourceNodeIdentityView *node; u8 pad1[0x50 - 8]; V4 currentPosition; } EfxElementSourcePositionView;
typedef struct EfxElementEmissionNodeView {
    u8 pad0[0x10]; u8 *compoundKey; u8 pad1[0x6c - 0x14]; V4 emissionPosition; V4 positionDelta, positionDeltaStep, positionDeltaStepChange, baseRotation, rotationStep, baseScale;
    u32 colorModulationRgba, fe0, fe4, fe8; EfxElementNodeResourceView *nodeResource; u32 elementResource; u8 pad2[0x104 - 0xf4]; EfxElementSourcePositionView *sourceElement;
} EfxElementEmissionNodeView;
typedef struct { u8 pad[0xc]; EfxElementNodeResourceView *nodeResource; } EfxElementSourceResourceView;
typedef struct EfxElementCommonStateView {
    u8 elementKind; u8 fl1; u16 h2; EfxElementEmissionNodeView *node; u8 *transformMatrix; EfxElementNodeResourceView *nodeResource; EfxElementResourceFlagsView *elementResource; u8 pad0[0x1c - 0x14]; u32 initialContextCounter;
    u32 evaluationAccumulatorFx12, wholeEvaluationAccumulator, evaluationIndex, evaluationUpdateCount, evaluationLifetimeLimit, f34, f38, f3c;
    V4 localPosition, currentPosition, previousPosition; u8 pad1[0x90 - 0x70]; V4 positionDelta, positionDeltaStep, positionDeltaStepChange, baseRotation, rotationStep, baseScale, rotation, scale;
    u8 pad2[0x120 - 0x110]; u32 f120, f124, f128; u8 pad3[0x130 - 0x12c];
    u8 b130[0x30]; V4 primaryTransformTranslationRow, v170, v180, v190, secondaryTransformTranslationRow;
    s32 activationMarks[8]; u32 colorModulationRgba; u32 f1d4; u32 f1d8, f1dc, f1e0; u16 transformResourceId; u16 pad_e6; u32 initialNodeCompoundKey;
    EfxElementEmissionNodeView *sourceElement; u8 *sourceNodeKey; u16 sourceNodeResourceId, h1f6;
} EfxElementCommonStateView;
extern void EfxTransform_Create(u16 h, s32 z, EfxElementCommonStateView *o, s32 x, s32 a, s32 b);
extern u8 *EfxTransform_Find(void *h, u32 id);
extern void Mtx_SetCurrent(void *a);
extern void Mtx_TransformPoint(V4 *a, V4 *b);
extern void MI_CpuCopy8(void *a, void *b, u32 n);
extern s32 EfxNode_GetSourceTransformId(EfxElementEmissionNodeView *s);
extern void MTX_Identity44_(void *a);
extern s32 Curve_EvaluateLinearIntegerChannel(void *a, s32 t);
extern void Color_ModulateRgbaArray(void *a, void *b, void *c, s32 d);
extern void EfxNode_ProcessActivationSlots(s32 a, void *o);
extern struct { u8 pad[0xc]; s8 b0c; } *gEfxCurrentCommandContext;
extern struct { u8 pad[0x34]; u32 f34; } data_0212876c;
extern u8 gEfxInstanceColorModulationSnapshot[];
extern u32 *gEfxCurrentNodeContext;
extern struct { u8 pad[0x10]; u32 f10; } *gEfxCurrentNode;

s32 EfxElement_InitializeCommonState(EfxElementCommonStateView *element, EfxElementEmissionNodeView *node, s32 emissionInputFx12)
{
    EfxElementNodeResourceView *nodeResource;
    u8 *resolvedTransform;
    EfxElementEmissionNodeView *sourceElementState;
    u32 zero;
    s32 activationSlotIndex;
    u32 v;
    nodeResource = node->nodeResource;
    element->nodeResource = nodeResource;
    if (nodeResource == 0) return 0;
    element->elementResource = (EfxElementResourceFlagsView *)node->elementResource;
    if (element->elementResource == 0) return 0;
    element->node = node;
    zero = 0;
    element->transformMatrix = (u8 *)zero;
    element->fl1 &= ~2;
    element->fl1 &= ~4;
    element->localPosition = node->emissionPosition;
    element->positionDelta = node->positionDelta;
    switch (nodeResource->transformBindingMode) {
    case 2:
        if (element->elementResource->createElementKeyedTransform) {
            EfxTransform_Create(element->nodeResource->transformResourceId, 0, element, gEfxCurrentCommandContext->b0c, 0, 0);
            element->transformMatrix = EfxTransform_Find((void *)(u16)(u32)element, element->nodeResource->transformResourceId);
        } else {
            element->transformMatrix = EfxTransform_Find(node->compoundKey, element->nodeResource->transformResourceId);
        }
        if (element->transformMatrix != 0) {
            Mtx_SetCurrent(element->transformMatrix);
            Mtx_TransformPoint(&element->localPosition, &element->currentPosition);
        }
        break;
    case 6:
        resolvedTransform = EfxTransform_Find(node->compoundKey, element->nodeResource->transformResourceId);
        element->transformMatrix = resolvedTransform;
        if (resolvedTransform != 0) {
            MI_CpuCopy8(resolvedTransform, element->b130, 0x80);
            element->transformMatrix = element->b130;
            Mtx_SetCurrent(element->transformMatrix);
            Mtx_TransformPoint(&element->localPosition, &element->currentPosition);
        }
        break;
    case 7:
        element->transformResourceId = EfxNode_GetSourceTransformId(node);
        if (element->transformResourceId != 0) {
            resolvedTransform = EfxTransform_Find(node->compoundKey, element->transformResourceId);
            element->transformMatrix = resolvedTransform;
            if (resolvedTransform != 0) {
                Mtx_SetCurrent(resolvedTransform);
                Mtx_TransformPoint(&element->localPosition, &element->currentPosition);
                if (((EfxElementSourceResourceView *)node->sourceElement)->nodeResource->transformBindingMode == 9) {
                    MI_CpuCopy8(element->transformMatrix, element->b130, 0x80);
                    element->transformMatrix = element->b130;
                    element->fl1 |= 2;
                }
            }
        }
        break;
    case 9:
        element->transformResourceId = element->nodeResource->transformResourceId;
        resolvedTransform = EfxTransform_Find(node->compoundKey, element->transformResourceId);
        element->transformMatrix = resolvedTransform;
        if (resolvedTransform != 0) {
            MI_CpuCopy8(resolvedTransform, element->b130, 0x80);
            element->transformMatrix = element->b130;
            element->fl1 |= 2;
        }
        break;
    case 10:
        sourceElementState = (EfxElementEmissionNodeView *)node->sourceElement;
        if (sourceElementState == 0) {
            element->transformMatrix = 0;
        } else {
            EfxElementSourcePositionView *sourceElement = (EfxElementSourcePositionView *)sourceElementState;
            element->sourceElement = sourceElementState;
            element->sourceNodeKey = (u8 *)sourceElement->node->compoundKey;
            element->sourceNodeResourceId = sourceElement->node->resourceId;
            element->h1f6 = sourceElement->node->be;
            element->transformMatrix = element->b130;
            MTX_Identity44_(element->b130);
            element->primaryTransformTranslationRow = sourceElement->currentPosition;
            MTX_Identity44_(&element->v170);
            element->secondaryTransformTranslationRow = sourceElement->currentPosition;
            element->fl1 |= 4;
        }
        break;
    default:
        element->transformMatrix = 0;
        element->currentPosition = element->localPosition;
        break;
    }
    element->previousPosition = element->currentPosition;
    element->evaluationLifetimeLimit = Curve_EvaluateLinearIntegerChannel(nodeResource->sub, emissionInputFx12);
    element->f34 = node->fe0;
    element->f38 = node->fe4;
    element->f3c = node->fe8;
    element->positionDeltaStep = node->positionDeltaStep;
    element->positionDeltaStepChange = node->positionDeltaStepChange;
    element->baseRotation = node->baseRotation;
    element->rotationStep = node->rotationStep;
    element->baseScale = node->baseScale;
    if (element->elementResource->inheritNodeColorModulation) element->colorModulationRgba = node->colorModulationRgba; else element->colorModulationRgba = 0x10101010;
    if (data_0212876c.f34 != 0x10101010) {
        Color_ModulateRgbaArray(&element->colorModulationRgba, gEfxInstanceColorModulationSnapshot, &element->colorModulationRgba, 1);
    }
    element->rotation = element->baseRotation;
    element->scale = element->baseScale;
    element->evaluationIndex = 0;
    element->evaluationAccumulatorFx12 = 0;
    element->wholeEvaluationAccumulator = 0;
    element->elementKind = element->elementResource->elementKind;
    activationSlotIndex = 0;
    goto cond;
body:
    element->activationMarks[activationSlotIndex] = -1;
    activationSlotIndex++;
cond:
    if (activationSlotIndex < 8) goto body;
    element->evaluationUpdateCount = 0;
    element->h2 = 0;
    element->fl1 &= ~1;
    element->f120 = 0;
    element->f124 = 0x1000;
    element->f128 = 0;
    element->initialContextCounter = *gEfxCurrentNodeContext;
    element->f1d8 = element->f34;
    element->f1e0 = element->f3c;
    element->f1dc = element->f38;
    if (element->elementResource->elementKind == 0) EfxNode_ProcessActivationSlots(1, element);
    element->initialNodeCompoundKey = gEfxCurrentNode->f10;
    return 1;
}
