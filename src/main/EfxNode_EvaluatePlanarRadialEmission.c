#include "types.h"

extern void Curve_EvaluateVector(void *sampleOut, void *vectorCurveGroup, s32 evaluationIndex);
extern s32 Curve_EvaluateChannel(void *channel, s32 evaluationIndex);
extern void Vec3_AddTo(void *destination, void *addend);
extern void Mtx_BuildFromRotation(void *rotationVector, void *destinationMatrix, s32 rotationOrder);
extern void Mtx_BuildBasisFromYDirection(void *destinationMatrix, void *direction, void *referenceVectorInOut);
extern void Mtx_BuildBasisFromXDirection(void *destinationMatrix, void *direction, void *referenceVectorInOut);
extern void Vec3_NormalizeWithZeroW(void *vector);
extern s32 Rand_NextBelow(s32 bound);
extern void Mtx_SetCurrent(void *matrix);
extern void Mtx_TransformPoint(void *sourcePoint, void *destinationPoint);
extern void Vec3_MultiplyFx32InPlace(void *vector, s32 factorFx12);
extern void MTX_Concat44(void *leftMatrix, void *rightMatrix, void *destinationMatrix);
extern void MTX_ScaleApply44(void *sourceMatrix, void *destinationMatrix, s32 scaleXFx12, s32 scaleYFx12, s32 scaleZFx12);
extern void EfxNodeResource_ApplyAttachmentTransform(void *node);

typedef struct { u32 w[4]; } PlanarEmissionVectorCarrier;
typedef struct { u32 w[16]; } PlanarEmissionMatrix44;

typedef struct {
    u8 pad0[0x251]; u8 rotationOrder;
    u8 pad1[0x264 - 0x252];
    u8 f264_a : 2; u8 f264_b : 2; u8 f264_c : 2; u8 f264_d : 2;
    u8 f265_a : 5; u8 normalizeEmissionDirection : 1;
} PlanarRadialEmissionResourcePrefixView;

typedef struct { u8 pad[0x1f2]; u16 f1f2_a : 11; u16 useInstanceRotationOffset : 1; } PlanarEmissionInstanceRotationView;
extern PlanarEmissionInstanceRotationView *gEfxCurrentInstance;

typedef struct {
    PlanarEmissionMatrix44 compositionMatrix;
    PlanarEmissionMatrix44 emissionTransformMatrix;
    PlanarEmissionVectorCarrier emissionPositionOffsetSample;
    PlanarEmissionVectorCarrier planarScaleSample;
    s32 va4[4];
    PlanarEmissionVectorCarrier emissionRotationSample;
    PlanarEmissionVectorCarrier radialRotationSample;
} PlanarRadialEmissionWorkspace;

