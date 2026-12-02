#include "types.h"
#include "efx_node.h"

extern s32 Curve_EvaluateChannel(void *channel, s32 x);
extern void Vec3_AddTo(void *a, void *b);
extern void Mtx_BuildFromRotation(void *rotationAngles, void *matrix, s32 rotationOrder);
extern void Mtx_BuildBasisFromYDirection(void *out, void *b, void *referenceVectorInOut);
extern void Mtx_BuildBasisFromXDirection(void *out, void *b, void *c);
extern void Vec3_NormalizeWithZeroW(void *a);
extern s32 Rand_NextBelow(s32 n);
extern void Mtx_SetCurrent(void *source);
extern void Mtx_TransformPoint(void *src, void *out);
extern void Vec3_MultiplyFx32InPlace(void *a, s32 k);
extern void MTX_Concat44(void *a, void *b, void *c);
extern void MTX_ScaleApply44(void *src, void *dst, s32 x, s32 y, s32 z);
extern void EfxNodeResource_ApplyAttachmentTransform(EfxNode *node);

extern s32 Rand_NextBelowForEffects(s32 n);

typedef struct { u8 pad[0x1f2]; u16 f1f2_a : 11; u16 useInstanceRotationOffset : 1; } EfxBoxEmissionInstanceFlagView;
extern EfxBoxEmissionInstanceFlagView *gEfxCurrentInstance;

