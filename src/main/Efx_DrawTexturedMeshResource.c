#include "arm9_shift.h"
#include "efx_element_resource.h"
#pragma opt_lifetimes off
#pragma opt_common_subs off
#pragma opt_strength_reduction off
#pragma opt_loop_invariants off
typedef struct { s32 x, y, z, w; } EfxTexturedMeshVertexView;
typedef struct {
    u32 polygonMode; u8 polygonAlpha; u8 p5[3]; u32 f8, textureFormat, textureCoordinateGenerationMode;
    s32 textureWidthCode, textureHeightCode, textureRepeatMode, textureFlipMode, transparentPaletteZero, textureBaseByteOffset, paletteAddressFormat, paletteBaseByteOffset;
} EfxTexturedMeshMaterialView;
typedef struct {
    u8 p0[0x10]; u16 triangleCount, quadCount, vertexCount, directionCount, colorEntryCount, textureCoordinatePairCount, h1c, h1e;
    EfxTexturedMeshVertexView *vertices; u8 p1[0x170 - 0x24]; u16 *vertexIndices; u8 p2[0x188 - 0x174]; u8 *primitiveDataBytes;
    s32 hasIndexLists : 1; s32 b : 1; s32 c : 1; s32 d : 1;
} EfxTexturedMeshResourceView;
typedef struct {
    u32 transformMatrix[16];
    u8 elementColorModulationRgba[8];
    s32 componentTextureCoordinateParameters[4][2];
    EfxComponentTextureDescriptor componentTextureDescriptors[4];
    u8 pad98[0xf8 - 0x98];
    u8 componentDrawTypes[4];
    u8 componentDrawControlCodes[4];
    u32 componentColorMultipliers[4];
    EfxComponentUvMappingSlot componentUvMappings[4];
    u8 p1[0x164 - 0x150];
    s8 componentVertexColorModes[4]; u8 useConstantComponentColors[4]; u8 textureCoordinateTransformModes[4];
    u8 p2[0x178 - 0x170];
    u32 componentDrawControlValueWords[4][2];
    u8 p3[0x1a8 - 0x198];
    u32 interpolateMeshAttributes, meshInterpolationWeightFx12;
    u8 componentCount;
    u8 f1b1_r : 7; u8 useComponentTextureCoordinateScaling : 1;
    u8 useInterpolationWeightUvScaling : 1; u8 f1b2_r : 7;
    u8 p4;
    u32 drawSortDepthBias;
    u8 advancePolygonIdPerComponent : 1; u8 useFixedMeshTranslationZ : 1; u8 f1b8_r : 6;
} EfxTexturedMeshDrawParametersView;
#include "efx_element.h"
typedef struct { u32 drawControlCode, pad, drawControlValueLowWord, drawControlValueHighWord; } EfxTexturedMeshDrawControlWordsView;
typedef struct {
    u32 uniformUvScalePair[2];
    s32 quadTextureCoordinateTriples[12];
    s16 quadVertexCoordinates[12];
    s32 triangleTranslation[3];
    s32 triangleTextureCoordinateTriples[9];
    s16 triangleVertexCoordinates[9];
    s32 quadTransformMatrix[16];
    s32 triangleLinearTransform[9];
    EfxTexturedMeshMaterialView material;
} EfxTexturedMeshDrawWorkspace;
extern EfxTexturedMeshDrawControlWordsView gEfxDrawControlCode;
extern u8 *RenderScratch_GetBuffer(u32);
extern s32 Efx_PrepareInterpolatedMeshAttributes(EfxTexturedMeshResourceView *, EfxTexturedMeshDrawParametersView *);
extern s32 Efx_PrepareUnblendedMeshAttributes(EfxTexturedMeshResourceView *, EfxTexturedMeshDrawParametersView *);
extern u8 Graphics_AdvancePolygonId(void);
extern void Color_ModulateRgbaArray(void *, void *, void *, s32);
extern void Array_CopySwappedPairs32(void *, void *, s32);
extern void Efx_TransformScaledUTextureCoordinates(void *, void *, void *, s32);
extern void Efx_TransformAndSwapScaledUTextureCoordinates(void *, void *, void *, s32);
extern void Efx_ScaleAndBiasTextureCoordinates(void *, void *, void *, s32);
extern void Graphics_QueueMapRelativeTexturedTriangle(EfxTexturedMeshMaterialView *, s32 *, s32 *, s16 *, u16, s32 *, u32, u32);
extern void Graphics_QueueTexturedFourVertexPrimitive(EfxTexturedMeshMaterialView *, s32 *, s16 *, u16, s32 *, u32, u32, u32, u32, u32, u32, u32);

