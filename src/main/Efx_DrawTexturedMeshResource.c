#include "types.h"
#pragma opt_lifetimes off
#pragma opt_common_subs off
#pragma opt_strength_reduction off
#pragma opt_loop_invariants off
typedef struct { s32 x, y, z, w; } Vt;
typedef struct { u32 textureByteOffset, paletteByteOffset; u8 textureFormat, textureUShift, textureVShift, pad; } EfxMeshTextureDescriptorView;
typedef struct {
    u32 f0; u8 polygonAlpha; u8 p5[3]; u32 f8, textureFormat, f10;
    s32 textureWidthCode, textureHeightCode, f1c, f20, f24, textureBaseByteOffset, f2c, paletteBaseByteOffset;
} S;
typedef struct {
    u8 p0[0x10]; u16 triangleCount, quadCount, vertexCount, directionCount, colorEntryCount, textureCoordinatePairCount, h1c, h1e;
    Vt *vertices; u8 p1[0x170 - 0x24]; u16 *vertexIndices; u8 p2[0x188 - 0x174]; u8 *f188;
    s32 a : 1; s32 b : 1; s32 c : 1; s32 d : 1;
} EfxTexturedMeshResourceView;
typedef struct {
    u32 transformMatrix[16];
    u8 c40[8];
    s32 componentTextureCoordinateParameters[4][2];
    EfxMeshTextureDescriptorView e[12];
    u8 componentDrawTypes[4];
    u8 d[4];
    u32 componentColorMultipliers[4];
    u32 componentUvTransformViews[4][4];
    u8 p1[0x164 - 0x150];
    s8 f164[4]; u8 useConstantComponentColors[4]; u8 textureCoordinateTransformModes[4];
    u8 p2[0x178 - 0x170];
    u32 g[4][2];
    u8 p3[0x1a8 - 0x198];
    u32 interpolateMeshAttributes, f1ac;
    u8 componentCount;
    u8 f1b1_r : 7; u8 f1b1_7 : 1;
    u8 f1b2_0 : 1; u8 f1b2_r : 7;
    u8 p4;
    u32 f1b4;
    u8 f1b8_0 : 1; u8 f1b8_1 : 1; u8 f1b8_r : 6;
} I;
typedef struct { u32 t; u8 pad[0xd4]; } E;
typedef struct { u8 p[0x204]; E e[4]; } P;
typedef struct { u32 f0, pad, f8, fc; } G;
typedef struct {
    u32 uniformUvScalePair[2];
    s32 quadTextureCoordinateTriples[12];
    s16 quadVertexCoordinates[12];
    s32 triangleTranslation[3];
    s32 triangleTextureCoordinateTriples[9];
    s16 triangleVertexCoordinates[9];
    s32 quadTransformMatrix[16];
    s32 triangleLinearTransform[9];
    S s;
} W;
extern G gEfxDrawControlCode;
extern u8 *RenderScratch_GetBuffer(u32);
extern s32 Efx_PrepareInterpolatedMeshAttributes(EfxTexturedMeshResourceView *, I *);
extern s32 Efx_PrepareUnblendedMeshAttributes(EfxTexturedMeshResourceView *, I *);
extern u8 Graphics_AdvancePolygonId(void);
extern void Color_ModulateRgbaArray(void *, void *, void *, s32);
extern void Array_CopySwappedPairs32(void *, void *, s32);
extern void Efx_TransformScaledUTextureCoordinates(void *, void *, void *, s32);
extern void Efx_TransformAndSwapScaledUTextureCoordinates(void *, void *, void *, s32);
extern void Efx_ScaleAndBiasTextureCoordinates(void *, void *, void *, s32);
extern void Graphics_QueueMapRelativeTexturedTriangle(S *, s32 *, s32 *, s16 *, u16, s32 *, u32, u32);
extern void Graphics_QueueTexturedFourVertexPrimitive(S *, s32 *, s16 *, u16, s32 *, u32, u32, u32, u32, u32, u32, u32);

static inline void setg(u32 a, u32 c, u32 b) { gEfxDrawControlCode.f0 = a; gEfxDrawControlCode.f8 = b; gEfxDrawControlCode.fc = c; }

static inline s32 fxm(s32 a, s32 b) { s64 t = (s64)a * b; return (s32)((t + 0x800) >> 12); }

