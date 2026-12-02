#pragma optimization_level 2
#include "arm9_shift.h"
#include "types.h"

typedef struct { s16 x, y, z; } EfxRibbonVectorS16;
typedef struct { s32 textureU, textureV, z; } EfxRibbonTextureCoordinateStride;
typedef struct { u32 polygonMode; u8 alpha; u32 c, textureFormat, textureCoordinateMode, textureWidthCode, textureHeightCode, textureRepeatFlags, textureFlipMode, transparentPaletteZero, textureAddress, paletteFormat, paletteAddress; } EfxRibbonPrimitiveMaterialView;
typedef struct { EfxRibbonVectorS16 vertices[4]; } EfxRibbonSegmentVertices;
typedef struct { EfxRibbonTextureCoordinateStride coordinates[4]; } EfxRibbonTextureCoordinateStrides;
typedef struct { s32 components[16]; } EfxRibbonDrawMatrix44;

#include "efx_element.h"

extern void MTX_Identity44_(EfxRibbonDrawMatrix44 *);
extern u32 Curve_EvaluateColorChannels(EfxCurveColor *colorCurveGroup, s32 evaluationIndex);
extern void Color_MultiplyRgbaBytes(EfxElementRgba *, EfxElementRgba *, EfxElementRgba *);
extern s32 Scene_GetCurrentId(void);
extern s32 DualScreen3D_IsEnabled(void);
extern s32 Map_GetViewPosition(s16 *, s16 *);
extern u8 Graphics_AdvancePolygonId(void);
extern s32 Curve_EvaluateChannel(void *, s32);
extern void VEC_Fx16Normalize(EfxRibbonVectorS16 *, EfxRibbonVectorS16 *);
extern void *Graphics_GetProjectionMatrix(void);
extern u8 *Graphics_GetDepthScaledViewMatrix(void);
extern void Graphics_QueueSolidFourVertexPrimitive(EfxRibbonPrimitiveMaterialView *, EfxRibbonDrawMatrix44 *, EfxRibbonSegmentVertices *, u32, s32, s32, void *, u8 *, s32);
extern void Graphics_QueueTexturedFourVertexPrimitive(EfxRibbonPrimitiveMaterialView *, EfxRibbonDrawMatrix44 *, EfxRibbonSegmentVertices *, u32, EfxRibbonTextureCoordinateStrides *, s32, s32, s32, s32, void *, u8 *, s32);

#define NRM(p) if ((p).x != 0 || (p).y != 0 || (p).z != 0) VEC_Fx16Normalize(&(p), &(p))
#define DIRV(p, hi, lo) { s16 dy = element->ribbonPointY[hi] - element->ribbonPointY[lo]; s16 dx = element->ribbonPointX[hi] - element->ribbonPointX[lo]; (p).x = dx; (p).z = 0; (p).y = dy; NRM(p); }
static inline s32 FX_Mul(s32 a, s32 b) { return (s32)(((s64)a * b + 0x800) >> 12); }
#define FXC(v) ((s32)((v) > 0.0f ? 0.5f + 4096.0f * (v) : 4096.0f * (v) - 0.5f))

