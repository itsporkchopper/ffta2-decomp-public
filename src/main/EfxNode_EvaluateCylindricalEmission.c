#include "types.h"

extern void Curve_EvaluateVector(void *sampleOut, void *vectorCurveGroup, s32 evaluationIndex);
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
extern void EfxNodeResource_ApplyAttachmentTransform(void *node);

typedef struct { u32 w[4]; } EfxCylindricalEmissionVectorCarrier;
typedef struct { u32 matrixWords[16]; } EfxCylindricalEmissionMatrix44;

typedef struct {
    u8 pad0[0x251]; u8 rotationOrder;
    u8 pad1[0x264 - 0x252];
    u8 f264_a : 2; u8 directionMatrixMode : 2; u8 radialSamplingMode : 2; u8 positionBasisMode : 2;
    u8 f265_a : 5; u8 normalizeTransformedDirection : 1; u8 axialSamplingMode : 2;
} EfxCylindricalEmissionResourcePrefixView;

typedef struct { u8 pad[0x1f2]; u16 f1f2_a : 11; u16 useInstanceRotationOffset : 1; } EfxCylindricalEmissionInstanceFlagView;
extern EfxCylindricalEmissionInstanceFlagView *gEfxCurrentInstance;

typedef struct {
    EfxCylindricalEmissionMatrix44 compositionMatrix;
    EfxCylindricalEmissionMatrix44 emissionMatrix;
    EfxCylindricalEmissionVectorCarrier positionOffsetSample;
    EfxCylindricalEmissionVectorCarrier scaleSample;
    s32 vectorWorkspace[4];
    EfxCylindricalEmissionVectorCarrier directionRotationSample;
    EfxCylindricalEmissionVectorCarrier positionRotationSample;
} EfxCylindricalEmissionWorkspace;

