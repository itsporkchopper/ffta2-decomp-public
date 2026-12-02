#include "types.h"
#include "efx_node.h"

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
extern void EfxNodeResource_ApplyAttachmentTransform(EfxNode *node);

typedef struct { u8 pad[0x1f2]; u16 f1f2_a : 11; u16 useInstanceRotationOffset : 1; } PlanarEmissionInstanceRotationView;
extern PlanarEmissionInstanceRotationView *gEfxCurrentInstance;

void EfxNode_EvaluatePlanarRadialEmission(EfxNode *node, s32 evaluationInputFx12)
{
    EfxElementVec4 radialRotationSample;
    EfxElementVec4 emissionRotationSample;
    s32 vectorWorkspace[4];
    EfxElementVec4 planarScaleSample;
    EfxElementVec4 emissionPositionOffsetSample;
    EfxElementMatrix emissionTransformMatrix;
    EfxElementMatrix compositionMatrix;
    EfxPlanarRadialNodeResource *nodeResource;
    s32 directionScaleFx12;
    s32 radialOffsetFx12;
    s32 yRotationVariationRange;
    s32 baseRadialOffsetFx12;
    s32 evaluationIndex;
    nodeResource = (EfxPlanarRadialNodeResource *)node->nodeResource;
    evaluationIndex = evaluationInputFx12 >> 12;
    emissionRotationSample = Curve_EvaluateVector(&nodeResource->base.emissionRotation, evaluationIndex);
    baseRadialOffsetFx12 = Curve_EvaluateChannel(&nodeResource->baseRadius, evaluationIndex);
    radialOffsetFx12 = Curve_EvaluateChannel(&nodeResource->radius, evaluationIndex);
    yRotationVariationRange = Curve_EvaluateChannel(&nodeResource->yRotationRange, evaluationIndex);
    radialRotationSample = Curve_EvaluateVector(&nodeResource->radialRotation, evaluationIndex);
    if (gEfxCurrentInstance->useInstanceRotationOffset) {
        Vec3_AddTo(&emissionRotationSample, (u8 *)gEfxCurrentInstance + 0x1a4);
    }
    planarScaleSample = Curve_EvaluateVector(&nodeResource->scale, evaluationIndex);
    planarScaleSample.y = 0x1000;
    directionScaleFx12 = Curve_EvaluateChannel(&nodeResource->base.emissionSpeed, evaluationIndex);
    Mtx_BuildFromRotation(&radialRotationSample, &emissionTransformMatrix, nodeResource->base.rotationOrder);
    MTX_ScaleApply44(&emissionTransformMatrix, &emissionTransformMatrix, planarScaleSample.x, planarScaleSample.y, planarScaleSample.z);
    if (nodeResource->base.basisMode != 1 && nodeResource->base.basisMode != 2 && nodeResource->base.basisMode == 3) {
        Mtx_BuildBasisFromYDirection(&compositionMatrix, &node->emissionDirection, &node->basisReference);
        MTX_Concat44(&emissionTransformMatrix, &compositionMatrix, &emissionTransformMatrix);
    }
    if (yRotationVariationRange != 0) {
        vectorWorkspace[0] = 0;
        vectorWorkspace[1] = Rand_NextBelow(yRotationVariationRange) - yRotationVariationRange / 2;
        vectorWorkspace[2] = 0;
        Mtx_BuildFromRotation(vectorWorkspace, &compositionMatrix, nodeResource->base.rotationOrder);
        MTX_Concat44(&compositionMatrix, &emissionTransformMatrix, &emissionTransformMatrix);
    }
    Mtx_SetCurrent(&emissionTransformMatrix);
    switch (nodeResource->base.samplingMode) {
    case 0:
        radialOffsetFx12 = Rand_NextBelow(radialOffsetFx12);
        break;
    case 1:
    case 2:
    case 3:
        break;
    }
    vectorWorkspace[0] = baseRadialOffsetFx12 + radialOffsetFx12;
    vectorWorkspace[1] = 0;
    vectorWorkspace[2] = 0;
    Mtx_TransformPoint(vectorWorkspace, &node->emissionPosition);
    emissionPositionOffsetSample = Curve_EvaluateVector(&nodeResource->base.emissionPosition, evaluationIndex);
    Vec3_AddTo(&node->emissionPosition, &emissionPositionOffsetSample);
    switch (nodeResource->base.rotationMode) {
    case 0:
        Mtx_BuildFromRotation(&emissionRotationSample, &emissionTransformMatrix, nodeResource->base.rotationOrder);
        break;
    case 1:
        Mtx_BuildFromRotation(&emissionRotationSample, &compositionMatrix, nodeResource->base.rotationOrder);
        MTX_Concat44(&compositionMatrix, &emissionTransformMatrix, &emissionTransformMatrix);
        break;
    case 2:
        Vec3_NormalizeWithZeroW(&node->emissionDirection);
        Mtx_BuildBasisFromXDirection(&compositionMatrix, &node->emissionDirection, &node->basisReference);
        Mtx_BuildFromRotation(&emissionRotationSample, &emissionTransformMatrix, node->nodeResource->rotationOrder);
        MTX_Concat44(&emissionTransformMatrix, &compositionMatrix, &emissionTransformMatrix);
        break;
    }
    node->emissionMatrix = emissionTransformMatrix;
    EfxNodeResource_ApplyAttachmentTransform(node);
    Mtx_SetCurrent(&node->emissionMatrix);
    if (nodeResource->base.normalizeEmissionVector) {
        vectorWorkspace[0] = 0x1000;
        vectorWorkspace[1] = 0;
        vectorWorkspace[2] = 0;
        Mtx_TransformPoint(vectorWorkspace, &node->positionDelta);
        Vec3_NormalizeWithZeroW(&node->positionDelta);
        Vec3_MultiplyFx32InPlace(&node->positionDelta, directionScaleFx12);
    } else {
        vectorWorkspace[0] = directionScaleFx12;
        vectorWorkspace[1] = 0;
        vectorWorkspace[2] = 0;
        Mtx_TransformPoint(vectorWorkspace, &node->positionDelta);
    }
}
