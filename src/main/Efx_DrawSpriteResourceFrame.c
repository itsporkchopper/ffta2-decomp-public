#include "types.h"
#pragma opt_strength_reduction off
#pragma opt_common_subs off
#include "efx_element.h"
typedef struct { s32 x, y, z, w; } EfxSpriteFrameVertexStrideView;
typedef struct { s32 textureU, textureV, z; } EfxSpriteTextureCoordinateStrideView;
typedef struct { s16 x, y, z; } EfxSpriteFrameVertexS16;
typedef struct {
    s32 polygonMode; u8 polygonAlpha; u8 p5[7];
    s32 textureFormat, textureCoordinateGenerationMode, textureWidthCode, textureHeightCode, textureRepeatMode, textureFlipMode, transparentPaletteZero, textureAddress, paletteFormat, paletteAddress;
} EfxSpriteTexturedPrimitiveMaterialView;
typedef struct {
    u8 p0[0x10]; s32 scaleXFx12, scaleYFx12; u8 p18[0x28 - 0x18]; s32 rotationZIndex; u8 p2c[0x30 - 0x2c];
    u8 pad30[0x8]; EfxElementMatrix *transformMatrix; u8 colorModulationRgba[4];
    u16 frameIndex; u8 f42; u8 p43; s32 depthSortOffset;
    u16 flags; u8 p4a[2]; s32 f4c, alphaScaleByteAddress;
} EfxSpriteFrameRenderParameterAccessView;
typedef struct { u16 useCameraAxes : 1; u16 rest : 15; } EfxSpriteFrameCameraAxisFlagView;

typedef struct {
    u8 p0[0x40]; u32 vertex0TextureU, vertex0TextureV, vertex1TextureU, vertex1TextureV, vertex2TextureU, vertex2TextureV, vertex3TextureU, vertex3TextureV; u8 p60[0xc]; u8 frameRecordFlags;
    u8 p6d[0x80 - 0x6d];
} EfxSpriteRuntimeFrameRecordView;

extern const s16 gFxSinCosTable[];

extern EfxSpriteRuntimeFrameRecordView *Efx_GetSpriteFrameByIndex(void *spriteResource, s32 frameIndex, s32 frameIndexMode);
extern u8 Graphics_AdvancePolygonId(void);
extern void Vec3_AddXYKeepFirstZ(void *vectorOut, void *firstVector, void *xyOffsetVector);
extern void Color_MultiplyRgbaBytes(void *rgbaOut, void *firstRgba, void *secondRgba);
extern s16 *Graphics_GetNormalizedFirstColumn(void);
extern s16 *Graphics_GetNormalizedSecondColumn(void);
extern s32 *Graphics_GetNormalizedThirdColumn(void);
extern void MTX_RotAxis33(void *matrixOut, void *axis, s32 sineFx12, s32 cosineFx12);
extern void MTX_MultVec33(void *vector, void *matrix, void *vectorOut);
extern void MTX_Scale44_(void *matrixOut, s32 x, s32 y, s32 z);
extern void MTX_Identity44_(void *matrixOut);
extern void MTX_ScaleApply44(void *sourceMatrix, void *matrixOut, s32 x, s32 y, s32 z);
extern void Graphics_QueueTexturedFourVertexPrimitive(void *material, void *transformMatrix, void *vertexPositions, u16 colorBgr555, void *textureCoordinates, s32 polygonId, s32 depthSortOffset, s32 s4c, s32 alphaScaleByteAddress, s32 projectionMatrixAddress, s32 viewMatrixAddress, s32 primitiveMode);

static inline s32 fxm(s32 value, s32 scaleFx12)
{
    return (s32)(((s64)value * scaleFx12 + 0x800) >> 12);
}