s32 Efx_DrawTexturedMeshResource(EfxTexturedMeshResourceView *meshResource, I *drawParameters, P *elementResource) {
    W drawWorkspace;
    s32 loopIndex;
    s32 vertexReferenceIndex;
    s32 textureCoordinateWordIndex;
    s32 *textureCoordinateParameters;
    s32 *activeTextureCoordinates;
    EfxMeshTextureDescriptorView *textureDescriptor;
    u8 (*baseVertexColors)[4];
    u32 *modulatedVertexColors;
    u8 (*activeVertexColors)[4];
    s32 *sourceTextureCoordinates;
    s32 *transformedTextureCoordinates;
    s32 componentIndex;
    u8 polygonId;
    s32 t;
    s32 sum;
    u8 *scratchBuffer;

    if (!meshResource->c) return 0;
    if (drawParameters->interpolateMeshAttributes != 0) {
        if (meshResource->a) {
            if (Efx_PrepareInterpolatedMeshAttributes(meshResource, drawParameters) == 0) return 0;
        } else {
            return 0;
        }
    } else {
        if (meshResource->a) {
            if (Efx_PrepareUnblendedMeshAttributes(meshResource, drawParameters) == 0) return 0;
        } else {
            return 0;
        }
    }
    { u32 directionCount = meshResource->directionCount; u32 scratchByteCount = directionCount * 16; scratchByteCount += directionCount * 16; scratchByteCount += meshResource->vertexCount * 16; scratchByteCount += meshResource->colorEntryCount * 4; scratchByteCount += meshResource->colorEntryCount * 8; scratchByteCount += meshResource->colorEntryCount * 8; scratchByteCount += meshResource->colorEntryCount * 8; scratchBuffer = RenderScratch_GetBuffer(scratchByteCount); }
    baseVertexColors = (u8 (*)[4])(scratchBuffer + meshResource->directionCount * 16 + meshResource->directionCount * 16 + meshResource->vertexCount * 16);
    sourceTextureCoordinates = (s32 *)((u8 *)baseVertexColors + meshResource->colorEntryCount * 8);
    modulatedVertexColors = (u32 *)((u8 *)baseVertexColors + meshResource->colorEntryCount * 4);
    transformedTextureCoordinates = (s32 *)((u8 *)sourceTextureCoordinates + meshResource->colorEntryCount * 8);
    componentIndex = 0;
    goto cond;
body:
    polygonId = 0x20;
    if (drawParameters->f1b8_0) polygonId = Graphics_AdvancePolygonId();
    textureDescriptor = &drawParameters->e[componentIndex];
    textureCoordinateParameters = drawParameters->componentTextureCoordinateParameters[componentIndex];
    setg(drawParameters->d[componentIndex], drawParameters->g[componentIndex][1], drawParameters->g[componentIndex][0]);
    drawWorkspace.s.f0 = 0;
    drawWorkspace.s.polygonAlpha = 0x1f;
    drawWorkspace.s.textureFormat = textureDescriptor->textureFormat;
    drawWorkspace.s.f10 = 0;
    drawWorkspace.s.textureWidthCode = textureDescriptor->textureUShift - 3;
    drawWorkspace.s.textureHeightCode = textureDescriptor->textureVShift - 3;
    { s32 componentRecordOffset = componentIndex * 0xd8; E *textureModeRecords = (E *)((u8 *)elementResource + 0x204); if (((E *)((u8 *)textureModeRecords + componentRecordOffset))->t == 0) drawWorkspace.s.f1c = 3; else if (((E *)((u8 *)textureModeRecords + componentRecordOffset))->t == 1) drawWorkspace.s.f1c = 2; else if (((E *)((u8 *)textureModeRecords + componentRecordOffset))->t == 4) drawWorkspace.s.f1c = 1; else if (((E *)((u8 *)textureModeRecords + componentRecordOffset))->t == 5) drawWorkspace.s.f1c = 0; }
    drawWorkspace.s.f20 = 0;
    drawWorkspace.s.f24 = 0;
    drawWorkspace.s.textureBaseByteOffset = textureDescriptor->textureByteOffset;
    drawWorkspace.s.f2c = textureDescriptor->textureFormat;
    drawWorkspace.s.paletteBaseByteOffset = textureDescriptor->paletteByteOffset;
    if (drawParameters->f164[componentIndex] == 0) {
        if (drawParameters->useConstantComponentColors[componentIndex]) {
            Color_ModulateRgbaArray(drawParameters->c40, &drawParameters->componentColorMultipliers[componentIndex], modulatedVertexColors, 1);
            loopIndex = 1;
            goto cc;
        bc: modulatedVertexColors[loopIndex] = modulatedVertexColors[0]; loopIndex++;
        cc: if (loopIndex < meshResource->colorEntryCount) goto bc;
            activeVertexColors = (u8 (*)[4])modulatedVertexColors;
        } else {
            u32 *componentColorMultiplier = &drawParameters->componentColorMultipliers[componentIndex];
            if (*componentColorMultiplier == 0x10101010) {
                activeVertexColors = baseVertexColors;
            } else {
                Color_ModulateRgbaArray(baseVertexColors, componentColorMultiplier, modulatedVertexColors, meshResource->colorEntryCount);
                activeVertexColors = (u8 (*)[4])modulatedVertexColors;
            }
        }
    }
    activeTextureCoordinates = sourceTextureCoordinates;
    switch (drawParameters->textureCoordinateTransformModes[componentIndex]) {
    case 0:
        break;
    case 1:
        Array_CopySwappedPairs32(activeTextureCoordinates, transformedTextureCoordinates, meshResource->textureCoordinatePairCount);
        activeTextureCoordinates = transformedTextureCoordinates;
        break;
    case 2:
        Efx_TransformScaledUTextureCoordinates(activeTextureCoordinates, transformedTextureCoordinates, drawParameters->componentUvTransformViews[componentIndex], meshResource->textureCoordinatePairCount);
        activeTextureCoordinates = transformedTextureCoordinates;
        break;
    case 3:
        Efx_TransformAndSwapScaledUTextureCoordinates(activeTextureCoordinates, transformedTextureCoordinates, drawParameters->componentUvTransformViews[componentIndex], meshResource->textureCoordinatePairCount);
        activeTextureCoordinates = transformedTextureCoordinates;
        break;
    }
    if (drawParameters->f1b1_7) {
        if (activeTextureCoordinates == sourceTextureCoordinates) {
            Efx_ScaleAndBiasTextureCoordinates(activeTextureCoordinates, transformedTextureCoordinates, textureCoordinateParameters, meshResource->textureCoordinatePairCount);
            activeTextureCoordinates = transformedTextureCoordinates;
        } else {
            Efx_ScaleAndBiasTextureCoordinates(activeTextureCoordinates, activeTextureCoordinates, textureCoordinateParameters, meshResource->textureCoordinatePairCount);
        }
        textureCoordinateParameters[0] = 0x800;
        textureCoordinateParameters[1] = 0x800;
    } else if (drawParameters->f1b2_0) {
        drawWorkspace.uniformUvScalePair[0] = drawParameters->f1ac;
        drawWorkspace.uniformUvScalePair[1] = drawParameters->f1ac;
        if (activeTextureCoordinates == sourceTextureCoordinates) {
            Efx_ScaleAndBiasTextureCoordinates(activeTextureCoordinates, transformedTextureCoordinates, drawWorkspace.uniformUvScalePair, meshResource->textureCoordinatePairCount);
            activeTextureCoordinates = transformedTextureCoordinates;
        } else {
            Efx_ScaleAndBiasTextureCoordinates(activeTextureCoordinates, activeTextureCoordinates, drawWorkspace.uniformUvScalePair, meshResource->textureCoordinatePairCount);
        }
        textureCoordinateParameters[0] += 0x800;
        textureCoordinateParameters[1] += 0x800;
    }
    { u8 *componentDrawTypeAddress = drawParameters->componentDrawTypes; componentDrawTypeAddress += componentIndex; t = *componentDrawTypeAddress; }
    if (t == 5) {
        if (gEfxDrawControlCode.f0 != 0) {
            loopIndex = 0;
            vertexReferenceIndex = loopIndex;
            goto ca1;
        ba1: vertexReferenceIndex += 3; loopIndex++;
        ca1: if (loopIndex < ((volatile EfxTexturedMeshResourceView *)meshResource)->triangleCount) goto ba1;
            loopIndex = 0;
            goto ca2;
        ba2: vertexReferenceIndex += 4; loopIndex++;
        ca2: if (loopIndex < ((volatile EfxTexturedMeshResourceView *)meshResource)->quadCount) goto ba2;
        } else {
            loopIndex = 0;
            vertexReferenceIndex = loopIndex;
            goto cb1;
        bb1: vertexReferenceIndex += 3; loopIndex++;
        cb1: if (loopIndex < ((volatile EfxTexturedMeshResourceView *)meshResource)->triangleCount) goto bb1;
            loopIndex = 0;
            goto cb2;
        bb2: vertexReferenceIndex += 4; loopIndex++;
        cb2: if (loopIndex < ((volatile EfxTexturedMeshResourceView *)meshResource)->quadCount) goto bb2;
        }
    } else if (t == 1) {
        sum = (s32)meshResource->f188;
        if (gEfxDrawControlCode.f0 != 0) {
            loopIndex = 0;
            vertexReferenceIndex = 0;
            textureCoordinateWordIndex = 0;
            goto cd1;
        bd1: sum++; vertexReferenceIndex += 3; textureCoordinateWordIndex += 6; loopIndex++;
        cd1: if (loopIndex < ((volatile EfxTexturedMeshResourceView *)meshResource)->triangleCount) goto bd1;
            loopIndex = 0;
            goto cd2;
        bd2: sum++; vertexReferenceIndex += 4; textureCoordinateWordIndex += 8; loopIndex++;
        cd2: if (loopIndex < ((volatile EfxTexturedMeshResourceView *)meshResource)->quadCount) goto bd2;
        } else {
            loopIndex = 0;
            vertexReferenceIndex = 0;
            textureCoordinateWordIndex = 0;
            goto cc1;
        bc1: sum++; vertexReferenceIndex += 3; textureCoordinateWordIndex += 6; loopIndex++;
        cc1: if (loopIndex < ((volatile EfxTexturedMeshResourceView *)meshResource)->triangleCount) goto bc1;
            loopIndex = 0;
            goto cc2;
        bc2: sum++; vertexReferenceIndex += 4; textureCoordinateWordIndex += 8; loopIndex++;
        cc2: if (loopIndex < ((volatile EfxTexturedMeshResourceView *)meshResource)->quadCount) goto bc2;
        }
    } else {
        textureCoordinateParameters[0] = fxm(textureCoordinateParameters[0], 0x29);
        textureCoordinateParameters[1] = fxm(textureCoordinateParameters[1], 0x29);
        loopIndex = 0;
        if (gEfxDrawControlCode.f0 != 0) {
            vertexReferenceIndex = loopIndex;
            textureCoordinateWordIndex = loopIndex;
            goto ct;
        bt:
            drawWorkspace.triangleVertexCoordinates[0] = meshResource->vertices[meshResource->vertexIndices[vertexReferenceIndex]].x;
            drawWorkspace.triangleVertexCoordinates[1] = meshResource->vertices[meshResource->vertexIndices[vertexReferenceIndex]].y;
            drawWorkspace.triangleVertexCoordinates[2] = meshResource->vertices[meshResource->vertexIndices[vertexReferenceIndex]].z;
            drawWorkspace.triangleVertexCoordinates[3] = meshResource->vertices[meshResource->vertexIndices[vertexReferenceIndex + 1]].x;
            drawWorkspace.triangleVertexCoordinates[4] = meshResource->vertices[meshResource->vertexIndices[vertexReferenceIndex + 1]].y;
            drawWorkspace.triangleVertexCoordinates[5] = meshResource->vertices[meshResource->vertexIndices[vertexReferenceIndex + 1]].z;
            drawWorkspace.triangleVertexCoordinates[6] = meshResource->vertices[meshResource->vertexIndices[vertexReferenceIndex + 2]].x;
            drawWorkspace.triangleVertexCoordinates[7] = meshResource->vertices[meshResource->vertexIndices[vertexReferenceIndex + 2]].y;
            drawWorkspace.triangleVertexCoordinates[8] = meshResource->vertices[meshResource->vertexIndices[vertexReferenceIndex + 2]].z;
            /* Counts may be >=32; mwcc emits ARM register LSL, zero for counts32..255. */
            drawWorkspace.triangleTextureCoordinateTriples[0] = (textureCoordinateParameters[0] + activeTextureCoordinates[textureCoordinateWordIndex]) << textureDescriptor->textureUShift;
            drawWorkspace.triangleTextureCoordinateTriples[1] = (textureCoordinateParameters[1] + activeTextureCoordinates[textureCoordinateWordIndex + 1]) << textureDescriptor->textureVShift;
            drawWorkspace.triangleTextureCoordinateTriples[3] = (textureCoordinateParameters[0] + activeTextureCoordinates[textureCoordinateWordIndex + 2]) << textureDescriptor->textureUShift;
            drawWorkspace.triangleTextureCoordinateTriples[4] = (textureCoordinateParameters[1] + activeTextureCoordinates[textureCoordinateWordIndex + 3]) << textureDescriptor->textureVShift;
            drawWorkspace.triangleTextureCoordinateTriples[6] = (textureCoordinateParameters[0] + activeTextureCoordinates[textureCoordinateWordIndex + 4]) << textureDescriptor->textureUShift;
            drawWorkspace.triangleTextureCoordinateTriples[7] = (textureCoordinateParameters[1] + activeTextureCoordinates[textureCoordinateWordIndex + 5]) << textureDescriptor->textureVShift;
            drawWorkspace.triangleLinearTransform[0] = drawParameters->transformMatrix[0]; drawWorkspace.triangleLinearTransform[1] = drawParameters->transformMatrix[1]; drawWorkspace.triangleLinearTransform[2] = drawParameters->transformMatrix[2];
            drawWorkspace.triangleLinearTransform[3] = drawParameters->transformMatrix[4]; drawWorkspace.triangleLinearTransform[4] = drawParameters->transformMatrix[5]; drawWorkspace.triangleLinearTransform[5] = drawParameters->transformMatrix[6];
            drawWorkspace.triangleLinearTransform[6] = drawParameters->transformMatrix[8]; drawWorkspace.triangleLinearTransform[7] = drawParameters->transformMatrix[9]; drawWorkspace.triangleLinearTransform[8] = drawParameters->transformMatrix[10];
            drawWorkspace.triangleTranslation[0] = drawParameters->transformMatrix[12]; drawWorkspace.triangleTranslation[1] = drawParameters->transformMatrix[13]; drawWorkspace.triangleTranslation[2] = drawParameters->transformMatrix[14];
            drawWorkspace.s.polygonAlpha = activeVertexColors[vertexReferenceIndex][3];
            if (drawWorkspace.s.polygonAlpha > 1) {
                if (drawParameters->f1b8_1) drawWorkspace.triangleTranslation[2] = 0x14000;
                Graphics_QueueMapRelativeTexturedTriangle(&drawWorkspace.s, drawWorkspace.triangleLinearTransform, drawWorkspace.triangleTranslation, drawWorkspace.triangleVertexCoordinates,
                    (u16)(activeVertexColors[vertexReferenceIndex][0] | (activeVertexColors[vertexReferenceIndex][1] << 5) | (activeVertexColors[vertexReferenceIndex][2] << 10)),
                    drawWorkspace.triangleTextureCoordinateTriples, polygonId, drawParameters->f1b4);
            }
            vertexReferenceIndex += 3;
            textureCoordinateWordIndex += 6;
            loopIndex++;
        ct:
            if (loopIndex < meshResource->triangleCount) goto bt;
            loopIndex = 0;
            goto cq;
        bq:
            drawWorkspace.quadVertexCoordinates[0] = meshResource->vertices[meshResource->vertexIndices[vertexReferenceIndex]].x;
            drawWorkspace.quadVertexCoordinates[1] = meshResource->vertices[meshResource->vertexIndices[vertexReferenceIndex]].y;
            drawWorkspace.quadVertexCoordinates[2] = meshResource->vertices[meshResource->vertexIndices[vertexReferenceIndex]].z;
            drawWorkspace.quadVertexCoordinates[3] = meshResource->vertices[meshResource->vertexIndices[vertexReferenceIndex + 1]].x;
            drawWorkspace.quadVertexCoordinates[4] = meshResource->vertices[meshResource->vertexIndices[vertexReferenceIndex + 1]].y;
            drawWorkspace.quadVertexCoordinates[5] = meshResource->vertices[meshResource->vertexIndices[vertexReferenceIndex + 1]].z;
            drawWorkspace.quadVertexCoordinates[6] = meshResource->vertices[meshResource->vertexIndices[vertexReferenceIndex + 2]].x;
            drawWorkspace.quadVertexCoordinates[7] = meshResource->vertices[meshResource->vertexIndices[vertexReferenceIndex + 2]].y;
            drawWorkspace.quadVertexCoordinates[8] = meshResource->vertices[meshResource->vertexIndices[vertexReferenceIndex + 2]].z;
            { s32 fourthVertexReferenceIndex = vertexReferenceIndex + 3;
            drawWorkspace.quadVertexCoordinates[9] = meshResource->vertices[meshResource->vertexIndices[fourthVertexReferenceIndex]].x;
            drawWorkspace.quadVertexCoordinates[10] = meshResource->vertices[meshResource->vertexIndices[fourthVertexReferenceIndex]].y;
            drawWorkspace.quadVertexCoordinates[11] = meshResource->vertices[meshResource->vertexIndices[fourthVertexReferenceIndex]].z; }
            drawWorkspace.quadTextureCoordinateTriples[0] = (textureCoordinateParameters[0] + activeTextureCoordinates[textureCoordinateWordIndex]) << textureDescriptor->textureUShift;
            drawWorkspace.quadTextureCoordinateTriples[1] = (textureCoordinateParameters[1] + activeTextureCoordinates[textureCoordinateWordIndex + 1]) << textureDescriptor->textureVShift;
            drawWorkspace.quadTextureCoordinateTriples[3] = (textureCoordinateParameters[0] + activeTextureCoordinates[textureCoordinateWordIndex + 2]) << textureDescriptor->textureUShift;
            drawWorkspace.quadTextureCoordinateTriples[4] = (textureCoordinateParameters[1] + activeTextureCoordinates[textureCoordinateWordIndex + 3]) << textureDescriptor->textureVShift;
            drawWorkspace.quadTextureCoordinateTriples[6] = (textureCoordinateParameters[0] + activeTextureCoordinates[textureCoordinateWordIndex + 4]) << textureDescriptor->textureUShift;
            drawWorkspace.quadTextureCoordinateTriples[7] = (textureCoordinateParameters[1] + activeTextureCoordinates[textureCoordinateWordIndex + 5]) << textureDescriptor->textureVShift;
            drawWorkspace.quadTextureCoordinateTriples[9] = (textureCoordinateParameters[0] + activeTextureCoordinates[textureCoordinateWordIndex + 6]) << textureDescriptor->textureUShift;
            drawWorkspace.quadTextureCoordinateTriples[10] = (textureCoordinateParameters[1] + activeTextureCoordinates[textureCoordinateWordIndex + 7]) << textureDescriptor->textureVShift;
            drawWorkspace.quadTransformMatrix[0] = drawParameters->transformMatrix[0];
            drawWorkspace.quadTransformMatrix[1] = drawParameters->transformMatrix[1];
            drawWorkspace.quadTransformMatrix[2] = drawParameters->transformMatrix[2];
            drawWorkspace.quadTransformMatrix[3] = 0;
            drawWorkspace.quadTransformMatrix[4] = drawParameters->transformMatrix[4];
            drawWorkspace.quadTransformMatrix[5] = drawParameters->transformMatrix[5];
            drawWorkspace.quadTransformMatrix[6] = drawParameters->transformMatrix[6];
            drawWorkspace.quadTransformMatrix[7] = 0;
            drawWorkspace.quadTransformMatrix[8] = drawParameters->transformMatrix[8];
            drawWorkspace.quadTransformMatrix[9] = drawParameters->transformMatrix[9];
            drawWorkspace.quadTransformMatrix[10] = drawParameters->transformMatrix[10];
            drawWorkspace.quadTransformMatrix[11] = 0;
            drawWorkspace.quadTransformMatrix[12] = drawParameters->transformMatrix[12];
            drawWorkspace.quadTransformMatrix[13] = drawParameters->transformMatrix[13];
            drawWorkspace.quadTransformMatrix[14] = drawParameters->transformMatrix[14];
            drawWorkspace.quadTransformMatrix[15] = 0x1000;
            drawWorkspace.s.polygonAlpha = activeVertexColors[vertexReferenceIndex][3];
            if (drawWorkspace.s.polygonAlpha > 1) {
                if (drawParameters->f1b8_1) drawWorkspace.quadTransformMatrix[14] = 0x14000;
                Graphics_QueueTexturedFourVertexPrimitive(&drawWorkspace.s, drawWorkspace.quadTransformMatrix, drawWorkspace.quadVertexCoordinates,
                    (u16)(activeVertexColors[vertexReferenceIndex][0] | (activeVertexColors[vertexReferenceIndex][1] << 5) | (activeVertexColors[vertexReferenceIndex][2] << 10)),
                    drawWorkspace.quadTextureCoordinateTriples, polygonId, drawParameters->f1b4, 0, 0, 0, 0, 1);
            }
            vertexReferenceIndex += 4;
            textureCoordinateWordIndex += 8;
            loopIndex++;
        cq:
            if (loopIndex < meshResource->quadCount) goto bq;
        } else {
            vertexReferenceIndex = loopIndex;
            textureCoordinateWordIndex = loopIndex;
            goto cs3;
        bs3:
            t = activeVertexColors[vertexReferenceIndex][3];
            sum = activeVertexColors[vertexReferenceIndex + 2][3] + (t + activeVertexColors[vertexReferenceIndex + 1][3]);
            if (sum / 3 != 0) {
                drawWorkspace.s.polygonAlpha = t;
                drawWorkspace.triangleLinearTransform[0] = drawParameters->transformMatrix[0]; drawWorkspace.triangleLinearTransform[1] = drawParameters->transformMatrix[1]; drawWorkspace.triangleLinearTransform[2] = drawParameters->transformMatrix[2];
                drawWorkspace.triangleLinearTransform[3] = drawParameters->transformMatrix[4]; drawWorkspace.triangleLinearTransform[4] = drawParameters->transformMatrix[5]; drawWorkspace.triangleLinearTransform[5] = drawParameters->transformMatrix[6];
                drawWorkspace.triangleLinearTransform[6] = drawParameters->transformMatrix[8]; drawWorkspace.triangleLinearTransform[7] = drawParameters->transformMatrix[9]; drawWorkspace.triangleLinearTransform[8] = drawParameters->transformMatrix[10];
            }
            vertexReferenceIndex += 3;
            textureCoordinateWordIndex += 6;
            loopIndex++;
        cs3:
            if (loopIndex < meshResource->triangleCount) goto bs3;
            loopIndex = 0;
            goto cs4;
        bs4:
            sum = activeVertexColors[vertexReferenceIndex][3] + activeVertexColors[vertexReferenceIndex + 1][3] + activeVertexColors[vertexReferenceIndex + 2][3] + activeVertexColors[vertexReferenceIndex + 3][3];
            sum >>= 2;
            if (sum != 0) {
                drawWorkspace.triangleLinearTransform[0] = drawParameters->transformMatrix[0]; drawWorkspace.triangleLinearTransform[1] = drawParameters->transformMatrix[1]; drawWorkspace.triangleLinearTransform[2] = drawParameters->transformMatrix[2];
                drawWorkspace.triangleLinearTransform[3] = drawParameters->transformMatrix[4]; drawWorkspace.triangleLinearTransform[4] = drawParameters->transformMatrix[5]; drawWorkspace.triangleLinearTransform[5] = drawParameters->transformMatrix[6];
                drawWorkspace.triangleLinearTransform[6] = drawParameters->transformMatrix[8]; drawWorkspace.triangleLinearTransform[7] = drawParameters->transformMatrix[9]; drawWorkspace.triangleLinearTransform[8] = drawParameters->transformMatrix[10];
                drawWorkspace.s.polygonAlpha = sum;
            }
            vertexReferenceIndex += 4;
            textureCoordinateWordIndex += 8;
            loopIndex++;
        cs4:
            if (loopIndex < meshResource->quadCount) goto bs4;
        }
    }
    componentIndex++;
cond:
    if (componentIndex < drawParameters->componentCount) goto body;
    return 1;
}