void EfxElement_DrawRibbonSegments(EfxRibbonElement *element)
{
    EfxRibbonPrimitiveMaterialView drawParameters;
    EfxComponentTextureDescriptor textureInfo;
    EfxRibbonSegmentVertices segmentQuad;
    EfxRibbonTextureCoordinateStrides textureCoordinates;
    EfxRibbonDrawMatrix44 drawMatrix;
    EfxRibbonVectorS16 solidDirections[5];
    EfxElementVec4 textureCoordinateVector;
    EfxRibbonVectorS16 texturedDirections[5];
    EfxElementRgba ribbonColor;
    EfxElementRgba componentColor;
    EfxElementRgba ribbonColorSample;
    EfxElementRgba componentColorSample;
    s16 viewOffsetX;
    s16 viewOffsetY;
    float textureUScale;
    float textureVScale;
    EfxElementComponentResource *componentResource;
    s32 midpointHalfWidth;
    s32 pointCount;
    s32 solidSegmentIndex;
    s32 texturedSegmentIndex;
    EfxRibbonElementResource *ribbonParameters;
    s16 segmentHalfWidth;
    s32 componentIndex;
    u16 packedColor;
    s32 textureUStep;
    s16 firstHalfWidthStep;
    s16 secondHalfWidthStep;
    s32 polygonId;

    MTX_Identity44_(&drawMatrix);
    if (element->base.kind == 0) return;
    ribbonParameters = (EfxRibbonElementResource *)element->base.elementResource;
    pointCount = ribbonParameters->pointCount;
    midpointHalfWidth = element->halfWidths[1];
    firstHalfWidthStep = (s16)((midpointHalfWidth - element->halfWidths[0]) / pointCount * 2);
    secondHalfWidthStep = (s16)((element->halfWidths[2] - midpointHalfWidth) / pointCount * 2);
    ribbonColorSample.rgba = Curve_EvaluateColorChannels(&ribbonParameters->color, element->base.evaluationIndex);
    ribbonColor = ribbonColorSample;
    if (element->base.colorModulation.rgba != 0x10101010) Color_MultiplyRgbaBytes(&ribbonColor, &ribbonColor, &element->base.colorModulation);
    if (ribbonColor.channels[3] == 0) return;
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
    componentResource = &ribbonParameters->components[componentIndex];
    if (ribbonParameters->polygonIdPerSegment) polygonId = 0x20;
    else polygonId = Graphics_AdvancePolygonId();
    componentColorSample.rgba = Curve_EvaluateColorChannels(&componentResource->color, element->base.evaluationIndex);
    componentColor = componentColorSample;
    if (ribbonColor.rgba != 0x10101010) Color_MultiplyRgbaBytes(&componentColor, &componentColor, &ribbonColor);
    packedColor = (u16)(componentColor.channels[0] | (componentColor.channels[1] << 5) | (componentColor.channels[2] << 10));
    if (componentColor.channels[3] <= 1) goto nj;
    drawParameters.alpha = componentColor.channels[3];
    switch (componentResource->kind) {
    case 5: {
        solidSegmentIndex = 0;
        goto c5;
    b5:
        if (solidSegmentIndex < ribbonParameters->pointCount / 2) segmentHalfWidth = (s16)(firstHalfWidthStep * solidSegmentIndex + element->halfWidths[0]);
        else segmentHalfWidth = (s16)(secondHalfWidthStep * (solidSegmentIndex - ribbonParameters->pointCount / 2) + element->halfWidths[1]);
        if (solidSegmentIndex == 0) {
            solidDirections[0].x = 0;
            solidDirections[0].y = 0;
            solidDirections[0].z = 0;
        } else {
            DIRV(solidDirections[0], solidSegmentIndex, solidSegmentIndex - 1);
        }
        DIRV(solidDirections[1], solidSegmentIndex + 1U, solidSegmentIndex);
        if (solidSegmentIndex == ribbonParameters->pointCount - 2) {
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
        if (ribbonParameters->fixedTranslationZ) drawMatrix.components[14] = 0x14000;
        else drawMatrix.components[14] = element->drawPosition.z;
        Graphics_QueueSolidFourVertexPrimitive(&drawParameters, &drawMatrix, &segmentQuad, packedColor, polygonId, element->depthSortOffset, Graphics_GetProjectionMatrix(), Graphics_GetDepthScaledViewMatrix(), 2);
        solidSegmentIndex++;
    c5:
        if (!(solidSegmentIndex < ribbonParameters->pointCount - 1)) break;
        goto b5;
    }
    case 2: {
        if (EfxElementResource_GetComponentTextureData(componentResource, &textureInfo, 0, element->base.evaluationIndex) == 0) goto nj;
        drawParameters.polygonMode = 0;
        drawParameters.textureFormat = textureInfo.textureFormat;
        drawParameters.textureCoordinateMode = 0;
        drawParameters.textureWidthCode = textureInfo.textureWidthExponent - 3;
        drawParameters.textureHeightCode = textureInfo.textureHeightExponent - 3;
        if (componentResource->textureRepeatSelector == 0) drawParameters.textureRepeatFlags = 3;
        else if (componentResource->textureRepeatSelector == 1) drawParameters.textureRepeatFlags = 2;
        else if (componentResource->textureRepeatSelector == 4) drawParameters.textureRepeatFlags = 1;
        else if (componentResource->textureRepeatSelector == 5) drawParameters.textureRepeatFlags = 0;
        drawParameters.textureFlipMode = 0;
        drawParameters.transparentPaletteZero = 0;
        drawParameters.textureAddress = textureInfo.textureByteOffset;
        drawParameters.paletteFormat = textureInfo.textureFormat;
        drawParameters.paletteAddress = textureInfo.paletteByteOffset;
        if (ribbonParameters->scaleTextureUStep == 1) {
            textureUStep = FX_Mul((1 << (textureInfo.textureWidthExponent + 12)) / (ribbonParameters->pointCount - 1), Curve_EvaluateChannel(&componentResource->value, element->base.evaluationIndex));
        } else {
            textureUStep = (1 << (textureInfo.textureWidthExponent + 12)) / (ribbonParameters->pointCount - 1);
        }
        textureUScale = 0.01f * (float)(1 << textureInfo.textureWidthExponent);
        textureVScale = 0.01f * (float)(1 << textureInfo.textureHeightExponent);
        textureCoordinateVector = Curve_EvaluateVector(&componentResource->textureCoordinates, element->base.evaluationIndex);
        textureCoordinateVector.x = FX_Mul(textureCoordinateVector.x, FXC(textureUScale));
        textureCoordinateVector.y = FX_Mul(textureCoordinateVector.y, FXC(textureVScale));
        textureCoordinateVector.x += element->componentTextureOffsets[componentIndex].u;
        textureCoordinateVector.y += element->componentTextureOffsets[componentIndex].v;
        textureCoordinates.coordinates[0].textureV = textureCoordinateVector.y;
        textureCoordinates.coordinates[1].textureV = (s32)Arm9_LslOne(
            textureInfo.textureHeightExponent + 12 + (u32)textureCoordinateVector.y);
        textureCoordinates.coordinates[2].textureV = textureCoordinateVector.y;
        textureCoordinates.coordinates[3].textureV = (s32)Arm9_LslOne(
            textureInfo.textureHeightExponent + 12 + (u32)textureCoordinateVector.y);
        texturedSegmentIndex = 0;
        goto c2;
    lb2:
        if (texturedSegmentIndex < ribbonParameters->pointCount / 2) segmentHalfWidth = (s16)(firstHalfWidthStep * texturedSegmentIndex + element->halfWidths[0]);
        else segmentHalfWidth = (s16)(secondHalfWidthStep * (texturedSegmentIndex - ribbonParameters->pointCount / 2) + element->halfWidths[1]);
        if (texturedSegmentIndex == 0) {
            texturedDirections[0].x = 0;
            texturedDirections[0].y = 0;
            texturedDirections[0].z = 0;
        } else {
            DIRV(texturedDirections[0], texturedSegmentIndex, texturedSegmentIndex - 1);
        }
        DIRV(texturedDirections[1], texturedSegmentIndex + 1U, texturedSegmentIndex);
        if (texturedSegmentIndex == ribbonParameters->pointCount - 2) {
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
        textureCoordinates.coordinates[0].textureU = textureUStep * texturedSegmentIndex - textureCoordinateVector.x;
        textureCoordinates.coordinates[1].textureU = textureUStep * texturedSegmentIndex - textureCoordinateVector.x;
        textureCoordinates.coordinates[2].textureU = textureUStep * (texturedSegmentIndex + 1) - textureCoordinateVector.x;
        textureCoordinates.coordinates[3].textureU = textureUStep * (texturedSegmentIndex + 1) - textureCoordinateVector.x;
        if (ribbonParameters->fixedTranslationZ) drawMatrix.components[14] = 0x14000;
        else drawMatrix.components[14] = element->drawPosition.z;
        Graphics_QueueTexturedFourVertexPrimitive(&drawParameters, &drawMatrix, &segmentQuad, packedColor, &textureCoordinates, polygonId, element->depthSortOffset, 0, 0, Graphics_GetProjectionMatrix(), Graphics_GetDepthScaledViewMatrix(), 2);
        texturedSegmentIndex++;
    c2:
        if (!(texturedSegmentIndex < ribbonParameters->pointCount - 1)) break;
        goto lb2;
    }
    }
nj:
    componentIndex++;
cj:
    if (componentIndex < EFX_RIBBON_ELEMENT_COMPONENT_COUNT) goto bj;
}
