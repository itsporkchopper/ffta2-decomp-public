#include "types.h"

extern void Map_BuildLayerRenderState(void *, void *);
extern void Map_ConfigureTextureImageParameters(void *, void *, s32);
extern void Map_SetGeometryPaletteSource(void *, void *, u32);
extern void Map_SubmitLayerQuad(void *, void *, void *, void *, void *);
extern BOOL Map_IntersectsViewportRectangle(void *, void *);

typedef struct { s16 left, top, right, bottom; } Rect;
typedef struct { u8 p[12]; } E12;
typedef struct { u8 hdr[0x10]; E12 e[1]; } TB;
typedef struct { u8 hdr[0x10]; u32 e[1]; } TC;
typedef struct { u8 alpha; u8 p1[3]; u32 polygonId, polygonMode, polygonMiscFlags; } Opt;
typedef struct { s32 f0; u8 p4[0xc]; s32 f10; u8 p14[0x1c]; u32 f30; } P;
typedef struct { s16 x, y, z; } T6;
typedef struct { s32 x, y, z; } T12;
typedef struct { T6 vertexPositions[4]; u16 vertexColors[4]; T12 textureCoordinates[4]; } MapLayerQuadVertexData;
typedef struct { u8 p0[0x24]; u8 translationXY[8]; s32 translationZ; u16 packedVertexColor; u16 f32; } MapLayerQuadRenderStateView;
typedef struct { s16 a, b; u8 p[2]; s16 c, d; s16 e; } Q;
typedef struct {
    s16 c0, c2, c4;
    struct { s16 x, y, p, q, r, s; } pt[4];
} Dummy;

typedef struct {
    s16 f0, f2, f4;
    s16 f6, f8;
    u8 pad[0x18 - 0xa];
    s16 f18, f1a;
    u8 pad2[0x32 - 0x1c];
    u8 f32, f33, f34, f35, f36, f37;
    u16 f38_0 : 1;
    u16 f38_1 : 8;
    u16 pad3a;
} Ent;

typedef struct {
    u8 pad0[0x10];
    s32 f10;
    u16 f14;
    u16 f16;
    u8 pad18[0x2c - 0x18];
    u8 f2c;
    u8 pad2d;
    u16 cnt[(0xa8 - 0x2e) / 2];
    s32 flag : 1;
    s32 pada8 : 31;
    u32 fac;
    u32 pad_b0;
    u32 fb4;
    u8 padb8[0xc0 - 0xb8];
    u16 fc0;
    u8 padc2[4];
    u8 fc6[10];
    u8 *fd0;
    u8 padd4[4];
    u8 *fd8;
    u8 *fdc;
} O;

