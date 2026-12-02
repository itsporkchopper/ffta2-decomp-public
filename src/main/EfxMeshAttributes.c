#include "graphics_cached_transform_storage.h"

typedef struct { u32 w[4]; } EfxMeshVectorWords;

u8 gEfxMeshFacingReferenceMatrix[0x40];
extern EfxMeshVectorWords gEfxMeshFacingReferencePosition;

typedef struct { u32 elements[16]; } EfxUnblendedMeshMatrix4x4;
typedef struct { s32 x, y, z; } EfxUnblendedMeshUpVector;
typedef struct {
    u8 p0[0x14]; u16 vertexCount, directionCount, colorEntryCount;
    u8 p1[0x24 - 0x1a]; u32 directionDataAddress, colorRgbaAddress, textureCoordinatePairsAddress;
} EfxUnblendedMeshResourcePrefix;
typedef struct {
    u8 p0[0x30]; EfxMeshVectorWords transformTranslationRow; EfxMeshVectorWords v40;
    u8 p1[0x1b1 - 0x50]; u8 facingSetupMode : 3;
} EfxUnblendedMeshParametersView;
typedef struct {
    EfxMeshVectorWords yawDirectionAndAngle, yawFacingPosition;
    EfxUnblendedMeshMatrix4x4 preparedYawMatrix;
    EfxMeshVectorWords facingDirection, facingPosition;
    EfxUnblendedMeshUpVector upDirection; s32 pad;
    EfxUnblendedMeshMatrix4x4 preparedFacingBasis;
} EfxUnblendedMeshWorkspace;
extern u8 *RenderScratch_GetBuffer(u32);
extern void Mtx_SetCurrent(void *);
extern void Mtx_TransformPoint(void *, void *);
extern void Vec3_SubtractInPlace(void *, void *);
extern void Mtx_BuildBasisFromZDirection(void *, void *, void *);
extern void Mtx_RotateY(void *, u32);
extern void MTX_Identity44_(void *);
extern s32 FX_Atan2Idx();
extern void Color_ModulateRgbaArray(void *, void *, void *, s32);
extern void MI_CpuCopy8(void *, void *, u32);

s32 Efx_PrepareUnblendedMeshAttributes(EfxUnblendedMeshResourcePrefix *meshResource, EfxUnblendedMeshParametersView *drawParameters) {
    EfxUnblendedMeshWorkspace workspace;
    u8 *colorBuffer; u8 *directionBuffer; u8 *textureCoordinateBuffer;
    directionBuffer = RenderScratch_GetBuffer(meshResource->directionCount * 16 + meshResource->directionCount * 16 + meshResource->colorEntryCount * 8 + meshResource->vertexCount * 16 + meshResource->colorEntryCount * 16);
    colorBuffer = directionBuffer + meshResource->directionCount * 16 + meshResource->directionCount * 16 + meshResource->vertexCount * 16;
    textureCoordinateBuffer = colorBuffer + meshResource->colorEntryCount * 8;
    switch (drawParameters->facingSetupMode) {
    case 4:
        workspace.upDirection.x = 0;
        workspace.upDirection.y = 0x1000;
        workspace.upDirection.z = 0;
        Mtx_SetCurrent(gEfxMeshFacingReferenceMatrix);
        workspace.facingPosition = drawParameters->transformTranslationRow;
        Mtx_TransformPoint(&workspace.facingPosition, &workspace.facingPosition);
        workspace.facingDirection = gEfxMeshFacingReferencePosition;
        Vec3_SubtractInPlace(&workspace.facingDirection, &workspace.facingPosition);
        Mtx_BuildBasisFromZDirection(&workspace.preparedFacingBasis, &workspace.facingDirection, &workspace.upDirection);
        break;
    case 5:
        Mtx_SetCurrent(gEfxMeshFacingReferenceMatrix);
        workspace.yawFacingPosition = drawParameters->transformTranslationRow;
        Mtx_TransformPoint(&workspace.yawFacingPosition, &workspace.yawFacingPosition);
        workspace.yawDirectionAndAngle = gEfxMeshFacingReferencePosition;
        Vec3_SubtractInPlace(&workspace.yawDirectionAndAngle, &workspace.yawFacingPosition);
        workspace.yawDirectionAndAngle.w[1] = FX_Atan2Idx(workspace.yawDirectionAndAngle.w[0], workspace.yawDirectionAndAngle.w[2]);
        MTX_Identity44_(&workspace.preparedYawMatrix);
        Mtx_RotateY(&workspace.preparedYawMatrix, workspace.yawDirectionAndAngle.w[1]);
        break;
    case 0: case 1: case 2: case 3:
        break;
    }
    Color_ModulateRgbaArray((void *)meshResource->colorRgbaAddress, &drawParameters->v40, colorBuffer, meshResource->colorEntryCount);
    MI_CpuCopy8((void *)meshResource->textureCoordinatePairsAddress, textureCoordinateBuffer, meshResource->colorEntryCount << 3);
    MI_CpuCopy8((void *)meshResource->directionDataAddress, directionBuffer, meshResource->directionCount << 4);
    return 1;
}

