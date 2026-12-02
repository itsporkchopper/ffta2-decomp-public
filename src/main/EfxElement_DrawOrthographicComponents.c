#include "arm9_shift.h"
#include "types.h"
#pragma opt_lifetimes off
#pragma opt_strength_reduction off
#pragma opt_loop_invariants off
#pragma opt_propagation off
#include "efx_element.h"
typedef struct { s32 x, y, z; } EfxOrthographicVector3;
typedef struct { s32 elements[9]; } EfxOrthographicMatrix33;
typedef union { u32 packedRgba; u8 channels[4]; } EfxOrthographicRgbaValue;
typedef struct { s16 x0, y0, x1, y1; } EfxOrthographicExclusionRect;
typedef struct {
    u32 polygonMode;
    u8 b4[4];
    u32 w8;
    u32 textureFormat, textureCoordinateGenerationMode, textureWidthCode, textureHeightCode, textureRepeatMode, textureFlipMode, transparentPaletteZero, textureBaseByteOffset, paletteFormat, paletteBaseByteOffset;
} EfxOrthographicMaterialView;
typedef struct {
    u8 pad[0x228];
    u32 lo : 5;
    u32 mirrorDrawX : 1;
    u32 mirrorDrawY : 1;
} EfxOrthographicInstanceMirrorView;

extern EfxOrthographicInstanceMirrorView *gEfxCurrentInstance;
extern const s16 gFxSinCosTable[8192];

extern u32 Curve_EvaluateColorChannels(EfxCurveColor *colorCurveGroup, s32 evaluationIndex);
extern void Color_MultiplyRgbaBytes(void *, void *, void *);
extern void EfxElement_InitColorModulation(EfxElement *, void *, void *);
extern void MI_CpuFill8(void *, u32, u32);
extern s32 Map_HasActiveRectangleCutouts(void);
extern s32 EfxMapController_GetRectangleCutoutBuffer(void);
extern EfxOrthographicExclusionRect *ObjBounds_GetRectangles(void *);
extern EfxOrthographicExclusionRect *ObjBounds_GetCenteredRectangleBuffer(void);
extern s32 DualScreen3D_IsEnabled(void);
extern s32 FX_Div(s32, s32);
extern s32 Curve_EvaluateChannel(void *, s32);
extern void MTX_RotZ33_(void *, s32, s32);
extern void MTX_Scale33_(void *, s32, s32, s32);
extern void MTX_ScaleApply33(void *, void *, s32, s32, s32);
extern void MTX_Concat33(void *, void *, void *);
extern s32 MTX_Inverse33(void *, void *);
extern void VEC_Subtract(void *, void *, void *);
extern void VEC_Add(void *, void *, void *);
extern void MTX_MultVec33(void *, void *, void *);
extern void Graphics_QueueOrthographicTexturedQuad(void *, void *, void *, s32, s32, u32, void *, u32);
extern void Graphics_QueueOrthographicTexturedQuadWithRectExclusions(void *, void *, void *, s32, s32, u32, void *, u32, void *, u32);

static inline u8 ReadTextureDimensionCode(const u8 *code)
{
#ifdef __MWERKS__
    /* Keep the original stack reload when building the quad coordinates. */
    return *(const volatile u8 *)code;
#else
    return *code;
#endif
}

static inline s16 SinIdx(s32 tableIndex) { return gFxSinCosTable[tableIndex * 2]; }
static inline s16 CosIdx(s32 tableIndex) { return gFxSinCosTable[tableIndex * 2 + 1]; }
static inline s32 AngIdx(u16 angleIndex) { return angleIndex >> 4; }
#define fxm(a, b) ((s32)(((s64)(a) * (b) + 0x800) >> 12))

