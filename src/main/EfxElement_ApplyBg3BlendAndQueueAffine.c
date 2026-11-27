#include "types.h"
#pragma opt_lifetimes off

typedef struct EfxBg3InverseAffineMatrixFx12 { s32 paFx12, pbFx12, pcFx12, pdFx12; } EfxBg3InverseAffineMatrixFx12;
typedef struct EfxBg3InstanceReflectionView { u8 pad[0x228]; u32 lo : 5; u32 reflectBg3X : 1; u32 reflectBg3Y : 1; } EfxBg3InstanceReflectionView;
typedef struct EfxBg3ResourceDimensionsView { u8 pad[0x10]; u32 widthPixels; u32 heightPixels; } EfxBg3ResourceDimensionsView;
typedef struct EfxBg3ElementResourceView { u8 pad[0x150]; u8 bg3ResourceKey; u8 pad2[3]; EfxBg3ResourceDimensionsView *bg3Resource; } EfxBg3ElementResourceView;
typedef struct EfxBg3ElementAffineView {
    u8 elementKind; u8 pad1[0xf]; EfxBg3ElementResourceView *resourceParameters; u8 pad2[0xe4];
    u32 rotationZIndex; u32 padfc; s32 scaleXFx12; s32 scaleYFx12; u8 pad3[0xf0];
    s32 drawPositionXFx12; s32 drawPositionYFx12; u8 pad4[0x0c]; s32 blendCoefficientA; s32 blendCoefficientB;
} EfxBg3ElementAffineView;

extern EfxBg3InstanceReflectionView *gEfxCurrentInstance;
extern const s16 gFxSinCosFirstQuadrantView[];
extern void G2x_SetBlendAlpha_(s32 blendRegistersAddress, s32 firstTargetMask, s32 secondTargetMask, s32 coefficientA, s32 coefficientB);
extern s32 Map_IsInitialized(void);
extern s32 DualScreen3D_IsEnabled(void);
extern s32 DualScreen3D_GetSwapParity(void);
extern void Map_GetViewPosition(s16 *viewXOut, s16 *viewYOut);
extern s32 FX_Div(s32 numerator, s32 denominator);
extern void MTX_Scale22_(s32 *matrixOut, u32 scaleXFx12, u32 scaleYFx12);
extern void MTX_Concat22(void *leftMatrix, void *rightMatrix, void *matrixOut);
extern void Graphics_QueueBg3AffineUpdate(EfxBg3InverseAffineMatrixFx12 affineMatrix, s16 centerX, s16 centerY, s16 originX, s16 originY);

void EfxElement_ApplyBg3BlendAndQueueAffine(EfxBg3ElementAffineView *element)
{
    EfxBg3InverseAffineMatrixFx12 inverseAffineMatrix;
    EfxBg3ResourceDimensionsView *bg3Resource;
    s32 reflectionMatrixFx12[4];
    s32 cs;
    s32 negatedDrawYTimes100;
    s16 mapViewX;
    s16 affineCenterX;
    s32 drawXTimes100;
    s16 affineCenterY;
    s16 mapViewY;
    EfxBg3ElementResourceView *resourceParameters;
    s32 sn;
    s16 affineOriginX;
    s16 affineOriginY;
    s32 rotationTableIndex;

    if (element->elementKind == 0 || (resourceParameters = element->resourceParameters)->bg3ResourceKey == 0) return;
    G2x_SetBlendAlpha_(0x4000050, 8, 1, element->blendCoefficientA, element->blendCoefficientB);
    drawXTimes100 = element->drawPositionXFx12 * 100;
    negatedDrawYTimes100 = -element->drawPositionYFx12 * 100;
    affineOriginX = -(s16)(drawXTimes100 / 4096);
    affineOriginY = -(s16)(negatedDrawYTimes100 / 4096);
    affineCenterY = affineCenterX = 0;
    if (Map_IsInitialized() != 0 && DualScreen3D_IsEnabled() == 0) {
        Map_GetViewPosition(&mapViewX, &mapViewY);
        affineOriginX = affineOriginX + mapViewX;
        affineOriginY = affineOriginY + mapViewY;
    } else {
        affineOriginX = affineOriginX - 0x80;
        if (DualScreen3D_GetSwapParity() != 0) {
            affineOriginY = affineOriginY - 0x60;
        } else {
            affineOriginY = affineOriginY - 0x120;
        }
    }
    bg3Resource = resourceParameters->bg3Resource;
    if (bg3Resource != 0) {
        u32 widthPixels = bg3Resource->widthPixels;
        u32 heightPixels = bg3Resource->heightPixels;
        affineOriginX = affineOriginX + (widthPixels >> 1);
        affineOriginY = affineOriginY + (heightPixels >> 1);
        affineCenterX = widthPixels >> 1;
        affineCenterY = heightPixels >> 1;
    }
    rotationTableIndex = ((u16)element->rotationZIndex) >> 4;
    sn = gFxSinCosFirstQuadrantView[rotationTableIndex * 2];
    cs = gFxSinCosFirstQuadrantView[rotationTableIndex * 2 + 1];
    inverseAffineMatrix.paFx12 = FX_Div(cs, element->scaleXFx12);
    inverseAffineMatrix.pbFx12 = FX_Div(sn, element->scaleXFx12);
    inverseAffineMatrix.pcFx12 = FX_Div(-sn, element->scaleYFx12);
    inverseAffineMatrix.pdFx12 = FX_Div(cs, element->scaleYFx12);
    {
        EfxBg3InstanceReflectionView *currentInstance = gEfxCurrentInstance;
        s32 reflectX;
        if (currentInstance != 0) {
            reflectX = currentInstance->reflectBg3X;
            if (reflectX != 1 && currentInstance->reflectBg3Y != 1) goto end;
            if (reflectX == 1 && currentInstance->reflectBg3Y == 1) {
                MTX_Scale22_(reflectionMatrixFx12, -0x1000, -0x1000);
                affineOriginX = -0x80 - affineOriginX;
                affineOriginY = -0x40 - affineOriginY;
            } else if (reflectX == 1) {
                MTX_Scale22_(reflectionMatrixFx12, -0x1000, 0x1000);
                affineOriginX = -0x80 - affineOriginX;
            } else if (currentInstance->reflectBg3Y == 1) {
                MTX_Scale22_(reflectionMatrixFx12, 0x1000, -0x1000);
                affineOriginY = -0x40 - affineOriginY;
            }
            MTX_Concat22(&inverseAffineMatrix, reflectionMatrixFx12, &inverseAffineMatrix);
        }
    }
end:
    Graphics_QueueBg3AffineUpdate(inverseAffineMatrix, affineCenterX, affineCenterY, affineOriginX, affineOriginY);
}
