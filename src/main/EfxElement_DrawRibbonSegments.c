#pragma optimization_level 2
#include "types.h"

typedef struct { s16 x, y, z; } EfxRibbonVectorS16;
typedef struct { s32 textureU, textureV, z; } EfxRibbonTextureCoordinateStride;
typedef struct { s32 textureUOffset, textureVOffset, z, w; } EfxRibbonTextureOffsetCarrier;
typedef union { u32 packedRgba; struct { u8 r, g, b, a; } channels; } EfxRibbonRgbaColor;
typedef struct { s32 textureAddress, paletteAddress; u8 textureFormat, textureWidthShift, textureHeightShift; } EfxRibbonTextureInfoView;
typedef struct { u32 polygonMode; u8 alpha; u32 c, textureFormat, textureCoordinateMode, textureWidthCode, textureHeightCode, textureRepeatFlags, i, j, textureAddress, paletteFormat, paletteAddress; } EfxRibbonPrimitiveMaterialView;
typedef struct { EfxRibbonVectorS16 vertices[4]; } EfxRibbonSegmentVertices;
typedef struct { EfxRibbonTextureCoordinateStride coordinates[4]; } EfxRibbonTextureCoordinateStrides;
typedef struct { s32 components[16]; } EfxRibbonDrawMatrix44;

typedef struct {
    u8 p0[0x34];
    u8 colorChannels[0x44];
    u8 textureUStepScaleChannel[0x10];
    u8 componentKind;
    u8 p89[0xb4 - 0x89];
    s32 textureRepeatSelector;
    u8 pb8[0xd8 - 0xb8];
} EfxRibbonComponentResourceView;

typedef struct {
    u8 p0[0x84];
    u8 col[0x84];
    EfxRibbonComponentResourceView componentResources[2];
    u8 ribbonPointCount;
    u8 p2b9;
    u8 useFixedTranslationZ : 1;
    u8 requestPolygonIdPerSegment : 1;
    u8 scaleTextureUStepByChannel : 1;
} EfxRibbonResourcePrefixView;

typedef struct {
    u8 pb[0];
    u8 p1[0xf];
    EfxRibbonResourcePrefixView *ribbonParameters;
    u8 p14[0x14];
    s32 evaluationIndex;
    u8 p2c[0x1d0 - 0x2c];
    EfxRibbonRgbaColor modulationRgba;
    u8 p1d4[0x200 - 0x1d4];
    s32 drawPositionZ;
    u8 p204[0x20c - 0x204];
    s32 depthSortOffset;
    s16 startHalfWidth, midpointHalfWidth, endHalfWidth;
    u8 p216[2];
    struct { s32 textureUOffset, textureVOffset; } componentTextureOffsets[2];
    u8 p228[0x428 - 0x228];
    s16 ribbonPointX[0x20];
    s16 ribbonPointY[0x20];
} EfxRibbonElementDrawAccessView;

extern void MTX_Identity44_(EfxRibbonDrawMatrix44 *);
extern EfxRibbonRgbaColor Curve_EvaluateColorChannels(void *, s32);
extern void Color_MultiplyRgbaBytes(EfxRibbonRgbaColor *, EfxRibbonRgbaColor *, EfxRibbonRgbaColor *);
extern s32 Scene_GetCurrentId(void);
extern s32 DualScreen3D_IsEnabled(void);
extern s32 Map_GetViewPosition(s16 *, s16 *);
extern u8 Graphics_AdvancePolygonId(void);
extern void *EfxElementResource_GetComponentTextureData(EfxRibbonComponentResourceView *, EfxRibbonTextureInfoView *, void *, s32);
extern s32 Curve_EvaluateChannel(void *, s32);
extern EfxRibbonTextureOffsetCarrier Curve_EvaluateVector(EfxRibbonComponentResourceView *, s32);
extern void VEC_Fx16Normalize(EfxRibbonVectorS16 *, EfxRibbonVectorS16 *);
extern void *Graphics_GetProjectionMatrix(void);
extern u8 *Graphics_GetDepthScaledViewMatrix(void);
extern void Graphics_QueueSolidFourVertexPrimitive(EfxRibbonPrimitiveMaterialView *, EfxRibbonDrawMatrix44 *, EfxRibbonSegmentVertices *, u32, s32, s32, void *, u8 *, s32);
extern void Graphics_QueueTexturedFourVertexPrimitive(EfxRibbonPrimitiveMaterialView *, EfxRibbonDrawMatrix44 *, EfxRibbonSegmentVertices *, u32, EfxRibbonTextureCoordinateStrides *, s32, s32, s32, s32, void *, u8 *, s32);

