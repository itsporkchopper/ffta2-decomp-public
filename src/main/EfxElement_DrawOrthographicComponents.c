#include "types.h"
#pragma opt_lifetimes off
#pragma opt_strength_reduction off
#pragma opt_loop_invariants off
#pragma opt_propagation off

typedef struct { s32 x, y, z; } EfxOrthographicVector3;
typedef struct { s32 x, y, z, w; } EfxOrthographicCurveVectorWords;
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
    s32 textureByteOffset, paletteByteOffset;
    u8 b[4];
} EfxOrthographicTextureDescriptorView;
typedef struct {
    EfxOrthographicVector3 rotatedTextureCoordinateVectors[4];
    EfxOrthographicVector3 textureCoordinateWorkVectors[4];
    EfxOrthographicMatrix33 componentRotationMatrix;
    EfxOrthographicMatrix33 inverseTextureRotationMatrix;
    EfxOrthographicMatrix33 textureRotationMatrix;
    EfxOrthographicVector3 quadTextureCoordinateTriples[4];
    EfxOrthographicVector3 quadTranslation;
    EfxOrthographicMatrix33 quadTransformMatrix;
    EfxOrthographicMaterialView material;
    u8 t19c[0x10];
    EfxOrthographicTextureDescriptorView textureDescriptor;
    EfxOrthographicCurveVectorWords curveVectorValues;
} EfxOrthographicDrawWorkspace;
typedef struct {
    u8 pad[0x228];
    u32 lo : 5;
    u32 mirrorDrawX : 1;
    u32 mirrorDrawY : 1;
} EfxOrthographicInstanceMirrorView;

extern EfxOrthographicInstanceMirrorView *gEfxCurrentInstance;
extern s16 gFxSinCosFirstQuadrantView[8192];

extern EfxOrthographicRgbaValue Curve_EvaluateColorChannels(void *, s32);
extern void Color_MultiplyRgbaBytes(void *, void *, void *);
extern void EfxElement_InitColorModulation(void *, void *, void *);
extern void MI_CpuFill8(void *, u32, u32);
extern s32 Map_HasActiveRectangleCutouts(void);
extern s32 EfxMapController_GetRectangleCutoutBuffer(void);
extern EfxOrthographicExclusionRect *ObjBounds_GetRectangles(void *);
extern EfxOrthographicExclusionRect *ObjBounds_GetCenteredRectangleBuffer(void);
extern u8 *EfxElementResource_GetComponentTextureData(void *, void *, void *, s32);
extern void Curve_EvaluateVector(EfxOrthographicCurveVectorWords *, void *, s32);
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

static inline s16 SinIdx(s32 tableIndex) { return gFxSinCosFirstQuadrantView[tableIndex * 2]; }
static inline s16 CosIdx(s32 tableIndex) { return gFxSinCosFirstQuadrantView[tableIndex * 2 + 1]; }
static inline s32 AngIdx(u16 angleIndex) { return angleIndex >> 4; }
#define fxm(a, b) ((s32)(((s64)(a) * (b) + 0x800) >> 12))

