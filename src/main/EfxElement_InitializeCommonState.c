#include "efx_transform_attachment.h"
#include "efx_node.h"
#include "efx_sequence_state.h"
extern void Mtx_SetCurrent(void *matrix);
extern void Mtx_TransformPoint(EfxElementVec4 *sourcePoint, EfxElementVec4 *pointOut);
extern void MI_CpuCopy8(void *source, void *destination, u32 byteCount);
extern u32 EfxNode_GetSourceTransformId(EfxNode *node);
extern void MTX_Identity44_(void *matrixOut);
extern s32 Curve_EvaluateLinearIntegerChannel(void *channel, s32 evaluationInput);
extern void Color_ModulateRgbaArray(void *rgbaSource, void *rgbaMultiplier, void *rgbaOut, s32 colorCount);
extern struct { u8 pad[0x34]; u32 instanceColorModulationRgba; } gEfxContextInstanceByte3Copy;
extern u8 gEfxInstanceColorModulationSnapshot[];

s32 EfxElement_InitializeCommonState(EfxElement *element, EfxNode *node, s32 emissionInputFx12)
{
    EfxNodeResource *nodeResource;
    EfxTransformAttachmentState *resolvedTransform;
    EfxElement *sourceElementState;
    u32 zero;
    s32 activationSlotIndex;
    u32 v;
    nodeResource = node->nodeResource;
    element->nodeResource = (u8 *)nodeResource;
    if (nodeResource == 0) return 0;
    element->elementResource = node->elementResource;
    if (element->elementResource == 0) return 0;
    element->node = node;
    zero = 0;
    element->transformMatrix = (u8 *)zero;
    element->flags &= ~EFX_ELEMENT_FLAG_REFRESH_TRANSFORM_SNAPSHOT;
    element->flags &= ~EFX_ELEMENT_FLAG_TRACK_SOURCE_ELEMENT;
    element->localPosition = node->emissionPosition;
    element->positionDelta = node->positionDelta;
    switch (nodeResource->transformBindingMode) {
    case 2:
        if (element->elementResource->createKeyedTransform) {
            EfxTransform_Create(((EfxNodeResource *)element->nodeResource)->transformResourceId, 0, (u32)element, gEfxCurrentCommandContext->attachmentContextIndex, 0, 0);
            element->transformMatrix = (u8 *)EfxTransform_Find((u16)(u32)element, ((EfxNodeResource *)element->nodeResource)->transformResourceId);
        } else {
            element->transformMatrix = (u8 *)EfxTransform_Find(node->compoundKey, ((EfxNodeResource *)element->nodeResource)->transformResourceId);
        }
        if (element->transformMatrix != 0) {
            Mtx_SetCurrent(element->transformMatrix);
            Mtx_TransformPoint(&element->localPosition, &element->currentPosition);
        }
        break;
    case 6:
        resolvedTransform = EfxTransform_Find(node->compoundKey, ((EfxNodeResource *)element->nodeResource)->transformResourceId);
        element->transformMatrix = (u8 *)resolvedTransform;
        if (resolvedTransform != 0) {
            MI_CpuCopy8(resolvedTransform, element->transformMatrices, 0x80);
            element->transformMatrix = (u8 *)element->transformMatrices;
            Mtx_SetCurrent(element->transformMatrix);
            Mtx_TransformPoint(&element->localPosition, &element->currentPosition);
        }
        break;
    case 7:
        element->transformResourceId = EfxNode_GetSourceTransformId(node);
        if (element->transformResourceId != 0) {
            resolvedTransform = EfxTransform_Find(node->compoundKey, element->transformResourceId);
            element->transformMatrix = (u8 *)resolvedTransform;
            if (resolvedTransform != 0) {
                Mtx_SetCurrent(&resolvedTransform->scaledMatrix);
                Mtx_TransformPoint(&element->localPosition, &element->currentPosition);
                if (((EfxNodeResource *)node->sourceElement->nodeResource)->transformBindingMode == 9) {
                    MI_CpuCopy8(element->transformMatrix, element->transformMatrices, 0x80);
                    element->transformMatrix = (u8 *)element->transformMatrices;
                    element->flags |= EFX_ELEMENT_FLAG_REFRESH_TRANSFORM_SNAPSHOT;
                }
            }
        }
        break;
    case 9:
        element->transformResourceId = ((EfxNodeResource *)element->nodeResource)->transformResourceId;
        resolvedTransform = EfxTransform_Find(node->compoundKey, element->transformResourceId);
        element->transformMatrix = (u8 *)resolvedTransform;
        if (resolvedTransform != 0) {
            MI_CpuCopy8(resolvedTransform, element->transformMatrices, 0x80);
            element->transformMatrix = (u8 *)element->transformMatrices;
            element->flags |= EFX_ELEMENT_FLAG_REFRESH_TRANSFORM_SNAPSHOT;
        }
        break;
    case 10:
        sourceElementState = node->sourceElement;
        if (sourceElementState == 0) {
            element->transformMatrix = 0;
        } else {
            EfxElement *sourceElement = sourceElementState;
            element->sourceElement = sourceElementState;
            element->sourceNodeKey = sourceElement->node->compoundKey;
            element->sourceNodeResourceId = sourceElement->node->resourceId;
            element->sourceNodeCommandEntryId = sourceElement->node->commandEntryId;
            element->transformMatrix = (u8 *)element->transformMatrices;
            MTX_Identity44_(&element->transformMatrices[0]);
            element->transformMatrices[0].rows[3] = sourceElement->currentPosition;
            MTX_Identity44_(&element->transformMatrices[1]);
            element->transformMatrices[1].rows[3] = sourceElement->currentPosition;
            element->flags |= EFX_ELEMENT_FLAG_TRACK_SOURCE_ELEMENT;
        }
        break;
    default:
        element->transformMatrix = 0;
        element->currentPosition = element->localPosition;
        break;
    }
    element->previousPosition = element->currentPosition;
    element->lifetimeTicks = Curve_EvaluateLinearIntegerChannel(&nodeResource->elementLifetime, emissionInputFx12);
    element->motionValue0 = node->motionValue0;
    element->motionValue1 = node->motionValue1;
    element->motionValue2 = node->motionValue2;
    element->positionDeltaStep = node->positionDeltaStep;
    element->positionDeltaStepChange = node->positionDeltaStepChange;
    element->baseRotation = node->baseRotation;
    element->rotationStep = node->rotationStep;
    element->baseScale = node->baseScale;
    if (element->elementResource->inheritNodeColor) element->colorModulation.rgba = node->colorModulation.rgba; else element->colorModulation.rgba = EFX_ELEMENT_IDENTITY_COLOR_MODULATION;
    if (gEfxContextInstanceByte3Copy.instanceColorModulationRgba != 0x10101010) {
        Color_ModulateRgbaArray(&element->colorModulation, gEfxInstanceColorModulationSnapshot, &element->colorModulation, 1);
    }
    element->rotation = element->baseRotation;
    element->scale = element->baseScale;
    element->evaluationIndex = 0;
    element->evaluationAccumulatorFx12 = 0;
    element->wholeEvaluationAccumulator = 0;
    element->kind = element->elementResource->kind;
    activationSlotIndex = 0;
    goto cond;
body:
    element->activationMarks[activationSlotIndex] = -1;
    activationSlotIndex++;
cond:
    if (activationSlotIndex < 8) goto body;
    element->evaluationUpdateCount = 0;
    element->drawSkipCounter = 0;
    element->flags &= ~EFX_ELEMENT_FLAG_DRAW_SKIP_PHASE;
    element->basisReference.x = 0;
    element->basisReference.y = 0x1000;
    element->basisReference.z = 0;
    element->creationContextStamp = gEfxCurrentNodeContext->elapsedTicks;
    element->motionChannel0 = element->motionValue0;
    element->motionChannel2 = element->motionValue2;
    element->motionChannel1 = element->motionValue1;
    if (element->elementResource->kind == 0) EfxNode_ProcessActivationSlots(1, element);
    element->creationNodeKey = gEfxCurrentNode->compoundKey;
    return 1;
}
