#include "types.h"
typedef struct { u32 w[4]; } EfxUnblendedMeshVectorWords;
typedef struct { u32 elements[16]; } EfxUnblendedMeshMatrix4x4;
typedef struct { s32 x, y, z; } EfxUnblendedMeshUpVector;
typedef struct {
    u8 p0[0x14]; u16 vertexCount, directionCount, colorEntryCount;
    u8 p1[0x24 - 0x1a]; u32 directionDataAddress, colorRgbaAddress, textureCoordinatePairsAddress;
} EfxUnblendedMeshResourcePrefix;
typedef struct {
    u8 p0[0x30]; EfxUnblendedMeshVectorWords transformTranslationRow; EfxUnblendedMeshVectorWords v40;
    u8 p1[0x1b1 - 0x50]; u8 facingSetupMode : 3;
} EfxUnblendedMeshParametersView;
typedef struct {
    EfxUnblendedMeshVectorWords v0, yawFacingPosition;
    EfxUnblendedMeshMatrix4x4 preparedYawMatrix;
    EfxUnblendedMeshVectorWords facingDirection, facingPosition;
    EfxUnblendedMeshUpVector upDirection; s32 pad;
    EfxUnblendedMeshMatrix4x4 preparedFacingBasis;
} EfxUnblendedMeshWorkspace;
extern u8 gEfxMeshFacingReferenceMatrix[];
extern EfxUnblendedMeshVectorWords gEfxMeshFacingReferencePosition;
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
        workspace.v0 = gEfxMeshFacingReferencePosition;
        Vec3_SubtractInPlace(&workspace.v0, &workspace.yawFacingPosition);
        workspace.v0.w[1] = FX_Atan2Idx(workspace.v0.w[0], workspace.v0.w[2]);
        MTX_Identity44_(&workspace.preparedYawMatrix);
        Mtx_RotateY(&workspace.preparedYawMatrix, workspace.v0.w[1]);
        break;
    case 0: case 1: case 2: case 3:
        break;
    }
    Color_ModulateRgbaArray((void *)meshResource->colorRgbaAddress, &drawParameters->v40, colorBuffer, meshResource->colorEntryCount);
    MI_CpuCopy8((void *)meshResource->textureCoordinatePairsAddress, textureCoordinateBuffer, meshResource->colorEntryCount << 3);
    MI_CpuCopy8((void *)meshResource->directionDataAddress, directionBuffer, meshResource->directionCount << 4);
    return 1;
}
