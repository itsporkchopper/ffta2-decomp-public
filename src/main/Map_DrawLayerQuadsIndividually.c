#include "types.h"

extern void Map_BuildLayerRenderState(void *, void *);
extern void Map_ConfigureTextureImageParameters(void *, void *, s32);
extern void Map_SetGeometryPaletteSource(void *, void *, u32);
extern void Map_SubmitLayerQuad(void *, void *, void *, void *, void *);
extern BOOL Map_IntersectsViewportRectangle(void *, void *);

typedef struct { s16 left, top, right, bottom; } MapIndividualQuadBounds;
typedef struct { u8 p[12]; } MapIndividualQuadTextureEntryView;
typedef struct { u8 hdr[0x10]; MapIndividualQuadTextureEntryView textureEntries[1]; } MapIndividualQuadTextureTableView;
typedef struct { u8 hdr[0x10]; u32 paletteEntries[1]; } MapIndividualQuadPaletteTableView;
typedef struct { u8 alpha; u8 p1[3]; u32 polygonId, polygonMode, polygonMiscFlags; } MapIndividualQuadSubmissionOptions;
typedef struct { s32 polygonMode; u8 p4[0xc]; s32 f10; u8 p14[0x1c]; u32 paletteAddress; } MapIndividualQuadMaterialView;
typedef struct { s16 x, y, z; } MapIndividualQuadVertexPosition;
typedef struct { s32 x, y, z; } MapIndividualQuadWordVectorCarrier;
typedef struct { MapIndividualQuadVertexPosition vertexPositions[4]; u16 vertexColors[4]; MapIndividualQuadWordVectorCarrier textureCoordinates[4]; } MapLayerQuadVertexData;
typedef struct { u8 p0[0x24]; u8 translationXY[8]; s32 translationZ; u16 packedVertexColor; u16 f32; } MapLayerQuadRenderStateView;
typedef struct { s16 a, b; u8 p[2]; s16 c, d; s16 e; } Q;
typedef struct {
    s16 c0, c2, c4;
    struct { s16 x, y, p, q, r, s; } pt[4];
} Dummy;

typedef struct {
    s16 vertex0X, vertex0Y, baseVertexZ;
    s16 vertex0TextureU, vertex0TextureV;
    u8 pad[0x18 - 0xa];
    s16 vertex2X, vertex2Y;
    u8 pad2[0x32 - 0x1c];
    u8 textureIndex, paletteIndex, alpha, vertexZMode, visibilityBitIndex, translationZ;
    u16 useIndividualDrawing : 1;
    u16 polygonIdSelector : 8;
    u16 cachedVertexZ;
} MapIndividualQuadRecordView;

typedef struct {
    u8 pad0[0x10];
    s32 viewScaleFx12;
    u16 viewAngle;
    u16 batchedQuadCount;
    u8 pad18[0x2c - 0x18];
    u8 paletteGroupCount;
    u8 pad2d;
    u16 cnt[(0xa8 - 0x2e) / 2];
    s32 fogEnabled : 1;
    s32 pada8 : 31;
    u32 polygonMode;
    u32 pad_b0;
    u32 textureAddressBase;
    u8 padb8[0xc0 - 0xb8];
    u16 paletteAddressBase;
    u8 padc2[4];
    u8 quadVisibilityBitAccessView[10];
    u8 *quadSection;
    u8 padd4[4];
    u8 *textureSection;
    u8 *paletteSection;
} MapIndividualQuadLayerContextView;

