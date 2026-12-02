#include "types.h"
#include "efx_node.h"

typedef struct {
    u8 pad[0x1f2];
    u16 p : 11;
    u16 addInstanceEmissionRotation : 1;
} EfxInstanceRotationFlagView;

extern EfxInstanceRotationFlagView *gEfxCurrentInstance;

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
extern void EfxNodeResource_ApplyAttachmentTransform(EfxNode *);

void EfxNode_EvaluateDiscreteRadialEmission(EfxNode *node, s32 evaluationInputFx12)
{
    EfxDiscreteRadialNodeResource *nodeResource = (EfxDiscreteRadialNodeResource *)node->nodeResource;
    EfxElementVec4 radialRotationAngles;
    EfxElementVec4 emissionRotationAngles;
    EfxElementVec4 vectorWorkspace;
    EfxElementVec4 radialScale;
    EfxElementVec4 emissionOffset;
    EfxElementMatrix emissionTransformMatrix;
    EfxElementMatrix compositionMatrix;
    /*S*/
    s32 radialStepCount;
    s32 emissionVectorScaleFx12;
    s32 radialOffset;
    s32 radialStepIndex;
    s32 evaluationInputWhole = evaluationInputFx12 >> 12;
    /*E*/

    emissionRotationAngles = Curve_EvaluateVector(&nodeResource->base.emissionRotation, evaluationInputWhole);
    radialOffset = Curve_EvaluateChannel(&nodeResource->radius, evaluationInputWhole);
    radialStepCount = Curve_EvaluateLinearIntegerChannel(&nodeResource->stepCount, evaluationInputWhole);
    radialRotationAngles = Curve_EvaluateVector(&nodeResource->rotation, evaluationInputWhole);
    if (gEfxCurrentInstance->addInstanceEmissionRotation) {
        Vec3_AddTo(&emissionRotationAngles, (u8 *)gEfxCurrentInstance + 0x1a4);
    }
    radialScale = Curve_EvaluateVector(&nodeResource->scale, evaluationInputWhole);
    emissionVectorScaleFx12 = Curve_EvaluateChannel(&nodeResource->base.emissionSpeed, evaluationInputWhole);
    if (radialStepCount == 0) return;
    Mtx_BuildFromRotation(&radialRotationAngles, &emissionTransformMatrix, nodeResource->base.rotationOrder);
    MTX_ScaleApply44(&emissionTransformMatrix, &emissionTransformMatrix, radialScale.x, radialScale.y, radialScale.z);
    switch (nodeResource->base.basisMode) {
    case 1:
    case 2:
        break;
    case 3:
        Mtx_BuildBasisFromYDirection(&compositionMatrix, &node->emissionDirection, &node->basisReference);
        MTX_Concat44(&emissionTransformMatrix, &compositionMatrix, &emissionTransformMatrix);
    }
    switch (nodeResource->base.samplingMode) {
    case 0:
    case 1:
    case 2:
    default:
        radialStepIndex = Rand_NextBelowForEffects(radialStepCount);
        break;
    case 3:
        radialStepIndex = node->sequentialSampleIndex++;
        if (node->sequentialSampleIndex >= radialStepCount) node->sequentialSampleIndex = 0;
        break;
    }
    vectorWorkspace.y = (radialStepIndex << 16) / radialStepCount;
    vectorWorkspace.x = 0;
    vectorWorkspace.z = 0;
    Mtx_BuildFromRotation(&vectorWorkspace, &compositionMatrix, nodeResource->base.rotationOrder);
    MTX_Concat44(&compositionMatrix, &emissionTransformMatrix, &emissionTransformMatrix);
    Mtx_SetCurrent(&emissionTransformMatrix);
    vectorWorkspace.y = 0;
    vectorWorkspace.z = 0;
    vectorWorkspace.x = radialOffset;
    Mtx_TransformPoint(&vectorWorkspace, &node->emissionPosition);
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
    node->emissionMatrix = emissionTransformMatrix;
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
