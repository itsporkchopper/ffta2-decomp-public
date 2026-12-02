#include "types.h"
#include "efx_node.h"

extern s32 Curve_EvaluateChannel(void *curveChannel, s32 evaluationIndex);
extern void Vec3_AddTo(void *destinationVector, void *sourceVector);
extern void Mtx_BuildFromRotation(void *rotationVector, void *matrixOut, s32 rotationOrder);
extern void Mtx_BuildBasisFromYDirection(void *matrixOut, void *directionVector, void *referenceVectorInOut);
extern void Mtx_BuildBasisFromXDirection(void *matrixOut, void *directionVector, void *referenceVectorInOut);
extern void Vec3_NormalizeWithZeroW(void *vectorInOut);
extern s32 Rand_NextBelow(s32 upperBound);
extern void Mtx_SetCurrent(void *matrix);
extern void Mtx_TransformPoint(void *sourcePoint, void *pointOut);
extern void Vec3_MultiplyFx32InPlace(void *vectorInOut, s32 scaleFx12);
extern void MTX_Concat44(void *firstMatrix, void *secondMatrix, void *matrixOut);
extern void MTX_ScaleApply44(void *sourceMatrix, void *matrixOut, s32 scaleXFx12, s32 scaleYFx12, s32 scaleZFx12);
extern void EfxNodeResource_ApplyAttachmentTransform(EfxNode *node);

typedef struct { u8 pad[0x1f2]; u16 f1f2_a : 11; u16 useInstanceRotationOffset : 1; } EfxCylindricalEmissionInstanceFlagView;
extern EfxCylindricalEmissionInstanceFlagView *gEfxCurrentInstance;

void EfxNode_EvaluateCylindricalEmission(EfxNode *node, s32 emissionInputFx12)
{
    EfxElementVec4 positionRotationSample;
    EfxElementVec4 directionRotationSample;
    s32 vectorWorkspace[4];
    EfxElementVec4 scaleSample;
    EfxElementVec4 positionOffsetSample;
    EfxElementMatrix emissionMatrix;
    EfxElementMatrix compositionMatrix;
    EfxCylindricalNodeResource *nodeResource;
    s32 positionDeltaScaleFx12;
    s32 baseRadialOffset;
    s32 radialOffset;
    s32 yRotationRandomRange;
    s32 axialOffset;
    s32 evaluationIndex;
    nodeResource = (EfxCylindricalNodeResource *)node->nodeResource;
    evaluationIndex = emissionInputFx12 >> 12;
    directionRotationSample = Curve_EvaluateVector(&nodeResource->base.emissionRotation, evaluationIndex);
    baseRadialOffset = Curve_EvaluateChannel(&nodeResource->baseRadius, evaluationIndex);
    radialOffset = Curve_EvaluateChannel(&nodeResource->radius, evaluationIndex);
    yRotationRandomRange = Curve_EvaluateChannel(&nodeResource->yRotationRange, evaluationIndex);
    axialOffset = Curve_EvaluateChannel(&nodeResource->axialOffset, evaluationIndex);
    positionRotationSample = Curve_EvaluateVector(&nodeResource->positionRotation, evaluationIndex);
    if (gEfxCurrentInstance->useInstanceRotationOffset) {
        Vec3_AddTo(&directionRotationSample, (u8 *)gEfxCurrentInstance + 0x1a4);
    }
    scaleSample = Curve_EvaluateVector(&nodeResource->scale, evaluationIndex);
    positionDeltaScaleFx12 = Curve_EvaluateChannel(&nodeResource->base.emissionSpeed, evaluationIndex);
    Mtx_BuildFromRotation(&positionRotationSample, &emissionMatrix, nodeResource->base.rotationOrder);
    MTX_ScaleApply44(&emissionMatrix, &emissionMatrix, scaleSample.x, scaleSample.y, scaleSample.z);
    if (nodeResource->base.basisMode != 1 && nodeResource->base.basisMode != 2 && nodeResource->base.basisMode == 3) {
        Mtx_BuildBasisFromYDirection(&compositionMatrix, &node->emissionDirection, &node->basisReference);
        MTX_Concat44(&emissionMatrix, &compositionMatrix, &emissionMatrix);
    }
    if (yRotationRandomRange != 0) {
        vectorWorkspace[0] = 0;
        vectorWorkspace[1] = Rand_NextBelow(yRotationRandomRange) - yRotationRandomRange / 2;
        vectorWorkspace[2] = 0;
        Mtx_BuildFromRotation(vectorWorkspace, &compositionMatrix, nodeResource->base.rotationOrder);
        MTX_Concat44(&compositionMatrix, &emissionMatrix, &emissionMatrix);
    }
    Mtx_SetCurrent(&emissionMatrix);
    switch (nodeResource->base.samplingMode) {
    case 0:
        radialOffset = Rand_NextBelow(radialOffset);
        break;
    case 1:
    case 2:
    case 3:
        break;
    }
    switch (nodeResource->base.verticalSamplingMode) {
    case 0:
        axialOffset = Rand_NextBelow(axialOffset) - axialOffset / 2;
        break;
    case 1:
        axialOffset = Rand_NextBelow(axialOffset) - axialOffset;
        break;
    case 2:
        axialOffset = Rand_NextBelow(axialOffset);
        break;
    }
    vectorWorkspace[0] = baseRadialOffset + radialOffset;
    vectorWorkspace[1] = axialOffset;
    vectorWorkspace[2] = 0;
    Mtx_TransformPoint(vectorWorkspace, &node->emissionPosition);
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
        vectorWorkspace[0] = 0x1000;
        vectorWorkspace[1] = 0;
        vectorWorkspace[2] = 0;
        Mtx_TransformPoint(vectorWorkspace, &node->positionDelta);
        Vec3_NormalizeWithZeroW(&node->positionDelta);
        Vec3_MultiplyFx32InPlace(&node->positionDelta, positionDeltaScaleFx12);
    } else {
        vectorWorkspace[0] = positionDeltaScaleFx12;
        vectorWorkspace[1] = 0;
        vectorWorkspace[2] = 0;
        Mtx_TransformPoint(vectorWorkspace, &node->positionDelta);
    }
}
