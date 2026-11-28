#include "types.h"
#pragma opt_loop_invariants off

typedef struct {
    u8 pad[0x2c];
    s32 translationZ;
} DisplayTextureMatrix43View;

typedef struct {
    s32 polygonMode;
    u8 polygonAlpha;
    u8 pad5[3];
    s32 fogEnabled;
    s32 textureFormat;
    s32 textureCoordinateGenerationMode;
    s32 textureWidthCode;
    s32 textureHeightCode;
    s32 textureRepeatMode;
    s32 textureFlipMode;
    s32 transparentPaletteZero;
    s32 textureBaseByteOffset;
    s32 paletteAddressFormat;
    u32 paletteBaseByteOffset;
} DisplayTextureRectMaterial;

typedef struct {
    s32 textureSFx12;
    s32 textureTFx12;
    s32 z;
} DisplayTextureUvWordsView;

typedef struct {
    s16 xPosition;
    s16 yPosition;
    s16 width;
    s16 height;
} DisplayTextureRectangle;

typedef struct {
    u8 pad0;
    u8 textureFormatSelector;
    u16 paletteOffsetBlocks16;
    u16 textureOffsetBlocks16;
    s16 rectangleCount;
    DisplayTextureRectangle rectangles[1];
} DisplayTextureRectangleEntryView;

typedef struct {
    u32 *rootAnimationKeyframe;
    u32 pad4;
    u32 pad8;
    s32 paletteBufferAddress;
    u32 paletteUploadDestination;
    u32 pad14;
    u32 (*textureBaseResolver)(void *, void *);
} DisplayTextureNodePrefixView;

typedef struct {
    u32 keyframeControlBits;
} DisplayTextureKeyframeControlWordView;

typedef struct {
    DisplayTextureRectangleEntryView *displayResourceEntry;
    DisplayTextureKeyframeControlWordView *selectedDrawKeyframe;
    DisplayTextureNodePrefixView *sourceDisplayNode;
    u8 padc[4];
    s32 nodeDrawDepthBias;
    s32 drawAlpha;
    u16 drawVertexColorRgb5;
} DisplayTextureRectDrawContextPrefixView;

typedef struct {
    u8 pad[0x10];
    u32 textureBaseByteOffset;
    u32 paletteBaseByteOffset;
} DisplayTextureInstancePrefixView;

extern u32 Graphics_AdvancePolygonId(void);
extern s32 Texture_GetWidthCode(s32);
extern s32 Texture_GetHeightCode(s32 height);
extern void Graphics_QueueTexturedQuadWithMatrix43(DisplayTextureRectMaterial *material, DisplayTextureMatrix43View *transformMatrix43, s16 *vertexPositions, s16 *vertexColors, DisplayTextureUvWordsView *textureCoordinatesFx12, u32 polygonId);

