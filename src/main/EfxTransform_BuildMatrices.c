#include "efx_transform_attachment.h"

extern void Mtx_BuildFromRotation(void *rotationAngles, void *matrixOut, s32 rotationOrder);
extern void Vec3_AddTo(void *destinationVector, void *sourceVector);
extern void Vec3_SubtractInPlace(void *destinationVector, void *sourceVector);
extern void Mtx_BuildBasisFromXDirection(void *matrixOut, void *direction, void *referenceVectorInOut);
extern void Mtx_BuildBasisFromZDirection(void *matrixOut, void *direction, void *referenceVectorInOut);
extern void Mtx_SetCurrent(void *sourceMatrix);
extern void Mtx_TransformPoint(void *sourcePoint, void *pointOut);
extern void MTX_Concat44(void *leftMatrix, void *rightMatrix, void *matrixOut);
extern void MTX_ScaleApply44(void *sourceMatrix, void *matrixOut, s32 scaleXFx12, s32 scaleYFx12, s32 scaleZFx12);

void EfxTransform_BuildMatrices(EfxTransformAttachmentState *transform, EfxElementVec4 *pathPosition)
{
    EfxElementVec4 direction;
    EfxElementMatrix orientationMatrix;
    Mtx_BuildFromRotation(&transform->rotation, &transform->scaledMatrix, transform->resource->rotationOrder);
    if (transform->resource->positionCompositionMode == 0) Vec3_AddTo(&transform->position, pathPosition);
    switch (transform->resource->orientationMode) {
    case 2:
        EfxTransform_EvaluateFirstAttachmentMatrix(transform, &orientationMatrix);
        orientationMatrix.rows[3].x = 0;
        orientationMatrix.rows[3].y = 0;
        orientationMatrix.rows[3].z = 0;
        orientationMatrix.rows[3].w = 0x1000;
        MTX_Concat44(&orientationMatrix, &transform->scaledMatrix, &transform->scaledMatrix);
        break;
    case 3:
        EfxTransform_EvaluateSecondAttachmentMatrix(transform, &orientationMatrix);
        orientationMatrix.rows[3].x = 0;
        orientationMatrix.rows[3].y = 0;
        orientationMatrix.rows[3].z = 0;
        orientationMatrix.rows[3].w = 0x1000;
        MTX_Concat44(&orientationMatrix, &transform->scaledMatrix, &transform->scaledMatrix);
        break;
    case 1:
        direction = transform->previousPosition;
    again:
        if (transform->resource->positionCompositionMode != 0) Vec3_SubtractInPlace(&direction, pathPosition);
        else Vec3_SubtractInPlace(&direction, &transform->position);
        switch (transform->resource->rotationOrder) {
        case 3:
        case 5:
            Mtx_BuildBasisFromXDirection(&orientationMatrix, &direction, &transform->basisReference);
            break;
        case 1:
        case 4:
            direction.x = -direction.x;
            direction.y = -direction.y;
            direction.z = -direction.z;
            Mtx_BuildBasisFromXDirection(&orientationMatrix, &direction, &transform->basisReference);
            break;
        case 0:
        case 2:
            Mtx_BuildBasisFromZDirection(&orientationMatrix, &direction, &transform->basisReference);
            break;
        }
        MTX_Concat44(&transform->scaledMatrix, &orientationMatrix, &transform->scaledMatrix);
        break;
    case 4:
        EfxTransform_EvaluateFirstAttachmentPosition(transform, &direction);
        goto again;
    case 5:
        EfxTransform_EvaluateSecondAttachmentPosition(transform, &direction);
        goto again;
    }
    if (transform->resource->positionCompositionMode != 0) {
        Mtx_SetCurrent(&transform->scaledMatrix);
        Mtx_TransformPoint(&transform->position, &transform->position);
        Vec3_AddTo(&transform->position, pathPosition);
    }
    transform->unscaledMatrix = transform->scaledMatrix;
    MTX_ScaleApply44(&transform->scaledMatrix, &transform->scaledMatrix, transform->scale.x, transform->scale.y, transform->scale.z);
    transform->position.w = 0x1000;
    transform->scaledMatrix.rows[3] = transform->position;
    transform->unscaledMatrix.rows[3] = transform->position;
}
