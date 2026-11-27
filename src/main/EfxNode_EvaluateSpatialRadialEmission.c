#include "types.h"

extern void Curve_EvaluateVector(void *sampleOut, void *vectorCurveGroup, s32 evaluationIndex);
extern s32 Curve_EvaluateChannel(void *channel, s32 evaluationIndex);
extern void Vec3_AddTo(void *destination, void *addend);
extern void Mtx_BuildFromRotation(void *rotationAngles, void *matrixOut, s32 rotationOrder);
extern void Mtx_BuildBasisFromYDirection(void *matrixOut, void *direction, void *referenceVectorInOut);
extern void Mtx_BuildBasisFromXDirection(void *matrixOut, void *direction, void *referenceVectorInOut);
extern void Vec3_NormalizeWithZeroW(void *vector);
extern s32 Rand_NextBelow(s32 bound);
extern void Mtx_SetCurrent(void *matrix);
extern void Mtx_TransformPoint(void *sourcePoint, void *pointOut);
extern void Vec3_MultiplyFx32InPlace(void *vector, s32 factorFx12);
extern void MTX_Concat44(void *leftMatrix, void *rightMatrix, void *matrixOut);
extern void MTX_ScaleApply44(void *sourceMatrix, void *matrixOut, s32 scaleXFx12, s32 scaleYFx12, s32 scaleZFx12);
extern void EfxNodeResource_ApplyAttachmentTransform(void *node);

typedef struct { u32 w[4]; } SpatialEmissionVectorCarrier;
typedef struct { u32 matrixElements[16]; } SpatialRadialEmissionMatrix44;

typedef struct {
    u8 pad0[0x251]; u8 rotationOrder;
    u8 pad1[0x264 - 0x252];
    u8 activeInsertionMode : 2; u8 directionMatrixMode : 2; u8 radialSamplingMode : 2; u8 positionBasisMode : 2;
    u8 f265_a : 5; u8 normalizeTransformedDirection : 1;
} SpatialRadialEmissionResourcePrefixView;

typedef struct { u8 pad[0x1f2]; u16 f1f2_a : 11; u16 useInstanceRotationOffset : 1; } SpatialEmissionInstanceRotationView;
extern SpatialEmissionInstanceRotationView *gEfxCurrentInstance;

typedef struct {
    SpatialRadialEmissionMatrix44 compositionMatrix;
    SpatialRadialEmissionMatrix44 emissionMatrix;
    SpatialEmissionVectorCarrier positionOffsetSample;
    SpatialEmissionVectorCarrier rotationVariationSample;
    SpatialEmissionVectorCarrier scaleSample;
    s32 vectorWorkspace[4];
    SpatialEmissionVectorCarrier directionRotationSample;
    SpatialEmissionVectorCarrier positionRotationSample;
} SpatialRadialEmissionWorkspace;

