#include "efx_element_resource.h"

typedef struct {
    u32 polygonMode;
    u8 polygonAlpha;
    u8 pad5[7];
    u32 textureFormat;
    u32 f10;
    u32 textureWidthCode;
    u32 textureHeightCode;
    u32 f1c;
    u32 f20;
    u32 f24;
    u32 textureAddress;
    u32 paletteFormat;
    u32 paletteAddress;
} EfxAuxTexturedPrimitiveMaterialView;

typedef struct { s16 x, y, z; } EfxAuxVertexPositionS16;
typedef struct { s16 coordinateComponent, b, c; } EfxAuxCoordinateHalfwordStrideView;
typedef struct { u32 textureU, textureV, c; } EfxAuxTextureCoordinateStrideView;
typedef struct { u8 r, g, b, a; } EfxAuxModulatedRgbaBytes;

typedef struct { u32 x, y, z, w; } EfxAuxSpriteFrameVertexView;

typedef struct {
    u8 pad[0x38];
    u32 transformMatrixAddress;
    u8 pad3c[4];
    u16 frameIndex;
    u8 pad42[2];
    u32 depthSortOffset;
    u8 pad48[4];
    u32 f4c;
    u32 alphaScaleByteAddress;
} EfxAuxSpriteDrawParameterView;

extern u8 gEfxScenePlaybackGateAndAuxAlphaStorage[];
extern u8 *Efx_GetSpriteFrameByIndex(u32, u32, s32 frameIndexMode);
extern u32 Graphics_AdvancePolygonId(void);
extern void Color_MultiplyRgbaBytes(void *, void *, void *);
extern void Graphics_QueueTexturedFourVertexPrimitive(void *, u32, void *, u16, void *, u32, u32, u32, u32, u32, u32, u32);

#pragma opt_strength_reduction off
void EfxAux_DrawSpriteFrame(u32 spriteResource, EfxAuxSpriteDrawParameterView *renderParameters, u32 frameIndexMode, u32 useTilePlaybackAlpha)
{
    EfxComponentTextureDescriptor textureInfo;
    EfxAuxTexturedPrimitiveMaterialView primitiveMaterial;
    EfxAuxVertexPositionS16 vertexPositions[4];
    EfxAuxTextureCoordinateStrideView textureCoordinates[4];
    EfxAuxModulatedRgbaBytes modulatedColor;
    s32 vertexIndex;
    u8 *frameRecord;
    u32 polygonId;

    frameRecord = Efx_GetSpriteFrameByIndex(spriteResource, renderParameters->frameIndex, frameIndexMode);
    if (frameRecord == 0) return;
    polygonId = Graphics_AdvancePolygonId();
    Color_MultiplyRgbaBytes(&modulatedColor, frameRecord + 0x60, (u8 *)renderParameters + 0x3c);
    if (modulatedColor.a <= 1) return;
    Efx_GetSpriteFrameTextureInfo((const void *)spriteResource, frameRecord, &textureInfo);
    primitiveMaterial.polygonMode = 0;
    primitiveMaterial.textureFormat = textureInfo.textureFormat;
    primitiveMaterial.f10 = 0;
    primitiveMaterial.textureWidthCode = textureInfo.textureWidthExponent - 3;
    primitiveMaterial.textureHeightCode = textureInfo.textureHeightExponent - 3;
    primitiveMaterial.f1c = 3;
    primitiveMaterial.f20 = 3;
    primitiveMaterial.f24 = 0;
    primitiveMaterial.textureAddress = textureInfo.textureByteOffset;
    primitiveMaterial.paletteFormat = textureInfo.textureFormat;
    primitiveMaterial.paletteAddress = textureInfo.paletteByteOffset;
    vertexIndex = 0;
    goto c1;
b1:
    ((EfxAuxCoordinateHalfwordStrideView *)&vertexPositions[0].x)[vertexIndex].coordinateComponent = ((EfxAuxSpriteFrameVertexView *)frameRecord)[vertexIndex].x;
    ((EfxAuxCoordinateHalfwordStrideView *)&vertexPositions[0].y)[vertexIndex].coordinateComponent = ((EfxAuxSpriteFrameVertexView *)frameRecord)[vertexIndex].y;
    ((EfxAuxCoordinateHalfwordStrideView *)&vertexPositions[0].z)[vertexIndex].coordinateComponent = ((EfxAuxSpriteFrameVertexView *)frameRecord)[vertexIndex].z;
    vertexIndex++;
c1:
    if (vertexIndex < 4) goto b1;
    textureCoordinates[0].textureU = *(u32 *)(frameRecord + 0x40) << textureInfo.textureWidthExponent;
    textureCoordinates[0].textureV = *(u32 *)(frameRecord + 0x44) << textureInfo.textureHeightExponent;
    textureCoordinates[1].textureU = *(u32 *)(frameRecord + 0x48) << textureInfo.textureWidthExponent;
    textureCoordinates[1].textureV = *(u32 *)(frameRecord + 0x4c) << textureInfo.textureHeightExponent;
    textureCoordinates[2].textureU = *(u32 *)(frameRecord + 0x50) << textureInfo.textureWidthExponent;
    textureCoordinates[2].textureV = *(u32 *)(frameRecord + 0x54) << textureInfo.textureHeightExponent;
    textureCoordinates[3].textureU = *(u32 *)(frameRecord + 0x58) << textureInfo.textureWidthExponent;
    textureCoordinates[3].textureV = *(u32 *)(frameRecord + 0x5c) << textureInfo.textureHeightExponent;
    if (useTilePlaybackAlpha != 0) {
        primitiveMaterial.polygonAlpha = (modulatedColor.a * gEfxScenePlaybackGateAndAuxAlphaStorage[4]) >> 4;
    } else {
        primitiveMaterial.polygonAlpha = (modulatedColor.a * gEfxScenePlaybackGateAndAuxAlphaStorage[5]) >> 4;
    }
    Graphics_QueueTexturedFourVertexPrimitive(&primitiveMaterial, renderParameters->transformMatrixAddress, vertexPositions, modulatedColor.r | (modulatedColor.g << 5) | (modulatedColor.b << 10), textureCoordinates, polygonId, renderParameters->depthSortOffset, renderParameters->f4c, renderParameters->alphaScaleByteAddress, 0, 0, 1);
}
