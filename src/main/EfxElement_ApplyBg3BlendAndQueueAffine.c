#include "graphics_transfer_queue.h"
#pragma opt_lifetimes off

typedef struct EfxBg3InstanceReflectionView { u8 pad[0x228]; u32 lo : 5; u32 reflectBg3X : 1; u32 reflectBg3Y : 1; } EfxBg3InstanceReflectionView;
typedef struct EfxBg3ResourceDimensionsView { u8 pad[0x10]; u32 widthPixels; u32 heightPixels; } EfxBg3ResourceDimensionsView;
#include "efx_element.h"

extern EfxBg3InstanceReflectionView *gEfxCurrentInstance;
extern const s16 gFxSinCosTable[];
extern void G2x_SetBlendAlpha_(s32 blendRegistersAddress, s32 firstTargetMask, s32 secondTargetMask, s32 coefficientA, s32 coefficientB);
extern s32 Map_IsInitialized(void);
extern s32 DualScreen3D_IsEnabled(void);
extern s32 DualScreen3D_GetSwapParity(void);
extern void Map_GetViewPosition(s16 *viewXOut, s16 *viewYOut);
extern s32 FX_Div(s32 numerator, s32 denominator);
extern void MTX_Scale22_(s32 *matrixOut, u32 scaleXFx12, u32 scaleYFx12);
extern void MTX_Concat22(void *leftMatrix, void *rightMatrix, void *matrixOut);

void EfxElement_ApplyBg3BlendAndQueueAffine(EfxBg3Element *element)
{
    GraphicsBg3InverseAffineMatrixFx12 inverseAffineMatrix;
    EfxBg3ResourceDimensionsView *bg3Resource;
    s32 reflectionMatrixFx12[4];
    s32 numerator;
    s32 negatedDrawYTimes100;
    s16 mapViewX;
    s16 affineCenterX;
    s32 drawXTimes100;
    s16 affineCenterY;
    s16 mapViewY;
    EfxBg3ElementResource *resourceParameters;
    s32 rotationSine;
    s16 affineOriginX;
    s16 affineOriginY;
    s32 rotationTableIndex;

    if (element->base.kind == 0 || (resourceParameters = (EfxBg3ElementResource *)element->base.elementResource)->bg3Number == 0) return;
    G2x_SetBlendAlpha_(0x4000050, 8, 1, element->blendCoefficientA, element->blendCoefficientB);
    drawXTimes100 = element->drawPosition.x * 100;
    negatedDrawYTimes100 = -element->drawPosition.y * 100;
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
    bg3Resource = (EfxBg3ResourceDimensionsView *)resourceParameters->bg3Resource;
    if (bg3Resource != 0) {
        u32 widthPixels = bg3Resource->widthPixels;
        u32 heightPixels = bg3Resource->heightPixels;
        affineOriginX = affineOriginX + (widthPixels >> 1);
        affineOriginY = affineOriginY + (heightPixels >> 1);
        affineCenterX = widthPixels >> 1;
        affineCenterY = heightPixels >> 1;
    }
    rotationTableIndex = ((u16)element->base.rotation.z) >> 4;
    rotationSine = gFxSinCosTable[rotationTableIndex * 2];
    numerator = gFxSinCosTable[rotationTableIndex * 2 + 1];
    inverseAffineMatrix.paFx12 = FX_Div(numerator, element->base.scale.x);
    inverseAffineMatrix.pbFx12 = FX_Div(rotationSine, element->base.scale.x);
    inverseAffineMatrix.pcFx12 = FX_Div(-rotationSine, element->base.scale.y);
    inverseAffineMatrix.pdFx12 = FX_Div(numerator, element->base.scale.y);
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