s32 Map_DrawLayerQuadsIndividually(O *layer)
{
    MapLayerQuadVertexData quadVertexData;
    P texturedDrawState;
    MapLayerQuadRenderStateView layerRenderState;
    Opt quadSubmissionOptions;
    Rect quadBounds;
    TB *textureTable;
    TC *paletteTable;
    u8 *quadTableData;
    u16 *g;
    Ent *quadRecord;
    s16 vertexZ;
    u16 packedVertexColor;
    s32 quadIndexInGroup, maximumVisibleTranslationZ;
    s32 vertexIndex;
    T12 *textureCoordinate;
    T6 *vertexPosition;
    T12 *sourceVertexData;
    Opt *submissionOptions;
    P *drawState;
    s32 quadGroupIndex;

    quadTableData = layer->fd0;
    textureTable = (TB *)layer->fd8;
    paletteTable = (TC *)layer->fdc;
    maximumVisibleTranslationZ = 0;
    if (quadTableData == 0 || textureTable == 0 || paletteTable == 0) return 0;
    submissionOptions = &quadSubmissionOptions;
    drawState = &texturedDrawState;
    quadSubmissionOptions.alpha = 0x1f;
    quadSubmissionOptions.polygonId = 1;
    quadSubmissionOptions.polygonMode = layer->fac;
    quadSubmissionOptions.polygonMiscFlags = layer->flag ? 0x8000 : 0;
    Map_BuildLayerRenderState(&layerRenderState, layer);
    quadGroupIndex = 0;
    *(u32 *)((u8 *)&texturedDrawState + 0x10) = 1;
    *(u32 *)((u8 *)&texturedDrawState + 0x1c) = quadGroupIndex;
    *(u32 *)((u8 *)&texturedDrawState + 0x20) = quadGroupIndex;
    texturedDrawState.f0 = layer->fac;
    packedVertexColor = layerRenderState.packedVertexColor;
    quadRecord = (Ent *)(quadTableData + 0xc + layer->f16 * 0x3c);
    goto outer_cond;
outer_body:
    Map_ConfigureTextureImageParameters(drawState, &textureTable->e[quadRecord->f32], *(s32 *)((u8 *)layer + 0xb4));
    Map_SetGeometryPaletteSource(drawState, &paletteTable->e[quadRecord->f33], layer->fc0);
    quadIndexInGroup = 0;
    goto inner_cond;
inner_body:
    {
        BOOL quadVisible;
        u8 visibilityBitIndex = quadRecord->f36;
        if (layer->fc6[visibilityBitIndex / 8] & (1 << (visibilityBitIndex % 8))) {
            quadVisible = 0;
            goto done;
        }
        if (layer->f14 != 0 || layer->f10 < 0x1000) {
            quadVisible = 1;
            goto done;
        }
        quadBounds.left = quadRecord->f0;
        quadBounds.top = quadRecord->f2;
        quadBounds.right = quadRecord->f18;
        quadBounds.bottom = quadRecord->f1a;
        if (layer->f14 != 0) goto one;
        if (Map_IntersectsViewportRectangle(layer, &quadBounds) == 0) {
            quadVisible = 0;
            goto done;
        }
    one:
        quadVisible = 1;
    done:
        if (quadVisible) {
            s32 quadTranslationZ;
            sourceVertexData = (T12 *)quadRecord;
            vertexPosition = quadVertexData.vertexPositions;
            textureCoordinate = quadVertexData.textureCoordinates;
            quadSubmissionOptions.alpha = quadRecord->f34;
            switch (quadRecord->f35) {
            case 0: vertexZ = quadRecord->f4 + 0x68; break;
            case 1: vertexZ = quadRecord->f4 + 0x48; break;
            case 2: vertexZ = 0x890; break;
            case 3: vertexZ = 0x20; break;
            }
            vertexIndex = 0;
            goto mcond;
        mbody:
            ((u16 *)((u8 *)&quadVertexData + 0x18))[vertexIndex] = packedVertexColor;
            textureCoordinate->x = ((s16 *)sourceVertexData)[3] * 4096;
            textureCoordinate->y = ((s16 *)sourceVertexData)[4] * 4096;
            textureCoordinate->z = 0x1000;
            vertexPosition->x = ((s16 *)sourceVertexData)[0];
            vertexPosition->y = ((s16 *)sourceVertexData)[1];
            vertexPosition->z = vertexZ;
            vertexIndex++;
            textureCoordinate++;
            vertexPosition++;
            sourceVertexData++;
        mcond:
            if (vertexIndex < 4) goto mbody;
            quadTranslationZ = quadRecord->f37;
            layerRenderState.translationZ = quadTranslationZ;
            if (quadTranslationZ > maximumVisibleTranslationZ) maximumVisibleTranslationZ = quadTranslationZ;
            submissionOptions->polygonId = (quadRecord->f38_1 % 4) + 1;
            Map_SubmitLayerQuad(&quadVertexData, &texturedDrawState, &layerRenderState, layerRenderState.translationXY, submissionOptions);
        }
    }
    quadIndexInGroup++;
    quadRecord++;
inner_cond:
    if (quadIndexInGroup < layer->cnt[quadGroupIndex]) goto inner_body;
    quadGroupIndex++;
outer_cond:
    if (quadGroupIndex < layer->f2c) goto outer_body;
    return maximumVisibleTranslationZ;
}