#pragma opt_strength_reduction off
void Graphics_DrawDisplayNodeTextureRects(DisplayTextureMatrix43View *nodeTransform, DisplayTextureInstancePrefixView *displayInstance, DisplayTextureRectDrawContextPrefixView *drawContext)
{
    s32 rectangleIndex;
    s16 vertexColors[4];
    DisplayTextureRectMaterial material;
    DisplayTextureMatrix43View drawTransform;
    DisplayTextureUvWordsView textureCoordinatesFx12[4];
    s16 vertexPositions[12];
    u32 polygonId;
    DisplayTextureNodePrefixView *sourceNode;
    u32 textureBaseByteOffset;
    s32 textureByteOffset;
    s32 zeroCoordinate;
    DisplayTextureRectangle *rectangle;
    s16 rectangleRight;
    s16 rectangleBottom;
    s32 textureWidthFx12;
    s32 textureHeightFx12;

    drawTransform = *nodeTransform;
    drawTransform.translationZ = drawTransform.translationZ + drawContext->nodeDrawDepthBias;
    sourceNode = drawContext->sourceDisplayNode;
    if (drawContext->drawAlpha <= 1) return;
    if (((*sourceNode->rootAnimationKeyframe) << 5) >> 31) return;
    if (drawContext->displayResourceEntry == 0) return;
    switch (drawContext->displayResourceEntry->textureFormatSelector) {
    case 0:
        material.textureFormat = 2;
        material.transparentPaletteZero = 1;
        break;
    case 1:
        material.textureFormat = 3;
        material.transparentPaletteZero = 1;
        break;
    case 2:
        material.textureFormat = 4;
        material.transparentPaletteZero = 1;
        break;
    case 3:
        material.textureFormat = 1;
        material.transparentPaletteZero = 0;
        break;
    case 4:
        material.textureFormat = 6;
        material.transparentPaletteZero = 0;
        break;
    }
    material.polygonMode = 0;
    material.fogEnabled = 0;
    material.polygonAlpha = drawContext->drawAlpha;
    vertexColors[0] = drawContext->drawVertexColorRgb5;
    vertexColors[1] = drawContext->drawVertexColorRgb5;
    vertexColors[2] = drawContext->drawVertexColorRgb5;
    vertexColors[3] = drawContext->drawVertexColorRgb5;
    material.textureCoordinateGenerationMode = 1;
    material.textureRepeatMode = 0;
    material.textureFlipMode = 0;
    material.paletteAddressFormat = material.textureFormat;
    if (sourceNode->paletteBufferAddress != 0 && ((drawContext->selectedDrawKeyframe->keyframeControlBits << 23) >> 28) != 0) {
        material.paletteBaseByteOffset = sourceNode->paletteUploadDestination;
    } else {
        material.paletteBaseByteOffset = (drawContext->displayResourceEntry->paletteOffsetBlocks16 << 4) + displayInstance->paletteBaseByteOffset;
    }
    if (sourceNode->textureBaseResolver != 0) {
        textureBaseByteOffset = sourceNode->textureBaseResolver(displayInstance, drawContext);
    } else {
        textureBaseByteOffset = (drawContext->displayResourceEntry->textureOffsetBlocks16 << 4) + displayInstance->textureBaseByteOffset;
    }
    textureByteOffset = 0;
    polygonId = Graphics_AdvancePolygonId();
    rectangleIndex = zeroCoordinate = textureByteOffset;
    goto cond;
body:
    {
        rectangle = &drawContext->displayResourceEntry->rectangles[rectangleIndex];
        material.textureBaseByteOffset = (s32)(textureBaseByteOffset + textureByteOffset);
        switch (drawContext->displayResourceEntry->textureFormatSelector) {
        case 0:
            textureByteOffset += (rectangle->width * rectangle->height) >> 2;
            break;
        case 1:
            textureByteOffset += (rectangle->width * rectangle->height) >> 1;
            break;
        default:
            textureByteOffset += (u32)rectangle->width * rectangle->height;
            break;
        }
        material.textureWidthCode = Texture_GetWidthCode(rectangle->width);
        material.textureHeightCode = Texture_GetHeightCode(rectangle->height);
        textureWidthFx12 = rectangle->width << 12;
        textureHeightFx12 = rectangle->height << 12;
        textureCoordinatesFx12[0].textureSFx12 = zeroCoordinate;
        textureCoordinatesFx12[1].textureSFx12 = zeroCoordinate;
        textureCoordinatesFx12[2].textureSFx12 = textureWidthFx12;
        textureCoordinatesFx12[3].textureSFx12 = textureWidthFx12;
        textureCoordinatesFx12[0].textureTFx12 = zeroCoordinate;
        textureCoordinatesFx12[1].textureTFx12 = textureHeightFx12;
        textureCoordinatesFx12[2].textureTFx12 = textureHeightFx12;
        textureCoordinatesFx12[3].textureTFx12 = zeroCoordinate;
        rectangleRight = rectangle->xPosition + rectangle->width;
        rectangleBottom = rectangle->yPosition + rectangle->height;
        vertexPositions[0] = rectangle->xPosition;
        vertexPositions[1] = rectangle->yPosition;
        vertexPositions[2] = zeroCoordinate;
        ((s16 *)(u32)vertexPositions)[3] = rectangle->xPosition;
        ((s16 *)(u32)vertexPositions)[4] = rectangleBottom;
        ((s16 *)(u32)vertexPositions)[7] = rectangleBottom;
        ((s16 *)(u32)vertexPositions)[5] = zeroCoordinate;
        ((s16 *)(u32)vertexPositions)[6] = rectangleRight;
        ((s16 *)(u32)vertexPositions)[9] = rectangleRight;
        ((s16 *)(u32)vertexPositions)[8] = zeroCoordinate;
        ((s16 *)(u32)vertexPositions)[10] = rectangle->yPosition;
        ((s16 *)(u32)vertexPositions)[11] = zeroCoordinate;
        Graphics_QueueTexturedQuadWithMatrix43(&material, &drawTransform, ((s16 *)(u32)vertexPositions), vertexColors, textureCoordinatesFx12, polygonId);
        rectangleIndex++;
    }
cond:
    if (rectangleIndex < drawContext->displayResourceEntry->rectangleCount) goto body;
}
