#include "types.h"
#pragma opt_lifetimes off
#pragma opt_common_subs off
#pragma opt_strength_reduction off
#pragma opt_loop_invariants off
typedef struct { s32 x, y, z, w; } Vt;
typedef struct { u32 a, b; u8 c8, c9, c10, pad; } E12;
typedef struct {
    u32 f0; u8 f4; u8 p5[3]; u32 f8, fc, f10;
    s32 f14, f18, f1c, f20, f24, f28, f2c, f30;
} S;
typedef struct {
    u8 p0[0x10]; u16 h10, h12, h14, h16, h18, h1a, h1c, h1e;
    Vt *f20; u8 p1[0x170 - 0x24]; u16 *f170; u8 p2[0x188 - 0x174]; u8 *f188;
    s32 a : 1; s32 b : 1; s32 c : 1; s32 d : 1;
} O;
typedef struct {
    u32 m[16];
    u8 c40[8];
    s32 pr[4][2];
    E12 e[12];
    u8 t[4];
    u8 d[4];
    u32 col[4];
    u32 q[4][4];
    u8 p1[0x164 - 0x150];
    s8 f164[4]; u8 f168[4]; u8 f16c[4];
    u8 p2[0x178 - 0x170];
    u32 g[4][2];
    u8 p3[0x1a8 - 0x198];
    u32 f1a8, f1ac;
    u8 f1b0;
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
    u32 tmp[2];
    s32 v60[12];
    s16 h90[12];
    s32 va8[3];
    s32 vb4[9];
    s16 hd8[9];
    s32 mec[16];
    s32 m12c[9];
    S s;
} W;
extern G data_02128b8c;
extern u8 *RenderScratch_GetBuffer(u32);
extern s32 Efx_PrepareInterpolatedMeshAttributes(O *, I *);
extern s32 Efx_PrepareUnblendedMeshAttributes(O *, I *);
extern u8 Graphics_AdvancePolygonId(void);
extern void Color_ModulateRgbaArray(void *, void *, void *, s32);
extern void Array_CopySwappedPairs32(void *, void *, s32);
extern void Efx_TransformScaledUTextureCoordinates(void *, void *, void *, s32);
extern void Efx_TransformAndSwapScaledUTextureCoordinates(void *, void *, void *, s32);
extern void Efx_ScaleAndBiasTextureCoordinates(void *, void *, void *, s32);
extern void Graphics_QueueMapRelativeTexturedTriangle(S *, s32 *, s32 *, s16 *, u16, s32 *, u32, u32);
extern void Graphics_QueueTexturedFourVertexPrimitive(S *, s32 *, s16 *, u16, s32 *, u32, u32, u32, u32, u32, u32, u32);

static inline void setg(u32 a, u32 c, u32 b) { data_02128b8c.f0 = a; data_02128b8c.f8 = b; data_02128b8c.fc = c; }

static inline s32 fxm(s32 a, s32 b) { s64 t = (s64)a * b; return (s32)((t + 0x800) >> 12); }