typedef struct { s32 x, y, z; } EfxMeshDirectionVector;
typedef struct {
    u8 p0[0x14]; u16 vertexCount, directionCount, colorEntryCount;
    u8 p1[0x20 - 0x1a]; u32 vertexDataAddress, directionDataAddress, colorRgbaAddress, textureCoordinatePairsAddress;
} EfxMeshInterpolationResourcePrefix;
typedef struct {
    u8 p[0x20]; u32 vertexDataAddress, directionDataAddress, colorRgbaAddress, textureCoordinatePairsAddress;
} EfxSecondMeshAttributeAddressView;
typedef struct {
    u8 p0[0x30]; EfxMeshVectorWords transformTranslationRow; u8 colorModulationRgba[4];
      EfxSecondMeshAttributeAddressView *secondMeshAttributes;
    u8 p2[0x1ac - 0x48]; s32 secondMeshWeightFx12;
    u8 p3[0x1b1 - 0x1b0]; u8 facingSetupMode : 3; u8 pb : 1; u8 skipColorInterpolation : 1; u8 copyFirstTextureCoordinates : 1; u8 copyFirstDirections : 1;
} EfxMeshInterpolationParametersView;
typedef struct {
    EfxMeshVectorWords yawDirectionAndAngle, yawFacingPosition;
    EfxMeshMatrix4x4 preparedYawMatrix;
    EfxMeshVectorWords facingDirection, facingPosition;
    EfxMeshDirectionVector upDirection; s32 pad;
    EfxMeshMatrix4x4 preparedFacingBasis;
    EfxMeshMatrix4x4 savedCombinedTransformMatrix;
} EfxMeshInterpolationWorkspace;
typedef struct { u8 pad[0x350]; u8 *interpolatedVertexBuffer; } EfxMeshInterpolationPointerView;
extern EfxMeshInterpolationPointerView gEfxDrawControlCode;
extern void Graphics_SetCurrentTransformMatrix(void *);
extern void Vec3_WeightedSumXYZArrayFx32(void *, void *, void *, s32, s32, s32);
extern void MTX_Concat44(void *, void *, void *);
extern void Color_InterpolateRgbaArray(void *, void *, void *, s32, s32);
extern void Array_InterpolateWordPairs(void *, void *, void *, s32, s32);
extern void Efx_PrepareInterpolatedMeshDirections(void *, void *, void *, s32, s32);

