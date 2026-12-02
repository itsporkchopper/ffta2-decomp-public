#include "types.h"
#include "efx_node.h"

extern s32 Curve_EvaluateChannel(void *channel, s32 evaluationIndex);
extern void Vec3_AddTo(void *destination, void *addend);
extern void Mtx_BuildFromRotation(void *rotationAngles, void *matrixOut, s32 rotationOrder);
extern void Mtx_BuildBasisFromXDirection(void *matrixOut, void *xDirection, void *referenceAxisInOut);
extern void Vec3_NormalizeWithZeroW(void *vectorInOut);
extern void Mtx_SetCurrent(void *matrix);
extern void Mtx_TransformPoint(void *sourcePoint, void *pointOut);
extern void Vec3_MultiplyFx32InPlace(void *vectorInOut, s32 factorFx12);
extern void MTX_Concat44(void *leftMatrix, void *rightMatrix, void *matrixOut);
extern void EfxNodeResource_ApplyAttachmentTransform(EfxNode *node);

typedef struct { u8 pad[0x1f2]; u16 f1f2_a : 11; u16 addInstanceEmissionRotation : 1; } SingleDirectionEmissionInstanceRotationFlagView;
extern SingleDirectionEmissionInstanceRotationFlagView *gEfxCurrentInstance;

void EfxNode_EvaluateSingleDirectionEmission(EfxNode *node, s32 evaluationInputFx12)
{
    EfxElementVec4 emissionRotationAngles;
    s32 axisInputVector[4];
    EfxElementMatrix emissionTransformMatrix;
    EfxElementMatrix directionBasisMatrix;
    EfxElementVec4 emissionPositionSample;
    EfxNodeResource *nodeResource = node->nodeResource;
    s32 evaluationIndex = evaluationInputFx12 >> 12;
    s32 directionScaleFx12;
    emissionPositionSample = Curve_EvaluateVector(&nodeResource->emissionPosition, evaluationIndex);
    node->emissionPosition = emissionPositionSample;
    directionScaleFx12 = Curve_EvaluateChannel(&nodeResource->emissionSpeed, evaluationIndex);
    emissionRotationAngles = Curve_EvaluateVector(&nodeResource->emissionRotation, evaluationIndex);
    if (gEfxCurrentInstance->addInstanceEmissionRotation) {
        Vec3_AddTo(&emissionRotationAngles, (u8 *)gEfxCurrentInstance + 0x1a4);
    }
    Mtx_BuildFromRotation(&emissionRotationAngles, &emissionTransformMatrix, nodeResource->rotationOrder);
    if (nodeResource->basisMode != 1 && nodeResource->basisMode != 2 && nodeResource->basisMode == 3) {
        Mtx_BuildBasisFromXDirection(&directionBasisMatrix, &node->emissionDirection, &node->basisReference);
        MTX_Concat44(&emissionTransformMatrix, &directionBasisMatrix, &emissionTransformMatrix);
    }
    if (nodeResource->rotationMode != 0 && nodeResource->rotationMode != 1 && nodeResource->rotationMode == 2) {
        Vec3_NormalizeWithZeroW(&node->emissionDirection);
        Mtx_BuildBasisFromXDirection(&directionBasisMatrix, &node->emissionDirection, &node->basisReference);
        Mtx_BuildFromRotation(&emissionRotationAngles, &emissionTransformMatrix, node->nodeResource->rotationOrder);
        MTX_Concat44(&emissionTransformMatrix, &directionBasisMatrix, &emissionTransformMatrix);
    }
    node->emissionMatrix = emissionTransformMatrix;
    EfxNodeResource_ApplyAttachmentTransform(node);
    Mtx_SetCurrent(&node->emissionMatrix);
    if (nodeResource->normalizeEmissionVector) {
        axisInputVector[0] = 0x1000;
        axisInputVector[1] = 0;
        axisInputVector[2] = 0;
        Mtx_TransformPoint(axisInputVector, &node->positionDelta);
        Vec3_NormalizeWithZeroW(&node->positionDelta);
        Vec3_MultiplyFx32InPlace(&node->positionDelta, directionScaleFx12);
    } else {
        axisInputVector[0] = directionScaleFx12;
        axisInputVector[1] = 0;
        axisInputVector[2] = 0;
        Mtx_TransformPoint(axisInputVector, &node->positionDelta);
    }
}
