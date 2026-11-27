#include "types.h"
#pragma opt_strength_reduction off
#pragma opt_common_subs off

typedef struct { s32 x, y, z, w; } V4;
typedef struct { s32 x, y, z; } P3;
typedef struct { s16 x, y, z; } S3;
typedef struct { u32 textureAddress, paletteAddress; u8 textureFormat, textureWidthShift, textureHeightShift; } R;
typedef struct {
    s32 f0; u8 f4; u8 p5[7];
    s32 fc, f10, f14, f18, f1c, f20, f24, f28, f2c, f30;
} T;
typedef struct {
    u8 p0[0x10]; s32 f10, f14; u8 p18[0x28 - 0x18]; s32 f28; u8 p2c[0x30 - 0x2c];
    u8 pad30[0x8]; s32 *f38; u8 col[4];
    u16 f40; u8 f42; u8 p43; s32 f44;
    u16 flags; u8 p4a[2]; s32 f4c, f50;
} S;
typedef struct { u16 b0 : 1; u16 rest : 15; } Flags;

typedef struct {
    u8 p0[0x40]; u32 f40, f44, f48, f4c, f50, f54, f58, f5c; u8 p60[0xc]; u8 f6c;
    u8 p6d[0x80 - 0x6d];
} E;

extern const volatile s16 gFxSinCosFirstQuadrantView[];

extern E *Efx_GetSpriteFrameByIndex(void *o, s32 idx, s32 mode);
extern u8 Graphics_AdvancePolygonId(void);
extern void Vec3_AddXYKeepFirstZ(void *o, void *a, void *b);
extern void Color_MultiplyRgbaBytes(void *o, void *a, void *b);
extern void Efx_GetSpriteFrameTextureInfo(void *o, void *e, void *r);
extern s16 *Graphics_GetNormalizedFirstColumn(void);
extern s16 *Graphics_GetNormalizedSecondColumn(void);
extern s32 *Graphics_GetNormalizedThirdColumn(void);
extern void MTX_RotAxis33(void *m, void *v, s32 sn, s32 cs);
extern void MTX_MultVec33(void *v, void *m, void *o);
extern void MTX_Scale44_(void *m, s32 x, s32 y, s32 z);
extern void MTX_Identity44_(void *m);
extern void MTX_ScaleApply44(void *a, void *b, s32 x, s32 y, s32 z);
extern void Graphics_QueueTexturedFourVertexPrimitive(void *a, void *b, void *c, u16 col, void *pts, s32 s2c, s32 s44, s32 s4c, s32 s50, s32 z1, s32 z2, s32 one);

static inline s32 fxm(s32 a, s32 b)
{
    return (s32)(((s64)a * b + 0x800) >> 12);
}