void EfxNode_EvaluateBoxEmission(EfxNode *node, s32 evaluationInputFx12)
{
    EfxElementVec4 boxRotationAngles;
    EfxElementVec4 emissionRotationAngles;
    s32 emissionVectorWorkspace[4];
    EfxElementVec4 boxScale;
    EfxElementVec4 boxDimensions;
    EfxElementVec4 emissionOffset;
    EfxElementMatrix emissionTransformMatrix;
    EfxElementMatrix compositionMatrix;
    EfxBoxNodeResource *nodeResource;
    s32 emissionVectorScaleFx12;
    s32 evaluationInputWhole;
    nodeResource = (EfxBoxNodeResource *)node->nodeResource;
    evaluationInputWhole = evaluationInputFx12 >> 12;
    emissionRotationAngles = Curve_EvaluateVector(&nodeResource->base.emissionRotation, evaluationInputWhole);
    boxDimensions = Curve_EvaluateVector(&nodeResource->dimensions, evaluationInputWhole);
    boxRotationAngles = Curve_EvaluateVector(&nodeResource->rotation, evaluationInputWhole);
    if (gEfxCurrentInstance->useInstanceRotationOffset) {
        Vec3_AddTo(&emissionRotationAngles, (u8 *)gEfxCurrentInstance + 0x1a4);
    }
    boxScale = Curve_EvaluateVector(&nodeResource->scale, evaluationInputWhole);
    emissionVectorScaleFx12 = Curve_EvaluateChannel(&nodeResource->base.emissionSpeed, evaluationInputWhole);
    Mtx_BuildFromRotation(&boxRotationAngles, &emissionTransformMatrix, nodeResource->base.rotationOrder);
    MTX_ScaleApply44(&emissionTransformMatrix, &emissionTransformMatrix, boxScale.x, boxScale.y, boxScale.z);
    if (nodeResource->base.basisMode != 1 && nodeResource->base.basisMode != 2 && nodeResource->base.basisMode == 3) {
        Mtx_BuildBasisFromYDirection(&compositionMatrix, &node->emissionDirection, &node->basisReference);
        MTX_Concat44(&emissionTransformMatrix, &compositionMatrix, &emissionTransformMatrix);
    }
    Mtx_SetCurrent(&emissionTransformMatrix);
    switch (nodeResource->base.samplingMode) {
    case 0:
        emissionVectorWorkspace[0] = Rand_NextBelow(boxDimensions.x) - boxDimensions.x / 2;
        emissionVectorWorkspace[1] = Rand_NextBelow(boxDimensions.y);
        emissionVectorWorkspace[2] = Rand_NextBelow(boxDimensions.z) - boxDimensions.z / 2;
        break;
    case 1:
        switch (Rand_NextBelowForEffects(6)) {
        case 0:
            emissionVectorWorkspace[0] = Rand_NextBelow(boxDimensions.x);
            emissionVectorWorkspace[1] = Rand_NextBelow(boxDimensions.y);
            emissionVectorWorkspace[2] = boxDimensions.z;
            break;
        case 1:
            emissionVectorWorkspace[0] = boxDimensions.x;
            emissionVectorWorkspace[1] = Rand_NextBelow(boxDimensions.y);
            emissionVectorWorkspace[2] = Rand_NextBelow(boxDimensions.z);
            break;
        case 2:
            emissionVectorWorkspace[0] = Rand_NextBelow(boxDimensions.x);
            emissionVectorWorkspace[1] = boxDimensions.y;
            emissionVectorWorkspace[2] = Rand_NextBelow(boxDimensions.z);
            break;
        case 3:
            emissionVectorWorkspace[0] = Rand_NextBelow(boxDimensions.x);
            emissionVectorWorkspace[1] = Rand_NextBelow(boxDimensions.y);
            emissionVectorWorkspace[2] = 0;
            break;
        case 4:
            emissionVectorWorkspace[0] = 0;
            emissionVectorWorkspace[1] = Rand_NextBelow(boxDimensions.y);
            emissionVectorWorkspace[2] = Rand_NextBelow(boxDimensions.z);
            break;
        case 5:
            emissionVectorWorkspace[0] = Rand_NextBelow(boxDimensions.x);
            emissionVectorWorkspace[1] = 0;
            emissionVectorWorkspace[2] = Rand_NextBelow(boxDimensions.z);
            break;
        }
        emissionVectorWorkspace[0] = emissionVectorWorkspace[0] - boxDimensions.x / 2;
        emissionVectorWorkspace[2] = emissionVectorWorkspace[2] - boxDimensions.z / 2;
        break;
    case 2: {
        s32 cornerSelectionBits;
        emissionVectorWorkspace[0] = 0;
        emissionVectorWorkspace[1] = 0;
        emissionVectorWorkspace[2] = 0;
        cornerSelectionBits = Rand_NextBelowForEffects(8);
        if (cornerSelectionBits & 1) emissionVectorWorkspace[0] = boxDimensions.x;
        if (cornerSelectionBits & 2) emissionVectorWorkspace[1] = boxDimensions.y;
        if (cornerSelectionBits & 4) emissionVectorWorkspace[2] = boxDimensions.z;
        emissionVectorWorkspace[0] = emissionVectorWorkspace[0] - boxDimensions.x / 2;
        emissionVectorWorkspace[2] = emissionVectorWorkspace[2] - boxDimensions.z / 2;
        break;
    }
    case 3:
        break;
    }
    switch (nodeResource->base.verticalSamplingMode) {
    case 0:
        emissionVectorWorkspace[1] = emissionVectorWorkspace[1] - boxDimensions.y / 2;
        break;
    case 1:
        emissionVectorWorkspace[1] = emissionVectorWorkspace[1] - boxDimensions.y;
        break;
    case 2:
        break;
    }
    Mtx_TransformPoint(emissionVectorWorkspace, &node->emissionPosition);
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
        emissionVectorWorkspace[0] = 0x1000;
        emissionVectorWorkspace[1] = 0;
        emissionVectorWorkspace[2] = 0;
        Mtx_TransformPoint(emissionVectorWorkspace, &node->positionDelta);
        Vec3_NormalizeWithZeroW(&node->positionDelta);
        Vec3_MultiplyFx32InPlace(&node->positionDelta, emissionVectorScaleFx12);
    } else {
        emissionVectorWorkspace[0] = emissionVectorScaleFx12;
        emissionVectorWorkspace[1] = 0;
        emissionVectorWorkspace[2] = 0;
        Mtx_TransformPoint(emissionVectorWorkspace, &node->positionDelta);
    }
}
