#include "types.h"

extern void Curve_EvaluateVector(void *vectorOut, void *vectorCurveDescriptor, s32 evaluationIndex);
extern s32 Curve_EvaluateChannel(void *channel, s32 evaluationIndex);
extern void Vec3_AddTo(void *destination, void *addend);
extern void Mtx_BuildFromRotation(void *rotationAngles, void *matrixOut, s32 rotationOrder);
extern void Mtx_BuildBasisFromXDirection(void *matrixOut, void *xDirection, void *referenceAxisInOut);
extern void Vec3_NormalizeWithZeroW(void *vectorInOut);
extern void Mtx_SetCurrent(void *matrix);
extern void Mtx_TransformPoint(void *sourcePoint, void *pointOut);
extern void Vec3_MultiplyFx32InPlace(void *vectorInOut, s32 factorFx12);
extern void MTX_Concat44(void *leftMatrix, void *rightMatrix, void *matrixOut);
extern void EfxNodeResource_ApplyAttachmentTransform(void *node);

typedef struct { u32 w[4]; } SingleDirectionEmissionVectorCarrier;
typedef struct { u32 w[16]; } SingleDirectionEmissionMatrix4x4;

typedef struct {
    u8 pad0[0x251]; u8 rotationOrder;
    u8 pad1[0x264 - 0x252];
    u8 f264_a : 2; u8 f264_b : 2; u8 f264_c : 2; u8 f264_d : 2;
    u8 f265_a : 5; u8 normalizeEmissionVectorBeforeScaling : 1;
} SingleDirectionEmissionResourceView;

typedef struct {
    u8 pad0[0x2c]; SingleDirectionEmissionMatrix4x4 emissionTransformMatrix;
    u8 pad1[0x6c - 0x6c]; 
} SingleDirectionEmissionNodeMatrixView;

typedef struct { u8 pad[0x1f2]; u16 f1f2_a : 11; u16 addInstanceEmissionRotation : 1; } SingleDirectionEmissionInstanceRotationFlagView;
extern SingleDirectionEmissionInstanceRotationFlagView *gEfxCurrentInstance;

typedef struct {
    SingleDirectionEmissionVectorCarrier emissionPositionSample;
    SingleDirectionEmissionMatrix4x4 directionBasisMatrix;
    SingleDirectionEmissionMatrix4x4 emissionTransformMatrix;
    s32 axisInputVector[4];
    SingleDirectionEmissionVectorCarrier emissionRotationAngles;
} SingleDirectionEmissionWorkspace;

void EfxNode_EvaluateSingleDirectionEmission(u8 *node, s32 evaluationInputFx12)
{
    SingleDirectionEmissionWorkspace emissionWorkspace;
    SingleDirectionEmissionResourceView *nodeResource = *(SingleDirectionEmissionResourceView **)(node + 0xec);
    s32 evaluationIndex = evaluationInputFx12 >> 12;
    s32 directionScaleFx12;
    Curve_EvaluateVector(&emissionWorkspace.emissionPositionSample, (u8 *)nodeResource + 0x70, evaluationIndex);
    *(SingleDirectionEmissionVectorCarrier *)(node + 0x6c) = emissionWorkspace.emissionPositionSample;
    directionScaleFx12 = Curve_EvaluateChannel((u8 *)nodeResource + 0x60, evaluationIndex);
    Curve_EvaluateVector(&emissionWorkspace.emissionRotationAngles, (u8 *)nodeResource + 0xa4, evaluationIndex);
    if (gEfxCurrentInstance->addInstanceEmissionRotation) {
        Vec3_AddTo(&emissionWorkspace.emissionRotationAngles, (u8 *)gEfxCurrentInstance + 0x1a4);
    }
    Mtx_BuildFromRotation(&emissionWorkspace.emissionRotationAngles, &emissionWorkspace.emissionTransformMatrix, nodeResource->rotationOrder);
    if (nodeResource->f264_d != 1 && nodeResource->f264_d != 2 && nodeResource->f264_d == 3) {
        Mtx_BuildBasisFromXDirection(&emissionWorkspace.directionBasisMatrix, node + 0x11c, node + 0x12c);
        MTX_Concat44(&emissionWorkspace.emissionTransformMatrix, &emissionWorkspace.directionBasisMatrix, &emissionWorkspace.emissionTransformMatrix);
    }
    if (nodeResource->f264_b != 0 && nodeResource->f264_b != 1 && nodeResource->f264_b == 2) {
        Vec3_NormalizeWithZeroW(node + 0x11c);
        Mtx_BuildBasisFromXDirection(&emissionWorkspace.directionBasisMatrix, node + 0x11c, node + 0x12c);
        Mtx_BuildFromRotation(&emissionWorkspace.emissionRotationAngles, &emissionWorkspace.emissionTransformMatrix, (*(SingleDirectionEmissionResourceView **)(node + 0xec))->rotationOrder);
        MTX_Concat44(&emissionWorkspace.emissionTransformMatrix, &emissionWorkspace.directionBasisMatrix, &emissionWorkspace.emissionTransformMatrix);
    }
    *(SingleDirectionEmissionMatrix4x4 *)(node + 0x2c) = emissionWorkspace.emissionTransformMatrix;
    EfxNodeResource_ApplyAttachmentTransform(node);
    Mtx_SetCurrent(node + 0x2c);
    if (nodeResource->normalizeEmissionVectorBeforeScaling) {
        emissionWorkspace.axisInputVector[0] = 0x1000;
        emissionWorkspace.axisInputVector[1] = 0;
        emissionWorkspace.axisInputVector[2] = 0;
        Mtx_TransformPoint(emissionWorkspace.axisInputVector, node + 0x7c);
        Vec3_NormalizeWithZeroW(node + 0x7c);
        Vec3_MultiplyFx32InPlace(node + 0x7c, directionScaleFx12);
    } else {
        emissionWorkspace.axisInputVector[0] = directionScaleFx12;
        emissionWorkspace.axisInputVector[1] = 0;
        emissionWorkspace.axisInputVector[2] = 0;
        Mtx_TransformPoint(emissionWorkspace.axisInputVector, node + 0x7c);
    }
}
