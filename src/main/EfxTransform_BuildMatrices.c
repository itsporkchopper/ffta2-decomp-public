#include "types.h"

typedef struct { s32 v[4]; } V;
typedef struct { s32 m[16]; } Mt;
typedef struct { u8 pad[0x9e]; u8 a2; u8 a3; u8 a0; u8 a1; } P;
typedef struct {
    Mt scaledMatrix;
    Mt unscaledMatrix;
    V position;
    u8 pad90[0x20];
    s32 scaleX;
    s32 scaleY;
    s32 scaleZ;
    u8 padbc[4];
    V previousPosition;
    u8 padd0[0x10];
    P *resource;
} S;

extern void Mtx_BuildFromRotation(void *a, void *b, s32 c);
extern void Vec3_AddTo(void *a, void *b);
extern void Vec3_SubtractInPlace(void *a, void *b);
extern void Mtx_BuildBasisFromXDirection(void *a, void *b, void *c);
extern void Mtx_BuildBasisFromZDirection(void *a, void *b, void *c);
extern void Mtx_SetCurrent(void *a);
extern void Mtx_TransformPoint(void *a, void *b);
extern void MTX_Concat44(void *a, void *b, void *c);
extern void MTX_ScaleApply44(void *a, void *b, s32 c, s32 d, s32 e);
extern void EfxTransform_EvaluateFirstAttachmentMatrix(void *self, void *v);
extern void EfxTransform_EvaluateSecondAttachmentMatrix(void *self, void *v);
extern void EfxTransform_EvaluateFirstAttachmentPosition(void *self, void *v);
extern void EfxTransform_EvaluateSecondAttachmentPosition(void *self, void *v);

void EfxTransform_BuildMatrices(S *transform, void *pathPosition)
{
    V v;
    Mt orientationMatrix;
    Mtx_BuildFromRotation((u8 *)transform + 0x90, transform, transform->resource->a0);
    if (transform->resource->a1 == 0) Vec3_AddTo(&transform->position, pathPosition);
    switch (transform->resource->a3) {
    case 2:
        EfxTransform_EvaluateFirstAttachmentMatrix(transform, &orientationMatrix);
        orientationMatrix.m[12] = 0;
        orientationMatrix.m[13] = 0;
        orientationMatrix.m[14] = 0;
        orientationMatrix.m[15] = 0x1000;
        MTX_Concat44(&orientationMatrix, transform, transform);
        break;
    case 3:
        EfxTransform_EvaluateSecondAttachmentMatrix(transform, &orientationMatrix);
        orientationMatrix.m[12] = 0;
        orientationMatrix.m[13] = 0;
        orientationMatrix.m[14] = 0;
        orientationMatrix.m[15] = 0x1000;
        MTX_Concat44(&orientationMatrix, transform, transform);
        break;
    case 1:
        v = transform->previousPosition;
    again:
        if (transform->resource->a1 != 0) Vec3_SubtractInPlace(&v, pathPosition);
        else Vec3_SubtractInPlace(&v, &transform->position);
        switch (transform->resource->a0) {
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
    if (transform->resource->a1 != 0) {
        Mtx_SetCurrent(transform);
        Mtx_TransformPoint(&transform->position, &transform->position);
        Vec3_AddTo(&transform->position, pathPosition);
    }
    transform->unscaledMatrix = transform->scaledMatrix;
    MTX_ScaleApply44(transform, transform, transform->scaleX, transform->scaleY, transform->scaleZ);
    ((s32 *)transform)[0x23] = 0x1000;
    *(V *)((u8 *)transform + 0x30) = transform->position;
    *(V *)((u8 *)transform + 0x70) = transform->position;
}
