#include "types.h"

u32 gEfxOamSpriteDrawingEnabled = 1;

typedef struct {
    s16 pixelOffsetX;
    s16 pixelOffsetY;
    u8 f4;
    u8 pad5;
    u8 f6;
    u8 f7;
    u8 f8;
    u8 pad9;
    u8 colorMode;
    u8 shapeCode;
    u8 sizeCode;
    u8 paletteBank;
    u16 attribute2Base;
} EfxOamSpritePartView;

typedef struct {
    u8 partCount;
    u8 pad1[3];
    EfxOamSpritePartView *parts;
} EfxOamSpriteFrameView;

typedef struct {
    u8 pad[0x14];
    EfxOamSpriteFrameView *frames;
} EfxOamSpriteResourceView;

typedef struct {
    u8 pad[0x150];
    u8 paletteResourceKey;
    u8 oamSpriteResourceKey;
    u8 pad2[6];
    EfxOamSpriteResourceView *oamSpriteResource;
} EfxOamElementResourceView;

typedef struct {
    u8 elementKind;
    u8 pad1[7];
    u32 transformMatrixAddress;
    u8 pad2[4];
    EfxOamElementResourceView *resourceParameters;
    u8 pad3[0xf8 - 0x14];
    u32 rotationZIndex;
    u8 padfc[4];
    s32 scaleXFx12;
    s32 scaleYFx12;
    u8 pad4[0x1f8 - 0x108];
    s32 drawPositionXFx12;
    s32 drawPositionYFx12;
    u8 pad5[0x208 - 0x200];
    EfxOamSpriteFrameView *spriteFrame;
    u8 pad6[4];
    s32 blendCoefficientA;
    s32 blendCoefficientB;
} EfxOamElementDrawView;

typedef struct { u32 attributes01; u16 attribute2; } EfxOamAttributeEntryView;

extern const s16 gFxSinCosFirstQuadrantView[];
extern s32 DualScreen3D_IsEnabled(void);
extern s32 DualScreen3D_GetSwapParity(void);
extern void DualScreen3D_SetHBlankLayerSplitMode(s32 splitMode);
extern s32 Map_IsLoaded(void);
extern void Map_GetViewPosition(s16 *viewXOut, s16 *viewYOut);
extern void G2x_SetBlendAlpha_(u32 blendRegistersAddress, s32 firstTargetPlaneMask, s32 secondTargetPlaneMask, s32 blendCoefficientA, s32 blendCoefficientB);
extern u32 Oam_PackShapeAndSize(u32 shapeCode, u32 sizeCode);
extern u32 Oam_PackTransformFlags(u32 a, u32 b, u32 c, u32 d);
extern void Oam_AppendEffectEntry(EfxOamAttributeEntryView *entry);
extern void Oam_SetEffectAffineParameters(s32 *inverseScaleRotationMatrixFx12);
extern s32 FX_Div(s32 numeratorFx12, s32 denominatorFx12);