s32 Efx_PrepareInterpolatedMeshAttributes(EfxMeshInterpolationResourcePrefix *meshResource, EfxMeshInterpolationParametersView *drawParameters) {
    EfxMeshInterpolationWorkspace workspace;
    u8 *directionBuffer, *interpolatedVertexBuffer, *colorBuffer, *textureCoordinateBuffer;
    EfxSecondMeshAttributeAddressView *secondMeshAttributes;
    s32 firstMeshWeightFx12, secondMeshWeightFx12;
    secondMeshWeightFx12 = drawParameters->secondMeshWeightFx12;
    firstMeshWeightFx12 = 0x1000 - secondMeshWeightFx12;
    secondMeshAttributes = drawParameters->secondMeshAttributes;
    directionBuffer = RenderScratch_GetBuffer(meshResource->colorEntryCount * 8 + (meshResource->directionCount << 5) + meshResource->vertexCount * 16 + meshResource->colorEntryCount * 16);
    interpolatedVertexBuffer = directionBuffer + meshResource->directionCount * 16 + meshResource->directionCount * 16;
    colorBuffer = interpolatedVertexBuffer + meshResource->vertexCount * 16;
    textureCoordinateBuffer = colorBuffer + meshResource->colorEntryCount * 8;
    gEfxDrawControlCode.interpolatedVertexBuffer = interpolatedVertexBuffer;
    workspace.savedCombinedTransformMatrix = gGraphicsCachedCombinedTransformMatrix;
    switch (drawParameters->facingSetupMode) {
    case 4:
        workspace.upDirection.x = 0;
        workspace.upDirection.y = 0x1000;
        workspace.upDirection.z = 0;
        Mtx_SetCurrent(gEfxMeshFacingReferenceMatrix);
        workspace.facingPosition = drawParameters->transformTranslationRow;
        Mtx_TransformPoint(&workspace.facingPosition, &workspace.facingPosition);
        workspace.facingDirection = gEfxMeshFacingReferencePosition;
        Vec3_SubtractInPlace(&workspace.facingDirection, &workspace.facingPosition);
        Mtx_BuildBasisFromZDirection(&workspace.preparedFacingBasis, &workspace.facingDirection, &workspace.upDirection);
        break;
    case 5:
        Mtx_SetCurrent(gEfxMeshFacingReferenceMatrix);
        workspace.yawFacingPosition = drawParameters->transformTranslationRow;
        Mtx_TransformPoint(&workspace.yawFacingPosition, &workspace.yawFacingPosition);
        workspace.yawDirectionAndAngle = gEfxMeshFacingReferencePosition;
        Vec3_SubtractInPlace(&workspace.yawDirectionAndAngle, &workspace.yawFacingPosition);
        workspace.yawDirectionAndAngle.w[1] = FX_Atan2Idx(workspace.yawDirectionAndAngle.w[0], workspace.yawDirectionAndAngle.w[2]);
        MTX_Identity44_(&workspace.preparedYawMatrix);
        Mtx_RotateY(&workspace.preparedYawMatrix, workspace.yawDirectionAndAngle.w[1]);
        break;
    case 0: case 1: case 2: case 3:
        break;
    }
    MTX_Concat44(drawParameters, &gGraphicsCachedCombinedTransformMatrix, &gGraphicsCachedCombinedTransformMatrix);
    Vec3_WeightedSumXYZArrayFx32(interpolatedVertexBuffer, (void *)meshResource->vertexDataAddress, (void *)secondMeshAttributes->vertexDataAddress, firstMeshWeightFx12, secondMeshWeightFx12, meshResource->vertexCount);
    Graphics_SetCurrentTransformMatrix(&gGraphicsCachedCombinedTransformMatrix);
    gGraphicsCachedCombinedTransformMatrix = workspace.savedCombinedTransformMatrix;
    if (drawParameters->skipColorInterpolation) {
        Color_ModulateRgbaArray((void *)meshResource->colorRgbaAddress, drawParameters->colorModulationRgba, colorBuffer, meshResource->colorEntryCount);
    } else {
        Color_InterpolateRgbaArray((void *)meshResource->colorRgbaAddress, (void *)secondMeshAttributes->colorRgbaAddress, colorBuffer, meshResource->colorEntryCount, firstMeshWeightFx12);
        Color_ModulateRgbaArray(colorBuffer, drawParameters->colorModulationRgba, colorBuffer, meshResource->colorEntryCount);
    }
    if (drawParameters->copyFirstTextureCoordinates) {
        MI_CpuCopy8((void *)meshResource->textureCoordinatePairsAddress, textureCoordinateBuffer, meshResource->colorEntryCount << 3);
    } else {
        Array_InterpolateWordPairs((void *)meshResource->textureCoordinatePairsAddress, (void *)secondMeshAttributes->textureCoordinatePairsAddress, textureCoordinateBuffer, meshResource->colorEntryCount, firstMeshWeightFx12);
    }
    if (drawParameters->copyFirstDirections) {
        MI_CpuCopy8((void *)meshResource->directionDataAddress, directionBuffer, meshResource->directionCount << 4);
    } else {
        Efx_PrepareInterpolatedMeshDirections((void *)meshResource->directionDataAddress, (void *)secondMeshAttributes->directionDataAddress, directionBuffer, meshResource->directionCount, firstMeshWeightFx12);
    }
    return 1;
}