s32 Map_DrawLayerQuadsIndividually(MapIndividualQuadLayerContextView *layer)
{
    MapLayerQuadVertexData quadVertexData;
    MapIndividualQuadMaterialView texturedDrawState;
    MapLayerQuadRenderStateView layerRenderState;
    MapIndividualQuadSubmissionOptions quadSubmissionOptions;
    MapIndividualQuadBounds quadBounds;
    MapIndividualQuadTextureTableView *textureTable;
    MapIndividualQuadPaletteTableView *paletteTable;
    u8 *quadTableData;
    u16 *g;
    MapIndividualQuadRecordView *quadRecord;
    s16 vertexZ;
    u16 packedVertexColor;
    s32 quadIndexInGroup, maximumVisibleTranslationZ;
    s32 vertexIndex;
    MapIndividualQuadWordVectorCarrier *textureCoordinate;
    MapIndividualQuadVertexPosition *vertexPosition;
    MapIndividualQuadWordVectorCarrier *sourceVertexData;
    MapIndividualQuadSubmissionOptions *submissionOptions;
    MapIndividualQuadMaterialView *drawState;
    s32 quadGroupIndex;

    quadTableData = layer->quadSection;
    textureTable = (MapIndividualQuadTextureTableView *)layer->textureSection;
    paletteTable = (MapIndividualQuadPaletteTableView *)layer->paletteSection;
    maximumVisibleTranslationZ = 0;
    if (quadTableData == 0 || textureTable == 0 || paletteTable == 0) return 0;
    submissionOptions = &quadSubmissionOptions;
    drawState = &texturedDrawState;
    quadSubmissionOptions.alpha = 0x1f;
    quadSubmissionOptions.polygonId = 1;
    quadSubmissionOptions.polygonMode = layer->polygonMode;
    quadSubmissionOptions.polygonMiscFlags = layer->fogEnabled ? 0x8000 : 0;
    Map_BuildLayerRenderState(&layerRenderState, layer);
    quadGroupIndex = 0;
    *(u32 *)((u8 *)&texturedDrawState + 0x10) = 1;
    *(u32 *)((u8 *)&texturedDrawState + 0x1c) = quadGroupIndex;
    *(u32 *)((u8 *)&texturedDrawState + 0x20) = quadGroupIndex;
    texturedDrawState.polygonMode = layer->polygonMode;
    packedVertexColor = layerRenderState.packedVertexColor;
    quadRecord = (MapIndividualQuadRecordView *)(quadTableData + 0xc + layer->batchedQuadCount * 0x3c);
    goto outer_cond;
outer_body:
    Map_ConfigureTextureImageParameters(drawState, &textureTable->textureEntries[quadRecord->textureIndex], *(s32 *)((u8 *)layer + 0xb4));
    Map_SetGeometryPaletteSource(drawState, &paletteTable->paletteEntries[quadRecord->paletteIndex], layer->paletteAddressBase);
    quadIndexInGroup = 0;
    goto inner_cond;
inner_body:
    {
        BOOL quadVisible;
        u8 visibilityBitIndex = quadRecord->visibilityBitIndex;
        if (layer->quadVisibilityBitAccessView[visibilityBitIndex / 8] & (1 << (visibilityBitIndex % 8))) {
            quadVisible = 0;
            goto done;
        }
        if (layer->viewAngle != 0 || layer->viewScaleFx12 < 0x1000) {
            quadVisible = 1;
            goto done;
        }
        quadBounds.left = quadRecord->vertex0X;
        quadBounds.top = quadRecord->vertex0Y;
        quadBounds.right = quadRecord->vertex2X;
        quadBounds.bottom = quadRecord->vertex2Y;
        if (layer->viewAngle != 0) goto one;
        if (Map_IntersectsViewportRectangle(layer, &quadBounds) == 0) {
            quadVisible = 0;
            goto done;
        }
    one:
        quadVisible = 1;
    done:
        if (quadVisible) {
            s32 quadTranslationZ;
            sourceVertexData = (MapIndividualQuadWordVectorCarrier *)quadRecord;
            vertexPosition = quadVertexData.vertexPositions;
            textureCoordinate = quadVertexData.textureCoordinates;
            quadSubmissionOptions.alpha = quadRecord->alpha;
            switch (quadRecord->vertexZMode) {
            case 0: vertexZ = quadRecord->baseVertexZ + 0x68; break;
            case 1: vertexZ = quadRecord->baseVertexZ + 0x48; break;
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
            quadTranslationZ = quadRecord->translationZ;
            layerRenderState.translationZ = quadTranslationZ;
            if (quadTranslationZ > maximumVisibleTranslationZ) maximumVisibleTranslationZ = quadTranslationZ;
            submissionOptions->polygonId = (quadRecord->polygonIdSelector % 4) + 1;
            Map_SubmitLayerQuad(&quadVertexData, &texturedDrawState, &layerRenderState, layerRenderState.translationXY, submissionOptions);
        }
    }
    quadIndexInGroup++;
    quadRecord++;
inner_cond:
    if (quadIndexInGroup < layer->cnt[quadGroupIndex]) goto inner_body;
    quadGroupIndex++;
outer_cond:
    if (quadGroupIndex < layer->paletteGroupCount) goto outer_body;
    return maximumVisibleTranslationZ;
}