s32 Efx_DrawTexturedMeshResource(O *meshResource, I *drawParameters, P *elementResource) {
    W drawWorkspace;
    s32 loopIndex;
    s32 vertexReferenceIndex;
    s32 textureCoordinateWordIndex;
    s32 *textureCoordinateParameters;
    s32 *activeTextureCoordinates;
    E12 *textureDescriptor;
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
    if (drawParameters->f1a8 != 0) {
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
    { u32 directionCount = meshResource->h16; u32 scratchByteCount = directionCount * 16; scratchByteCount += directionCount * 16; scratchByteCount += meshResource->h14 * 16; scratchByteCount += meshResource->h18 * 4; scratchByteCount += meshResource->h18 * 8; scratchByteCount += meshResource->h18 * 8; scratchByteCount += meshResource->h18 * 8; scratchBuffer = RenderScratch_GetBuffer(scratchByteCount); }
    baseVertexColors = (u8 (*)[4])(scratchBuffer + meshResource->h16 * 16 + meshResource->h16 * 16 + meshResource->h14 * 16);
    sourceTextureCoordinates = (s32 *)((u8 *)baseVertexColors + meshResource->h18 * 8);
    modulatedVertexColors = (u32 *)((u8 *)baseVertexColors + meshResource->h18 * 4);
    transformedTextureCoordinates = (s32 *)((u8 *)sourceTextureCoordinates + meshResource->h18 * 8);
    componentIndex = 0;
    goto cond;
body:
    polygonId = 0x20;
    if (drawParameters->f1b8_0) polygonId = Graphics_AdvancePolygonId();
    textureDescriptor = &drawParameters->e[componentIndex];
    textureCoordinateParameters = drawParameters->pr[componentIndex];
    setg(drawParameters->d[componentIndex], drawParameters->g[componentIndex][1], drawParameters->g[componentIndex][0]);
    drawWorkspace.s.f0 = 0;
    drawWorkspace.s.f4 = 0x1f;
    drawWorkspace.s.fc = textureDescriptor->c8;
    drawWorkspace.s.f10 = 0;
    drawWorkspace.s.f14 = textureDescriptor->c9 - 3;
    drawWorkspace.s.f18 = textureDescriptor->c10 - 3;
    { s32 componentRecordOffset = componentIndex * 0xd8; E *textureModeRecords = (E *)((u8 *)elementResource + 0x204); if (((E *)((u8 *)textureModeRecords + componentRecordOffset))->t == 0) drawWorkspace.s.f1c = 3; else if (((E *)((u8 *)textureModeRecords + componentRecordOffset))->t == 1) drawWorkspace.s.f1c = 2; else if (((E *)((u8 *)textureModeRecords + componentRecordOffset))->t == 4) drawWorkspace.s.f1c = 1; else if (((E *)((u8 *)textureModeRecords + componentRecordOffset))->t == 5) drawWorkspace.s.f1c = 0; }
    drawWorkspace.s.f20 = 0;
    drawWorkspace.s.f24 = 0;
    drawWorkspace.s.f28 = textureDescriptor->a;
    drawWorkspace.s.f2c = textureDescriptor->c8;
    drawWorkspace.s.f30 = textureDescriptor->b;
    if (drawParameters->f164[componentIndex] == 0) {
        if (drawParameters->f168[componentIndex]) {
            Color_ModulateRgbaArray(drawParameters->c40, &drawParameters->col[componentIndex], modulatedVertexColors, 1);
            loopIndex = 1;
            goto cc;
        bc: modulatedVertexColors[loopIndex] = modulatedVertexColors[0]; loopIndex++;
        cc: if (loopIndex < meshResource->h18) goto bc;
            activeVertexColors = (u8 (*)[4])modulatedVertexColors;
        } else {
            u32 *componentColorMultiplier = &drawParameters->col[componentIndex];
            if (*componentColorMultiplier == 0x10101010) {
                activeVertexColors = baseVertexColors;
            } else {
                Color_ModulateRgbaArray(baseVertexColors, componentColorMultiplier, modulatedVertexColors, meshResource->h18);
                activeVertexColors = (u8 (*)[4])modulatedVertexColors;
            }
        }
    }
    activeTextureCoordinates = sourceTextureCoordinates;
    switch (drawParameters->f16c[componentIndex]) {
    case 0:
        break;
    case 1:
        Array_CopySwappedPairs32(activeTextureCoordinates, transformedTextureCoordinates, meshResource->h1a);
        activeTextureCoordinates = transformedTextureCoordinates;
        break;
    case 2:
        Efx_TransformScaledUTextureCoordinates(activeTextureCoordinates, transformedTextureCoordinates, drawParameters->q[componentIndex], meshResource->h1a);
        activeTextureCoordinates = transformedTextureCoordinates;
        break;
    case 3:
        Efx_TransformAndSwapScaledUTextureCoordinates(activeTextureCoordinates, transformedTextureCoordinates, drawParameters->q[componentIndex], meshResource->h1a);
        activeTextureCoordinates = transformedTextureCoordinates;
        break;
    }
    if (drawParameters->f1b1_7) {
        if (activeTextureCoordinates == sourceTextureCoordinates) {
            Efx_ScaleAndBiasTextureCoordinates(activeTextureCoordinates, transformedTextureCoordinates, textureCoordinateParameters, meshResource->h1a);
            activeTextureCoordinates = transformedTextureCoordinates;
        } else {
            Efx_ScaleAndBiasTextureCoordinates(activeTextureCoordinates, activeTextureCoordinates, textureCoordinateParameters, meshResource->h1a);
        }
        textureCoordinateParameters[0] = 0x800;
        textureCoordinateParameters[1] = 0x800;
    } else if (drawParameters->f1b2_0) {
        drawWorkspace.tmp[0] = drawParameters->f1ac;
        drawWorkspace.tmp[1] = drawParameters->f1ac;
        if (activeTextureCoordinates == sourceTextureCoordinates) {
            Efx_ScaleAndBiasTextureCoordinates(activeTextureCoordinates, transformedTextureCoordinates, drawWorkspace.tmp, meshResource->h1a);
            activeTextureCoordinates = transformedTextureCoordinates;
        } else {
            Efx_ScaleAndBiasTextureCoordinates(activeTextureCoordinates, activeTextureCoordinates, drawWorkspace.tmp, meshResource->h1a);
        }
        textureCoordinateParameters[0] += 0x800;
        textureCoordinateParameters[1] += 0x800;
    }
    { u8 *componentDrawTypeAddress = drawParameters->t; componentDrawTypeAddress += componentIndex; t = *componentDrawTypeAddress; }
    if (t == 5) {
        if (data_02128b8c.f0 != 0) {
            loopIndex = 0;
            vertexReferenceIndex = loopIndex;
            goto ca1;
        ba1: vertexReferenceIndex += 3; loopIndex++;
        ca1: if (loopIndex < ((volatile O *)meshResource)->h10) goto ba1;
            loopIndex = 0;
            goto ca2;
        ba2: vertexReferenceIndex += 4; loopIndex++;
        ca2: if (loopIndex < ((volatile O *)meshResource)->h12) goto ba2;
        } else {
            loopIndex = 0;
            vertexReferenceIndex = loopIndex;
            goto cb1;
        bb1: vertexReferenceIndex += 3; loopIndex++;
        cb1: if (loopIndex < ((volatile O *)meshResource)->h10) goto bb1;
            loopIndex = 0;
            goto cb2;
        bb2: vertexReferenceIndex += 4; loopIndex++;
        cb2: if (loopIndex < ((volatile O *)meshResource)->h12) goto bb2;
        }
    } else if (t == 1) {
        sum = (s32)meshResource->f188;
        if (data_02128b8c.f0 != 0) {
            loopIndex = 0;
            vertexReferenceIndex = 0;
            textureCoordinateWordIndex = 0;
            goto cd1;
        bd1: sum++; vertexReferenceIndex += 3; textureCoordinateWordIndex += 6; loopIndex++;
        cd1: if (loopIndex < ((volatile O *)meshResource)->h10) goto bd1;
            loopIndex = 0;
            goto cd2;
        bd2: sum++; vertexReferenceIndex += 4; textureCoordinateWordIndex += 8; loopIndex++;
        cd2: if (loopIndex < ((volatile O *)meshResource)->h12) goto bd2;
        } else {
            loopIndex = 0;
            vertexReferenceIndex = 0;
            textureCoordinateWordIndex = 0;
            goto cc1;
        bc1: sum++; vertexReferenceIndex += 3; textureCoordinateWordIndex += 6; loopIndex++;
        cc1: if (loopIndex < ((volatile O *)meshResource)->h10) goto bc1;
            loopIndex = 0;
            goto cc2;
        bc2: sum++; vertexReferenceIndex += 4; textureCoordinateWordIndex += 8; loopIndex++;
        cc2: if (loopIndex < ((volatile O *)meshResource)->h12) goto bc2;
        }
    } else {
        textureCoordinateParameters[0] = fxm(textureCoordinateParameters[0], 0x29);
        textureCoordinateParameters[1] = fxm(textureCoordinateParameters[1], 0x29);
        loopIndex = 0;
        if (data_02128b8c.f0 != 0) {
            vertexReferenceIndex = loopIndex;
            textureCoordinateWordIndex = loopIndex;
            goto ct;
        bt:
            drawWorkspace.hd8[0] = meshResource->f20[meshResource->f170[vertexReferenceIndex]].x;
            drawWorkspace.hd8[1] = meshResource->f20[meshResource->f170[vertexReferenceIndex]].y;
            drawWorkspace.hd8[2] = meshResource->f20[meshResource->f170[vertexReferenceIndex]].z;
            drawWorkspace.hd8[3] = meshResource->f20[meshResource->f170[vertexReferenceIndex + 1]].x;
            drawWorkspace.hd8[4] = meshResource->f20[meshResource->f170[vertexReferenceIndex + 1]].y;
            drawWorkspace.hd8[5] = meshResource->f20[meshResource->f170[vertexReferenceIndex + 1]].z;
            drawWorkspace.hd8[6] = meshResource->f20[meshResource->f170[vertexReferenceIndex + 2]].x;
            drawWorkspace.hd8[7] = meshResource->f20[meshResource->f170[vertexReferenceIndex + 2]].y;
            drawWorkspace.hd8[8] = meshResource->f20[meshResource->f170[vertexReferenceIndex + 2]].z;
            /* Counts may be >=32; mwcc emits ARM register LSL, zero for counts32..255. */
            drawWorkspace.vb4[0] = (textureCoordinateParameters[0] + activeTextureCoordinates[textureCoordinateWordIndex]) << textureDescriptor->c9;
            drawWorkspace.vb4[1] = (textureCoordinateParameters[1] + activeTextureCoordinates[textureCoordinateWordIndex + 1]) << textureDescriptor->c10;
            drawWorkspace.vb4[3] = (textureCoordinateParameters[0] + activeTextureCoordinates[textureCoordinateWordIndex + 2]) << textureDescriptor->c9;
            drawWorkspace.vb4[4] = (textureCoordinateParameters[1] + activeTextureCoordinates[textureCoordinateWordIndex + 3]) << textureDescriptor->c10;
            drawWorkspace.vb4[6] = (textureCoordinateParameters[0] + activeTextureCoordinates[textureCoordinateWordIndex + 4]) << textureDescriptor->c9;
            drawWorkspace.vb4[7] = (textureCoordinateParameters[1] + activeTextureCoordinates[textureCoordinateWordIndex + 5]) << textureDescriptor->c10;
            drawWorkspace.m12c[0] = drawParameters->m[0]; drawWorkspace.m12c[1] = drawParameters->m[1]; drawWorkspace.m12c[2] = drawParameters->m[2];
            drawWorkspace.m12c[3] = drawParameters->m[4]; drawWorkspace.m12c[4] = drawParameters->m[5]; drawWorkspace.m12c[5] = drawParameters->m[6];
            drawWorkspace.m12c[6] = drawParameters->m[8]; drawWorkspace.m12c[7] = drawParameters->m[9]; drawWorkspace.m12c[8] = drawParameters->m[10];
            drawWorkspace.va8[0] = drawParameters->m[12]; drawWorkspace.va8[1] = drawParameters->m[13]; drawWorkspace.va8[2] = drawParameters->m[14];
            drawWorkspace.s.f4 = activeVertexColors[vertexReferenceIndex][3];
            if (drawWorkspace.s.f4 > 1) {
                if (drawParameters->f1b8_1) drawWorkspace.va8[2] = 0x14000;
                Graphics_QueueMapRelativeTexturedTriangle(&drawWorkspace.s, drawWorkspace.m12c, drawWorkspace.va8, drawWorkspace.hd8,
                    (u16)(activeVertexColors[vertexReferenceIndex][0] | (activeVertexColors[vertexReferenceIndex][1] << 5) | (activeVertexColors[vertexReferenceIndex][2] << 10)),
                    drawWorkspace.vb4, polygonId, drawParameters->f1b4);
            }
            vertexReferenceIndex += 3;
            textureCoordinateWordIndex += 6;
            loopIndex++;
        ct:
            if (loopIndex < meshResource->h10) goto bt;
            loopIndex = 0;
            goto cq;
        bq:
            drawWorkspace.h90[0] = meshResource->f20[meshResource->f170[vertexReferenceIndex]].x;
            drawWorkspace.h90[1] = meshResource->f20[meshResource->f170[vertexReferenceIndex]].y;
            drawWorkspace.h90[2] = meshResource->f20[meshResource->f170[vertexReferenceIndex]].z;
            drawWorkspace.h90[3] = meshResource->f20[meshResource->f170[vertexReferenceIndex + 1]].x;
            drawWorkspace.h90[4] = meshResource->f20[meshResource->f170[vertexReferenceIndex + 1]].y;
            drawWorkspace.h90[5] = meshResource->f20[meshResource->f170[vertexReferenceIndex + 1]].z;
            drawWorkspace.h90[6] = meshResource->f20[meshResource->f170[vertexReferenceIndex + 2]].x;
            drawWorkspace.h90[7] = meshResource->f20[meshResource->f170[vertexReferenceIndex + 2]].y;
            drawWorkspace.h90[8] = meshResource->f20[meshResource->f170[vertexReferenceIndex + 2]].z;
            { s32 fourthVertexReferenceIndex = vertexReferenceIndex + 3;
            drawWorkspace.h90[9] = meshResource->f20[meshResource->f170[fourthVertexReferenceIndex]].x;
            drawWorkspace.h90[10] = meshResource->f20[meshResource->f170[fourthVertexReferenceIndex]].y;
            drawWorkspace.h90[11] = meshResource->f20[meshResource->f170[fourthVertexReferenceIndex]].z; }
            drawWorkspace.v60[0] = (textureCoordinateParameters[0] + activeTextureCoordinates[textureCoordinateWordIndex]) << textureDescriptor->c9;
            drawWorkspace.v60[1] = (textureCoordinateParameters[1] + activeTextureCoordinates[textureCoordinateWordIndex + 1]) << textureDescriptor->c10;
            drawWorkspace.v60[3] = (textureCoordinateParameters[0] + activeTextureCoordinates[textureCoordinateWordIndex + 2]) << textureDescriptor->c9;
            drawWorkspace.v60[4] = (textureCoordinateParameters[1] + activeTextureCoordinates[textureCoordinateWordIndex + 3]) << textureDescriptor->c10;
            drawWorkspace.v60[6] = (textureCoordinateParameters[0] + activeTextureCoordinates[textureCoordinateWordIndex + 4]) << textureDescriptor->c9;
            drawWorkspace.v60[7] = (textureCoordinateParameters[1] + activeTextureCoordinates[textureCoordinateWordIndex + 5]) << textureDescriptor->c10;
            drawWorkspace.v60[9] = (textureCoordinateParameters[0] + activeTextureCoordinates[textureCoordinateWordIndex + 6]) << textureDescriptor->c9;
            drawWorkspace.v60[10] = (textureCoordinateParameters[1] + activeTextureCoordinates[textureCoordinateWordIndex + 7]) << textureDescriptor->c10;
            drawWorkspace.mec[0] = drawParameters->m[0];
            drawWorkspace.mec[1] = drawParameters->m[1];
            drawWorkspace.mec[2] = drawParameters->m[2];
            drawWorkspace.mec[3] = 0;
            drawWorkspace.mec[4] = drawParameters->m[4];
            drawWorkspace.mec[5] = drawParameters->m[5];
            drawWorkspace.mec[6] = drawParameters->m[6];
            drawWorkspace.mec[7] = 0;
            drawWorkspace.mec[8] = drawParameters->m[8];
            drawWorkspace.mec[9] = drawParameters->m[9];
            drawWorkspace.mec[10] = drawParameters->m[10];
            drawWorkspace.mec[11] = 0;
            drawWorkspace.mec[12] = drawParameters->m[12];
            drawWorkspace.mec[13] = drawParameters->m[13];
            drawWorkspace.mec[14] = drawParameters->m[14];
            drawWorkspace.mec[15] = 0x1000;
            drawWorkspace.s.f4 = activeVertexColors[vertexReferenceIndex][3];
            if (drawWorkspace.s.f4 > 1) {
                if (drawParameters->f1b8_1) drawWorkspace.mec[14] = 0x14000;
                Graphics_QueueTexturedFourVertexPrimitive(&drawWorkspace.s, drawWorkspace.mec, drawWorkspace.h90,
                    (u16)(activeVertexColors[vertexReferenceIndex][0] | (activeVertexColors[vertexReferenceIndex][1] << 5) | (activeVertexColors[vertexReferenceIndex][2] << 10)),
                    drawWorkspace.v60, polygonId, drawParameters->f1b4, 0, 0, 0, 0, 1);
            }
            vertexReferenceIndex += 4;
            textureCoordinateWordIndex += 8;
            loopIndex++;
        cq:
            if (loopIndex < meshResource->h12) goto bq;
        } else {
            vertexReferenceIndex = loopIndex;
            textureCoordinateWordIndex = loopIndex;
            goto cs3;
        bs3:
            t = activeVertexColors[vertexReferenceIndex][3];
            sum = activeVertexColors[vertexReferenceIndex + 2][3] + (t + activeVertexColors[vertexReferenceIndex + 1][3]);
            if (sum / 3 != 0) {
                drawWorkspace.s.f4 = t;
                drawWorkspace.m12c[0] = drawParameters->m[0]; drawWorkspace.m12c[1] = drawParameters->m[1]; drawWorkspace.m12c[2] = drawParameters->m[2];
                drawWorkspace.m12c[3] = drawParameters->m[4]; drawWorkspace.m12c[4] = drawParameters->m[5]; drawWorkspace.m12c[5] = drawParameters->m[6];
                drawWorkspace.m12c[6] = drawParameters->m[8]; drawWorkspace.m12c[7] = drawParameters->m[9]; drawWorkspace.m12c[8] = drawParameters->m[10];
            }
            vertexReferenceIndex += 3;
            textureCoordinateWordIndex += 6;
            loopIndex++;
        cs3:
            if (loopIndex < meshResource->h10) goto bs3;
            loopIndex = 0;
            goto cs4;
        bs4:
            sum = activeVertexColors[vertexReferenceIndex][3] + activeVertexColors[vertexReferenceIndex + 1][3] + activeVertexColors[vertexReferenceIndex + 2][3] + activeVertexColors[vertexReferenceIndex + 3][3];
            sum >>= 2;
            if (sum != 0) {
                drawWorkspace.m12c[0] = drawParameters->m[0]; drawWorkspace.m12c[1] = drawParameters->m[1]; drawWorkspace.m12c[2] = drawParameters->m[2];
                drawWorkspace.m12c[3] = drawParameters->m[4]; drawWorkspace.m12c[4] = drawParameters->m[5]; drawWorkspace.m12c[5] = drawParameters->m[6];
                drawWorkspace.m12c[6] = drawParameters->m[8]; drawWorkspace.m12c[7] = drawParameters->m[9]; drawWorkspace.m12c[8] = drawParameters->m[10];
                drawWorkspace.s.f4 = sum;
            }
            vertexReferenceIndex += 4;
            textureCoordinateWordIndex += 8;
            loopIndex++;
        cs4:
            if (loopIndex < meshResource->h12) goto bs4;
        }
    }
    componentIndex++;
cond:
    if (componentIndex < drawParameters->f1b0) goto body;
    return 1;
}