void EfxNode_EvaluateCylindricalEmission(u8 *node, s32 emissionInputFx12)
{
    EfxCylindricalEmissionWorkspace workspace;
    EfxCylindricalEmissionResourcePrefixView *nodeResource;
    s32 positionDeltaScaleFx12;
    s32 baseRadialOffset;
    s32 radialOffset;
    s32 yRotationRandomRange;
    s32 axialOffset;
    s32 evaluationIndex;
    nodeResource = *(EfxCylindricalEmissionResourcePrefixView **)(node + 0xec);
    evaluationIndex = emissionInputFx12 >> 12;
    Curve_EvaluateVector(&workspace.directionRotationSample, (u8 *)nodeResource + 0xa4, evaluationIndex);
    baseRadialOffset = Curve_EvaluateChannel((u8 *)nodeResource + 0x27c, evaluationIndex);
    radialOffset = Curve_EvaluateChannel((u8 *)nodeResource + 0x28c, evaluationIndex);
    yRotationRandomRange = Curve_EvaluateChannel((u8 *)nodeResource + 0x29c, evaluationIndex);
    axialOffset = Curve_EvaluateChannel((u8 *)nodeResource + 0x2ac, evaluationIndex);
    Curve_EvaluateVector(&workspace.positionRotationSample, (u8 *)nodeResource + 0x2bc, evaluationIndex);
    if (gEfxCurrentInstance->useInstanceRotationOffset) {
        Vec3_AddTo(&workspace.directionRotationSample, (u8 *)gEfxCurrentInstance + 0x1a4);
    }
    Curve_EvaluateVector(&workspace.scaleSample, (u8 *)nodeResource + 0x2f0, evaluationIndex);
    positionDeltaScaleFx12 = Curve_EvaluateChannel((u8 *)nodeResource + 0x60, evaluationIndex);
    Mtx_BuildFromRotation(&workspace.positionRotationSample, &workspace.emissionMatrix, nodeResource->rotationOrder);
    MTX_ScaleApply44(&workspace.emissionMatrix, &workspace.emissionMatrix, workspace.scaleSample.w[0], workspace.scaleSample.w[1], workspace.scaleSample.w[2]);
    if (nodeResource->positionBasisMode != 1 && nodeResource->positionBasisMode != 2 && nodeResource->positionBasisMode == 3) {
        Mtx_BuildBasisFromYDirection(&workspace.compositionMatrix, node + 0x11c, node + 0x12c);
        MTX_Concat44(&workspace.emissionMatrix, &workspace.compositionMatrix, &workspace.emissionMatrix);
    }
    if (yRotationRandomRange != 0) {
        workspace.vectorWorkspace[0] = 0;
        workspace.vectorWorkspace[1] = Rand_NextBelow(yRotationRandomRange) - yRotationRandomRange / 2;
        workspace.vectorWorkspace[2] = 0;
        Mtx_BuildFromRotation(workspace.vectorWorkspace, &workspace.compositionMatrix, nodeResource->rotationOrder);
        MTX_Concat44(&workspace.compositionMatrix, &workspace.emissionMatrix, &workspace.emissionMatrix);
    }
    Mtx_SetCurrent(&workspace.emissionMatrix);
    switch (nodeResource->radialSamplingMode) {
    case 0:
        radialOffset = Rand_NextBelow(radialOffset);
        break;
    case 1:
    case 2:
    case 3:
        break;
    }
    switch (nodeResource->axialSamplingMode) {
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
    workspace.vectorWorkspace[0] = baseRadialOffset + radialOffset;
    workspace.vectorWorkspace[1] = axialOffset;
    workspace.vectorWorkspace[2] = 0;
    Mtx_TransformPoint(workspace.vectorWorkspace, node + 0x6c);
    Curve_EvaluateVector(&workspace.positionOffsetSample, (u8 *)nodeResource + 0x70, evaluationIndex);
    Vec3_AddTo(node + 0x6c, &workspace.positionOffsetSample);
    switch (nodeResource->directionMatrixMode) {
    case 0:
        Mtx_BuildFromRotation(&workspace.directionRotationSample, &workspace.emissionMatrix, nodeResource->rotationOrder);
        break;
    case 1:
        Mtx_BuildFromRotation(&workspace.directionRotationSample, &workspace.compositionMatrix, nodeResource->rotationOrder);
        MTX_Concat44(&workspace.compositionMatrix, &workspace.emissionMatrix, &workspace.emissionMatrix);
        break;
    case 2:
        Vec3_NormalizeWithZeroW(node + 0x11c);
        Mtx_BuildBasisFromXDirection(&workspace.compositionMatrix, node + 0x11c, node + 0x12c);
        Mtx_BuildFromRotation(&workspace.directionRotationSample, &workspace.emissionMatrix, (*(EfxCylindricalEmissionResourcePrefixView **)(node + 0xec))->rotationOrder);
        MTX_Concat44(&workspace.emissionMatrix, &workspace.compositionMatrix, &workspace.emissionMatrix);
        break;
    }
    *(EfxCylindricalEmissionMatrix44 *)(node + 0x2c) = workspace.emissionMatrix;
    EfxNodeResource_ApplyAttachmentTransform(node);
    Mtx_SetCurrent(node + 0x2c);
    if (nodeResource->normalizeTransformedDirection) {
        workspace.vectorWorkspace[0] = 0x1000;
        workspace.vectorWorkspace[1] = 0;
        workspace.vectorWorkspace[2] = 0;
        Mtx_TransformPoint(workspace.vectorWorkspace, node + 0x7c);
        Vec3_NormalizeWithZeroW(node + 0x7c);
        Vec3_MultiplyFx32InPlace(node + 0x7c, positionDeltaScaleFx12);
    } else {
        workspace.vectorWorkspace[0] = positionDeltaScaleFx12;
        workspace.vectorWorkspace[1] = 0;
        workspace.vectorWorkspace[2] = 0;
        Mtx_TransformPoint(workspace.vectorWorkspace, node + 0x7c);
    }
}
