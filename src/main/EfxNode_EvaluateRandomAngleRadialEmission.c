#include "types.h"
#include "efx_node.h"

typedef struct {
    u8 pad[0x1f2];
    u16 p : 11;
    u16 useInstanceRotationOffset : 1;
} RandomAngleEmissionInstanceRotationView;

extern RandomAngleEmissionInstanceRotationView *gEfxCurrentInstance;

extern s32 Curve_EvaluateChannel(void *, s32);
extern void Vec3_AddTo(void *, void *);
extern void Mtx_BuildFromRotation(void *, void *, u32);
extern void MTX_ScaleApply44(void *, void *, u32, u32, u32);
extern void Mtx_BuildBasisFromXDirection(void *, void *, void *);
extern void MTX_Concat44(void *, void *, void *);
extern s32 Rand_NextBelow(s32);
extern void Mtx_SetCurrent(void *);
extern void Mtx_TransformPoint(void *, void *);
extern void Vec3_NormalizeWithZeroW(void *);
extern void Vec3_MultiplyFx32InPlace(void *, s32);
extern void EfxNodeResource_ApplyAttachmentTransform(EfxNode *);

void EfxNode_EvaluateRandomAngleRadialEmission(EfxNode *node, s32 emissionInputFx12)
{
    EfxRandomAngleRadialNodeResource *nodeResource = (EfxRandomAngleRadialNodeResource *)node->nodeResource;
    EfxElementVec4 positionRotationSample;
    EfxElementVec4 directionRotationSample;
    EfxElementVec4 vectorWorkspace;
    EfxElementVec4 scaleSample;
    EfxElementVec4 positionOffsetSample;
    EfxElementMatrix emissionMatrix;
    EfxElementMatrix compositionMatrix;
    /*S*/
    s32 positionDeltaScaleFx12;
    s32 baseRadialOffsetFx12;
    s32 xRotationRandomRange;
    s32 zRotationRandomRange;
    s32 radialOffsetFx12;
    s32 evaluationIndex = emissionInputFx12 >> 12;
    /*E*/

    directionRotationSample = Curve_EvaluateVector(&nodeResource->base.emissionRotation, evaluationIndex);
    baseRadialOffsetFx12 = Curve_EvaluateChannel(&nodeResource->baseRadius, evaluationIndex);
    radialOffsetFx12 = Curve_EvaluateChannel(&nodeResource->radius, evaluationIndex);
    xRotationRandomRange = Curve_EvaluateChannel(&nodeResource->xRotationRange, evaluationIndex);
    zRotationRandomRange = Curve_EvaluateChannel(&nodeResource->zRotationRange, evaluationIndex);
    positionRotationSample = Curve_EvaluateVector(&nodeResource->positionRotation, evaluationIndex);
    if (gEfxCurrentInstance->useInstanceRotationOffset) {
        Vec3_AddTo(&directionRotationSample, (u8 *)gEfxCurrentInstance + 0x1a4);
    }
    scaleSample = Curve_EvaluateVector(&nodeResource->scale, evaluationIndex);
    positionDeltaScaleFx12 = Curve_EvaluateChannel(&nodeResource->base.emissionSpeed, evaluationIndex);
    Mtx_BuildFromRotation(&positionRotationSample, &emissionMatrix, nodeResource->base.rotationOrder);
    MTX_ScaleApply44(&emissionMatrix, &emissionMatrix, scaleSample.x, scaleSample.y, scaleSample.z);
    switch (nodeResource->base.basisMode) {
    case 1:
    case 2:
        break;
    case 3:
        Mtx_BuildBasisFromXDirection(&compositionMatrix, &node->emissionDirection, &node->basisReference);
        MTX_Concat44(&emissionMatrix, &compositionMatrix, &emissionMatrix);
    }
    vectorWorkspace.x = Rand_NextBelow(xRotationRandomRange) - (xRotationRandomRange / 2);
    vectorWorkspace.y = 0;
    vectorWorkspace.z = Rand_NextBelow(zRotationRandomRange);
    Mtx_BuildFromRotation(&vectorWorkspace, &compositionMatrix, nodeResource->base.rotationOrder);
    MTX_Concat44(&compositionMatrix, &emissionMatrix, &emissionMatrix);
    Mtx_SetCurrent(&emissionMatrix);
    switch (nodeResource->base.samplingMode) {
    case 0:
    case 1:
    case 2:
    case 3:
        radialOffsetFx12 = Rand_NextBelow(radialOffsetFx12);
    }
    vectorWorkspace.x = (s32)((u32)baseRadialOffsetFx12 + (u32)radialOffsetFx12);
    vectorWorkspace.y = 0;
    vectorWorkspace.z = 0;
    Mtx_TransformPoint(&vectorWorkspace, &node->emissionPosition);
    positionOffsetSample = Curve_EvaluateVector(&nodeResource->base.emissionPosition, evaluationIndex);
    Vec3_AddTo(&node->emissionPosition, &positionOffsetSample);
    switch (nodeResource->base.rotationMode) {
    case 0:
        Mtx_BuildFromRotation(&directionRotationSample, &emissionMatrix, nodeResource->base.rotationOrder);
        break;
    case 1:
        Mtx_BuildFromRotation(&directionRotationSample, &compositionMatrix, nodeResource->base.rotationOrder);
        MTX_Concat44(&compositionMatrix, &emissionMatrix, &emissionMatrix);
        break;
    case 2:
        Vec3_NormalizeWithZeroW(&node->emissionDirection);
        Mtx_BuildBasisFromXDirection(&compositionMatrix, &node->emissionDirection, &node->basisReference);
        Mtx_BuildFromRotation(&directionRotationSample, &emissionMatrix, node->nodeResource->rotationOrder);
        MTX_Concat44(&emissionMatrix, &compositionMatrix, &emissionMatrix);
        break;
    }
    node->emissionMatrix = emissionMatrix;
    EfxNodeResource_ApplyAttachmentTransform(node);
    Mtx_SetCurrent(&node->emissionMatrix);
    if (nodeResource->base.normalizeEmissionVector) {
        vectorWorkspace.x = 0x1000;
        vectorWorkspace.y = 0;
        vectorWorkspace.z = 0;
        Mtx_TransformPoint(&vectorWorkspace, &node->positionDelta);
        Vec3_NormalizeWithZeroW(&node->positionDelta);
        Vec3_MultiplyFx32InPlace(&node->positionDelta, positionDeltaScaleFx12);
    } else {
        vectorWorkspace.x = positionDeltaScaleFx12;
        vectorWorkspace.y = 0;
        vectorWorkspace.z = 0;
        Mtx_TransformPoint(&vectorWorkspace, &node->positionDelta);
    }
}
