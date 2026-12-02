#include "types.h"
#include "efx_node.h"

typedef struct { u8 pad0[0x14]; u16 pointCount; u8 pad16[0x20 - 0x16]; EfxElementVec4 *points; } EfxEmissionPointTableView;

typedef struct {
    u8 pad[0x1f2];
    u16 p : 11;
    u16 addInstanceEmissionRotation : 1;
} EfxInstanceRotationFlagView;

extern EfxInstanceRotationFlagView *gEfxCurrentInstance;

extern s32 Curve_EvaluateChannel(EfxCurve *curve, s32 time);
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
extern void EfxNodeResource_ApplyAttachmentTransform(EfxNode *);

extern void MI_CpuCopy8(void *, void *, u32);
extern void MTX_Identity44_(void *);
extern u32 rand(void);
extern u32 FX_ModS32(u32, u32);

#pragma opt_propagation off
void EfxNode_EvaluatePointTableEmission(EfxNode *node, s32 evaluationInputFx12)
{
    EfxElementVec4 pointTableRotationAngles;
    EfxElementVec4 emissionRotationAngles;
    EfxElementVec4 vectorWorkspace;
    EfxElementVec4 adjacentPoint;
    EfxElementVec4 pointTableScale;
    EfxElementVec4 emissionOffset;
    EfxElementMatrix emissionTransformMatrix;
    EfxElementMatrix compositionMatrix;
    /*S*/
    s32 pointTableIndex;
    EfxElementResource *elementResource;
    s32 emissionVectorScaleFx12;
    EfxPointTableNodeResource *nodeResource;
    EfxEmissionPointTableView *basePointTable;
    EfxEmissionPointTableView *pointTable;
    u32 pointIndex;
    EfxEmissionPointTableView *interpolationPointTable;
    EfxEmissionPointTableView *adjacentPointTable;
    s32 evaluationInputWhole, tableSelector;
    /*E*/

    nodeResource = (EfxPointTableNodeResource *)node->nodeResource;
    evaluationInputWhole = evaluationInputFx12 >> 12;

    emissionRotationAngles = Curve_EvaluateVector(&nodeResource->base.emissionRotation, evaluationInputWhole);
    pointTableRotationAngles = Curve_EvaluateVector(&nodeResource->rotation, evaluationInputWhole);
    if (gEfxCurrentInstance->addInstanceEmissionRotation) {
        Vec3_AddTo(&emissionRotationAngles, (u8 *)gEfxCurrentInstance + 0x1a4);
    }
    pointTableScale = Curve_EvaluateVector(&nodeResource->scale, evaluationInputWhole);
    emissionVectorScaleFx12 = Curve_EvaluateChannel(&nodeResource->base.emissionSpeed, evaluationInputWhole);
    Mtx_BuildFromRotation(&pointTableRotationAngles, &emissionTransformMatrix, nodeResource->base.rotationOrder);
    MTX_ScaleApply44(&emissionTransformMatrix, &emissionTransformMatrix, pointTableScale.x, pointTableScale.y, pointTableScale.z);
    switch (nodeResource->base.basisMode) {
    case 1:
    case 2:
        break;
    case 3:
        Mtx_BuildBasisFromYDirection(&compositionMatrix, &node->emissionDirection, &node->basisReference);
        MTX_Concat44(&emissionTransformMatrix, &compositionMatrix, &emissionTransformMatrix);
    }
    Mtx_SetCurrent(&emissionTransformMatrix);
    pointTableIndex = 0;
    interpolationPointTable = 0;
    elementResource = node->elementResource;
    tableSelector = Curve_EvaluateChannel(&nodeResource->tableSelector, evaluationInputWhole);
    if (tableSelector != 0) {
        basePointTable = (EfxEmissionPointTableView *)nodeResource->pointTables[tableSelector];
        pointTableIndex = tableSelector;
        if (basePointTable != 0) {
            adjacentPointTable = (EfxEmissionPointTableView *)nodeResource->pointTables[tableSelector + 1];
            if (adjacentPointTable != 0) {
                tableSelector = tableSelector - pointTableIndex;
                if (basePointTable->pointCount <= adjacentPointTable->pointCount) interpolationPointTable = adjacentPointTable;
            }
        }
    }
    pointTable = (EfxEmissionPointTableView *)nodeResource->pointTables[pointTableIndex];
    if (pointTable == 0) {
        vectorWorkspace.x = 0;
        vectorWorkspace.y = 0;
        vectorWorkspace.z = 0;
    } else {
        switch (nodeResource->base.samplingMode) {
        case 0:
        case 1:
            return;
        case 2:
        default:
            pointIndex = FX_ModS32(rand(), pointTable->pointCount);
            break;
        case 3:
            pointIndex = node->sequentialSampleIndex;
            node->sequentialSampleIndex = pointIndex + 1;
            if (node->sequentialSampleIndex >= pointTable->pointCount) node->sequentialSampleIndex = 0;
            break;
        }
        if (interpolationPointTable != 0) {
            vectorWorkspace = pointTable->points[pointIndex];
            adjacentPoint = interpolationPointTable->points[pointIndex];
            Vec3_MultiplyFx32InPlace(&vectorWorkspace, 0x1000 - tableSelector);
            Vec3_MultiplyFx32InPlace(&adjacentPoint, tableSelector);
            Vec3_AddTo(&vectorWorkspace, &adjacentPoint);
        } else {
            vectorWorkspace = pointTable->points[pointIndex];
        }
    }
    if (elementResource->skipPointTableTransform != 0) {
        MI_CpuCopy8(&vectorWorkspace, &node->emissionPosition, 0);
        MTX_Identity44_(&emissionTransformMatrix);
    } else {
        Mtx_TransformPoint(&vectorWorkspace, &node->emissionPosition);
    }
    emissionOffset = Curve_EvaluateVector(&nodeResource->base.emissionPosition, evaluationInputWhole);
    Vec3_AddTo(&node->emissionPosition, &emissionOffset);
    switch (nodeResource->base.rotationMode) {
    case 0:
        Mtx_BuildFromRotation(&emissionRotationAngles, &emissionTransformMatrix, nodeResource->base.rotationOrder);
        break;
    case 1:
        Mtx_BuildFromRotation(&emissionRotationAngles, &compositionMatrix, nodeResource->base.rotationOrder);
        MTX_Concat44(&compositionMatrix, &emissionTransformMatrix, &emissionTransformMatrix);
        break;
    case 2:
        Vec3_NormalizeWithZeroW(&node->emissionDirection);
        Mtx_BuildBasisFromXDirection(&compositionMatrix, &node->emissionDirection, &node->basisReference);
        Mtx_BuildFromRotation(&emissionRotationAngles, &emissionTransformMatrix, node->nodeResource->rotationOrder);
        MTX_Concat44(&emissionTransformMatrix, &compositionMatrix, &emissionTransformMatrix);
        break;
    }
    MI_CpuCopy8(&emissionTransformMatrix, &node->emissionMatrix, 0x40);
    EfxNodeResource_ApplyAttachmentTransform(node);
    Mtx_SetCurrent(&node->emissionMatrix);
    if (nodeResource->base.normalizeEmissionVector) {
        vectorWorkspace.x = 0x1000;
        vectorWorkspace.y = 0;
        vectorWorkspace.z = 0;
        Mtx_TransformPoint(&vectorWorkspace, &node->positionDelta);
        Vec3_NormalizeWithZeroW(&node->positionDelta);
        Vec3_MultiplyFx32InPlace(&node->positionDelta, emissionVectorScaleFx12);
    } else {
        vectorWorkspace.x = emissionVectorScaleFx12;
        vectorWorkspace.y = 0;
        vectorWorkspace.z = 0;
        Mtx_TransformPoint(&vectorWorkspace, &node->positionDelta);
    }
}
