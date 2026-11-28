#include "types.h"
typedef struct { s32 paletteSlotIndex; s32 depthValue; s16 positionX; s16 positionY; s16 width; s16 height; u16 textureStartS; u16 textureStartT; u16 textureWidth; u16 textureHeight; u16 colorBgr555; u8 polygonId; u8 polygonAlpha; u8 colorIntensity; u8 paletteBankIndex; } UiTextureQuadDrawParameters;
typedef struct { u8 pad0[6]; u8 textureFormat; u8 pad1[5]; u16 flags; u8 pad2[2]; u8 textureWidthCode; u8 textureHeightCode; u16 paletteBankStrideBytes; u8 pad3[0x24]; u32 textureAddress; } UiTextureQuadTexturePrefixView;
typedef struct { u8 pad[0x34]; s32 drawDepthCursor; s32 quadDrawCount; u8 alphaScaleQ7; u8 colorIntensityScaleQ7; u8 scaledAlpha; u8 scaledColorIntensity; } UiTextureQuadDrawContextPrefixView;
extern u32 UiTexture_GetPaletteAddress(UiTextureQuadTexturePrefixView *, s32);

static inline void G3_TexImageParam(u32 textureFormat, u32 coordinateGenerationMode, u32 textureWidthCode, u32 textureHeightCode, u32 repeatMode, u32 flip, u32 transparentPaletteZero, u32 textureAddress)
{ *(vu32 *)0x40004a8 = (textureAddress >> 3) | (textureFormat << 26) | (coordinateGenerationMode << 30) | (textureWidthCode << 20) | (textureHeightCode << 23) | (repeatMode << 16) | (flip << 18) | (transparentPaletteZero << 29); }
static inline void G3_PolygonAttr(u32 lightMask, u32 polygonMode, u32 cullMode, u32 polygonId, u32 alpha, u32 miscAttributeBits)
{ *(vu32 *)0x40004a4 = lightMask | (polygonMode << 4) | (cullMode << 6) | miscAttributeBits | (polygonId << 24) | (alpha << 16); }
static inline void G3_TexCoord(s32 textureSFx12, s32 textureTFx12)
{
    s32 packedTextureS = textureSFx12 >> 8;
    packedTextureS = (s16)packedTextureS;
    *(vu32 *)0x4000488 = (u32)(u16)packedTextureS | ((u32)(u16)(s16)(textureTFx12 >> 8) << 16);
}
static inline void G3_Vtx(s16 x, s16 y, s16 z) { *(vu32 *)0x400048c = (u32)(u16)x | ((u32)(u16)y << 16); *(vu32 *)0x400048c = (u32)(u16)z; }
static inline void G3_Translate(s32 x, s32 y, s32 z) { *(vu32 *)0x04000470 = x; *(vu32 *)0x04000470 = y; *(vu32 *)0x04000470 = z; }
void UiTexture_DrawTexturedQuad(UiTextureQuadTexturePrefixView *texture, UiTextureQuadDrawParameters *drawParameters, UiTextureQuadDrawContextPrefixView *drawContext, s32 refreshScaledModulation) {
    s32 greenComponent;
    u32 paletteAddress;
    u32 textureFormat;
    u32 paletteBankStrideBytes;
    s32 topTextureTFx12;
    s32 modulatedColorBgr555;
    s16 quadWidth;
    s32 blueComponent;
    s32 bottomRightTextureSFx12;
    u8 colorIntensity;
    s32 textureStartT;
    s32 textureEndS;
    s32 redComponent;
    s32 topRightTextureSFx12;
    s32 textureStartS;
    s32 sourceColorBgr555;
    s32 bottomTextureTFx12;
    s16 quadHeight;
    s32 leftTextureSFx12;
    enum { SEARCH_W32_MIN = (-2147483647 - 1), SEARCH_W32_MAX = 2147483647 } textureEndT;
    s32 sourceAlpha;
    if (texture == 0) {
        return;
    }
    if ((texture->flags & 4) == 0) {
        return;
    }
    sourceAlpha = drawParameters->polygonAlpha;
    colorIntensity = drawParameters->colorIntensity;
    if (drawContext != 0) {
        if (refreshScaledModulation != 0) {
            drawContext->scaledAlpha = (drawContext->alphaScaleQ7 * sourceAlpha) >> 7;
            drawContext->scaledColorIntensity = (drawContext->colorIntensityScaleQ7 * colorIntensity) >> 7;
        }
        colorIntensity = drawContext->scaledColorIntensity;
    }
    quadHeight = drawParameters->height;
    textureStartS = drawParameters->textureStartS;
    leftTextureSFx12 = textureStartS << 12;
    textureStartT = drawParameters->textureStartT;
    textureEndS = drawParameters->textureStartS + drawParameters->textureWidth;
    textureEndT = drawParameters->textureStartT + drawParameters->textureHeight;
    topTextureTFx12 = textureStartT << 12;
    quadWidth = drawParameters->width;
    bottomRightTextureSFx12 = textureEndS << 12;
    bottomTextureTFx12 = textureEndT << 12;
    topRightTextureSFx12 = bottomRightTextureSFx12;
    if ((texture->flags & 0x8000) != 0) {
        topRightTextureSFx12 = leftTextureSFx12 - 0x800;
        leftTextureSFx12 = bottomRightTextureSFx12 - 0x800;
        bottomRightTextureSFx12 = topRightTextureSFx12;
    }
    G3_TexImageParam(texture->textureFormat, 0, texture->textureWidthCode, texture->textureHeightCode, 0, 0, 1, texture->textureAddress);
    textureFormat = texture->textureFormat;
    paletteBankStrideBytes = texture->paletteBankStrideBytes;
    paletteAddress = UiTexture_GetPaletteAddress(texture, drawParameters->paletteSlotIndex);
    paletteAddress = drawParameters->paletteBankIndex * paletteBankStrideBytes + paletteAddress;
    *(vu32 *)0x040004ac = paletteAddress >> (4 - (textureFormat == 2));
    G3_PolygonAttr(0, 0, 3, drawParameters->polygonId, drawParameters->polygonAlpha, 0);
    *(vu32 *)0x04000440 = 1;
    *(vu32 *)0x04000444 = 0;
    if (drawContext != 0) {
        G3_Translate(drawParameters->positionX, drawParameters->positionY, (s32)(0u - ((u32)drawContext->drawDepthCursor - (u32)drawParameters->depthValue)));
        drawContext->drawDepthCursor = (s32)((u32)drawContext->drawDepthCursor - 100u);
        drawContext->quadDrawCount = (s32)((u32)drawContext->quadDrawCount + 1u);
    } else {
        G3_Translate(drawParameters->positionX, drawParameters->positionY, (s32)(0u - (u32)drawParameters->depthValue));
    }
    *(vu32 *)0x0400046c = 0x1000;
    *(vu32 *)0x0400046c = 0x1000;
    *(vu32 *)0x0400046c = 0x1000;
    *(vu32 *)0x04000500 = 1;
    sourceColorBgr555 = drawParameters->colorBgr555;
    greenComponent = ((sourceColorBgr555 & 0x3e0) >> 5) * colorIntensity;
    redComponent = (sourceColorBgr555 & 0x1f) * colorIntensity;
    blueComponent = ((sourceColorBgr555 & 0x7c00) >> 10) * colorIntensity;
    redComponent = redComponent / 31;
    greenComponent = greenComponent / 31;
    blueComponent = blueComponent / 31;
    modulatedColorBgr555 = (u8)redComponent | ((u8)greenComponent << 5) | ((u8)blueComponent << 10);
    modulatedColorBgr555 = (u16)modulatedColorBgr555;
    *(vu32 *)0x04000480 = modulatedColorBgr555;
    G3_TexCoord(leftTextureSFx12, topTextureTFx12);
    G3_Vtx(0, 0, 0);
    G3_TexCoord(leftTextureSFx12, bottomTextureTFx12);
    G3_Vtx(0, quadHeight, 0);
    G3_TexCoord(bottomRightTextureSFx12, bottomTextureTFx12);
    G3_Vtx(quadWidth, quadHeight, 0);
    G3_TexCoord(topRightTextureSFx12, topTextureTFx12);
    G3_Vtx(quadWidth, 0, 0);
    *(vu32 *)0x04000504 = 0;
    *(vu32 *)0x04000448 = 1;
}
