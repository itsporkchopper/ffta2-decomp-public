#include "types.h"

typedef struct { s32 x, y, z, w; } V16;
typedef struct { s32 x, y, z; } V12;
typedef struct { u32 elements[16]; } EfxEmissionTransformMatrix4x4;

typedef struct {
    u8 pad0[0x251];
    u8 rotationOrder;
    u8 pad252[0x264 - 0x252];
    u8 a0 : 2;
    u8 emissionRotationMode : 2;
    u8 radialStepSelectionMode : 2;
    u8 radialBasisMode : 2;
    u8 b0 : 5;
    u8 normalizeEmissionVectorBeforeScaling : 1;
} EfxDiscreteRadialEmissionResourceView;

typedef struct {
    u8 pad[0x1f2];
    u16 p : 11;
    u16 f : 1;
} G;

extern G *gEfxCurrentInstance;

extern V16 Curve_EvaluateVector(void *, u32);
extern s32 Curve_EvaluateChannel(void *, s32);
extern s32 Curve_EvaluateLinearIntegerChannel(void *, s32);
extern s32 Rand_NextBelowForEffects(s32);
extern void Mtx_BuildBasisFromYDirection(void *, void *, void *);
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

void EfxNode_EvaluateDiscreteRadialEmission(u8 *node, s32 evaluationInputFx12)
{
    EfxDiscreteRadialEmissionResourceView *nodeResource = *(EfxDiscreteRadialEmissionResourceView **)(node + 0xec);
    s32 evaluationInputWhole = evaluationInputFx12 >> 12;
    V16 radialRotationAngles;
    V16 emissionRotationAngles;
    V16 s;
    V16 radialScale;
    V16 emissionOffset;
    EfxEmissionTransformMatrix4x4 m2;
    EfxEmissionTransformMatrix4x4 m1;
    /*S*/
    s32 radialStepCount;
    s32 emissionVectorScaleFx12;
    s32 radialOffset;
    s32 radialStepIndex;
    /*E*/

    emissionRotationAngles = Curve_EvaluateVector((u8 *)nodeResource + 0xa4, evaluationInputWhole);
    radialOffset = Curve_EvaluateChannel((u8 *)nodeResource + 0x27c, evaluationInputWhole);
    radialStepCount = Curve_EvaluateLinearIntegerChannel((u8 *)nodeResource + 0x28c, evaluationInputWhole);
    radialRotationAngles = Curve_EvaluateVector((u8 *)nodeResource + 0x29c, evaluationInputWhole);
    if (gEfxCurrentInstance->f) {
        Vec3_AddTo(&emissionRotationAngles, (u8 *)gEfxCurrentInstance + 0x1a4);
    }
    radialScale = Curve_EvaluateVector((u8 *)nodeResource + 0x2d0, evaluationInputWhole);
    emissionVectorScaleFx12 = Curve_EvaluateChannel((u8 *)nodeResource + 0x60, evaluationInputWhole);
    if (radialStepCount == 0) return;
    Mtx_BuildFromRotation(&radialRotationAngles, &m2, nodeResource->rotationOrder);
    MTX_ScaleApply44(&m2, &m2, radialScale.x, radialScale.y, radialScale.z);
    switch (nodeResource->radialBasisMode) {
    case 1:
    case 2:
        break;
    case 3:
        Mtx_BuildBasisFromYDirection(&m1, node + 0x11c, node + 0x12c);
        MTX_Concat44(&m2, &m1, &m2);
    }
    switch (nodeResource->radialStepSelectionMode) {
    case 0:
    case 1:
    case 2:
    default:
        radialStepIndex = Rand_NextBelowForEffects(radialStepCount);
        break;
    case 3:
        radialStepIndex = (*(u16 *)(node + 0x16))++;
        if (*(u16 *)(node + 0x16) >= radialStepCount) *(u16 *)(node + 0x16) = 0;
        break;
    }
    s.y = (radialStepIndex << 16) / radialStepCount;
    s.x = 0;
    s.z = 0;
    Mtx_BuildFromRotation(&s, &m1, nodeResource->rotationOrder);
    MTX_Concat44(&m1, &m2, &m2);
    Mtx_SetCurrent(&m2);
    s.y = 0;
    s.z = 0;
    s.x = radialOffset;
    Mtx_TransformPoint(&s, node + 0x6c);
    emissionOffset = Curve_EvaluateVector((u8 *)nodeResource + 0x70, evaluationInputWhole);
    Vec3_AddTo(node + 0x6c, &emissionOffset);
    switch (nodeResource->emissionRotationMode) {
    case 0:
        Mtx_BuildFromRotation(&emissionRotationAngles, &m2, nodeResource->rotationOrder);
        break;
    case 1:
        Mtx_BuildFromRotation(&emissionRotationAngles, &m1, nodeResource->rotationOrder);
        MTX_Concat44(&m1, &m2, &m2);
        break;
    case 2:
        Vec3_NormalizeWithZeroW(node + 0x11c);
        Mtx_BuildBasisFromXDirection(&m1, node + 0x11c, node + 0x12c);
        Mtx_BuildFromRotation(&emissionRotationAngles, &m2, (*(EfxDiscreteRadialEmissionResourceView **)(node + 0xec))->rotationOrder);
        MTX_Concat44(&m2, &m1, &m2);
        break;
    }
    *(EfxEmissionTransformMatrix4x4 *)(node + 0x2c) = m2;
    EfxNodeResource_ApplyAttachmentTransform(node);
    Mtx_SetCurrent(node + 0x2c);
    if (nodeResource->normalizeEmissionVectorBeforeScaling) {
        s.x = 0x1000;
        s.y = 0;
        s.z = 0;
        Mtx_TransformPoint(&s, node + 0x7c);
        Vec3_NormalizeWithZeroW(node + 0x7c);
        Vec3_MultiplyFx32InPlace(node + 0x7c, emissionVectorScaleFx12);
    } else {
        s.x = emissionVectorScaleFx12;
        s.y = 0;
        s.z = 0;
        Mtx_TransformPoint(&s, node + 0x7c);
    }
}