void EfxElement_DrawOrthographicComponents(EfxOrthographicElement *element)
{
    EfxElementVec4 curveVectorValues;
    EfxComponentTextureDescriptor textureDescriptor;
    EfxComponentUvMappingSlot spriteUvMapping;
    EfxOrthographicMaterialView material;
    EfxOrthographicMatrix33 quadTransformMatrix;
    EfxOrthographicVector3 quadTranslation;
    EfxOrthographicVector3 quadTextureCoordinateTriples[4];
    EfxOrthographicMatrix33 textureRotationMatrix;
    EfxOrthographicMatrix33 inverseTextureRotationMatrix;
    EfxOrthographicMatrix33 componentRotationMatrix;
    EfxOrthographicVector3 textureCoordinateWorkVectors[4];
    EfxOrthographicVector3 rotatedTextureCoordinateVectors[4];
    EfxOrthographicRgbaValue baseColorModulation;
    EfxOrthographicRgbaValue workingColorChannels;
    EfxOrthographicRgbaValue baseColorModulationSample;
    EfxOrthographicRgbaValue workingColorChannelsSample;
    u8 exclusionRectCount;
    u32 vertexColorRgb555;
    u32 projectionLayerIndex;
    s32 useRectangleExclusions;
    s32 componentRecordByteOffset;
    EfxOrthographicExclusionRect *exclusionRectView;
    EfxOrthographicElementResource *componentResourceData;
    s32 j;
    EfxOrthographicExclusionRect *centeredExclusionRects;
    s32 componentIndex;
    u8 *componentTextureRecord;
    s32 ang;
    s32 angleTableIndex;
    s32 curveTime;
    EfxOrthographicRgbaValue *rgbaValue;
    s32 textureUScaleFx12;
    s32 textureVScaleFx12;
    s32 cosineFx12;
    s32 sineFx12;
    s32 scaledTextureEdgeV;

    if (element->base.kind == 0) return;
    componentResourceData = (EfxOrthographicElementResource *)element->base.elementResource;
    curveTime = element->base.evaluationIndex;
    projectionLayerIndex = componentResourceData->projectionLayer;
    baseColorModulationSample.packedRgba = Curve_EvaluateColorChannels(&componentResourceData->color, curveTime);
    baseColorModulation = baseColorModulationSample;
    rgbaValue = &baseColorModulation;
    if (element->base.colorModulation.rgba != 0x10101010) {
        Color_MultiplyRgbaBytes(rgbaValue, rgbaValue, &element->base.colorModulation);
    }
    if (baseColorModulation.channels[3] == 0) return;
    EfxElement_InitColorModulation(&element->base, &element->base.currentPosition, &workingColorChannels);
    if (workingColorChannels.packedRgba != 0x10101010) {
        Color_MultiplyRgbaBytes(&baseColorModulation, &baseColorModulation, &workingColorChannels);
    }
    if (baseColorModulation.channels[3] == 0) return;
    MI_CpuFill8(&material, 0, 0x34);
    MI_CpuFill8(quadTextureCoordinateTriples, 0, 0x30);
    if (Map_HasActiveRectangleCutouts() != 0 && EfxMapController_GetRectangleCutoutBuffer() != 0) {
        useRectangleExclusions = 1;
    } else {
        useRectangleExclusions = 0;
    }
    componentIndex = 0;
    goto cond;
body:
    if (useRectangleExclusions != 0) {
        if (projectionLayerIndex - 2 <= 1) {
            useRectangleExclusions = 0;
        } else {
            exclusionRectView = ObjBounds_GetRectangles(&exclusionRectCount);
            centeredExclusionRects = ObjBounds_GetCenteredRectangleBuffer();
            j = 0;
            goto c1;
        b1:
            {
                s32 sourceLeft = exclusionRectView[j].x0;
                EfxOrthographicExclusionRect *centeredRect = &centeredExclusionRects[j];
                EfxOrthographicExclusionRect *sourceRect = &exclusionRectView[j];
                centeredExclusionRects[j].x0 = sourceLeft - 0x80;
                centeredRect->y0 = sourceRect->y0 - 0x60;
                centeredRect->x1 = sourceRect->x1 - 0x80;
                centeredRect->y1 = sourceRect->y1 - 0x60;
            }
            j++;
        c1:
            if (j < exclusionRectCount) goto b1;
            if (exclusionRectCount == 0) useRectangleExclusions = 0;
        }
    }
    componentRecordByteOffset = componentIndex * 0xd8;
    switch (componentResourceData->components[componentIndex].kind) {
    case 0:
        goto next;
    case 5:
        material.polygonMode = 0;
        material.textureFormat = 0;
#ifndef __MWERKS__
        /* Untextured components have no texture dimensions. */
        textureDescriptor.textureWidthExponent = 0;
        textureDescriptor.textureHeightExponent = 0;
#endif
        break;
    case 1:
        return;
    case 2: {
        u32 textureFormat;
        componentTextureRecord = EfxElementResource_GetComponentTextureData(&componentResourceData->components[componentIndex], &textureDescriptor, 0, element->base.evaluationIndex);
        if (componentTextureRecord == 0) goto next;
        material.polygonMode = 0;
        textureFormat = textureDescriptor.textureFormat;
        material.textureFormat = textureFormat;
        material.textureCoordinateGenerationMode = 0;
        material.textureWidthCode = textureDescriptor.textureWidthExponent - 3;
        material.textureHeightCode = textureDescriptor.textureHeightExponent - 3;
        {
            s32 textureRepeatSelector = *(s32 *)((s32)&componentResourceData->components[0].textureRepeatSelector + componentRecordByteOffset);
            if (textureRepeatSelector == 0) material.textureRepeatMode = 3;
            else if (textureRepeatSelector == 1) material.textureRepeatMode = 2;
            else if (textureRepeatSelector == 4) material.textureRepeatMode = 1;
            else if (textureRepeatSelector == 5) material.textureRepeatMode = 0;
        }
        {
            u32 textureHeightFx12;
            u32 textureWidthFx12;
            material.textureFlipMode = 0;
            material.transparentPaletteZero = 0;
            material.textureBaseByteOffset = textureDescriptor.textureByteOffset;
            material.paletteFormat = textureFormat;
            material.paletteBaseByteOffset = textureDescriptor.paletteByteOffset;
            textureHeightFx12 = ReadTextureDimensionCode(&textureDescriptor.textureHeightExponent) + 12;
            textureHeightFx12 = (s32)Arm9_LslOne(textureHeightFx12);
            textureWidthFx12 = ReadTextureDimensionCode(&textureDescriptor.textureWidthExponent) + 12;
            textureWidthFx12 = (s32)Arm9_LslOne(textureWidthFx12);
            quadTextureCoordinateTriples[0].x = 0;
            quadTextureCoordinateTriples[0].y = 0;
            quadTextureCoordinateTriples[1].x = 0;
            quadTextureCoordinateTriples[1].y = textureHeightFx12;
            quadTextureCoordinateTriples[2].x = textureWidthFx12;
            quadTextureCoordinateTriples[2].y = textureHeightFx12;
            quadTextureCoordinateTriples[3].x = textureWidthFx12;
            quadTextureCoordinateTriples[3].y = 0;
        }
        break;
    }
    case 3: {
        u32 textureFormat;
        componentTextureRecord = EfxElementResource_GetComponentTextureData(&componentResourceData->components[componentIndex], &textureDescriptor, &spriteUvMapping.mapping, element->base.evaluationIndex);
        if (componentTextureRecord == 0) goto next;
        material.polygonMode = 0;
        textureFormat = textureDescriptor.textureFormat;
        material.textureFormat = textureFormat;
        material.textureCoordinateGenerationMode = 0;
        material.textureWidthCode = textureDescriptor.textureWidthExponent - 3;
        material.textureHeightCode = textureDescriptor.textureHeightExponent - 3;
        {
            s32 textureRepeatSelector = *(s32 *)((s32)&componentResourceData->components[0].textureRepeatSelector + componentRecordByteOffset);
            if (textureRepeatSelector == 0) material.textureRepeatMode = 3;
            else if (textureRepeatSelector == 1) material.textureRepeatMode = 2;
            else if (textureRepeatSelector == 4) material.textureRepeatMode = 1;
            else if (textureRepeatSelector == 5) material.textureRepeatMode = 0;
        }
        {
            s32 textureWidthFx12;
            s32 textureHeightFx12;
            material.textureFlipMode = 0;
            material.transparentPaletteZero = 0;
            material.textureBaseByteOffset = textureDescriptor.textureByteOffset;
            material.paletteFormat = textureFormat;
            material.paletteBaseByteOffset = textureDescriptor.paletteByteOffset;
            textureWidthFx12 = ReadTextureDimensionCode(&textureDescriptor.textureWidthExponent) + 12;
            textureWidthFx12 = (s32)Arm9_LslOne(textureWidthFx12);
            quadTextureCoordinateTriples[0].x = fxm(*(s32 *)(componentTextureRecord + 0x40), textureWidthFx12);
            textureHeightFx12 = ReadTextureDimensionCode(&textureDescriptor.textureHeightExponent) + 12;
            textureHeightFx12 = (s32)Arm9_LslOne(textureHeightFx12);
            quadTextureCoordinateTriples[0].y = fxm(*(s32 *)(componentTextureRecord + 0x44), textureHeightFx12);
            quadTextureCoordinateTriples[1].x = fxm(*(s32 *)(componentTextureRecord + 0x48), textureWidthFx12);
            quadTextureCoordinateTriples[1].y = fxm(*(s32 *)(componentTextureRecord + 0x4c), textureHeightFx12);
            quadTextureCoordinateTriples[2].x = fxm(*(s32 *)(componentTextureRecord + 0x50), textureWidthFx12);
            quadTextureCoordinateTriples[2].y = fxm(*(s32 *)(componentTextureRecord + 0x54), textureHeightFx12);
            quadTextureCoordinateTriples[3].x = fxm(*(s32 *)(componentTextureRecord + 0x58), textureWidthFx12);
            quadTextureCoordinateTriples[3].y = fxm(*(s32 *)(componentTextureRecord + 0x5c), textureHeightFx12);
        }
        break;
    }
    case 4:
        break;
    }
    curveVectorValues = Curve_EvaluateVector(&componentResourceData->quadPosition[componentIndex], element->base.evaluationIndex);
    if (DualScreen3D_IsEnabled() != 0) {
        quadTranslation.x = curveVectorValues.x >> 8;
        quadTranslation.y = curveVectorValues.y >> 8;
    } else {
        quadTranslation.x = FX_Div(curveVectorValues.x, 0xa000);
        quadTranslation.y = FX_Div(curveVectorValues.y, 0xa000);
    }
    quadTranslation.z = curveVectorValues.z;
    if (useRectangleExclusions != 0) {
        j = 0;
        goto c2;
    b2:
        {
            EfxOrthographicExclusionRect *adjustedExclusionRect = &centeredExclusionRects[j];
            centeredExclusionRects[j].x0 = centeredExclusionRects[j].x0 - (quadTranslation.x >> 4);
            adjustedExclusionRect->y0 = adjustedExclusionRect->y0 + (quadTranslation.y >> 4);
            adjustedExclusionRect->x1 = adjustedExclusionRect->x1 - (quadTranslation.x >> 4);
            adjustedExclusionRect->y1 = adjustedExclusionRect->y1 + (quadTranslation.y >> 4);
        }
        j++;
    c2:
        if (j < exclusionRectCount) goto b2;
    }
    if (useRectangleExclusions != 0) goto flagset;
    if (gEfxCurrentInstance != 0 && (gEfxCurrentInstance->mirrorDrawX == 1 || gEfxCurrentInstance->mirrorDrawY == 1)) {
        ang = Curve_EvaluateChannel(&componentResourceData->quadRotation[componentIndex], element->base.evaluationIndex);
        curveVectorValues.z = ang;
        if (gEfxCurrentInstance->mirrorDrawX == 1 && gEfxCurrentInstance->mirrorDrawY == 1) {
            angleTableIndex = AngIdx(ang);
            cosineFx12 = CosIdx(angleTableIndex); sineFx12 = SinIdx(angleTableIndex); MTX_RotZ33_(&componentRotationMatrix, sineFx12, cosineFx12);
            curveVectorValues = Curve_EvaluateVector(&componentResourceData->quadScale[componentIndex], element->base.evaluationIndex);
            MTX_Scale33_(&quadTransformMatrix, (s32)(0u - (u32)curveVectorValues.x), (s32)(0u - (u32)curveVectorValues.y), curveVectorValues.z);
        } else if (gEfxCurrentInstance->mirrorDrawX == 1) {
            ang = (s32)(0u - (u32)curveVectorValues.z);
            angleTableIndex = AngIdx(ang);
            curveVectorValues.z = ang;
            cosineFx12 = CosIdx(angleTableIndex); sineFx12 = SinIdx(angleTableIndex); MTX_RotZ33_(&componentRotationMatrix, sineFx12, cosineFx12);
            curveVectorValues = Curve_EvaluateVector(&componentResourceData->quadScale[componentIndex], element->base.evaluationIndex);
            MTX_Scale33_(&quadTransformMatrix, (s32)(0u - (u32)curveVectorValues.x), curveVectorValues.y, curveVectorValues.z);
        } else if (gEfxCurrentInstance->mirrorDrawY == 1) {
            ang = (s32)(0u - (u32)curveVectorValues.z);
            angleTableIndex = AngIdx(ang);
            curveVectorValues.z = ang;
            cosineFx12 = CosIdx(angleTableIndex); sineFx12 = SinIdx(angleTableIndex); MTX_RotZ33_(&componentRotationMatrix, sineFx12, cosineFx12);
            curveVectorValues = Curve_EvaluateVector(&componentResourceData->quadScale[componentIndex], element->base.evaluationIndex);
            MTX_Scale33_(&quadTransformMatrix, curveVectorValues.x, (s32)(0u - (u32)curveVectorValues.y), curveVectorValues.z);
        }
        MTX_Concat33(&quadTransformMatrix, &componentRotationMatrix, &quadTransformMatrix);
    } else {
        ang = Curve_EvaluateChannel(&componentResourceData->quadRotation[componentIndex], element->base.evaluationIndex);
        angleTableIndex = AngIdx(ang);
        curveVectorValues.z = ang;
        cosineFx12 = CosIdx(angleTableIndex); sineFx12 = SinIdx(angleTableIndex); MTX_RotZ33_(&quadTransformMatrix, sineFx12, cosineFx12);
        curveVectorValues = Curve_EvaluateVector(&componentResourceData->quadScale[componentIndex], element->base.evaluationIndex);
        MTX_ScaleApply33(&quadTransformMatrix, &quadTransformMatrix, curveVectorValues.x, curveVectorValues.y, curveVectorValues.z);
    }
    goto after;
flagset:
    curveVectorValues = Curve_EvaluateVector(&componentResourceData->quadScale[componentIndex], element->base.evaluationIndex);
    MTX_Scale33_(&quadTransformMatrix, curveVectorValues.x, curveVectorValues.y, curveVectorValues.z);
    if (gEfxCurrentInstance != 0 && gEfxCurrentInstance->mirrorDrawX == 1) {
        MTX_ScaleApply33(&quadTransformMatrix, &quadTransformMatrix, -0x1000, 0x1000, 0x1000);
    }
    j = 0;
    goto c3;
b3:
    exclusionRectView = &centeredExclusionRects[j];
    if (curveVectorValues.x != 0) {
        exclusionRectView->x0 = FX_Div((s32)((u32)(s32)exclusionRectView->x0 << 12), curveVectorValues.x) >> 12;
        exclusionRectView->x1 = FX_Div((s32)((u32)(s32)exclusionRectView->x1 << 12), curveVectorValues.x) >> 12;
    }
    if (curveVectorValues.y != 0) {
        exclusionRectView->y0 = FX_Div((s32)((u32)(s32)exclusionRectView->y0 << 12), curveVectorValues.y) >> 12;
        exclusionRectView->y1 = FX_Div((s32)((u32)(s32)exclusionRectView->y1 << 12), curveVectorValues.y) >> 12;
    }
    j++;
c3:
    if (j < exclusionRectCount) goto b3;
after:
    workingColorChannelsSample.packedRgba = Curve_EvaluateColorChannels(&componentResourceData->components[componentIndex].color, element->base.evaluationIndex);
    workingColorChannels = workingColorChannelsSample;
    rgbaValue = &workingColorChannels;
    if (baseColorModulation.packedRgba != 0x10101010) {
        Color_MultiplyRgbaBytes(rgbaValue, rgbaValue, &baseColorModulation);
    }
    vertexColorRgb555 = (u16)(workingColorChannels.channels[0] | (workingColorChannels.channels[1] << 5) | (workingColorChannels.channels[2] << 10));
    if (workingColorChannels.channels[3] == 0) return;
    material.b4[0] = workingColorChannels.channels[3];
    if (useRectangleExclusions != 0) {
        { s32 evaluationIndex = element->base.evaluationIndex; s32 componentRotationAngle = Curve_EvaluateChannel(&componentResourceData->quadRotation[componentIndex], evaluationIndex); ang = componentRotationAngle; }
        angleTableIndex = (u16)((u16)ang * (u32)-1);
        angleTableIndex = AngIdx(angleTableIndex);
        cosineFx12 = CosIdx(angleTableIndex); sineFx12 = SinIdx(angleTableIndex); MTX_RotZ33_(&textureRotationMatrix, sineFx12, cosineFx12);
        MTX_Inverse33(&textureRotationMatrix, &inverseTextureRotationMatrix);
        { s32 evaluationIndex = element->base.evaluationIndex; curveVectorValues = Curve_EvaluateVector(&componentResourceData->textureScale[componentIndex], evaluationIndex); }
        VEC_Subtract(&quadTextureCoordinateTriples[1], &quadTextureCoordinateTriples[0], &textureCoordinateWorkVectors[0]);
        VEC_Subtract(&quadTextureCoordinateTriples[3], &quadTextureCoordinateTriples[0], &textureCoordinateWorkVectors[1]);
        textureUScaleFx12 = curveVectorValues.x;
        textureCoordinateWorkVectors[0].x = fxm(textureCoordinateWorkVectors[0].x, textureUScaleFx12);
        textureVScaleFx12 = curveVectorValues.y;
        textureCoordinateWorkVectors[0].y = fxm(textureCoordinateWorkVectors[0].y, textureVScaleFx12);
        textureCoordinateWorkVectors[1].x = fxm(textureCoordinateWorkVectors[1].x, textureUScaleFx12);
        scaledTextureEdgeV = fxm(textureCoordinateWorkVectors[1].y, textureVScaleFx12);
        textureCoordinateWorkVectors[1].y = scaledTextureEdgeV;
        VEC_Add(&quadTextureCoordinateTriples[0], &textureCoordinateWorkVectors[0], &quadTextureCoordinateTriples[1]);
        VEC_Add(&quadTextureCoordinateTriples[1], &textureCoordinateWorkVectors[1], &quadTextureCoordinateTriples[2]);
        VEC_Add(&quadTextureCoordinateTriples[0], &textureCoordinateWorkVectors[1], &quadTextureCoordinateTriples[3]);
        if (ang != 0) {
            EfxOrthographicVector3 *textureDisplacements;
            EfxOrthographicVector3 *rotatedTextureDisplacements;
            VEC_Subtract(&quadTextureCoordinateTriples[0], &quadTextureCoordinateTriples[2], &textureCoordinateWorkVectors[0]);
            textureCoordinateWorkVectors[0].x = textureCoordinateWorkVectors[0].x >> 1;
            textureCoordinateWorkVectors[0].y = textureCoordinateWorkVectors[0].y >> 1;
            VEC_Subtract(&quadTextureCoordinateTriples[1], &quadTextureCoordinateTriples[3], &textureCoordinateWorkVectors[1]);
            textureCoordinateWorkVectors[1].x = textureCoordinateWorkVectors[1].x >> 1;
            textureCoordinateWorkVectors[1].y = textureCoordinateWorkVectors[1].y >> 1;
            VEC_Subtract(&quadTextureCoordinateTriples[2], &quadTextureCoordinateTriples[0], &textureCoordinateWorkVectors[2]);
            textureCoordinateWorkVectors[2].x = textureCoordinateWorkVectors[2].x >> 1;
            textureCoordinateWorkVectors[2].y = textureCoordinateWorkVectors[2].y >> 1;
            VEC_Subtract(&quadTextureCoordinateTriples[3], &quadTextureCoordinateTriples[1], &textureCoordinateWorkVectors[3]);
            textureCoordinateWorkVectors[3].x = textureCoordinateWorkVectors[3].x >> 1;
            textureCoordinateWorkVectors[3].y = textureCoordinateWorkVectors[3].y >> 1;
            j = 0;
            textureDisplacements = textureCoordinateWorkVectors;
            rotatedTextureDisplacements = rotatedTextureCoordinateVectors;
            goto c4;
        b4:
            MTX_MultVec33(&textureDisplacements[j], &textureRotationMatrix, &rotatedTextureDisplacements[j]);
            VEC_Subtract(&textureDisplacements[j], &rotatedTextureDisplacements[j], &textureDisplacements[j]);
            MTX_MultVec33(&textureDisplacements[j], &inverseTextureRotationMatrix, &textureDisplacements[j]);
            VEC_Add(&quadTextureCoordinateTriples[j], &textureDisplacements[j], &quadTextureCoordinateTriples[j]);
            j++;
        c4:
            if (j < 4) goto b4;
        }
    } else {
        curveVectorValues = Curve_EvaluateVector(&componentResourceData->textureScale[componentIndex], element->base.evaluationIndex);
        textureVScaleFx12 = curveVectorValues.y;
        quadTextureCoordinateTriples[1].y = fxm(quadTextureCoordinateTriples[1].y, textureVScaleFx12);
        textureUScaleFx12 = curveVectorValues.x;
        quadTextureCoordinateTriples[2].x = fxm(quadTextureCoordinateTriples[2].x, textureUScaleFx12);
        quadTextureCoordinateTriples[2].y = fxm(quadTextureCoordinateTriples[2].y, textureVScaleFx12);
        quadTextureCoordinateTriples[3].x = fxm(quadTextureCoordinateTriples[3].x, textureUScaleFx12);
    }
    {
        float textureUOffsetScale = 0.01f * (float)(s32)Arm9_LslOne(textureDescriptor.textureWidthExponent);
        float textureVOffsetScale = 0.01f * (float)(s32)Arm9_LslOne(textureDescriptor.textureHeightExponent);
        float roundedOffsetScale;
        s32 xs;
        s32 textureUOffsetSample;
        curveVectorValues = Curve_EvaluateVector(&componentResourceData->components[componentIndex].textureCoordinates, element->base.evaluationIndex);
        textureUOffsetSample = curveVectorValues.x;
        if (textureUOffsetScale > 0.0f) roundedOffsetScale = 0.5f + 4096.0f * textureUOffsetScale;
        else roundedOffsetScale = 4096.0f * textureUOffsetScale - 0.5f;
        curveVectorValues.x = fxm(textureUOffsetSample, (s32)roundedOffsetScale);
        xs = curveVectorValues.y;
        if (textureVOffsetScale > 0.0f) roundedOffsetScale = 0.5f + 4096.0f * textureVOffsetScale;
        else roundedOffsetScale = 4096.0f * textureVOffsetScale - 0.5f;
        curveVectorValues.y = fxm(xs, (s32)roundedOffsetScale);
        xs = curveVectorValues.x = (s32)((u32)curveVectorValues.x + (u32)element->componentTextureOffsets[componentIndex].u);
        ang = curveVectorValues.y = (s32)((u32)curveVectorValues.y + (u32)element->componentTextureOffsets[componentIndex].v);
        j = 0;
        goto c5;
    b5:
        quadTextureCoordinateTriples[j].x = (s32)((u32)quadTextureCoordinateTriples[j].x - (u32)xs);
        quadTextureCoordinateTriples[j].y += (u32)ang;
        j++;
    c5:
        if (j < 4) goto b5;
    }
    if (useRectangleExclusions == 0) {
        Graphics_QueueOrthographicTexturedQuad(&material, &quadTransformMatrix, &quadTranslation, 0x1000, 0x1000, vertexColorRgb555, quadTextureCoordinateTriples, projectionLayerIndex);
    } else {
        Graphics_QueueOrthographicTexturedQuadWithRectExclusions(&material, &quadTransformMatrix, &quadTranslation, 0x1000, 0x1000, vertexColorRgb555, quadTextureCoordinateTriples, projectionLayerIndex, centeredExclusionRects, exclusionRectCount);
    }
next:
    componentIndex++;
cond:
    if (componentIndex < 2) goto body;
}