s32 Efx_DrawSpriteResourceFrame(void *spriteResource, S *renderParameters, s32 frameIndexMode)
{
    s32 frameVertices[16];
    R textureInfo;
    T viewAlignedDrawParameters;
    s32 viewAlignedMatrix[16];
    S3 viewAlignedVertices[4];
    P3 viewAlignedTextureCoordinates[4];
    s32 viewAlignedVertex[3];
    s32 axisRotationMatrix[9];
    T transformedDrawParameters;
    s32 transformedMatrix[16];
    S3 transformedVertices[4];
    P3 transformedTextureCoordinates[4];
    u8 modulatedColor[4];
    s32 polygonId;
    s32 f28;
    s32 f24;
    E *frameRecord;
    u8 cnt;
    s32 flipX;

    f28 = 0;
    f24 = 0;
    frameRecord = Efx_GetSpriteFrameByIndex(spriteResource, renderParameters->f40, frameIndexMode);
    if (frameRecord == 0) return 0;
    polygonId = Graphics_AdvancePolygonId();
    if (((u32)renderParameters->flags << 23) >> 31 == 1) {
        cnt = 0;
        for (;;) {
            if (frameRecord->f6c & 2) break;
            frameRecord = (E *)((u8 *)frameRecord + 0x80);
            if (frameRecord->f6c & 1) break;
            cnt = cnt + 1;
        }
        if (cnt == 3) {
            f28 = 1;
        } else if (cnt == 1) {
            f24 = 1;
        }
        frameRecord = Efx_GetSpriteFrameByIndex(spriteResource, renderParameters->f40, frameIndexMode);
        if (f28 != 0) {
            if (frameRecord->f40 <= 0x100 && frameRecord->f44 <= 0x100 && frameRecord->f50 >= 0xf00 && frameRecord->f54 >= 0xf00) {
            } else {
                f28 = 0;
            }
        } else if (f24 != 0) {
            f24 = 0;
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
    if (((Flags *)&renderParameters->flags)->b0) {
        s16 *viewXAxis = Graphics_GetNormalizedFirstColumn();
        s16 *viewYAxis = Graphics_GetNormalizedSecondColumn();
        s32 *viewZAxis = Graphics_GetNormalizedThirdColumn();
        s64 viewAlignedXMultiplierFx12, viewAlignedYMultiplierFx12;
        s32 rotationTableIndex, a, b, sa, sb;
        s32 rotationCosineFx12;
        s32 viewAlignedVertexIndex;
        viewAlignedDrawParameters.f0 = 0;
        viewAlignedDrawParameters.f4 = 0x1f;
        viewAlignedDrawParameters.fc = textureInfo.textureFormat;
        viewAlignedDrawParameters.f10 = 0;
        viewAlignedDrawParameters.f14 = textureInfo.textureWidthShift - 3;
        viewAlignedDrawParameters.f18 = textureInfo.textureHeightShift - 3;
        viewAlignedDrawParameters.f1c = 3;
        viewAlignedDrawParameters.f20 = 3;
        viewAlignedDrawParameters.f24 = 0;
        viewAlignedDrawParameters.f28 = textureInfo.textureAddress;
        viewAlignedDrawParameters.f2c = textureInfo.textureFormat;
        viewAlignedDrawParameters.f30 = textureInfo.paletteAddress;
        rotationTableIndex = (u16)renderParameters->f28 >> 4;
        rotationTableIndex <<= 1;
        rotationCosineFx12 = gFxSinCosFirstQuadrantView[rotationTableIndex + 1];
        MTX_RotAxis33(axisRotationMatrix, viewZAxis, gFxSinCosFirstQuadrantView[rotationTableIndex], rotationCosineFx12);
        viewAlignedXMultiplierFx12 = -0x1000;
        viewAlignedYMultiplierFx12 = -0x1000;
        viewAlignedVertexIndex = 0;
        goto rotate_cond;
rotate_body:
        {
            s32 scaledVertexX, scaledVertexY, viewXAxisContributionX, viewXAxisContributionY, viewXAxisContributionZ;
            s32 viewAlignedVertexByteOffset;
            if (f28 != 0) {
                scaledVertexX = fxm(((s32)((u32)((V4 *)&frameVertices[0])[viewAlignedVertexIndex].x - (u32)(frameVertices[0] / 2))), renderParameters->f10);
                scaledVertexY = fxm(((s32)((u32)((V4 *)&frameVertices[1])[viewAlignedVertexIndex].x - (u32)(frameVertices[1] / 2))), renderParameters->f14);
            } else if (f24 != 0) {
                scaledVertexX = fxm(((s32)((u32)((V4 *)&frameVertices[0])[viewAlignedVertexIndex].x - (u32)(frameVertices[0] / 2))), renderParameters->f10);
                scaledVertexY = fxm(((V4 *)&frameVertices[1])[viewAlignedVertexIndex].x, renderParameters->f14);
            } else {
                scaledVertexX = fxm(((V4 *)&frameVertices[0])[viewAlignedVertexIndex].x, renderParameters->f10);
                scaledVertexY = fxm(((V4 *)&frameVertices[1])[viewAlignedVertexIndex].x, renderParameters->f14);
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
            ((S3 *)&viewAlignedVertices[0].z)[viewAlignedVertexIndex].x = viewAlignedVertex[2];
            ((S3 *)&viewAlignedVertices[0].x)[viewAlignedVertexIndex].x = (s16)(((s64)((S3 *)&viewAlignedVertices[0].x)[viewAlignedVertexIndex].x * viewAlignedXMultiplierFx12 + 0x800) >> 12);
            ((S3 *)&viewAlignedVertices[0].y)[viewAlignedVertexIndex].x = (s16)(((s64)((S3 *)&viewAlignedVertices[0].y)[viewAlignedVertexIndex].x * viewAlignedYMultiplierFx12 + 0x800) >> 12);
        }
        viewAlignedVertexIndex++;
rotate_cond:
        if (viewAlignedVertexIndex < 4) goto rotate_body;
        if (f28 != 0) {
            MTX_Scale44_(viewAlignedMatrix, 0x2000, 0x2000, 0x1000);
        } else if (f24 != 0) {
            MTX_Scale44_(viewAlignedMatrix, 0x2000, 0x1000, 0x1000);
        } else {
            MTX_Identity44_(viewAlignedMatrix);
        }
        viewAlignedMatrix[12] = renderParameters->f38[12];
        viewAlignedMatrix[13] = renderParameters->f38[13];
        viewAlignedMatrix[14] = renderParameters->f38[14];
        a = 0;
        b = 0;
        if (f28 != 0) {
            a = 1;
            b = 1;
        } else if (f24 != 0) {
            a = 1;
        }
        sa = textureInfo.textureWidthShift;
        sa += a;
        viewAlignedTextureCoordinates[0].x = frameRecord->f40 << sa;
        sb = textureInfo.textureHeightShift + b;
        viewAlignedTextureCoordinates[0].y = frameRecord->f44 << sb;
        viewAlignedTextureCoordinates[1].x = frameRecord->f48 << sa;
        viewAlignedTextureCoordinates[1].y = frameRecord->f4c << sb;
        viewAlignedTextureCoordinates[2].x = frameRecord->f50 << sa;
        viewAlignedTextureCoordinates[2].y = frameRecord->f54 << sb;
        viewAlignedTextureCoordinates[3].x = frameRecord->f58 << sa;
        viewAlignedTextureCoordinates[3].y = frameRecord->f5c << sb;
        viewAlignedDrawParameters.f4 = modulatedColor[3];
        if (((u32)renderParameters->flags << 25) >> 31 == 1) viewAlignedMatrix[14] = 0x14000;
        Graphics_QueueTexturedFourVertexPrimitive(&viewAlignedDrawParameters, viewAlignedMatrix, viewAlignedVertices, modulatedColor[0] | (modulatedColor[1] << 5) | (modulatedColor[2] << 10), viewAlignedTextureCoordinates, polygonId, renderParameters->f44, renderParameters->f4c, renderParameters->f50, 0, 0, 1);
    } else {
        s32 a, b, sa, sb;
        s32 transformedVertexByteOffset;
        s32 transformedVertexIndex;
        transformedDrawParameters.f0 = 0;
        transformedDrawParameters.f4 = 0x1f;
        transformedDrawParameters.fc = textureInfo.textureFormat;
        transformedDrawParameters.f10 = 0;
        transformedDrawParameters.f14 = textureInfo.textureWidthShift - 3;
        transformedDrawParameters.f18 = textureInfo.textureHeightShift - 3;
        transformedDrawParameters.f1c = 3;
        transformedDrawParameters.f20 = 3;
        transformedDrawParameters.f24 = 0;
        transformedDrawParameters.f28 = textureInfo.textureAddress;
        transformedDrawParameters.f2c = textureInfo.textureFormat;
        transformedDrawParameters.f30 = textureInfo.paletteAddress;
        transformedVertexIndex = 0;
        if (f28 != 0) {
            goto both_cond;
both_body:
            {
                transformedVertexByteOffset = transformedVertexIndex * 6;
                *(s16 *)((u8 *)&transformedVertices[0].x + transformedVertexByteOffset) = (s32)((u32)((V4 *)&frameVertices[0])[transformedVertexIndex].x - (u32)(frameVertices[0] / 2));
                *(s16 *)((u8 *)&transformedVertices[0].y + transformedVertexByteOffset) = (s32)((u32)((V4 *)&frameVertices[1])[transformedVertexIndex].x - (u32)(frameVertices[1] / 2));
                *(s16 *)((u8 *)&transformedVertices[0].z + transformedVertexByteOffset) = ((V4 *)&frameVertices[2])[transformedVertexIndex].x;
            }
            transformedVertexIndex++;
both_cond:
            if (transformedVertexIndex < 4) goto both_body;
        } else if (f24 != 0) {
            goto x_cond;
x_body:
            {
                transformedVertexByteOffset = transformedVertexIndex * 6;
                *(s16 *)((u8 *)&transformedVertices[0].x + transformedVertexByteOffset) = (s32)((u32)((V4 *)&frameVertices[0])[transformedVertexIndex].x - (u32)(frameVertices[0] / 2));
                *(s16 *)((u8 *)&transformedVertices[0].y + transformedVertexByteOffset) = ((V4 *)&frameVertices[1])[transformedVertexIndex].x;
                *(s16 *)((u8 *)&transformedVertices[0].z + transformedVertexByteOffset) = ((V4 *)&frameVertices[2])[transformedVertexIndex].x;
            }
            transformedVertexIndex++;
x_cond:
            if (transformedVertexIndex < 4) goto x_body;
        } else {
            goto plain_cond;
plain_body:
            {
                transformedVertexByteOffset = transformedVertexIndex * 6;
                *(s16 *)((u8 *)&transformedVertices[0].x + transformedVertexByteOffset) = ((V4 *)&frameVertices[0])[transformedVertexIndex].x;
                *(s16 *)((u8 *)&transformedVertices[0].y + transformedVertexByteOffset) = ((V4 *)&frameVertices[1])[transformedVertexIndex].x;
                *(s16 *)((u8 *)&transformedVertices[0].z + transformedVertexByteOffset) = ((V4 *)&frameVertices[2])[transformedVertexIndex].x;
            }
            transformedVertexIndex++;
plain_cond:
            if (transformedVertexIndex < 4) goto plain_body;
        }
        transformedMatrix[0] = renderParameters->f38[0];
        transformedMatrix[1] = renderParameters->f38[1];
        transformedMatrix[2] = renderParameters->f38[2];
        transformedMatrix[3] = 0;
        transformedMatrix[4] = renderParameters->f38[4];
        transformedMatrix[5] = renderParameters->f38[5];
        transformedMatrix[6] = renderParameters->f38[6];
        transformedMatrix[7] = 0;
        transformedMatrix[8] = renderParameters->f38[8];
        transformedMatrix[9] = renderParameters->f38[9];
        transformedMatrix[10] = renderParameters->f38[10];
        transformedMatrix[11] = 0;
        transformedMatrix[12] = renderParameters->f38[12];
        transformedMatrix[13] = renderParameters->f38[13];
        transformedMatrix[14] = renderParameters->f38[14];
        transformedMatrix[15] = 0x1000;
        if (f28 != 0) {
            MTX_ScaleApply44(transformedMatrix, transformedMatrix, 0x2000, 0x2000, 0x1000);
        } else if (f24 != 0) {
            MTX_ScaleApply44(transformedMatrix, transformedMatrix, 0x2000, 0x1000, 0x1000);
        }
        a = 0;
        b = 0;
        if (f28 != 0) {
            a = 1;
            b = 1;
        } else if (f24 != 0) {
            a = 1;
        }
        sa = textureInfo.textureWidthShift;
        sa += a;
        transformedTextureCoordinates[0].x = frameRecord->f40 << sa;
        sb = textureInfo.textureHeightShift + b;
        transformedTextureCoordinates[0].y = frameRecord->f44 << sb;
        transformedTextureCoordinates[1].x = frameRecord->f48 << sa;
        transformedTextureCoordinates[1].y = frameRecord->f4c << sb;
        transformedTextureCoordinates[2].x = frameRecord->f50 << sa;
        transformedTextureCoordinates[2].y = frameRecord->f54 << sb;
        transformedTextureCoordinates[3].x = frameRecord->f58 << sa;
        transformedTextureCoordinates[3].y = frameRecord->f5c << sb;
        if (((u32)renderParameters->flags << 24) >> 31 == 1) {
            transformedTextureCoordinates[0].x = frameRecord->f58 << textureInfo.textureWidthShift;
            transformedTextureCoordinates[1].x = frameRecord->f50 << textureInfo.textureWidthShift;
            transformedTextureCoordinates[2].x = frameRecord->f48 << textureInfo.textureWidthShift;
            transformedTextureCoordinates[3].x = frameRecord->f40 << textureInfo.textureWidthShift;
        }
        transformedDrawParameters.f4 = modulatedColor[3];
        if (((u32)renderParameters->flags << 25) >> 31 == 1) transformedMatrix[14] = 0x14000;
        Graphics_QueueTexturedFourVertexPrimitive(&transformedDrawParameters, transformedMatrix, transformedVertices, modulatedColor[0] | (modulatedColor[1] << 5) | (modulatedColor[2] << 10), transformedTextureCoordinates, polygonId, renderParameters->f44, renderParameters->f4c, renderParameters->f50, 0, 0, 1);
    }
    if (f28 == 0 && f24 == 0) {
        if (!(frameRecord->f6c & 2)) {
            frameRecord = (E *)((u8 *)frameRecord + 0x80);
            if (!(frameRecord->f6c & 1)) goto top;
        }
    }
done:
    return 1;
}
