#include "types.h"

extern void Curve_EvaluateVector(void *out, void *in, s32 s);
extern s32 Curve_EvaluateChannel(void *in, s32 s);
extern void Vec3_AddTo(void *a, void *b);
extern void Mtx_BuildFromRotation(void *a, void *b, s32 c);
extern void Mtx_BuildBasisFromYDirection(void *a, void *b, void *c);
extern void Mtx_BuildBasisFromXDirection(void *a, void *b, void *c);
extern void Vec3_NormalizeWithZeroW(void *a);
extern s32 Rand_NextBelow(s32 a);
extern void Mtx_SetCurrent(void *a);
extern void Mtx_TransformPoint(void *a, void *b);
extern void Vec3_MultiplyFx32InPlace(void *a, s32 b);
extern void MTX_Concat44(void *a, void *b, void *c);
extern void MTX_ScaleApply44(void *a, void *b, s32 c, s32 d, s32 e);
extern void EfxNodeResource_ApplyAttachmentTransform(void *o);

typedef struct { u32 w[4]; } V16;
typedef struct { u32 elements[16]; } EfxBoxEmissionTransformMatrix4x4;

extern s32 Rand_NextBelowForEffects(s32 a);

typedef struct {
    u8 pad0[0x251]; u8 rotationOrder;
    u8 pad1[0x264 - 0x252];
    u8 f264_a : 2; u8 emissionRotationMode : 2; u8 boxPointSelectionMode : 2; u8 boxBasisMode : 2;
    u8 f265_a : 5; u8 normalizeEmissionVectorBeforeScaling : 1; u8 verticalOriginMode : 2;
} EfxBoxEmissionResourceView;

typedef struct { u8 pad[0x1f2]; u16 f1f2_a : 11; u16 useInstanceRotationOffset : 1; } EfxBoxEmissionInstanceFlagView;
extern EfxBoxEmissionInstanceFlagView *gEfxCurrentInstance;

typedef struct {
    EfxBoxEmissionTransformMatrix4x4 compositionMatrix;
    EfxBoxEmissionTransformMatrix4x4 emissionTransformMatrix;
    V16 emissionOffset;
    V16 boxDimensions;
    V16 boxScale;
    s32 emissionVectorWorkspace[4];
    V16 emissionRotationAngles;
    V16 boxRotationAngles;
} EfxBoxEmissionWorkspace;