s32 Efx_DrawSpriteResourceFrame(void *spriteResource, EfxSpriteFrameRenderParameterAccessView *renderParameters, s32 frameIndexMode)
{
    s32 frameVertices[16];
    EfxComponentTextureDescriptor textureInfo;
    EfxSpriteTexturedPrimitiveMaterialView viewAlignedDrawParameters;
    s32 viewAlignedMatrix[16];
    EfxSpriteFrameVertexS16 viewAlignedVertices[4];
    EfxSpriteTextureCoordinateStrideView viewAlignedTextureCoordinates[4];
    s32 viewAlignedVertex[3];
    s32 axisRotationMatrix[9];
    EfxSpriteTexturedPrimitiveMaterialView transformedDrawParameters;
    s32 transformedMatrix[16];
    EfxSpriteFrameVertexS16 transformedVertices[4];
    EfxSpriteTextureCoordinateStrideView transformedTextureCoordinates[4];
    u8 modulatedColor[4];
    s32 polygonId;
    s32 doubleXYScaleEnabled;
    s32 doubleXScaleEnabled;
    EfxSpriteRuntimeFrameRecordView *frameRecord;
    u8 additionalFrameRecordCount;
    s32 flipX;

    doubleXYScaleEnabled = 0;
    doubleXScaleEnabled = 0;
    frameRecord = Efx_GetSpriteFrameByIndex(spriteResource, renderParameters->frameIndex, frameIndexMode);
    if (frameRecord == 0) return 0;
    polygonId = Graphics_AdvancePolygonId();
    if (((u32)renderParameters->flags << 23) >> 31 == 1) {
        additionalFrameRecordCount = 0;
        for (;;) {
            if (frameRecord->frameRecordFlags & 2) break;
            frameRecord = (EfxSpriteRuntimeFrameRecordView *)((u8 *)frameRecord + 0x80);
            if (frameRecord->frameRecordFlags & 1) break;
            additionalFrameRecordCount = additionalFrameRecordCount + 1;
        }
        if (additionalFrameRecordCount == 3) {
            doubleXYScaleEnabled = 1;
        } else if (additionalFrameRecordCount == 1) {
            doubleXScaleEnabled = 1;
        }
        frameRecord = Efx_GetSpriteFrameByIndex(spriteResource, renderParameters->frameIndex, frameIndexMode);
        if (doubleXYScaleEnabled != 0) {
            if (frameRecord->vertex0TextureU <= 0x100 && frameRecord->vertex0TextureV <= 0x100 && frameRecord->vertex2TextureU >= 0xf00 && frameRecord->vertex2TextureV >= 0xf00) {
            } else {
                doubleXYScaleEnabled = 0;
            }
        } else if (doubleXScaleEnabled != 0) {
            doubleXScaleEnabled = 0;
        }
    }
top:
    Vec3_AddXYKeepFirstZ(&frameVertices[0], frameRecord, (u8 *)renderParameters + 0x30);
    Vec3_AddXYKeepFirstZ(&frameVertices[4], (u8 *)frameRecord + 0x10, (u8 *)renderParameters + 0x30);
    Vec3_AddXYKeepFirstZ(&frameVertices[8], (u8 *)frameRecord + 0x20, (u8 *)renderParameters + 0x30);
    Vec3_AddXYKeepFirstZ(&frameVertices[12], (u8 *)frameRecord + 0x30, (u8 *)renderParameters + 0x30);
    flipX = ((u32)renderParameters->flags << 27) >> 31;
    if (flipX || ((u32)renderParameters->flags << 26) >> 31) {
        if (flipX) {
            frameVertices[0] = (s32)(0u - (u32)frameVertices[0]); frameVertices[4] = (s32)(0u - (u32)frameVertices[4]); frameVertices[8] = (s32)(0u - (u32)frameVertices[8]); frameVertices[12] = (s32)(0u - (u32)frameVertices[12]);
        }
        if (((u32)renderParameters->flags << 26) >> 31) {
            frameVertices[1] = (s32)(0u - (u32)frameVertices[1]); frameVertices[5] = (s32)(0u - (u32)frameVertices[5]); frameVertices[9] = (s32)(0u - (u32)frameVertices[9]); frameVertices[13] = (s32)(0u - (u32)frameVertices[13]);
        }
    }
    Color_MultiplyRgbaBytes(modulatedColor, (u8 *)frameRecord + 0x60, (u8 *)renderParameters + 0x3c);
    if (modulatedColor[3] <= 1) goto done;
    Efx_GetSpriteFrameTextureInfo(spriteResource, frameRecord, &textureInfo);
    if (((EfxSpriteFrameCameraAxisFlagView *)&renderParameters->flags)->useCameraAxes) {
        s16 *viewXAxis = Graphics_GetNormalizedFirstColumn();
        s16 *viewYAxis = Graphics_GetNormalizedSecondColumn();
        s32 *viewZAxis = Graphics_GetNormalizedThirdColumn();
        s64 viewAlignedXMultiplierFx12, viewAlignedYMultiplierFx12;
        s32 rotationTableIndex, textureWidthShiftAdjustment, textureHeightShiftAdjustment, textureUShift, textureVShift;
        s32 rotationCosineFx12;
        s32 viewAlignedVertexIndex;
        viewAlignedDrawParameters.polygonMode = 0;
        viewAlignedDrawParameters.polygonAlpha = 0x1f;
        viewAlignedDrawParameters.textureFormat = textureInfo.textureFormat;
        viewAlignedDrawParameters.textureCoordinateGenerationMode = 0;
        viewAlignedDrawParameters.textureWidthCode = textureInfo.textureWidthExponent - 3;
        viewAlignedDrawParameters.textureHeightCode = textureInfo.textureHeightExponent - 3;
        viewAlignedDrawParameters.textureRepeatMode = 3;
        viewAlignedDrawParameters.textureFlipMode = 3;
        viewAlignedDrawParameters.transparentPaletteZero = 0;
        viewAlignedDrawParameters.textureAddress = textureInfo.textureByteOffset;
        viewAlignedDrawParameters.paletteFormat = textureInfo.textureFormat;
        viewAlignedDrawParameters.paletteAddress = textureInfo.paletteByteOffset;
        rotationTableIndex = (u16)renderParameters->rotationZIndex >> 4;
        rotationTableIndex <<= 1;
        rotationCosineFx12 = ((const volatile s16 *)gFxSinCosTable)[rotationTableIndex + 1];
        MTX_RotAxis33(axisRotationMatrix, viewZAxis, ((const volatile s16 *)gFxSinCosTable)[rotationTableIndex], rotationCosineFx12);
        viewAlignedXMultiplierFx12 = -0x1000;
        viewAlignedYMultiplierFx12 = -0x1000;
        viewAlignedVertexIndex = 0;
        goto rotate_cond;
rotate_body:
        {
            s32 scaledVertexX, scaledVertexY, viewXAxisContributionX, viewXAxisContributionY, viewXAxisContributionZ;
            s32 viewAlignedVertexByteOffset;
            if (doubleXYScaleEnabled != 0) {
                scaledVertexX = fxm(((s32)((u32)((EfxSpriteFrameVertexStrideView *)&frameVertices[0])[viewAlignedVertexIndex].x - (u32)(frameVertices[0] / 2))), renderParameters->scaleXFx12);
                scaledVertexY = fxm(((s32)((u32)((EfxSpriteFrameVertexStrideView *)&frameVertices[1])[viewAlignedVertexIndex].x - (u32)(frameVertices[1] / 2))), renderParameters->scaleYFx12);
            } else if (doubleXScaleEnabled != 0) {
                scaledVertexX = fxm(((s32)((u32)((EfxSpriteFrameVertexStrideView *)&frameVertices[0])[viewAlignedVertexIndex].x - (u32)(frameVertices[0] / 2))), renderParameters->scaleXFx12);
                scaledVertexY = fxm(((EfxSpriteFrameVertexStrideView *)&frameVertices[1])[viewAlignedVertexIndex].x, renderParameters->scaleYFx12);
            } else {
                scaledVertexX = fxm(((EfxSpriteFrameVertexStrideView *)&frameVertices[0])[viewAlignedVertexIndex].x, renderParameters->scaleXFx12);
                scaledVertexY = fxm(((EfxSpriteFrameVertexStrideView *)&frameVertices[1])[viewAlignedVertexIndex].x, renderParameters->scaleYFx12);
            }
            viewXAxisContributionX = viewAlignedVertex[0] = (s16)(((s64)viewXAxis[0] * scaledVertexX + 0x800) >> 12);
            viewXAxisContributionY = viewAlignedVertex[1] = (s16)(((s64)viewXAxis[1] * scaledVertexX + 0x800) >> 12);
            viewXAxisContributionZ = viewAlignedVertex[2] = (s16)(((s64)viewXAxis[2] * scaledVertexX + 0x800) >> 12);
            viewAlignedVertex[0] = viewXAxisContributionX + (s16)(((s64)viewYAxis[0] * scaledVertexY + 0x800) >> 12);
            viewAlignedVertex[1] = viewXAxisContributionY + (s16)(((s64)viewYAxis[1] * scaledVertexY + 0x800) >> 12);
            viewAlignedVertex[2] = viewXAxisContributionZ + (s16)(((s64)viewYAxis[2] * scaledVertexY + 0x800) >> 12);
            MTX_MultVec33(viewAlignedVertex, axisRotationMatrix, viewAlignedVertex);
            viewAlignedVertexByteOffset = viewAlignedVertexIndex * 6;
            *(s16 *)((u8 *)&viewAlignedVertices[0].x + viewAlignedVertexByteOffset) = viewAlignedVertex[0];
            *(s16 *)((u8 *)&viewAlignedVertices[0].y + viewAlignedVertexByteOffset) = viewAlignedVertex[1];
            ((EfxSpriteFrameVertexS16 *)&viewAlignedVertices[0].z)[viewAlignedVertexIndex].x = viewAlignedVertex[2];
            ((EfxSpriteFrameVertexS16 *)&viewAlignedVertices[0].x)[viewAlignedVertexIndex].x = (s16)(((s64)((EfxSpriteFrameVertexS16 *)&viewAlignedVertices[0].x)[viewAlignedVertexIndex].x * viewAlignedXMultiplierFx12 + 0x800) >> 12);
            ((EfxSpriteFrameVertexS16 *)&viewAlignedVertices[0].y)[viewAlignedVertexIndex].x = (s16)(((s64)((EfxSpriteFrameVertexS16 *)&viewAlignedVertices[0].y)[viewAlignedVertexIndex].x * viewAlignedYMultiplierFx12 + 0x800) >> 12);
        }
        viewAlignedVertexIndex++;
rotate_cond:
        if (viewAlignedVertexIndex < 4) goto rotate_body;
        if (doubleXYScaleEnabled != 0) {
            MTX_Scale44_(viewAlignedMatrix, 0x2000, 0x2000, 0x1000);
        } else if (doubleXScaleEnabled != 0) {
            MTX_Scale44_(viewAlignedMatrix, 0x2000, 0x1000, 0x1000);
        } else {
            MTX_Identity44_(viewAlignedMatrix);
        }
        viewAlignedMatrix[12] = renderParameters->transformMatrix->rows[3].x;
        viewAlignedMatrix[13] = renderParameters->transformMatrix->rows[3].y;
        viewAlignedMatrix[14] = renderParameters->transformMatrix->rows[3].z;
        textureWidthShiftAdjustment = 0;
        textureHeightShiftAdjustment = 0;
        if (doubleXYScaleEnabled != 0) {
            textureWidthShiftAdjustment = 1;
            textureHeightShiftAdjustment = 1;
        } else if (doubleXScaleEnabled != 0) {
            textureWidthShiftAdjustment = 1;
        }
        textureUShift = textureInfo.textureWidthExponent;
        textureUShift += textureWidthShiftAdjustment;
        viewAlignedTextureCoordinates[0].textureU = frameRecord->vertex0TextureU << textureUShift;
        textureVShift = textureInfo.textureHeightExponent + textureHeightShiftAdjustment;
        viewAlignedTextureCoordinates[0].textureV = frameRecord->vertex0TextureV << textureVShift;
        viewAlignedTextureCoordinates[1].textureU = frameRecord->vertex1TextureU << textureUShift;
        viewAlignedTextureCoordinates[1].textureV = frameRecord->vertex1TextureV << textureVShift;
        viewAlignedTextureCoordinates[2].textureU = frameRecord->vertex2TextureU << textureUShift;
        viewAlignedTextureCoordinates[2].textureV = frameRecord->vertex2TextureV << textureVShift;
        viewAlignedTextureCoordinates[3].textureU = frameRecord->vertex3TextureU << textureUShift;
        viewAlignedTextureCoordinates[3].textureV = frameRecord->vertex3TextureV << textureVShift;
        viewAlignedDrawParameters.polygonAlpha = modulatedColor[3];
        if (((u32)renderParameters->flags << 25) >> 31 == 1) viewAlignedMatrix[14] = 0x14000;
        Graphics_QueueTexturedFourVertexPrimitive(&viewAlignedDrawParameters, viewAlignedMatrix, viewAlignedVertices, modulatedColor[0] | (modulatedColor[1] << 5) | (modulatedColor[2] << 10), viewAlignedTextureCoordinates, polygonId, renderParameters->depthSortOffset, renderParameters->f4c, renderParameters->alphaScaleByteAddress, 0, 0, 1);
    } else {
        s32 textureWidthShiftAdjustment, textureHeightShiftAdjustment, textureUShift, textureVShift;
        s32 transformedVertexByteOffset;
        s32 transformedVertexIndex;
        transformedDrawParameters.polygonMode = 0;
        transformedDrawParameters.polygonAlpha = 0x1f;
        transformedDrawParameters.textureFormat = textureInfo.textureFormat;
        transformedDrawParameters.textureCoordinateGenerationMode = 0;
        transformedDrawParameters.textureWidthCode = textureInfo.textureWidthExponent - 3;
        transformedDrawParameters.textureHeightCode = textureInfo.textureHeightExponent - 3;
        transformedDrawParameters.textureRepeatMode = 3;
        transformedDrawParameters.textureFlipMode = 3;
        transformedDrawParameters.transparentPaletteZero = 0;
        transformedDrawParameters.textureAddress = textureInfo.textureByteOffset;
        transformedDrawParameters.paletteFormat = textureInfo.textureFormat;
        transformedDrawParameters.paletteAddress = textureInfo.paletteByteOffset;
        transformedVertexIndex = 0;
        if (doubleXYScaleEnabled != 0) {
            goto both_cond;
both_body:
            {
                transformedVertexByteOffset = transformedVertexIndex * 6;
                *(s16 *)((u8 *)&transformedVertices[0].x + transformedVertexByteOffset) = (s32)((u32)((EfxSpriteFrameVertexStrideView *)&frameVertices[0])[transformedVertexIndex].x - (u32)(frameVertices[0] / 2));
                *(s16 *)((u8 *)&transformedVertices[0].y + transformedVertexByteOffset) = (s32)((u32)((EfxSpriteFrameVertexStrideView *)&frameVertices[1])[transformedVertexIndex].x - (u32)(frameVertices[1] / 2));
                *(s16 *)((u8 *)&transformedVertices[0].z + transformedVertexByteOffset) = ((EfxSpriteFrameVertexStrideView *)&frameVertices[2])[transformedVertexIndex].x;
            }
            transformedVertexIndex++;
both_cond:
            if (transformedVertexIndex < 4) goto both_body;
        } else if (doubleXScaleEnabled != 0) {
            goto x_cond;
x_body:
            {
                transformedVertexByteOffset = transformedVertexIndex * 6;
                *(s16 *)((u8 *)&transformedVertices[0].x + transformedVertexByteOffset) = (s32)((u32)((EfxSpriteFrameVertexStrideView *)&frameVertices[0])[transformedVertexIndex].x - (u32)(frameVertices[0] / 2));
                *(s16 *)((u8 *)&transformedVertices[0].y + transformedVertexByteOffset) = ((EfxSpriteFrameVertexStrideView *)&frameVertices[1])[transformedVertexIndex].x;
                *(s16 *)((u8 *)&transformedVertices[0].z + transformedVertexByteOffset) = ((EfxSpriteFrameVertexStrideView *)&frameVertices[2])[transformedVertexIndex].x;
            }
            transformedVertexIndex++;
x_cond:
            if (transformedVertexIndex < 4) goto x_body;
        } else {
            goto plain_cond;
plain_body:
            {
                transformedVertexByteOffset = transformedVertexIndex * 6;
                *(s16 *)((u8 *)&transformedVertices[0].x + transformedVertexByteOffset) = ((EfxSpriteFrameVertexStrideView *)&frameVertices[0])[transformedVertexIndex].x;
                *(s16 *)((u8 *)&transformedVertices[0].y + transformedVertexByteOffset) = ((EfxSpriteFrameVertexStrideView *)&frameVertices[1])[transformedVertexIndex].x;
                *(s16 *)((u8 *)&transformedVertices[0].z + transformedVertexByteOffset) = ((EfxSpriteFrameVertexStrideView *)&frameVertices[2])[transformedVertexIndex].x;
            }
            transformedVertexIndex++;
plain_cond:
            if (transformedVertexIndex < 4) goto plain_body;
        }
        transformedMatrix[0] = renderParameters->transformMatrix->rows[0].x;
        transformedMatrix[1] = renderParameters->transformMatrix->rows[0].y;
        transformedMatrix[2] = renderParameters->transformMatrix->rows[0].z;
        transformedMatrix[3] = 0;
        transformedMatrix[4] = renderParameters->transformMatrix->rows[1].x;
        transformedMatrix[5] = renderParameters->transformMatrix->rows[1].y;
        transformedMatrix[6] = renderParameters->transformMatrix->rows[1].z;
        transformedMatrix[7] = 0;
        transformedMatrix[8] = renderParameters->transformMatrix->rows[2].x;
        transformedMatrix[9] = renderParameters->transformMatrix->rows[2].y;
        transformedMatrix[10] = renderParameters->transformMatrix->rows[2].z;
        transformedMatrix[11] = 0;
        transformedMatrix[12] = renderParameters->transformMatrix->rows[3].x;
        transformedMatrix[13] = renderParameters->transformMatrix->rows[3].y;
        transformedMatrix[14] = renderParameters->transformMatrix->rows[3].z;
        transformedMatrix[15] = 0x1000;
        if (doubleXYScaleEnabled != 0) {
            MTX_ScaleApply44(transformedMatrix, transformedMatrix, 0x2000, 0x2000, 0x1000);
        } else if (doubleXScaleEnabled != 0) {
            MTX_ScaleApply44(transformedMatrix, transformedMatrix, 0x2000, 0x1000, 0x1000);
        }
        textureWidthShiftAdjustment = 0;
        textureHeightShiftAdjustment = 0;
        if (doubleXYScaleEnabled != 0) {
            textureWidthShiftAdjustment = 1;
            textureHeightShiftAdjustment = 1;
        } else if (doubleXScaleEnabled != 0) {
            textureWidthShiftAdjustment = 1;
        }
        textureUShift = textureInfo.textureWidthExponent;
        textureUShift += textureWidthShiftAdjustment;
        transformedTextureCoordinates[0].textureU = frameRecord->vertex0TextureU << textureUShift;
        textureVShift = textureInfo.textureHeightExponent + textureHeightShiftAdjustment;
        transformedTextureCoordinates[0].textureV = frameRecord->vertex0TextureV << textureVShift;
        transformedTextureCoordinates[1].textureU = frameRecord->vertex1TextureU << textureUShift;
        transformedTextureCoordinates[1].textureV = frameRecord->vertex1TextureV << textureVShift;
        transformedTextureCoordinates[2].textureU = frameRecord->vertex2TextureU << textureUShift;
        transformedTextureCoordinates[2].textureV = frameRecord->vertex2TextureV << textureVShift;
        transformedTextureCoordinates[3].textureU = frameRecord->vertex3TextureU << textureUShift;
        transformedTextureCoordinates[3].textureV = frameRecord->vertex3TextureV << textureVShift;
        if (((u32)renderParameters->flags << 24) >> 31 == 1) {
            transformedTextureCoordinates[0].textureU = frameRecord->vertex3TextureU << textureInfo.textureWidthExponent;
            transformedTextureCoordinates[1].textureU = frameRecord->vertex2TextureU << textureInfo.textureWidthExponent;
            transformedTextureCoordinates[2].textureU = frameRecord->vertex1TextureU << textureInfo.textureWidthExponent;
            transformedTextureCoordinates[3].textureU = frameRecord->vertex0TextureU << textureInfo.textureWidthExponent;
        }
        transformedDrawParameters.polygonAlpha = modulatedColor[3];
        if (((u32)renderParameters->flags << 25) >> 31 == 1) transformedMatrix[14] = 0x14000;
        Graphics_QueueTexturedFourVertexPrimitive(&transformedDrawParameters, transformedMatrix, transformedVertices, modulatedColor[0] | (modulatedColor[1] << 5) | (modulatedColor[2] << 10), transformedTextureCoordinates, polygonId, renderParameters->depthSortOffset, renderParameters->f4c, renderParameters->alphaScaleByteAddress, 0, 0, 1);
    }
    if (doubleXYScaleEnabled == 0 && doubleXScaleEnabled == 0) {
        if (!(frameRecord->frameRecordFlags & 2)) {
            frameRecord = (EfxSpriteRuntimeFrameRecordView *)((u8 *)frameRecord + 0x80);
            if (!(frameRecord->frameRecordFlags & 1)) goto top;
        }
    }
done:
    return 1;
}