void EfxElement_DrawOrthographicComponents(u8 *element)
{
    EfxOrthographicDrawWorkspace drawWorkspace;
    EfxOrthographicRgbaValue baseColorModulation;
    EfxOrthographicRgbaValue workingColorChannels;
    u8 exclusionRectCount;
    u32 vertexColorRgb555;
    u32 projectionLayerIndex;
    s32 useRectangleExclusions;
    s32 componentRecordByteOffset;
    u8 *self = element;
    EfxOrthographicExclusionRect *exclusionRectView;
    u8 *componentResourceData;
    s32 j;
    EfxOrthographicExclusionRect *centeredExclusionRects;
    s32 componentVectorCurveByteOffset;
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

    if (self[0] == 0) return;
    componentResourceData = *(u8 **)(self + 0x10);
    curveTime = *(s32 *)(self + 0x28);
    projectionLayerIndex = componentResourceData[0x3ac];
    baseColorModulation = Curve_EvaluateColorChannels(componentResourceData + 0x50, curveTime);
    rgbaValue = &baseColorModulation;
    if (*(u32 *)(self + 0x1d0) != 0x10101010) {
        Color_MultiplyRgbaBytes(rgbaValue, rgbaValue, self + 0x1d0);
    }
    if (baseColorModulation.channels[3] == 0) return;
    EfxElement_InitColorModulation(self, self + 0x50, &workingColorChannels);
    if (workingColorChannels.packedRgba != 0x10101010) {
        Color_MultiplyRgbaBytes(&baseColorModulation, &baseColorModulation, &workingColorChannels);
    }
    if (baseColorModulation.channels[3] == 0) return;
    MI_CpuFill8(&drawWorkspace.material, 0, 0x34);
    MI_CpuFill8(drawWorkspace.quadTextureCoordinateTriples, 0, 0x30);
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
    switch ((componentResourceData + componentRecordByteOffset)[0x274]) {
    case 0:
        goto next;
    case 5:
        drawWorkspace.material.polygonMode = 0;
        drawWorkspace.material.textureFormat = 0;
        break;
    case 1:
        return;
    case 2: {
        u32 textureFormat;
        componentTextureRecord = EfxElementResource_GetComponentTextureData(componentResourceData + 0x1ec + componentRecordByteOffset, &drawWorkspace.textureDescriptor, 0, *(s32 *)(self + 0x28));
        if (componentTextureRecord == 0) goto next;
        drawWorkspace.material.polygonMode = 0;
        textureFormat = drawWorkspace.textureDescriptor.b[0];
        drawWorkspace.material.textureFormat = textureFormat;
        drawWorkspace.material.textureCoordinateGenerationMode = 0;
        drawWorkspace.material.textureWidthCode = drawWorkspace.textureDescriptor.b[1] - 3;
        drawWorkspace.material.textureHeightCode = drawWorkspace.textureDescriptor.b[2] - 3;
        {
            s32 textureRepeatSelector = *(s32 *)((s32)componentResourceData + 0x2a0 + componentRecordByteOffset);
            if (textureRepeatSelector == 0) drawWorkspace.material.textureRepeatMode = 3;
            else if (textureRepeatSelector == 1) drawWorkspace.material.textureRepeatMode = 2;
            else if (textureRepeatSelector == 4) drawWorkspace.material.textureRepeatMode = 1;
            else if (textureRepeatSelector == 5) drawWorkspace.material.textureRepeatMode = 0;
        }
        {
            u32 textureHeightFx12;
            u32 textureWidthFx12;
            drawWorkspace.material.textureFlipMode = 0;
            drawWorkspace.material.transparentPaletteZero = 0;
            drawWorkspace.material.textureBaseByteOffset = drawWorkspace.textureDescriptor.textureByteOffset;
            drawWorkspace.material.paletteFormat = textureFormat;
            drawWorkspace.material.paletteBaseByteOffset = drawWorkspace.textureDescriptor.paletteByteOffset;
            textureHeightFx12 = drawWorkspace.textureDescriptor.b[2] + 12;
            textureHeightFx12 = 1 << textureHeightFx12;
            textureWidthFx12 = drawWorkspace.textureDescriptor.b[1] + 12;
            textureWidthFx12 = 1 << textureWidthFx12;
            drawWorkspace.quadTextureCoordinateTriples[0].x = 0;
            drawWorkspace.quadTextureCoordinateTriples[0].y = 0;
            drawWorkspace.quadTextureCoordinateTriples[1].x = 0;
            drawWorkspace.quadTextureCoordinateTriples[1].y = textureHeightFx12;
            drawWorkspace.quadTextureCoordinateTriples[2].x = textureWidthFx12;
            drawWorkspace.quadTextureCoordinateTriples[2].y = textureHeightFx12;
            drawWorkspace.quadTextureCoordinateTriples[3].x = textureWidthFx12;
            drawWorkspace.quadTextureCoordinateTriples[3].y = 0;
        }
        break;
    }
    case 3: {
        u32 textureFormat;
        componentTextureRecord = EfxElementResource_GetComponentTextureData(componentResourceData + 0x1ec + componentRecordByteOffset, &drawWorkspace.textureDescriptor, drawWorkspace.t19c + 0, *(s32 *)(self + 0x28));
        if (componentTextureRecord == 0) goto next;
        drawWorkspace.material.polygonMode = 0;
        textureFormat = drawWorkspace.textureDescriptor.b[0];
        drawWorkspace.material.textureFormat = textureFormat;
        drawWorkspace.material.textureCoordinateGenerationMode = 0;
        drawWorkspace.material.textureWidthCode = drawWorkspace.textureDescriptor.b[1] - 3;
        drawWorkspace.material.textureHeightCode = drawWorkspace.textureDescriptor.b[2] - 3;
        {
            s32 textureRepeatSelector = *(s32 *)((s32)componentResourceData + 0x2a0 + componentRecordByteOffset);
            if (textureRepeatSelector == 0) drawWorkspace.material.textureRepeatMode = 3;
            else if (textureRepeatSelector == 1) drawWorkspace.material.textureRepeatMode = 2;
            else if (textureRepeatSelector == 4) drawWorkspace.material.textureRepeatMode = 1;
            else if (textureRepeatSelector == 5) drawWorkspace.material.textureRepeatMode = 0;
        }
        {
            s32 textureWidthFx12;
            s32 textureHeightFx12;
            drawWorkspace.material.textureFlipMode = 0;
            drawWorkspace.material.transparentPaletteZero = 0;
            drawWorkspace.material.textureBaseByteOffset = drawWorkspace.textureDescriptor.textureByteOffset;
            drawWorkspace.material.paletteFormat = textureFormat;
            drawWorkspace.material.paletteBaseByteOffset = drawWorkspace.textureDescriptor.paletteByteOffset;
            textureWidthFx12 = drawWorkspace.textureDescriptor.b[1] + 12;
            textureWidthFx12 = 1 << textureWidthFx12;
            drawWorkspace.quadTextureCoordinateTriples[0].x = fxm(*(s32 *)(componentTextureRecord + 0x40), textureWidthFx12);
            textureHeightFx12 = drawWorkspace.textureDescriptor.b[2] + 12;
            textureHeightFx12 = 1 << textureHeightFx12;
            drawWorkspace.quadTextureCoordinateTriples[0].y = fxm(*(s32 *)(componentTextureRecord + 0x44), textureHeightFx12);
            drawWorkspace.quadTextureCoordinateTriples[1].x = fxm(*(s32 *)(componentTextureRecord + 0x48), textureWidthFx12);
            drawWorkspace.quadTextureCoordinateTriples[1].y = fxm(*(s32 *)(componentTextureRecord + 0x4c), textureHeightFx12);
            drawWorkspace.quadTextureCoordinateTriples[2].x = fxm(*(s32 *)(componentTextureRecord + 0x50), textureWidthFx12);
            drawWorkspace.quadTextureCoordinateTriples[2].y = fxm(*(s32 *)(componentTextureRecord + 0x54), textureHeightFx12);
            drawWorkspace.quadTextureCoordinateTriples[3].x = fxm(*(s32 *)(componentTextureRecord + 0x58), textureWidthFx12);
            drawWorkspace.quadTextureCoordinateTriples[3].y = fxm(*(s32 *)(componentTextureRecord + 0x5c), textureHeightFx12);
        }
        break;
    }
    case 4:
        break;
    }
    componentVectorCurveByteOffset = componentIndex * 0x34;
    Curve_EvaluateVector(&drawWorkspace.curveVectorValues, componentResourceData + 0x94 + componentVectorCurveByteOffset, *(s32 *)(self + 0x28));
    if (DualScreen3D_IsEnabled() != 0) {
        drawWorkspace.quadTranslation.x = drawWorkspace.curveVectorValues.x >> 8;
        drawWorkspace.quadTranslation.y = drawWorkspace.curveVectorValues.y >> 8;
    } else {
        drawWorkspace.quadTranslation.x = FX_Div(drawWorkspace.curveVectorValues.x, 0xa000);
        drawWorkspace.quadTranslation.y = FX_Div(drawWorkspace.curveVectorValues.y, 0xa000);
    }
    drawWorkspace.quadTranslation.z = drawWorkspace.curveVectorValues.z;
    if (useRectangleExclusions != 0) {
        j = 0;
        goto c2;
    b2:
        {
            EfxOrthographicExclusionRect *adjustedExclusionRect = &centeredExclusionRects[j];
            centeredExclusionRects[j].x0 = centeredExclusionRects[j].x0 - (drawWorkspace.quadTranslation.x >> 4);
            adjustedExclusionRect->y0 = adjustedExclusionRect->y0 + (drawWorkspace.quadTranslation.y >> 4);
            adjustedExclusionRect->x1 = adjustedExclusionRect->x1 - (drawWorkspace.quadTranslation.x >> 4);
            adjustedExclusionRect->y1 = adjustedExclusionRect->y1 + (drawWorkspace.quadTranslation.y >> 4);
        }
        j++;
    c2:
        if (j < exclusionRectCount) goto b2;
    }
    if (useRectangleExclusions != 0) goto flagset;
    if (gEfxCurrentInstance != 0 && (gEfxCurrentInstance->mirrorDrawX == 1 || gEfxCurrentInstance->mirrorDrawY == 1)) {
        ang = Curve_EvaluateChannel(componentResourceData + 0xfc + componentIndex * 16, *(s32 *)(self + 0x28));
        drawWorkspace.curveVectorValues.z = ang;
        if (gEfxCurrentInstance->mirrorDrawX == 1 && gEfxCurrentInstance->mirrorDrawY == 1) {
            angleTableIndex = AngIdx(ang);
            cosineFx12 = CosIdx(angleTableIndex); sineFx12 = SinIdx(angleTableIndex); MTX_RotZ33_(&drawWorkspace.componentRotationMatrix, sineFx12, cosineFx12);
            Curve_EvaluateVector(&drawWorkspace.curveVectorValues, componentResourceData + 0x11c + componentVectorCurveByteOffset, *(s32 *)(self + 0x28));
            MTX_Scale33_(&drawWorkspace.quadTransformMatrix, (s32)(0u - (u32)drawWorkspace.curveVectorValues.x), (s32)(0u - (u32)drawWorkspace.curveVectorValues.y), drawWorkspace.curveVectorValues.z);
        } else if (gEfxCurrentInstance->mirrorDrawX == 1) {
            ang = (s32)(0u - (u32)drawWorkspace.curveVectorValues.z);
            angleTableIndex = AngIdx(ang);
            drawWorkspace.curveVectorValues.z = ang;
            cosineFx12 = CosIdx(angleTableIndex); sineFx12 = SinIdx(angleTableIndex); MTX_RotZ33_(&drawWorkspace.componentRotationMatrix, sineFx12, cosineFx12);
            Curve_EvaluateVector(&drawWorkspace.curveVectorValues, componentResourceData + 0x11c + componentVectorCurveByteOffset, *(s32 *)(self + 0x28));
            MTX_Scale33_(&drawWorkspace.quadTransformMatrix, (s32)(0u - (u32)drawWorkspace.curveVectorValues.x), drawWorkspace.curveVectorValues.y, drawWorkspace.curveVectorValues.z);
        } else if (gEfxCurrentInstance->mirrorDrawY == 1) {
            ang = (s32)(0u - (u32)drawWorkspace.curveVectorValues.z);
            angleTableIndex = AngIdx(ang);
            drawWorkspace.curveVectorValues.z = ang;
            cosineFx12 = CosIdx(angleTableIndex); sineFx12 = SinIdx(angleTableIndex); MTX_RotZ33_(&drawWorkspace.componentRotationMatrix, sineFx12, cosineFx12);
            Curve_EvaluateVector(&drawWorkspace.curveVectorValues, componentResourceData + 0x11c + componentVectorCurveByteOffset, *(s32 *)(self + 0x28));
            MTX_Scale33_(&drawWorkspace.quadTransformMatrix, drawWorkspace.curveVectorValues.x, (s32)(0u - (u32)drawWorkspace.curveVectorValues.y), drawWorkspace.curveVectorValues.z);
        }
        MTX_Concat33(&drawWorkspace.quadTransformMatrix, &drawWorkspace.componentRotationMatrix, &drawWorkspace.quadTransformMatrix);
    } else {
        ang = Curve_EvaluateChannel(componentResourceData + 0xfc + componentIndex * 16, *(s32 *)(self + 0x28));
        angleTableIndex = AngIdx(ang);
        drawWorkspace.curveVectorValues.z = ang;
        cosineFx12 = CosIdx(angleTableIndex); sineFx12 = SinIdx(angleTableIndex); MTX_RotZ33_(&drawWorkspace.quadTransformMatrix, sineFx12, cosineFx12);
        Curve_EvaluateVector(&drawWorkspace.curveVectorValues, componentResourceData + 0x11c + componentVectorCurveByteOffset, *(s32 *)(self + 0x28));
        MTX_ScaleApply33(&drawWorkspace.quadTransformMatrix, &drawWorkspace.quadTransformMatrix, drawWorkspace.curveVectorValues.x, drawWorkspace.curveVectorValues.y, drawWorkspace.curveVectorValues.z);
    }
    goto after;
flagset:
    Curve_EvaluateVector(&drawWorkspace.curveVectorValues, componentResourceData + 0x11c + componentVectorCurveByteOffset, *(s32 *)(self + 0x28));
    MTX_Scale33_(&drawWorkspace.quadTransformMatrix, drawWorkspace.curveVectorValues.x, drawWorkspace.curveVectorValues.y, drawWorkspace.curveVectorValues.z);
    if (gEfxCurrentInstance != 0 && gEfxCurrentInstance->mirrorDrawX == 1) {
        MTX_ScaleApply33(&drawWorkspace.quadTransformMatrix, &drawWorkspace.quadTransformMatrix, -0x1000, 0x1000, 0x1000);
    }
    j = 0;
    goto c3;
b3:
    exclusionRectView = &centeredExclusionRects[j];
    if (drawWorkspace.curveVectorValues.x != 0) {
        exclusionRectView->x0 = FX_Div((s32)((u32)(s32)exclusionRectView->x0 << 12), drawWorkspace.curveVectorValues.x) >> 12;
        exclusionRectView->x1 = FX_Div((s32)((u32)(s32)exclusionRectView->x1 << 12), drawWorkspace.curveVectorValues.x) >> 12;
    }
    if (drawWorkspace.curveVectorValues.y != 0) {
        exclusionRectView->y0 = FX_Div((s32)((u32)(s32)exclusionRectView->y0 << 12), drawWorkspace.curveVectorValues.y) >> 12;
        exclusionRectView->y1 = FX_Div((s32)((u32)(s32)exclusionRectView->y1 << 12), drawWorkspace.curveVectorValues.y) >> 12;
    }
    j++;
c3:
    if (j < exclusionRectCount) goto b3;
after:
    workingColorChannels = Curve_EvaluateColorChannels(componentResourceData + 0x220 + componentRecordByteOffset, *(s32 *)(self + 0x28));
    rgbaValue = &workingColorChannels;
    if (baseColorModulation.packedRgba != 0x10101010) {
        Color_MultiplyRgbaBytes(rgbaValue, rgbaValue, &baseColorModulation);
    }
    vertexColorRgb555 = (u16)(workingColorChannels.channels[0] | (workingColorChannels.channels[1] << 5) | (workingColorChannels.channels[2] << 10));
    if (workingColorChannels.channels[3] == 0) return;
    drawWorkspace.material.b4[0] = workingColorChannels.channels[3];
    if (useRectangleExclusions != 0) {
        { s32 evaluationIndex = *(s32 *)(self + 0x28); s32 componentRotationAngle = Curve_EvaluateChannel(componentResourceData + 0xfc + componentIndex * 16, evaluationIndex); ang = componentRotationAngle; }
        angleTableIndex = (u16)((u16)ang * (u32)-1);
        angleTableIndex = AngIdx(angleTableIndex);
        cosineFx12 = CosIdx(angleTableIndex); sineFx12 = SinIdx(angleTableIndex); MTX_RotZ33_(&drawWorkspace.textureRotationMatrix, sineFx12, cosineFx12);
        MTX_Inverse33(&drawWorkspace.textureRotationMatrix, &drawWorkspace.inverseTextureRotationMatrix);
        { s32 evaluationIndex = *(s32 *)(self + 0x28); Curve_EvaluateVector(&drawWorkspace.curveVectorValues, componentResourceData + 0x184 + componentVectorCurveByteOffset, evaluationIndex); }
        VEC_Subtract(&drawWorkspace.quadTextureCoordinateTriples[1], &drawWorkspace.quadTextureCoordinateTriples[0], &drawWorkspace.textureCoordinateWorkVectors[0]);
        VEC_Subtract(&drawWorkspace.quadTextureCoordinateTriples[3], &drawWorkspace.quadTextureCoordinateTriples[0], &drawWorkspace.textureCoordinateWorkVectors[1]);
        textureUScaleFx12 = drawWorkspace.curveVectorValues.x;
        drawWorkspace.textureCoordinateWorkVectors[0].x = fxm(drawWorkspace.textureCoordinateWorkVectors[0].x, textureUScaleFx12);
        textureVScaleFx12 = drawWorkspace.curveVectorValues.y;
        drawWorkspace.textureCoordinateWorkVectors[0].y = fxm(drawWorkspace.textureCoordinateWorkVectors[0].y, textureVScaleFx12);
        drawWorkspace.textureCoordinateWorkVectors[1].x = fxm(drawWorkspace.textureCoordinateWorkVectors[1].x, textureUScaleFx12);
        scaledTextureEdgeV = fxm(drawWorkspace.textureCoordinateWorkVectors[1].y, textureVScaleFx12);
        drawWorkspace.textureCoordinateWorkVectors[1].y = scaledTextureEdgeV;
        VEC_Add(&drawWorkspace.quadTextureCoordinateTriples[0], &drawWorkspace.textureCoordinateWorkVectors[0], &drawWorkspace.quadTextureCoordinateTriples[1]);
        VEC_Add(&drawWorkspace.quadTextureCoordinateTriples[1], &drawWorkspace.textureCoordinateWorkVectors[1], &drawWorkspace.quadTextureCoordinateTriples[2]);
        VEC_Add(&drawWorkspace.quadTextureCoordinateTriples[0], &drawWorkspace.textureCoordinateWorkVectors[1], &drawWorkspace.quadTextureCoordinateTriples[3]);
        if (ang != 0) {
            EfxOrthographicVector3 *textureDisplacements;
            EfxOrthographicVector3 *rotatedTextureDisplacements;
            VEC_Subtract(&drawWorkspace.quadTextureCoordinateTriples[0], &drawWorkspace.quadTextureCoordinateTriples[2], &drawWorkspace.textureCoordinateWorkVectors[0]);
            drawWorkspace.textureCoordinateWorkVectors[0].x = drawWorkspace.textureCoordinateWorkVectors[0].x >> 1;
            drawWorkspace.textureCoordinateWorkVectors[0].y = drawWorkspace.textureCoordinateWorkVectors[0].y >> 1;
            VEC_Subtract(&drawWorkspace.quadTextureCoordinateTriples[1], &drawWorkspace.quadTextureCoordinateTriples[3], &drawWorkspace.textureCoordinateWorkVectors[1]);
            drawWorkspace.textureCoordinateWorkVectors[1].x = drawWorkspace.textureCoordinateWorkVectors[1].x >> 1;
            drawWorkspace.textureCoordinateWorkVectors[1].y = drawWorkspace.textureCoordinateWorkVectors[1].y >> 1;
            VEC_Subtract(&drawWorkspace.quadTextureCoordinateTriples[2], &drawWorkspace.quadTextureCoordinateTriples[0], &drawWorkspace.textureCoordinateWorkVectors[2]);
            drawWorkspace.textureCoordinateWorkVectors[2].x = drawWorkspace.textureCoordinateWorkVectors[2].x >> 1;
            drawWorkspace.textureCoordinateWorkVectors[2].y = drawWorkspace.textureCoordinateWorkVectors[2].y >> 1;
            VEC_Subtract(&drawWorkspace.quadTextureCoordinateTriples[3], &drawWorkspace.quadTextureCoordinateTriples[1], &drawWorkspace.textureCoordinateWorkVectors[3]);
            drawWorkspace.textureCoordinateWorkVectors[3].x = drawWorkspace.textureCoordinateWorkVectors[3].x >> 1;
            drawWorkspace.textureCoordinateWorkVectors[3].y = drawWorkspace.textureCoordinateWorkVectors[3].y >> 1;
            j = 0;
            textureDisplacements = drawWorkspace.textureCoordinateWorkVectors;
            rotatedTextureDisplacements = drawWorkspace.rotatedTextureCoordinateVectors;
            goto c4;
        b4:
            MTX_MultVec33(&textureDisplacements[j], &drawWorkspace.textureRotationMatrix, &rotatedTextureDisplacements[j]);
            VEC_Subtract(&textureDisplacements[j], &rotatedTextureDisplacements[j], &textureDisplacements[j]);
            MTX_MultVec33(&textureDisplacements[j], &drawWorkspace.inverseTextureRotationMatrix, &textureDisplacements[j]);
            VEC_Add(&drawWorkspace.quadTextureCoordinateTriples[j], &textureDisplacements[j], &drawWorkspace.quadTextureCoordinateTriples[j]);
            j++;
        c4:
            if (j < 4) goto b4;
        }
    } else {
        Curve_EvaluateVector(&drawWorkspace.curveVectorValues, componentResourceData + 0x184 + componentVectorCurveByteOffset, *(s32 *)(self + 0x28));
        textureVScaleFx12 = drawWorkspace.curveVectorValues.y;
        drawWorkspace.quadTextureCoordinateTriples[1].y = fxm(drawWorkspace.quadTextureCoordinateTriples[1].y, textureVScaleFx12);
        textureUScaleFx12 = drawWorkspace.curveVectorValues.x;
        drawWorkspace.quadTextureCoordinateTriples[2].x = fxm(drawWorkspace.quadTextureCoordinateTriples[2].x, textureUScaleFx12);
        drawWorkspace.quadTextureCoordinateTriples[2].y = fxm(drawWorkspace.quadTextureCoordinateTriples[2].y, textureVScaleFx12);
        drawWorkspace.quadTextureCoordinateTriples[3].x = fxm(drawWorkspace.quadTextureCoordinateTriples[3].x, textureUScaleFx12);
    }
    {
        float textureUOffsetScale = 0.01f * (float)(1 << drawWorkspace.textureDescriptor.b[1]);
        float textureVOffsetScale = 0.01f * (float)(1 << drawWorkspace.textureDescriptor.b[2]);
        float roundedOffsetScale;
        s32 xs;
        s32 textureUOffsetSample;
        Curve_EvaluateVector(&drawWorkspace.curveVectorValues, componentResourceData + 0x1ec + componentRecordByteOffset, *(s32 *)(self + 0x28));
        textureUOffsetSample = drawWorkspace.curveVectorValues.x;
        if (textureUOffsetScale > 0.0f) roundedOffsetScale = 0.5f + 4096.0f * textureUOffsetScale;
        else roundedOffsetScale = 4096.0f * textureUOffsetScale - 0.5f;
        drawWorkspace.curveVectorValues.x = fxm(textureUOffsetSample, (s32)roundedOffsetScale);
        xs = drawWorkspace.curveVectorValues.y;
        if (textureVOffsetScale > 0.0f) roundedOffsetScale = 0.5f + 4096.0f * textureVOffsetScale;
        else roundedOffsetScale = 4096.0f * textureVOffsetScale - 0.5f;
        drawWorkspace.curveVectorValues.y = fxm(xs, (s32)roundedOffsetScale);
        xs = drawWorkspace.curveVectorValues.x = (s32)((u32)drawWorkspace.curveVectorValues.x + (u32)*(s32 *)(self + 0x24c + componentIndex * 8));
        ang = drawWorkspace.curveVectorValues.y = (s32)((u32)drawWorkspace.curveVectorValues.y + (u32)*(s32 *)(self + 0x250 + componentIndex * 8));
        j = 0;
        goto c5;
    b5:
        drawWorkspace.quadTextureCoordinateTriples[j].x = (s32)((u32)drawWorkspace.quadTextureCoordinateTriples[j].x - (u32)xs);
        drawWorkspace.quadTextureCoordinateTriples[j].y += (u32)ang;
        j++;
    c5:
        if (j < 4) goto b5;
    }
    if (useRectangleExclusions == 0) {
        Graphics_QueueOrthographicTexturedQuad(&drawWorkspace.material, &drawWorkspace.quadTransformMatrix, &drawWorkspace.quadTranslation, 0x1000, 0x1000, vertexColorRgb555, drawWorkspace.quadTextureCoordinateTriples, projectionLayerIndex);
    } else {
        Graphics_QueueOrthographicTexturedQuadWithRectExclusions(&drawWorkspace.material, &drawWorkspace.quadTransformMatrix, &drawWorkspace.quadTranslation, 0x1000, 0x1000, vertexColorRgb555, drawWorkspace.quadTextureCoordinateTriples, projectionLayerIndex, centeredExclusionRects, exclusionRectCount);
    }
next:
    componentIndex++;
cond:
    if (componentIndex < 2) goto body;
}