static inline void setg(u32 drawCode, u32 valueHighWord, u32 valueLowWord) { gEfxDrawControlCode.drawControlCode = drawCode; gEfxDrawControlCode.drawControlValueLowWord = valueLowWord; gEfxDrawControlCode.drawControlValueHighWord = valueHighWord; }

static inline s32 fxm(s32 leftOperandFx12, s32 rightOperandFx12) { s64 productFx24 = (s64)leftOperandFx12 * rightOperandFx12; return (s32)((productFx24 + 0x800) >> 12); }

s32 Efx_DrawTexturedMeshResource(EfxTexturedMeshResourceView *meshResource, EfxTexturedMeshDrawParametersView *drawParameters, EfxMeshElementResource *elementResource) {
    EfxTexturedMeshDrawWorkspace drawWorkspace;
    s32 loopIndex;
    s32 vertexReferenceIndex;
    s32 textureCoordinateWordIndex;
    s32 *textureCoordinateParameters;
    s32 *activeTextureCoordinates;
    EfxComponentTextureDescriptor *textureDescriptor;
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
        if (meshResource->hasIndexLists) {
            if (Efx_PrepareInterpolatedMeshAttributes(meshResource, drawParameters) == 0) return 0;
        } else {
            return 0;
        }
    } else {
        if (meshResource->hasIndexLists) {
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
    if (drawParameters->advancePolygonIdPerComponent) polygonId = Graphics_AdvancePolygonId();
    textureDescriptor = &drawParameters->componentTextureDescriptors[componentIndex];
    textureCoordinateParameters = drawParameters->componentTextureCoordinateParameters[componentIndex];
    setg(drawParameters->componentDrawControlCodes[componentIndex], drawParameters->componentDrawControlValueWords[componentIndex][1], drawParameters->componentDrawControlValueWords[componentIndex][0]);
    drawWorkspace.material.polygonMode = 0;
    drawWorkspace.material.polygonAlpha = 0x1f;
    drawWorkspace.material.textureFormat = textureDescriptor->textureFormat;
    drawWorkspace.material.textureCoordinateGenerationMode = 0;
    drawWorkspace.material.textureWidthCode = textureDescriptor->textureWidthExponent - 3;
    drawWorkspace.material.textureHeightCode = textureDescriptor->textureHeightExponent - 3;
    { s32 componentRecordOffset = componentIndex * sizeof(EfxElementComponentResource); u8 *textureModeRecords = (u8 *)&elementResource->components[0].textureRepeatSelector; if (*(s32 *)(textureModeRecords + componentRecordOffset) == 0) drawWorkspace.material.textureRepeatMode = 3; else if (*(s32 *)(textureModeRecords + componentRecordOffset) == 1) drawWorkspace.material.textureRepeatMode = 2; else if (*(s32 *)(textureModeRecords + componentRecordOffset) == 4) drawWorkspace.material.textureRepeatMode = 1; else if (*(s32 *)(textureModeRecords + componentRecordOffset) == 5) drawWorkspace.material.textureRepeatMode = 0; }
    drawWorkspace.material.textureFlipMode = 0;
    drawWorkspace.material.transparentPaletteZero = 0;
    drawWorkspace.material.textureBaseByteOffset = textureDescriptor->textureByteOffset;
    drawWorkspace.material.paletteAddressFormat = textureDescriptor->textureFormat;
    drawWorkspace.material.paletteBaseByteOffset = textureDescriptor->paletteByteOffset;
    if (drawParameters->componentVertexColorModes[componentIndex] == 0) {
        if (drawParameters->useConstantComponentColors[componentIndex]) {
            Color_ModulateRgbaArray(drawParameters->elementColorModulationRgba, &drawParameters->componentColorMultipliers[componentIndex], modulatedVertexColors, 1);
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
        Efx_TransformScaledUTextureCoordinates(activeTextureCoordinates, transformedTextureCoordinates, &drawParameters->componentUvMappings[componentIndex].mapping, meshResource->textureCoordinatePairCount);
        activeTextureCoordinates = transformedTextureCoordinates;
        break;
    case 3:
        Efx_TransformAndSwapScaledUTextureCoordinates(activeTextureCoordinates, transformedTextureCoordinates, &drawParameters->componentUvMappings[componentIndex].mapping, meshResource->textureCoordinatePairCount);
        activeTextureCoordinates = transformedTextureCoordinates;
        break;
    }
    if (drawParameters->useComponentTextureCoordinateScaling) {
        if (activeTextureCoordinates == sourceTextureCoordinates) {
            Efx_ScaleAndBiasTextureCoordinates(activeTextureCoordinates, transformedTextureCoordinates, textureCoordinateParameters, meshResource->textureCoordinatePairCount);
            activeTextureCoordinates = transformedTextureCoordinates;
        } else {
            Efx_ScaleAndBiasTextureCoordinates(activeTextureCoordinates, activeTextureCoordinates, textureCoordinateParameters, meshResource->textureCoordinatePairCount);
        }
        textureCoordinateParameters[0] = 0x800;
        textureCoordinateParameters[1] = 0x800;
    } else if (drawParameters->useInterpolationWeightUvScaling) {
        drawWorkspace.uniformUvScalePair[0] = drawParameters->meshInterpolationWeightFx12;
        drawWorkspace.uniformUvScalePair[1] = drawParameters->meshInterpolationWeightFx12;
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
        if (gEfxDrawControlCode.drawControlCode != 0) {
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
        sum = (s32)meshResource->primitiveDataBytes;
        if (gEfxDrawControlCode.drawControlCode != 0) {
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
        if (gEfxDrawControlCode.drawControlCode != 0) {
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
            drawWorkspace.triangleTextureCoordinateTriples[0] = (s32)Arm9_Lsl(
                (u32)textureCoordinateParameters[0] + (u32)activeTextureCoordinates[textureCoordinateWordIndex],
                textureDescriptor->textureWidthExponent);
            drawWorkspace.triangleTextureCoordinateTriples[1] = (s32)Arm9_Lsl(
                (u32)textureCoordinateParameters[1] + (u32)activeTextureCoordinates[textureCoordinateWordIndex + 1],
                textureDescriptor->textureHeightExponent);
            drawWorkspace.triangleTextureCoordinateTriples[3] = (s32)Arm9_Lsl(
                (u32)textureCoordinateParameters[0] + (u32)activeTextureCoordinates[textureCoordinateWordIndex + 2],
                textureDescriptor->textureWidthExponent);
            drawWorkspace.triangleTextureCoordinateTriples[4] = (s32)Arm9_Lsl(
                (u32)textureCoordinateParameters[1] + (u32)activeTextureCoordinates[textureCoordinateWordIndex + 3],
                textureDescriptor->textureHeightExponent);
            drawWorkspace.triangleTextureCoordinateTriples[6] = (s32)Arm9_Lsl(
                (u32)textureCoordinateParameters[0] + (u32)activeTextureCoordinates[textureCoordinateWordIndex + 4],
                textureDescriptor->textureWidthExponent);
            drawWorkspace.triangleTextureCoordinateTriples[7] = (s32)Arm9_Lsl(
                (u32)textureCoordinateParameters[1] + (u32)activeTextureCoordinates[textureCoordinateWordIndex + 5],
                textureDescriptor->textureHeightExponent);
            drawWorkspace.triangleLinearTransform[0] = drawParameters->transformMatrix[0]; drawWorkspace.triangleLinearTransform[1] = drawParameters->transformMatrix[1]; drawWorkspace.triangleLinearTransform[2] = drawParameters->transformMatrix[2];
            drawWorkspace.triangleLinearTransform[3] = drawParameters->transformMatrix[4]; drawWorkspace.triangleLinearTransform[4] = drawParameters->transformMatrix[5]; drawWorkspace.triangleLinearTransform[5] = drawParameters->transformMatrix[6];
            drawWorkspace.triangleLinearTransform[6] = drawParameters->transformMatrix[8]; drawWorkspace.triangleLinearTransform[7] = drawParameters->transformMatrix[9]; drawWorkspace.triangleLinearTransform[8] = drawParameters->transformMatrix[10];
            drawWorkspace.triangleTranslation[0] = drawParameters->transformMatrix[12]; drawWorkspace.triangleTranslation[1] = drawParameters->transformMatrix[13]; drawWorkspace.triangleTranslation[2] = drawParameters->transformMatrix[14];
            drawWorkspace.material.polygonAlpha = activeVertexColors[vertexReferenceIndex][3];
            if (drawWorkspace.material.polygonAlpha > 1) {
                if (drawParameters->useFixedMeshTranslationZ) drawWorkspace.triangleTranslation[2] = 0x14000;
                Graphics_QueueMapRelativeTexturedTriangle(&drawWorkspace.material, drawWorkspace.triangleLinearTransform, drawWorkspace.triangleTranslation, drawWorkspace.triangleVertexCoordinates,
                    (u16)(activeVertexColors[vertexReferenceIndex][0] | (activeVertexColors[vertexReferenceIndex][1] << 5) | (activeVertexColors[vertexReferenceIndex][2] << 10)),
                    drawWorkspace.triangleTextureCoordinateTriples, polygonId, drawParameters->drawSortDepthBias);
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
            drawWorkspace.quadTextureCoordinateTriples[0] = (s32)Arm9_Lsl(
                (u32)textureCoordinateParameters[0] + (u32)activeTextureCoordinates[textureCoordinateWordIndex],
                textureDescriptor->textureWidthExponent);
            drawWorkspace.quadTextureCoordinateTriples[1] = (s32)Arm9_Lsl(
                (u32)textureCoordinateParameters[1] + (u32)activeTextureCoordinates[textureCoordinateWordIndex + 1],
                textureDescriptor->textureHeightExponent);
            drawWorkspace.quadTextureCoordinateTriples[3] = (s32)Arm9_Lsl(
                (u32)textureCoordinateParameters[0] + (u32)activeTextureCoordinates[textureCoordinateWordIndex + 2],
                textureDescriptor->textureWidthExponent);
            drawWorkspace.quadTextureCoordinateTriples[4] = (s32)Arm9_Lsl(
                (u32)textureCoordinateParameters[1] + (u32)activeTextureCoordinates[textureCoordinateWordIndex + 3],
                textureDescriptor->textureHeightExponent);
            drawWorkspace.quadTextureCoordinateTriples[6] = (s32)Arm9_Lsl(
                (u32)textureCoordinateParameters[0] + (u32)activeTextureCoordinates[textureCoordinateWordIndex + 4],
                textureDescriptor->textureWidthExponent);
            drawWorkspace.quadTextureCoordinateTriples[7] = (s32)Arm9_Lsl(
                (u32)textureCoordinateParameters[1] + (u32)activeTextureCoordinates[textureCoordinateWordIndex + 5],
                textureDescriptor->textureHeightExponent);
            drawWorkspace.quadTextureCoordinateTriples[9] = (s32)Arm9_Lsl(
                (u32)textureCoordinateParameters[0] + (u32)activeTextureCoordinates[textureCoordinateWordIndex + 6],
                textureDescriptor->textureWidthExponent);
            drawWorkspace.quadTextureCoordinateTriples[10] = (s32)Arm9_Lsl(
                (u32)textureCoordinateParameters[1] + (u32)activeTextureCoordinates[textureCoordinateWordIndex + 7],
                textureDescriptor->textureHeightExponent);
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
            drawWorkspace.material.polygonAlpha = activeVertexColors[vertexReferenceIndex][3];
            if (drawWorkspace.material.polygonAlpha > 1) {
                if (drawParameters->useFixedMeshTranslationZ) drawWorkspace.quadTransformMatrix[14] = 0x14000;
                Graphics_QueueTexturedFourVertexPrimitive(&drawWorkspace.material, drawWorkspace.quadTransformMatrix, drawWorkspace.quadVertexCoordinates,
                    (u16)(activeVertexColors[vertexReferenceIndex][0] | (activeVertexColors[vertexReferenceIndex][1] << 5) | (activeVertexColors[vertexReferenceIndex][2] << 10)),
                    drawWorkspace.quadTextureCoordinateTriples, polygonId, drawParameters->drawSortDepthBias, 0, 0, 0, 0, 1);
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
                drawWorkspace.material.polygonAlpha = t;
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
                drawWorkspace.material.polygonAlpha = sum;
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
