#include "types.h"

typedef struct { s32 x, y, z, w; } RandomAngleEmissionVectorCarrier;
typedef struct { s32 x, y, z; } V12;
typedef struct { u32 matrixElements[16]; } RandomAngleEmissionMatrix44;

typedef struct {
    u8 pad0[0x251];
    u8 rotationOrder;
    u8 pad252[0x264 - 0x252];
    u8 activeInsertionMode : 2;
    u8 directionMatrixMode : 2;
    u8 a4 : 2;
    u8 positionBasisMode : 2;
    u8 b0 : 5;
    u8 normalizeTransformedDirection : 1;
} RandomAngleRadialEmissionResourcePrefixView;

typedef struct {
    u8 pad[0x1f2];
    u16 p : 11;
    u16 useInstanceRotationOffset : 1;
} RandomAngleEmissionInstanceRotationView;

extern RandomAngleEmissionInstanceRotationView *gEfxCurrentInstance;

extern RandomAngleEmissionVectorCarrier Curve_EvaluateVector(void *, u32);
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
extern void EfxNodeResource_ApplyAttachmentTransform(void *);

void EfxNode_EvaluateRandomAngleRadialEmission(u8 *node, s32 emissionInputFx12)
{
    RandomAngleRadialEmissionResourcePrefixView *nodeResource = *(RandomAngleRadialEmissionResourcePrefixView **)(node + 0xec);
    s32 evaluationIndex = emissionInputFx12 >> 12;
    RandomAngleEmissionVectorCarrier positionRotationSample;
    RandomAngleEmissionVectorCarrier directionRotationSample;
    RandomAngleEmissionVectorCarrier vectorWorkspace;
    RandomAngleEmissionVectorCarrier scaleSample;
    RandomAngleEmissionVectorCarrier positionOffsetSample;
    RandomAngleEmissionMatrix44 emissionMatrix;
    RandomAngleEmissionMatrix44 compositionMatrix;
    /*S*/
    s32 positionDeltaScaleFx12;
    s32 baseRadialOffsetFx12;
    s32 xRotationRandomRange;
    s32 zRotationRandomRange;
    s32 radialOffsetFx12;
    /*E*/

    directionRotationSample = Curve_EvaluateVector((u8 *)nodeResource + 0xa4, evaluationIndex);
    baseRadialOffsetFx12 = Curve_EvaluateChannel((u8 *)nodeResource + 0x27c, evaluationIndex);
    radialOffsetFx12 = Curve_EvaluateChannel((u8 *)nodeResource + 0x28c, evaluationIndex);
    xRotationRandomRange = Curve_EvaluateChannel((u8 *)nodeResource + 0x29c, evaluationIndex);
    zRotationRandomRange = Curve_EvaluateChannel((u8 *)nodeResource + 0x2ac, evaluationIndex);
    positionRotationSample = Curve_EvaluateVector((u8 *)nodeResource + 0x2bc, evaluationIndex);
    if (gEfxCurrentInstance->useInstanceRotationOffset) {
        Vec3_AddTo(&directionRotationSample, (u8 *)gEfxCurrentInstance + 0x1a4);
    }
    scaleSample = Curve_EvaluateVector((u8 *)nodeResource + 0x2f0, evaluationIndex);
    positionDeltaScaleFx12 = Curve_EvaluateChannel((u8 *)nodeResource + 0x60, evaluationIndex);
    Mtx_BuildFromRotation(&positionRotationSample, &emissionMatrix, nodeResource->rotationOrder);
    MTX_ScaleApply44(&emissionMatrix, &emissionMatrix, scaleSample.x, scaleSample.y, scaleSample.z);
    switch (nodeResource->positionBasisMode) {
    case 1:
    case 2:
        break;
    case 3:
        Mtx_BuildBasisFromXDirection(&compositionMatrix, node + 0x11c, node + 0x12c);
        MTX_Concat44(&emissionMatrix, &compositionMatrix, &emissionMatrix);
    }
    vectorWorkspace.x = Rand_NextBelow(xRotationRandomRange) - (xRotationRandomRange / 2);
    vectorWorkspace.y = 0;
    vectorWorkspace.z = Rand_NextBelow(zRotationRandomRange);
    Mtx_BuildFromRotation(&vectorWorkspace, &compositionMatrix, nodeResource->rotationOrder);
    MTX_Concat44(&compositionMatrix, &emissionMatrix, &emissionMatrix);
    Mtx_SetCurrent(&emissionMatrix);
    switch (nodeResource->a4) {
    case 0:
    case 1:
    case 2:
    case 3:
        radialOffsetFx12 = Rand_NextBelow(radialOffsetFx12);
    }
    vectorWorkspace.x = (s32)((u32)baseRadialOffsetFx12 + (u32)radialOffsetFx12);
    vectorWorkspace.y = 0;
    vectorWorkspace.z = 0;
    Mtx_TransformPoint(&vectorWorkspace, node + 0x6c);
    positionOffsetSample = Curve_EvaluateVector((u8 *)nodeResource + 0x70, evaluationIndex);
    Vec3_AddTo(node + 0x6c, &positionOffsetSample);
    switch (nodeResource->directionMatrixMode) {
    case 0:
        Mtx_BuildFromRotation(&directionRotationSample, &emissionMatrix, nodeResource->rotationOrder);
        break;
    case 1:
        Mtx_BuildFromRotation(&directionRotationSample, &compositionMatrix, nodeResource->rotationOrder);
        MTX_Concat44(&compositionMatrix, &emissionMatrix, &emissionMatrix);
        break;
    case 2:
        Vec3_NormalizeWithZeroW(node + 0x11c);
        Mtx_BuildBasisFromXDirection(&compositionMatrix, node + 0x11c, node + 0x12c);
        Mtx_BuildFromRotation(&directionRotationSample, &emissionMatrix, (*(RandomAngleRadialEmissionResourcePrefixView **)(node + 0xec))->rotationOrder);
        MTX_Concat44(&emissionMatrix, &compositionMatrix, &emissionMatrix);
        break;
    }
    *(RandomAngleEmissionMatrix44 *)(node + 0x2c) = emissionMatrix;
    EfxNodeResource_ApplyAttachmentTransform(node);
    Mtx_SetCurrent(node + 0x2c);
    if (nodeResource->normalizeTransformedDirection) {
        vectorWorkspace.x = 0x1000;
        vectorWorkspace.y = 0;
        vectorWorkspace.z = 0;
        Mtx_TransformPoint(&vectorWorkspace, node + 0x7c);
        Vec3_NormalizeWithZeroW(node + 0x7c);
        Vec3_MultiplyFx32InPlace(node + 0x7c, positionDeltaScaleFx12);
    } else {
        vectorWorkspace.x = positionDeltaScaleFx12;
        vectorWorkspace.y = 0;
        vectorWorkspace.z = 0;
        Mtx_TransformPoint(&vectorWorkspace, node + 0x7c);
    }
}
