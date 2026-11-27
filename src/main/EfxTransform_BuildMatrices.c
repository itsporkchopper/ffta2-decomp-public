#include "types.h"

typedef struct { s32 v[4]; } EfxTransformBuildVectorCarrier;
typedef struct { s32 matrixElements[16]; } EfxTransformBuildMatrix4x4;
typedef struct { u8 pad[0x9e]; u8 pathKind; u8 orientationMode; u8 rotationOrder; u8 positionCompositionMode; } EfxTransformBuildResourceView;
typedef struct {
    EfxTransformBuildMatrix4x4 scaledMatrix;
    EfxTransformBuildMatrix4x4 unscaledMatrix;
    EfxTransformBuildVectorCarrier position;
    u8 pad90[0x20];
    s32 scaleX;
    s32 scaleY;
    s32 scaleZ;
    u8 padbc[4];
    EfxTransformBuildVectorCarrier previousPosition;
    u8 padd0[0x10];
    EfxTransformBuildResourceView *resource;
} EfxTransformBuildStateView;

extern void Mtx_BuildFromRotation(void *rotationAngles, void *matrixOut, s32 rotationOrder);
extern void Vec3_AddTo(void *destinationVector, void *sourceVector);
extern void Vec3_SubtractInPlace(void *destinationVector, void *sourceVector);
extern void Mtx_BuildBasisFromXDirection(void *matrixOut, void *direction, void *referenceVectorInOut);
extern void Mtx_BuildBasisFromZDirection(void *matrixOut, void *direction, void *referenceVectorInOut);
extern void Mtx_SetCurrent(void *sourceMatrix);
extern void Mtx_TransformPoint(void *sourcePoint, void *pointOut);
extern void MTX_Concat44(void *leftMatrix, void *rightMatrix, void *matrixOut);
extern void MTX_ScaleApply44(void *sourceMatrix, void *matrixOut, s32 scaleXFx12, s32 scaleYFx12, s32 scaleZFx12);
extern void EfxTransform_EvaluateFirstAttachmentMatrix(void *transform, void *matrixOut);
extern void EfxTransform_EvaluateSecondAttachmentMatrix(void *transform, void *matrixOut);
extern void EfxTransform_EvaluateFirstAttachmentPosition(void *transform, void *positionOut);
extern void EfxTransform_EvaluateSecondAttachmentPosition(void *transform, void *positionOut);

void EfxTransform_BuildMatrices(EfxTransformBuildStateView *transform, void *pathPosition)
{
    EfxTransformBuildVectorCarrier v;
    EfxTransformBuildMatrix4x4 orientationMatrix;
    Mtx_BuildFromRotation((u8 *)transform + 0x90, transform, transform->resource->rotationOrder);
    if (transform->resource->positionCompositionMode == 0) Vec3_AddTo(&transform->position, pathPosition);
    switch (transform->resource->orientationMode) {
    case 2:
        EfxTransform_EvaluateFirstAttachmentMatrix(transform, &orientationMatrix);
        orientationMatrix.matrixElements[12] = 0;
        orientationMatrix.matrixElements[13] = 0;
        orientationMatrix.matrixElements[14] = 0;
        orientationMatrix.matrixElements[15] = 0x1000;
        MTX_Concat44(&orientationMatrix, transform, transform);
        break;
    case 3:
        EfxTransform_EvaluateSecondAttachmentMatrix(transform, &orientationMatrix);
        orientationMatrix.matrixElements[12] = 0;
        orientationMatrix.matrixElements[13] = 0;
        orientationMatrix.matrixElements[14] = 0;
        orientationMatrix.matrixElements[15] = 0x1000;
        MTX_Concat44(&orientationMatrix, transform, transform);
        break;
    case 1:
        v = transform->previousPosition;
    again:
        if (transform->resource->positionCompositionMode != 0) Vec3_SubtractInPlace(&v, pathPosition);
        else Vec3_SubtractInPlace(&v, &transform->position);
        switch (transform->resource->rotationOrder) {
        case 3:
        case 5:
            Mtx_BuildBasisFromXDirection(&orientationMatrix, &v, (u8 *)transform + 0xd0);
            break;
        case 1:
        case 4:
            v.v[0] = -v.v[0];
            v.v[1] = -v.v[1];
            v.v[2] = -v.v[2];
            Mtx_BuildBasisFromXDirection(&orientationMatrix, &v, (u8 *)transform + 0xd0);
            break;
        case 0:
        case 2:
            Mtx_BuildBasisFromZDirection(&orientationMatrix, &v, (u8 *)transform + 0xd0);
            break;
        }
        MTX_Concat44(transform, &orientationMatrix, transform);
        break;
    case 4:
        EfxTransform_EvaluateFirstAttachmentPosition(transform, &v);
        goto again;
    case 5:
        EfxTransform_EvaluateSecondAttachmentPosition(transform, &v);
        goto again;
    }
    if (transform->resource->positionCompositionMode != 0) {
        Mtx_SetCurrent(transform);
        Mtx_TransformPoint(&transform->position, &transform->position);
        Vec3_AddTo(&transform->position, pathPosition);
    }
    transform->unscaledMatrix = transform->scaledMatrix;
    MTX_ScaleApply44(transform, transform, transform->scaleX, transform->scaleY, transform->scaleZ);
    ((s32 *)transform)[0x23] = 0x1000;
    *(EfxTransformBuildVectorCarrier *)((u8 *)transform + 0x30) = transform->position;
    *(EfxTransformBuildVectorCarrier *)((u8 *)transform + 0x70) = transform->position;
}