#pragma opt_strength_reduction off
#pragma opt_loop_invariants off
void EfxElement_DrawOamSprites(EfxOamElementDrawView *element)
{
    s32 inverseScaleRotationMatrixFx12[4];
    EfxOamAttributeEntryView oam;
    s16 viewX, viewY;
    EfxOamElementResourceView *resourceParameters;
    EfxOamSpriteResourceView *spriteResource;
    EfxOamSpriteFrameView *spriteFrame;
    s16 elementPixelOffsetX, elementPixelOffsetY;
    s16 viewPixelOffsetX, viewPixelOffsetY;
    s32 partIndex;

    if (element->elementKind == 0) {
        return;
    }
    resourceParameters = element->resourceParameters;
    if (resourceParameters->paletteResourceKey == 0 || resourceParameters->oamSpriteResourceKey == 0) {
        return;
    }
    if (gEfxOamSpriteDrawingEnabled == 0) {
        return;
    }
    elementPixelOffsetX = (element->drawPositionXFx12 * 100) / 4096;
    elementPixelOffsetY = (-element->drawPositionYFx12 * 100) / 4096;
    viewPixelOffsetX = 0;
    viewPixelOffsetY = 0;
    spriteResource = resourceParameters->oamSpriteResource;
    if (element->transformMatrixAddress != 0) {
        if (DualScreen3D_IsEnabled() == 0) {
            viewX = 0;
            viewY = 0;
            if (Map_IsLoaded() != 0) {
                Map_GetViewPosition(&viewX, &viewY);
            }
            viewPixelOffsetX = (s16)-viewX;
            viewPixelOffsetY = (s16)-viewY;
        } else {
            viewPixelOffsetX = 0x80;
            viewPixelOffsetY = 0x60;
        }
    }
    G2x_SetBlendAlpha_(0x4000050, 0, 9, element->blendCoefficientA, element->blendCoefficientB);
    spriteFrame = element->spriteFrame;
    if (spriteFrame == 0) {
        spriteFrame = spriteResource->frames;
    }
    partIndex = 0;
    goto cond;
body:
    {
        EfxOamSpritePartView *spritePart = &spriteFrame->parts[partIndex];
        u32 shapeAndSize;
        u32 transformFlags;
        s32 partScaleOffsetX;
        s32 partScaleOffsetY;
        s32 oamPixelX, oamPixelY;
        shapeAndSize = Oam_PackShapeAndSize(spritePart->shapeCode, spritePart->sizeCode);
        transformFlags = Oam_PackTransformFlags(spritePart->f4, spritePart->f6, spritePart->f7, spritePart->f8);
        partScaleOffsetX = 0;
        partScaleOffsetY = 0;
        if (spriteFrame->partCount == 4 && shapeAndSize == 0xc0000000) {
            s32 hx, hy;
            switch (partIndex) {
            case 0:
                partScaleOffsetX = (s16)(((0x1000 - element->scaleXFx12) << 5) >> 12);
                partScaleOffsetY = (s16)(((0x1000 - element->scaleYFx12) << 5) >> 12);
                break;
            case 1:
                partScaleOffsetX = (s16)((-((0x1000 - element->scaleXFx12) << 5)) >> 12);
                partScaleOffsetY = (s16)(((0x1000 - element->scaleYFx12) << 5) >> 12);
                break;
            case 2:
                partScaleOffsetX = (s16)(((0x1000 - element->scaleXFx12) << 5) >> 12);
                partScaleOffsetY = (s16)((-((0x1000 - element->scaleYFx12) << 5)) >> 12);
                break;
            case 3:
                partScaleOffsetX = (s16)((-((0x1000 - element->scaleXFx12) << 5)) >> 12);
                partScaleOffsetY = (s16)((-((0x1000 - element->scaleYFx12) << 5)) >> 12);
                break;
            }
        }
        oamPixelX = viewPixelOffsetX + (partScaleOffsetX + (spritePart->pixelOffsetX + elementPixelOffsetX));
        oamPixelY = viewPixelOffsetY + (partScaleOffsetY + (spritePart->pixelOffsetY + elementPixelOffsetY));
        if (DualScreen3D_IsEnabled() != 0) {
            if (oamPixelY >= 0xc0) {
                goto next;
            }
            if (oamPixelY >= 0) {
                if (DualScreen3D_GetSwapParity() == 0) {
                    goto next;
                }
                if (oamPixelY >= 0x80) {
                    DualScreen3D_SetHBlankLayerSplitMode(3);
                } else {
                    DualScreen3D_SetHBlankLayerSplitMode(0);
                }
            } else if (DualScreen3D_GetSwapParity() == 0) {
                oamPixelY += 0xc0;
                if (oamPixelY >= 0x80) {
                    DualScreen3D_SetHBlankLayerSplitMode(1);
                } else if (oamPixelY <= 0) {
                    DualScreen3D_SetHBlankLayerSplitMode(2);
                } else {
                    DualScreen3D_SetHBlankLayerSplitMode(0);
                }
            } else {
                if (oamPixelY < -128) {
                    goto next;
                }
                DualScreen3D_SetHBlankLayerSplitMode(4);
            }
        }
        {
            u32 rotationZIndex;
            s32 sinCosHalfwordIndex;
            u32 colorMode, attribute2Base, paletteBank;
            s32 rotationSampleIndex;
            s32 sineFx12, cosineFx12;
            paletteBank = spritePart->paletteBank;
            attribute2Base = spritePart->attribute2Base;
            colorMode = spritePart->colorMode;
            switch (transformFlags) {
            case 0x100:
            case 0x300:
                oam.attributes01 = (oamPixelY & 0xff) | (colorMode << 13) | 0x400 | shapeAndSize | ((oamPixelX & 0x1ff) << 16) | transformFlags;
                break;
            default:
                oam.attributes01 = (oamPixelY & 0xff) | (colorMode << 13) | 0x400 | shapeAndSize | ((oamPixelX & 0x1ff) << 16) | transformFlags;
                break;
            }
            oam.attribute2 = attribute2Base | (paletteBank << 12);
            Oam_AppendEffectEntry(&oam);
            rotationZIndex = element->rotationZIndex;
            rotationSampleIndex = ((u16)rotationZIndex) >> 4;
            sinCosHalfwordIndex = rotationSampleIndex * 2;
            sineFx12 = *(s16 *)((u8 *)gFxSinCosFirstQuadrantView + sinCosHalfwordIndex * 2);
            cosineFx12 = *(s16 *)((u8 *)gFxSinCosFirstQuadrantView + (sinCosHalfwordIndex + 1) * 2);
            inverseScaleRotationMatrixFx12[0] = FX_Div(cosineFx12, element->scaleXFx12);
            inverseScaleRotationMatrixFx12[1] = FX_Div(sineFx12, element->scaleXFx12);
            inverseScaleRotationMatrixFx12[2] = FX_Div(-sineFx12, element->scaleYFx12);
            inverseScaleRotationMatrixFx12[3] = FX_Div(cosineFx12, element->scaleYFx12);
            Oam_SetEffectAffineParameters(inverseScaleRotationMatrixFx12);
        }
    }
next:
    partIndex++;
cond:
    if (partIndex < spriteFrame->partCount) goto body;
}

#pragma opt_strength_reduction reset
#pragma opt_loop_invariants reset

extern void Graphics_SetHBlankEffectsEnabled(s32 a);

void EfxElement_ReleaseOamHBlankState(void)
{
    if (DualScreen3D_IsEnabled() == 0) {
        return;
    }
    Graphics_SetHBlankEffectsEnabled(0);
    DualScreen3D_SetHBlankLayerSplitMode(0);
}


void EfxElement_SetOamSpriteDrawingSuppressed(s32 a)
{
    gEfxOamSpriteDrawingEnabled = (a == 0);
}