void EfxNode_EvaluateBoxEmission(u8 *node, s32 evaluationInputFx12)
{
    EfxBoxEmissionWorkspace workspace;
    EfxBoxEmissionResourceView *nodeResource;
    s32 emissionVectorScaleFx12;
    s32 evaluationInputWhole;
    nodeResource = *(EfxBoxEmissionResourceView **)(node + 0xec);
    evaluationInputWhole = evaluationInputFx12 >> 12;
    Curve_EvaluateVector(&workspace.emissionRotationAngles, (u8 *)nodeResource + 0xa4, evaluationInputWhole);
    Curve_EvaluateVector(&workspace.boxDimensions, (u8 *)nodeResource + 0x27c, evaluationInputWhole);
    Curve_EvaluateVector(&workspace.boxRotationAngles, (u8 *)nodeResource + 0x2b0, evaluationInputWhole);
    if (gEfxCurrentInstance->useInstanceRotationOffset) {
        Vec3_AddTo(&workspace.emissionRotationAngles, (u8 *)gEfxCurrentInstance + 0x1a4);
    }
    Curve_EvaluateVector(&workspace.boxScale, (u8 *)nodeResource + 0x2e4, evaluationInputWhole);
    emissionVectorScaleFx12 = Curve_EvaluateChannel((u8 *)nodeResource + 0x60, evaluationInputWhole);
    Mtx_BuildFromRotation(&workspace.boxRotationAngles, &workspace.emissionTransformMatrix, nodeResource->rotationOrder);
    MTX_ScaleApply44(&workspace.emissionTransformMatrix, &workspace.emissionTransformMatrix, workspace.boxScale.w[0], workspace.boxScale.w[1], workspace.boxScale.w[2]);
    if (nodeResource->boxBasisMode != 1 && nodeResource->boxBasisMode != 2 && nodeResource->boxBasisMode == 3) {
        Mtx_BuildBasisFromYDirection(&workspace.compositionMatrix, node + 0x11c, node + 0x12c);
        MTX_Concat44(&workspace.emissionTransformMatrix, &workspace.compositionMatrix, &workspace.emissionTransformMatrix);
    }
    Mtx_SetCurrent(&workspace.emissionTransformMatrix);
    switch (nodeResource->boxPointSelectionMode) {
    case 0:
        workspace.emissionVectorWorkspace[0] = Rand_NextBelow(workspace.boxDimensions.w[0]) - (s32)workspace.boxDimensions.w[0] / 2;
        workspace.emissionVectorWorkspace[1] = Rand_NextBelow(workspace.boxDimensions.w[1]);
        workspace.emissionVectorWorkspace[2] = Rand_NextBelow(workspace.boxDimensions.w[2]) - (s32)workspace.boxDimensions.w[2] / 2;
        break;
    case 1:
        switch (Rand_NextBelowForEffects(6)) {
        case 0:
            workspace.emissionVectorWorkspace[0] = Rand_NextBelow(workspace.boxDimensions.w[0]);
            workspace.emissionVectorWorkspace[1] = Rand_NextBelow(workspace.boxDimensions.w[1]);
            workspace.emissionVectorWorkspace[2] = workspace.boxDimensions.w[2];
            break;
        case 1:
            workspace.emissionVectorWorkspace[0] = workspace.boxDimensions.w[0];
            workspace.emissionVectorWorkspace[1] = Rand_NextBelow(workspace.boxDimensions.w[1]);
            workspace.emissionVectorWorkspace[2] = Rand_NextBelow(workspace.boxDimensions.w[2]);
            break;
        case 2:
            workspace.emissionVectorWorkspace[0] = Rand_NextBelow(workspace.boxDimensions.w[0]);
            workspace.emissionVectorWorkspace[1] = workspace.boxDimensions.w[1];
            workspace.emissionVectorWorkspace[2] = Rand_NextBelow(workspace.boxDimensions.w[2]);
            break;
        case 3:
            workspace.emissionVectorWorkspace[0] = Rand_NextBelow(workspace.boxDimensions.w[0]);
            workspace.emissionVectorWorkspace[1] = Rand_NextBelow(workspace.boxDimensions.w[1]);
            workspace.emissionVectorWorkspace[2] = 0;
            break;
        case 4:
            workspace.emissionVectorWorkspace[0] = 0;
            workspace.emissionVectorWorkspace[1] = Rand_NextBelow(workspace.boxDimensions.w[1]);
            workspace.emissionVectorWorkspace[2] = Rand_NextBelow(workspace.boxDimensions.w[2]);
            break;
        case 5:
            workspace.emissionVectorWorkspace[0] = Rand_NextBelow(workspace.boxDimensions.w[0]);
            workspace.emissionVectorWorkspace[1] = 0;
            workspace.emissionVectorWorkspace[2] = Rand_NextBelow(workspace.boxDimensions.w[2]);
            break;
        }
        workspace.emissionVectorWorkspace[0] = workspace.emissionVectorWorkspace[0] - (s32)workspace.boxDimensions.w[0] / 2;
        workspace.emissionVectorWorkspace[2] = workspace.emissionVectorWorkspace[2] - (s32)workspace.boxDimensions.w[2] / 2;
        break;
    case 2: {
        s32 cornerSelectionBits;
        workspace.emissionVectorWorkspace[0] = 0;
        workspace.emissionVectorWorkspace[1] = 0;
        workspace.emissionVectorWorkspace[2] = 0;
        cornerSelectionBits = Rand_NextBelowForEffects(8);
        if (cornerSelectionBits & 1) workspace.emissionVectorWorkspace[0] = workspace.boxDimensions.w[0];
        if (cornerSelectionBits & 2) workspace.emissionVectorWorkspace[1] = workspace.boxDimensions.w[1];
        if (cornerSelectionBits & 4) workspace.emissionVectorWorkspace[2] = workspace.boxDimensions.w[2];
        workspace.emissionVectorWorkspace[0] = workspace.emissionVectorWorkspace[0] - (s32)workspace.boxDimensions.w[0] / 2;
        workspace.emissionVectorWorkspace[2] = workspace.emissionVectorWorkspace[2] - (s32)workspace.boxDimensions.w[2] / 2;
        break;
    }
    case 3:
        break;
    }
    switch (nodeResource->verticalOriginMode) {
    case 0:
        workspace.emissionVectorWorkspace[1] = workspace.emissionVectorWorkspace[1] - (s32)workspace.boxDimensions.w[1] / 2;
        break;
    case 1:
        workspace.emissionVectorWorkspace[1] = workspace.emissionVectorWorkspace[1] - workspace.boxDimensions.w[1];
        break;
    case 2:
        break;
    }
    Mtx_TransformPoint(workspace.emissionVectorWorkspace, node + 0x6c);
    Curve_EvaluateVector(&workspace.emissionOffset, (u8 *)nodeResource + 0x70, evaluationInputWhole);
    Vec3_AddTo(node + 0x6c, &workspace.emissionOffset);
    switch (nodeResource->emissionRotationMode) {
    case 0:
        Mtx_BuildFromRotation(&workspace.emissionRotationAngles, &workspace.emissionTransformMatrix, nodeResource->rotationOrder);
        break;
    case 1:
        Mtx_BuildFromRotation(&workspace.emissionRotationAngles, &workspace.compositionMatrix, nodeResource->rotationOrder);
        MTX_Concat44(&workspace.compositionMatrix, &workspace.emissionTransformMatrix, &workspace.emissionTransformMatrix);
        break;
    case 2:
        Vec3_NormalizeWithZeroW(node + 0x11c);
        Mtx_BuildBasisFromXDirection(&workspace.compositionMatrix, node + 0x11c, node + 0x12c);
        Mtx_BuildFromRotation(&workspace.emissionRotationAngles, &workspace.emissionTransformMatrix, (*(EfxBoxEmissionResourceView **)(node + 0xec))->rotationOrder);
        MTX_Concat44(&workspace.emissionTransformMatrix, &workspace.compositionMatrix, &workspace.emissionTransformMatrix);
        break;
    }
    *(EfxBoxEmissionTransformMatrix4x4 *)(node + 0x2c) = workspace.emissionTransformMatrix;
    EfxNodeResource_ApplyAttachmentTransform(node);
    Mtx_SetCurrent(node + 0x2c);
    if (nodeResource->normalizeEmissionVectorBeforeScaling) {
        workspace.emissionVectorWorkspace[0] = 0x1000;
        workspace.emissionVectorWorkspace[1] = 0;
        workspace.emissionVectorWorkspace[2] = 0;
        Mtx_TransformPoint(workspace.emissionVectorWorkspace, node + 0x7c);
        Vec3_NormalizeWithZeroW(node + 0x7c);
        Vec3_MultiplyFx32InPlace(node + 0x7c, emissionVectorScaleFx12);
    } else {
        workspace.emissionVectorWorkspace[0] = emissionVectorScaleFx12;
        workspace.emissionVectorWorkspace[1] = 0;
        workspace.emissionVectorWorkspace[2] = 0;
        Mtx_TransformPoint(workspace.emissionVectorWorkspace, node + 0x7c);
    }
}
