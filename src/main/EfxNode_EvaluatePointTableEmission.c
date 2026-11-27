#include "types.h"

typedef struct { s32 x, y, z, w; } V16;
typedef struct { s32 x, y, z; } V12;
typedef struct { u32 m[16]; } EfxEmissionTransformMatrix4x4;

typedef struct { u8 pad0[0x14]; u16 pointCount; u8 pad16[0x20 - 0x16]; V16 *points; } EfxEmissionPointTableView;
typedef struct { u8 pad0[0x4a]; u8 f4a0 : 2; } H;

typedef struct {
    u8 pad0[0x251];
    u8 rotationOrder;
    u8 pad252[0x264 - 0x252];
    u8 a0 : 2;
    u8 emissionRotationMode : 2;
    u8 pointSelectionMode : 2;
    u8 pointTableBasisMode : 2;
    u8 b0 : 5;
    u8 normalizeEmissionVectorBeforeScaling : 1;
} EfxPointTableEmissionResourceView;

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

extern void MI_CpuCopy8(void *, void *, u32);
extern void MTX_Identity44_(void *);
extern u32 rand(void);
extern u32 FX_ModS32(u32, u32);

#pragma opt_propagation off
void EfxNode_EvaluatePointTableEmission(u8 *node, s32 evaluationInputFx12, s32 w)
{
    V16 pointTableRotationAngles;
    V16 emissionRotationAngles;
    V16 s;
    V16 adjacentPoint;
    V16 pointTableScale;
    V16 emissionOffset;
    EfxEmissionTransformMatrix4x4 m2;
    EfxEmissionTransformMatrix4x4 m1;
    /*S*/
    s32 pointTableIndex;
    H *h;
    s32 emissionVectorScaleFx12;
    EfxPointTableEmissionResourceView *nodeResource;
    EfxEmissionPointTableView *p1;
    EfxEmissionPointTableView *pointTable;
    u32 pointIndex;
    EfxEmissionPointTableView *interpolationPointTable;
    EfxEmissionPointTableView *adjacentPointTable;
    s32 evaluationInputWhole;
    /*E*/

    nodeResource = *(EfxPointTableEmissionResourceView **)(node + 0xec);
    evaluationInputWhole = evaluationInputFx12 >> 12;

    emissionRotationAngles = Curve_EvaluateVector((u8 *)nodeResource + 0xa4, evaluationInputWhole);
    pointTableRotationAngles = Curve_EvaluateVector((u8 *)nodeResource + 0x27c, evaluationInputWhole);
    if (gEfxCurrentInstance->f) {
        Vec3_AddTo(&emissionRotationAngles, (u8 *)gEfxCurrentInstance + 0x1a4);
    }
    pointTableScale = Curve_EvaluateVector((u8 *)nodeResource + 0x2b0, evaluationInputWhole);
    emissionVectorScaleFx12 = Curve_EvaluateChannel((u8 *)nodeResource + 0x60, evaluationInputWhole);
    Mtx_BuildFromRotation(&pointTableRotationAngles, &m2, nodeResource->rotationOrder);
    MTX_ScaleApply44(&m2, &m2, pointTableScale.x, pointTableScale.y, pointTableScale.z);
    switch (nodeResource->pointTableBasisMode) {
    case 1:
    case 2:
        break;
    case 3:
        Mtx_BuildBasisFromYDirection(&m1, node + 0x11c, node + 0x12c);
        MTX_Concat44(&m2, &m1, &m2);
    }
    Mtx_SetCurrent(&m2);
    pointTableIndex = 0;
    interpolationPointTable = 0;
    h = *(H **)(node + 0xf0);
    w = Curve_EvaluateChannel((u8 *)nodeResource + 0x2e4, evaluationInputWhole);
    if (w != 0) {
        p1 = ((EfxEmissionPointTableView **)((u8 *)nodeResource + 0x324))[w];
        pointTableIndex = w;
        if (p1 != 0) {
            adjacentPointTable = ((EfxEmissionPointTableView **)((u8 *)nodeResource + 0x324))[w + 1];
            if (adjacentPointTable != 0) {
                w = w - pointTableIndex;
                if (p1->pointCount <= adjacentPointTable->pointCount) interpolationPointTable = adjacentPointTable;
            }
        }
    }
    pointTable = ((EfxEmissionPointTableView **)((u8 *)nodeResource + 0x324))[pointTableIndex];
    if (pointTable == 0) {
        s.x = 0;
        s.y = 0;
        s.z = 0;
    } else {
        switch (nodeResource->pointSelectionMode) {
        case 0:
        case 1:
            return;
        case 2:
        default:
            pointIndex = FX_ModS32(rand(), pointTable->pointCount);
            break;
        case 3:
            pointIndex = *(u16 *)(node + 0x16);
            *(u16 *)(node + 0x16) = pointIndex + 1;
            if (*(u16 *)(node + 0x16) >= pointTable->pointCount) *(u16 *)(node + 0x16) = 0;
            break;
        }
        if (interpolationPointTable != 0) {
            s = pointTable->points[pointIndex];
            adjacentPoint = interpolationPointTable->points[pointIndex];
            Vec3_MultiplyFx32InPlace(&s, 0x1000 - w);
            Vec3_MultiplyFx32InPlace(&adjacentPoint, w);
            Vec3_AddTo(&s, &adjacentPoint);
        } else {
            s = pointTable->points[pointIndex];
        }
    }
    if (h->f4a0 != 0) {
        MI_CpuCopy8(&s, node + 0x6c, 0);
        MTX_Identity44_(&m2);
    } else {
        Mtx_TransformPoint(&s, node + 0x6c);
    }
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
        Mtx_BuildFromRotation(&emissionRotationAngles, &m2, (*(EfxPointTableEmissionResourceView **)(node + 0xec))->rotationOrder);
        MTX_Concat44(&m2, &m1, &m2);
        break;
    }
    MI_CpuCopy8(&m2, node + 0x2c, 0x40);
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