void EfxNode_EvaluateSpatialRadialEmission(u8 *node, s32 emissionInputFx12)
{
    SpatialRadialEmissionWorkspace emissionWorkspace;
    SpatialRadialEmissionResourcePrefixView *nodeResource;
    s32 positionDeltaScaleFx12;
    s32 baseRadialOffsetFx12;
    s32 radialOffsetFx12;
    s32 evaluationIndex;
    nodeResource = *(SpatialRadialEmissionResourcePrefixView **)(node + 0xec);
    evaluationIndex = emissionInputFx12 >> 12;
    Curve_EvaluateVector(&emissionWorkspace.directionRotationSample, (u8 *)nodeResource + 0xa4, evaluationIndex);
    baseRadialOffsetFx12 = Curve_EvaluateChannel((u8 *)nodeResource + 0x27c, evaluationIndex);
    radialOffsetFx12 = Curve_EvaluateChannel((u8 *)nodeResource + 0x28c, evaluationIndex);
    Curve_EvaluateVector(&emissionWorkspace.rotationVariationSample, (u8 *)nodeResource + 0x29c, evaluationIndex);
    Curve_EvaluateVector(&emissionWorkspace.positionRotationSample, (u8 *)nodeResource + 0x2d0, evaluationIndex);
    if (gEfxCurrentInstance->useInstanceRotationOffset) {
        Vec3_AddTo(&emissionWorkspace.directionRotationSample, (u8 *)gEfxCurrentInstance + 0x1a4);
    }
    Curve_EvaluateVector(&emissionWorkspace.scaleSample, (u8 *)nodeResource + 0x304, evaluationIndex);
    positionDeltaScaleFx12 = Curve_EvaluateChannel((u8 *)nodeResource + 0x60, evaluationIndex);
    Mtx_BuildFromRotation(&emissionWorkspace.positionRotationSample, &emissionWorkspace.emissionMatrix, nodeResource->rotationOrder);
    MTX_ScaleApply44(&emissionWorkspace.emissionMatrix, &emissionWorkspace.emissionMatrix, emissionWorkspace.scaleSample.w[0], emissionWorkspace.scaleSample.w[1], emissionWorkspace.scaleSample.w[2]);
    if (nodeResource->positionBasisMode != 1 && nodeResource->positionBasisMode != 2 && nodeResource->positionBasisMode == 3) {
        Mtx_BuildBasisFromYDirection(&emissionWorkspace.compositionMatrix, node + 0x11c, node + 0x12c);
        MTX_Concat44(&emissionWorkspace.emissionMatrix, &emissionWorkspace.compositionMatrix, &emissionWorkspace.emissionMatrix);
    }
    emissionWorkspace.vectorWorkspace[0] = 0;
    emissionWorkspace.vectorWorkspace[1] = Rand_NextBelow(emissionWorkspace.rotationVariationSample.w[1]) - (emissionWorkspace.rotationVariationSample.w[1] << 11);
    emissionWorkspace.vectorWorkspace[2] = Rand_NextBelow(emissionWorkspace.rotationVariationSample.w[0]) - (emissionWorkspace.rotationVariationSample.w[0] << 11);
    Mtx_BuildFromRotation(emissionWorkspace.vectorWorkspace, &emissionWorkspace.compositionMatrix, nodeResource->rotationOrder);
    MTX_Concat44(&emissionWorkspace.compositionMatrix, &emissionWorkspace.emissionMatrix, &emissionWorkspace.emissionMatrix);
    Mtx_SetCurrent(&emissionWorkspace.emissionMatrix);
    switch (nodeResource->radialSamplingMode) {
    case 0:
        radialOffsetFx12 = Rand_NextBelow(radialOffsetFx12);
        break;
    case 1:
    case 2:
    case 3:
        break;
    }
    emissionWorkspace.vectorWorkspace[0] = baseRadialOffsetFx12 + radialOffsetFx12;
    emissionWorkspace.vectorWorkspace[1] = 0;
    emissionWorkspace.vectorWorkspace[2] = 0;
    Mtx_TransformPoint(emissionWorkspace.vectorWorkspace, node + 0x6c);
    Curve_EvaluateVector(&emissionWorkspace.positionOffsetSample, (u8 *)nodeResource + 0x70, evaluationIndex);
    Vec3_AddTo(node + 0x6c, &emissionWorkspace.positionOffsetSample);
    switch (nodeResource->directionMatrixMode) {
    case 0:
        Mtx_BuildFromRotation(&emissionWorkspace.directionRotationSample, &emissionWorkspace.emissionMatrix, nodeResource->rotationOrder);
        break;
    case 1:
        Mtx_BuildFromRotation(&emissionWorkspace.directionRotationSample, &emissionWorkspace.compositionMatrix, nodeResource->rotationOrder);
        MTX_Concat44(&emissionWorkspace.compositionMatrix, &emissionWorkspace.emissionMatrix, &emissionWorkspace.emissionMatrix);
        break;
    case 2:
        Vec3_NormalizeWithZeroW(node + 0x11c);
        Mtx_BuildBasisFromXDirection(&emissionWorkspace.compositionMatrix, node + 0x11c, node + 0x12c);
        Mtx_BuildFromRotation(&emissionWorkspace.directionRotationSample, &emissionWorkspace.emissionMatrix, (*(SpatialRadialEmissionResourcePrefixView **)(node + 0xec))->rotationOrder);
        MTX_Concat44(&emissionWorkspace.emissionMatrix, &emissionWorkspace.compositionMatrix, &emissionWorkspace.emissionMatrix);
        break;
    }
    *(SpatialRadialEmissionMatrix44 *)(node + 0x2c) = emissionWorkspace.emissionMatrix;
    EfxNodeResource_ApplyAttachmentTransform(node);
    Mtx_SetCurrent(node + 0x2c);
    if (nodeResource->normalizeTransformedDirection) {
        emissionWorkspace.vectorWorkspace[0] = 0x1000;
        emissionWorkspace.vectorWorkspace[1] = 0;
        emissionWorkspace.vectorWorkspace[2] = 0;
        Mtx_TransformPoint(emissionWorkspace.vectorWorkspace, node + 0x7c);
        Vec3_NormalizeWithZeroW(node + 0x7c);
        Vec3_MultiplyFx32InPlace(node + 0x7c, positionDeltaScaleFx12);
    } else {
        emissionWorkspace.vectorWorkspace[0] = positionDeltaScaleFx12;
        emissionWorkspace.vectorWorkspace[1] = 0;
        emissionWorkspace.vectorWorkspace[2] = 0;
        Mtx_TransformPoint(emissionWorkspace.vectorWorkspace, node + 0x7c);
    }
}