#define NRM(p) if ((p).x != 0 || (p).y != 0 || (p).z != 0) VEC_Fx16Normalize(&(p), &(p))
#define DIRV(p, hi, lo) { s16 dy = element->ribbonPointY[hi] - element->ribbonPointY[lo]; s16 dx = element->ribbonPointX[hi] - element->ribbonPointX[lo]; (p).x = dx; (p).z = 0; (p).y = dy; NRM(p); }
static inline s32 FX_Mul(s32 a, s32 b) { return (s32)(((s64)a * b + 0x800) >> 12); }
#define FXC(v) ((s32)((v) > 0.0f ? 0.5f + 4096.0f * (v) : 4096.0f * (v) - 0.5f))

void EfxElement_DrawRibbonSegments(EfxRibbonElementDrawAccessView *element)
{
    EfxRibbonPrimitiveMaterialView drawParameters;
    EfxRibbonTextureInfoView textureInfo;
    EfxRibbonSegmentVertices segmentQuad;
    EfxRibbonTextureCoordinateStrides textureCoordinates;
    EfxRibbonDrawMatrix44 drawMatrix;
    EfxRibbonVectorS16 solidDirections[5];
    EfxRibbonTextureOffsetCarrier textureCoordinateVector;
    EfxRibbonVectorS16 texturedDirections[5];
    EfxRibbonRgbaColor ribbonColor;
    EfxRibbonRgbaColor componentColor;
    s16 viewOffsetX;
    s16 viewOffsetY;
    float textureUScale;
    float textureVScale;
    EfxRibbonComponentResourceView *componentResource;
    s32 midpointHalfWidth;
    s32 pointCount;
    s32 solidSegmentIndex;
    s32 texturedSegmentIndex;
    EfxRibbonResourcePrefixView *ribbonParameters;
    s16 segmentHalfWidth;
    s32 componentIndex;
    u16 packedColor;
    s32 textureUStep;
    s16 firstHalfWidthStep;
    s16 secondHalfWidthStep;
    s32 polygonId;

    MTX_Identity44_(&drawMatrix);
    if (element->pb[0] == 0) return;
    ribbonParameters = element->ribbonParameters;
    pointCount = ribbonParameters->ribbonPointCount;
    midpointHalfWidth = element->midpointHalfWidth;
    firstHalfWidthStep = (s16)((midpointHalfWidth - element->startHalfWidth) / pointCount * 2);
    secondHalfWidthStep = (s16)((element->endHalfWidth - midpointHalfWidth) / pointCount * 2);
    ribbonColor = Curve_EvaluateColorChannels(ribbonParameters->col, element->evaluationIndex);
    if (element->modulationRgba.packedRgba != 0x10101010) Color_MultiplyRgbaBytes(&ribbonColor, &ribbonColor, &element->modulationRgba);
    if (ribbonColor.channels.a == 0) return;
    if (Scene_GetCurrentId() == 2) {
        if (DualScreen3D_IsEnabled() == 0) {
            Map_GetViewPosition(&viewOffsetX, &viewOffsetY);
        } else {
            viewOffsetX = -0x80;
            viewOffsetY = -0x60;
        }
        viewOffsetX = viewOffsetX + 0x80;
        viewOffsetY = viewOffsetY + 0x60;
        viewOffsetX = viewOffsetX << 5;
        viewOffsetY = viewOffsetY << 5;
    }
    componentIndex = 0;
    goto cj;
bj:
    componentResource = &ribbonParameters->componentResources[componentIndex];
    if (ribbonParameters->requestPolygonIdPerSegment) polygonId = 0x20;
    else polygonId = Graphics_AdvancePolygonId();
    componentColor = Curve_EvaluateColorChannels(componentResource->colorChannels, element->evaluationIndex);
    if (ribbonColor.packedRgba != 0x10101010) Color_MultiplyRgbaBytes(&componentColor, &componentColor, &ribbonColor);
    packedColor = (u16)(componentColor.channels.r | (componentColor.channels.g << 5) | (componentColor.channels.b << 10));
    if (componentColor.channels.a <= 1) goto nj;
    drawParameters.alpha = componentColor.channels.a;
    switch (componentResource->componentKind) {
    case 5: {
        solidSegmentIndex = 0;
        goto c5;
    b5:
        if (solidSegmentIndex < ribbonParameters->ribbonPointCount / 2) segmentHalfWidth = (s16)(firstHalfWidthStep * solidSegmentIndex + element->startHalfWidth);
        else segmentHalfWidth = (s16)(secondHalfWidthStep * (solidSegmentIndex - ribbonParameters->ribbonPointCount / 2) + element->midpointHalfWidth);
        if (solidSegmentIndex == 0) {
            solidDirections[0].x = 0;
            solidDirections[0].y = 0;
            solidDirections[0].z = 0;
        } else {
            DIRV(solidDirections[0], solidSegmentIndex, solidSegmentIndex - 1);
        }
        DIRV(solidDirections[1], solidSegmentIndex + 1U, solidSegmentIndex);
        if (solidSegmentIndex == ribbonParameters->ribbonPointCount - 2) {
            solidDirections[2].x = 0;
            solidDirections[2].y = 0;
            solidDirections[2].z = 0;
        } else {
            DIRV(solidDirections[2], solidSegmentIndex + 2, solidSegmentIndex + 1U);
        }
        solidDirections[3].z = 0;
        solidDirections[3].x = solidDirections[0].x + solidDirections[1].x;
        solidDirections[3].y = solidDirections[0].y + solidDirections[1].y;
        if (solidDirections[3].x != 0 || solidDirections[3].y != 0 || solidDirections[3].z != 0) VEC_Fx16Normalize(&solidDirections[3], &solidDirections[3]);
        solidDirections[4].z = 0;
        solidDirections[4].x = solidDirections[1].x + solidDirections[2].x;
        solidDirections[4].y = solidDirections[1].y + solidDirections[2].y;
        if (solidDirections[4].x != 0 || solidDirections[4].y != 0 || solidDirections[4].z != 0) VEC_Fx16Normalize(&solidDirections[4], &solidDirections[4]);
        segmentQuad.vertices[0].x = element->ribbonPointX[solidSegmentIndex] - FX_Mul(segmentHalfWidth, solidDirections[3].y) - viewOffsetX;
        segmentQuad.vertices[0].y = viewOffsetY + (element->ribbonPointY[solidSegmentIndex] + FX_Mul(segmentHalfWidth, solidDirections[3].x));
        segmentQuad.vertices[0].z = 0;
        segmentQuad.vertices[1].x = element->ribbonPointX[solidSegmentIndex] + FX_Mul(segmentHalfWidth, solidDirections[3].y) - viewOffsetX;
        segmentQuad.vertices[1].y = viewOffsetY + (element->ribbonPointY[solidSegmentIndex] - FX_Mul(segmentHalfWidth, solidDirections[3].x));
        segmentQuad.vertices[1].z = 0;
        segmentQuad.vertices[2].x = element->ribbonPointX[solidSegmentIndex + 1] - FX_Mul(segmentHalfWidth, solidDirections[4].y) - viewOffsetX;
        segmentQuad.vertices[2].y = viewOffsetY + (element->ribbonPointY[solidSegmentIndex + 1] + FX_Mul(segmentHalfWidth, solidDirections[4].x));
        segmentQuad.vertices[2].z = 0;
        segmentQuad.vertices[3].x = element->ribbonPointX[solidSegmentIndex + 1] + FX_Mul(segmentHalfWidth, solidDirections[4].y) - viewOffsetX;
        segmentQuad.vertices[3].y = viewOffsetY + (element->ribbonPointY[solidSegmentIndex + 1] - FX_Mul(segmentHalfWidth, solidDirections[4].x));
        segmentQuad.vertices[3].z = 0;
        if (ribbonParameters->useFixedTranslationZ) drawMatrix.components[14] = 0x14000;
        else drawMatrix.components[14] = element->drawPositionZ;
        Graphics_QueueSolidFourVertexPrimitive(&drawParameters, &drawMatrix, &segmentQuad, packedColor, polygonId, element->depthSortOffset, Graphics_GetProjectionMatrix(), Graphics_GetDepthScaledViewMatrix(), 2);
        solidSegmentIndex++;
    c5:
        if (!(solidSegmentIndex < ribbonParameters->ribbonPointCount - 1)) break;
        goto b5;
    }
    case 2: {
        if (EfxElementResource_GetComponentTextureData(componentResource, &textureInfo, 0, element->evaluationIndex) == 0) goto nj;
        drawParameters.polygonMode = 0;
        drawParameters.textureFormat = textureInfo.textureFormat;
        drawParameters.textureCoordinateMode = 0;
        drawParameters.textureWidthCode = textureInfo.textureWidthShift - 3;
        drawParameters.textureHeightCode = textureInfo.textureHeightShift - 3;
        if (componentResource->textureRepeatSelector == 0) drawParameters.textureRepeatFlags = 3;
        else if (componentResource->textureRepeatSelector == 1) drawParameters.textureRepeatFlags = 2;
        else if (componentResource->textureRepeatSelector == 4) drawParameters.textureRepeatFlags = 1;
        else if (componentResource->textureRepeatSelector == 5) drawParameters.textureRepeatFlags = 0;
        drawParameters.i = 0;
        drawParameters.j = 0;
        drawParameters.textureAddress = textureInfo.textureAddress;
        drawParameters.paletteFormat = textureInfo.textureFormat;
        drawParameters.paletteAddress = textureInfo.paletteAddress;
        if (ribbonParameters->scaleTextureUStepByChannel == 1) {
            textureUStep = FX_Mul((1 << (textureInfo.textureWidthShift + 12)) / (ribbonParameters->ribbonPointCount - 1), Curve_EvaluateChannel(componentResource->textureUStepScaleChannel, element->evaluationIndex));
        } else {
            textureUStep = (1 << (textureInfo.textureWidthShift + 12)) / (ribbonParameters->ribbonPointCount - 1);
        }
        textureUScale = 0.01f * (float)(1 << textureInfo.textureWidthShift);
        textureVScale = 0.01f * (float)(1 << textureInfo.textureHeightShift);
        textureCoordinateVector = Curve_EvaluateVector(componentResource, element->evaluationIndex);
        textureCoordinateVector.textureUOffset = FX_Mul(textureCoordinateVector.textureUOffset, FXC(textureUScale));
        textureCoordinateVector.textureVOffset = FX_Mul(textureCoordinateVector.textureVOffset, FXC(textureVScale));
        textureCoordinateVector.textureUOffset += element->componentTextureOffsets[componentIndex].textureUOffset;
        textureCoordinateVector.textureVOffset += element->componentTextureOffsets[componentIndex].textureVOffset;
        textureCoordinates.coordinates[0].textureV = textureCoordinateVector.textureVOffset;
        textureCoordinates.coordinates[1].textureV = 1 << (textureInfo.textureHeightShift + 12 + textureCoordinateVector.textureVOffset);
        textureCoordinates.coordinates[2].textureV = textureCoordinateVector.textureVOffset;
        textureCoordinates.coordinates[3].textureV = 1 << (textureInfo.textureHeightShift + 12 + textureCoordinateVector.textureVOffset);
        texturedSegmentIndex = 0;
        goto c2;
    lb2:
        if (texturedSegmentIndex < ribbonParameters->ribbonPointCount / 2) segmentHalfWidth = (s16)(firstHalfWidthStep * texturedSegmentIndex + element->startHalfWidth);
        else segmentHalfWidth = (s16)(secondHalfWidthStep * (texturedSegmentIndex - ribbonParameters->ribbonPointCount / 2) + element->midpointHalfWidth);
        if (texturedSegmentIndex == 0) {
            texturedDirections[0].x = 0;
            texturedDirections[0].y = 0;
            texturedDirections[0].z = 0;
        } else {
            DIRV(texturedDirections[0], texturedSegmentIndex, texturedSegmentIndex - 1);
        }
        DIRV(texturedDirections[1], texturedSegmentIndex + 1U, texturedSegmentIndex);
        if (texturedSegmentIndex == ribbonParameters->ribbonPointCount - 2) {
            texturedDirections[2].x = 0;
            texturedDirections[2].y = 0;
            texturedDirections[2].z = 0;
        } else {
            DIRV(texturedDirections[2], texturedSegmentIndex + 2, texturedSegmentIndex + 1U);
        }
        texturedDirections[3].z = 0;
        texturedDirections[3].x = texturedDirections[0].x + texturedDirections[1].x;
        texturedDirections[3].y = texturedDirections[0].y + texturedDirections[1].y;
        if (texturedDirections[3].x != 0 || texturedDirections[3].y != 0 || texturedDirections[3].z != 0) VEC_Fx16Normalize(&texturedDirections[3], &texturedDirections[3]);
        texturedDirections[4].z = 0;
        texturedDirections[4].x = texturedDirections[1].x + texturedDirections[2].x;
        texturedDirections[4].y = texturedDirections[1].y + texturedDirections[2].y;
        if (texturedDirections[4].x != 0 || texturedDirections[4].y != 0 || texturedDirections[4].z != 0) VEC_Fx16Normalize(&texturedDirections[4], &texturedDirections[4]);
        segmentQuad.vertices[0].x = element->ribbonPointX[texturedSegmentIndex] - FX_Mul(segmentHalfWidth, texturedDirections[3].y) - viewOffsetX;
        segmentQuad.vertices[0].y = viewOffsetY + (element->ribbonPointY[texturedSegmentIndex] + FX_Mul(segmentHalfWidth, texturedDirections[3].x));
        segmentQuad.vertices[0].z = 0;
        segmentQuad.vertices[1].x = element->ribbonPointX[texturedSegmentIndex] + FX_Mul(segmentHalfWidth, texturedDirections[3].y) - viewOffsetX;
        segmentQuad.vertices[1].y = viewOffsetY + (element->ribbonPointY[texturedSegmentIndex] - FX_Mul(segmentHalfWidth, texturedDirections[3].x));
        segmentQuad.vertices[1].z = 0;
        segmentQuad.vertices[2].x = element->ribbonPointX[texturedSegmentIndex + 1] - FX_Mul(segmentHalfWidth, texturedDirections[4].y) - viewOffsetX;
        segmentQuad.vertices[2].y = viewOffsetY + (element->ribbonPointY[texturedSegmentIndex + 1] + FX_Mul(segmentHalfWidth, texturedDirections[4].x));
        segmentQuad.vertices[2].z = 0;
        segmentQuad.vertices[3].x = element->ribbonPointX[texturedSegmentIndex + 1] + FX_Mul(segmentHalfWidth, texturedDirections[4].y) - viewOffsetX;
        segmentQuad.vertices[3].y = viewOffsetY + (element->ribbonPointY[texturedSegmentIndex + 1] - FX_Mul(segmentHalfWidth, texturedDirections[4].x));
        segmentQuad.vertices[3].z = 0;
        textureCoordinates.coordinates[0].textureU = textureUStep * texturedSegmentIndex - textureCoordinateVector.textureUOffset;
        textureCoordinates.coordinates[1].textureU = textureUStep * texturedSegmentIndex - textureCoordinateVector.textureUOffset;
        textureCoordinates.coordinates[2].textureU = textureUStep * (texturedSegmentIndex + 1) - textureCoordinateVector.textureUOffset;
        textureCoordinates.coordinates[3].textureU = textureUStep * (texturedSegmentIndex + 1) - textureCoordinateVector.textureUOffset;
        if (ribbonParameters->useFixedTranslationZ) drawMatrix.components[14] = 0x14000;
        else drawMatrix.components[14] = element->drawPositionZ;
        Graphics_QueueTexturedFourVertexPrimitive(&drawParameters, &drawMatrix, &segmentQuad, packedColor, &textureCoordinates, polygonId, element->depthSortOffset, 0, 0, Graphics_GetProjectionMatrix(), Graphics_GetDepthScaledViewMatrix(), 2);
        texturedSegmentIndex++;
    c2:
        if (!(texturedSegmentIndex < ribbonParameters->ribbonPointCount - 1)) break;
        goto lb2;
    }
    }
nj:
    componentIndex++;
cj:
    if (componentIndex < 2) goto bj;
}