void EfxNode_EvaluatePlanarRadialEmission(u8 *node, s32 evaluationInputFx12)
{
    PlanarRadialEmissionWorkspace emissionWorkspace;
    PlanarRadialEmissionResourcePrefixView *nodeResource;
    s32 directionScaleFx12;
    s32 radialOffsetFx12;
    s32 yRotationVariationRange;
    s32 baseRadialOffsetFx12;
    s32 evaluationIndex;
    nodeResource = *(PlanarRadialEmissionResourcePrefixView **)(node + 0xec);
    evaluationIndex = evaluationInputFx12 >> 12;
    Curve_EvaluateVector(&emissionWorkspace.emissionRotationSample, (u8 *)nodeResource + 0xa4, evaluationIndex);
    baseRadialOffsetFx12 = Curve_EvaluateChannel((u8 *)nodeResource + 0x27c, evaluationIndex);
    radialOffsetFx12 = Curve_EvaluateChannel((u8 *)nodeResource + 0x28c, evaluationIndex);
    yRotationVariationRange = Curve_EvaluateChannel((u8 *)nodeResource + 0x29c, evaluationIndex);
    Curve_EvaluateVector(&emissionWorkspace.radialRotationSample, (u8 *)nodeResource + 0x2ac, evaluationIndex);
    if (gEfxCurrentInstance->useInstanceRotationOffset) {
        Vec3_AddTo(&emissionWorkspace.emissionRotationSample, (u8 *)gEfxCurrentInstance + 0x1a4);
    }
    Curve_EvaluateVector(&emissionWorkspace.planarScaleSample, (u8 *)nodeResource + 0x2e0, evaluationIndex);
    emissionWorkspace.planarScaleSample.w[1] = 0x1000;
    directionScaleFx12 = Curve_EvaluateChannel((u8 *)nodeResource + 0x60, evaluationIndex);
    Mtx_BuildFromRotation(&emissionWorkspace.radialRotationSample, &emissionWorkspace.emissionTransformMatrix, nodeResource->rotationOrder);
    MTX_ScaleApply44(&emissionWorkspace.emissionTransformMatrix, &emissionWorkspace.emissionTransformMatrix, emissionWorkspace.planarScaleSample.w[0], emissionWorkspace.planarScaleSample.w[1], emissionWorkspace.planarScaleSample.w[2]);
    if (nodeResource->f264_d != 1 && nodeResource->f264_d != 2 && nodeResource->f264_d == 3) {
        Mtx_BuildBasisFromYDirection(&emissionWorkspace.compositionMatrix, node + 0x11c, node + 0x12c);
        MTX_Concat44(&emissionWorkspace.emissionTransformMatrix, &emissionWorkspace.compositionMatrix, &emissionWorkspace.emissionTransformMatrix);
    }
    if (yRotationVariationRange != 0) {
        emissionWorkspace.va4[0] = 0;
        emissionWorkspace.va4[1] = Rand_NextBelow(yRotationVariationRange) - yRotationVariationRange / 2;
        emissionWorkspace.va4[2] = 0;
        Mtx_BuildFromRotation(emissionWorkspace.va4, &emissionWorkspace.compositionMatrix, nodeResource->rotationOrder);
        MTX_Concat44(&emissionWorkspace.compositionMatrix, &emissionWorkspace.emissionTransformMatrix, &emissionWorkspace.emissionTransformMatrix);
    }
    Mtx_SetCurrent(&emissionWorkspace.emissionTransformMatrix);
    switch (nodeResource->f264_c) {
    case 0:
        radialOffsetFx12 = Rand_NextBelow(radialOffsetFx12);
        break;
    case 1:
    case 2:
    case 3:
        break;
    }
    emissionWorkspace.va4[0] = baseRadialOffsetFx12 + radialOffsetFx12;
    emissionWorkspace.va4[1] = 0;
    emissionWorkspace.va4[2] = 0;
    Mtx_TransformPoint(emissionWorkspace.va4, node + 0x6c);
    Curve_EvaluateVector(&emissionWorkspace.emissionPositionOffsetSample, (u8 *)nodeResource + 0x70, evaluationIndex);
    Vec3_AddTo(node + 0x6c, &emissionWorkspace.emissionPositionOffsetSample);
    switch (nodeResource->f264_b) {
    case 0:
        Mtx_BuildFromRotation(&emissionWorkspace.emissionRotationSample, &emissionWorkspace.emissionTransformMatrix, nodeResource->rotationOrder);
        break;
    case 1:
        Mtx_BuildFromRotation(&emissionWorkspace.emissionRotationSample, &emissionWorkspace.compositionMatrix, nodeResource->rotationOrder);
        MTX_Concat44(&emissionWorkspace.compositionMatrix, &emissionWorkspace.emissionTransformMatrix, &emissionWorkspace.emissionTransformMatrix);
        break;
    case 2:
        Vec3_NormalizeWithZeroW(node + 0x11c);
        Mtx_BuildBasisFromXDirection(&emissionWorkspace.compositionMatrix, node + 0x11c, node + 0x12c);
        Mtx_BuildFromRotation(&emissionWorkspace.emissionRotationSample, &emissionWorkspace.emissionTransformMatrix, (*(PlanarRadialEmissionResourcePrefixView **)(node + 0xec))->rotationOrder);
        MTX_Concat44(&emissionWorkspace.emissionTransformMatrix, &emissionWorkspace.compositionMatrix, &emissionWorkspace.emissionTransformMatrix);
        break;
    }
    *(PlanarEmissionMatrix44 *)(node + 0x2c) = emissionWorkspace.emissionTransformMatrix;
    EfxNodeResource_ApplyAttachmentTransform(node);
    Mtx_SetCurrent(node + 0x2c);
    if (nodeResource->normalizeEmissionDirection) {
        emissionWorkspace.va4[0] = 0x1000;
        emissionWorkspace.va4[1] = 0;
        emissionWorkspace.va4[2] = 0;
        Mtx_TransformPoint(emissionWorkspace.va4, node + 0x7c);
        Vec3_NormalizeWithZeroW(node + 0x7c);
        Vec3_MultiplyFx32InPlace(node + 0x7c, directionScaleFx12);
    } else {
        emissionWorkspace.va4[0] = directionScaleFx12;
        emissionWorkspace.va4[1] = 0;
        emissionWorkspace.va4[2] = 0;
        Mtx_TransformPoint(emissionWorkspace.va4, node + 0x7c);
    }
}
