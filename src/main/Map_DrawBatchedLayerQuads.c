#include "types.h"
#pragma opt_lifetimes off
#pragma opt_strength_reduction off
#pragma opt_common_subs off

extern void Map_BuildLayerRenderState(void *, void *);
extern void Map_ConfigureTextureImageParameters(void *, void *, s32);
extern void Map_SetGeometryPaletteSource(void *, void *, u32);
extern BOOL Map_IntersectsViewportRectangle(void *, void *);

typedef struct { s16 left, top, right, bottom; } MapBatchViewportRect16;
typedef struct { u8 p[12]; } MapBatchTextureDescriptorView;
typedef struct { u8 hdr[0x10]; MapBatchTextureDescriptorView textureDescriptors[1]; } MapBatchTextureTableView;
typedef struct { u8 hdr[0x10]; u32 paletteDescriptorWords[1]; } MapBatchPaletteTableView;
typedef struct { s16 x, y, z; } MapBatchVertexPosition16;
typedef struct { s32 x, y, z; } MapBatchTextureVectorWords;
typedef struct { MapBatchVertexPosition16 vertexPositions[4]; u16 vertexColors[4]; MapBatchTextureVectorWords textureCoordinates[4]; } MapBatchQuadVertexData;
typedef struct { u8 p0[0x30]; u16 packedVertexColor; u16 f32; } MapBatchLayerRenderStateView;

typedef struct {
    s16 left, top;
    u8 pad[0x18 - 4];
    s16 right, bottom;
    u8 pad2[0x32 - 0x1c];
    u8 textureIndex, paletteIndex, alpha, vertexZMode, visibilityBitIndex, translationZ;
    u16 f38;
    u16 vertexZ;
} MapBatchQuadRecordView;

typedef struct {
    u8 pad0[0x10];
    s32 viewScaleFx12;
    u16 viewAngleIndex;
    u8 pad16[2];
    u8 translationGroupCount;
    u8 pad19;
    u16 cnt[(0xa8 - 0x1a) / 2];
    s32 flag : 1;
    s32 pada8 : 31;
    u32 polygonMode;
    u32 layerColorRgba;
    u32 textureBaseOffset;
    u8 padb8[0xc0 - 0xb8];
    u16 paletteBaseOffset;
    u8 padc2[4];
    u8 fc6[10];
    u8 *quadTableData;
    u8 padd4[4];
    u8 *textureTableData;
    u8 *paletteTableData;
} MapBatchLayerContextView;

static inline u32 pack(s32 textureTFx12, s32 textureSFx12) { s16 packedTextureT = textureTFx12 >> 8; s16 packedTextureS = textureSFx12 >> 8; return (u16)packedTextureS | ((u16)packedTextureT << 16); }
s32 Map_DrawBatchedLayerQuads(MapBatchLayerContextView *layer)
{
    MapBatchQuadVertexData quadVertexData;
    MapBatchLayerRenderStateView layerRenderState;
    MapBatchViewportRect16 quadBounds;
    MapBatchTextureTableView *textureTable;
    MapBatchPaletteTableView *paletteTable;
    MapBatchQuadRecordView *quadRecord;
    MapBatchVertexPosition16 *vertexPositions;
    MapBatchTextureVectorWords *textureCoordinates;
    u16 packedVertexColor;
    u16 *vertexColors;
    s32 quadIndexInGroup, previousTranslationZ, translationGroupIndex;
    s32 vertexBuildIndex, vertexEmitIndex, groupTranslationZ;
    MapBatchTextureVectorWords *textureCoordinate;
    MapBatchVertexPosition16 *vertexPosition;
    MapBatchQuadRecordView *sourceVertexRecord;
    u32 vertexZWord;

    quadRecord = (MapBatchQuadRecordView *)layer->quadTableData;
    textureTable = (MapBatchTextureTableView *)layer->textureTableData;
    paletteTable = (MapBatchPaletteTableView *)layer->paletteTableData;
    vertexPositions = quadVertexData.vertexPositions;
    textureCoordinates = quadVertexData.textureCoordinates;
    if (quadRecord == 0 || textureTable == 0 || paletteTable == 0) return 0;
    Map_BuildLayerRenderState(&layerRenderState, layer);
    packedVertexColor = layerRenderState.packedVertexColor;
    { u32 optionalPolygonAttributeBits = layer->flag ? 0x8000 : 0; u32 basePolygonAttributeBits = (layer->polygonMode << 4) | 0xc0; *(vu32 *)0x40004a4 = (optionalPolygonAttributeBits | basePolygonAttributeBits) | 0x1f0000 | 0x1000000; }
    previousTranslationZ = 0;
    *(vu32 *)0x4000444 = 0;
    *(vu32 *)0x400046c = 0x1000;
    *(vu32 *)0x400046c = 0x1000;
    *(vu32 *)0x400046c = 0x80000;
    quadRecord = (MapBatchQuadRecordView *)((u8 *)quadRecord + 0xc);
    Map_ConfigureTextureImageParameters((void *)previousTranslationZ, &textureTable->textureDescriptors[quadRecord->textureIndex], *(s32 *)((u8 *)layer + 0xb4));
    Map_SetGeometryPaletteSource(0, &paletteTable->paletteDescriptorWords[quadRecord->paletteIndex], layer->paletteBaseOffset);
    translationGroupIndex = 0;
    goto outer_cond;
outer_body:
    if (translationGroupIndex > 0) {
        groupTranslationZ = quadRecord->translationZ;
        *(vu32 *)0x4000470 = 0;
        *(vu32 *)0x4000470 = 0;
        *(vu32 *)0x4000470 = groupTranslationZ - previousTranslationZ;
        previousTranslationZ = quadRecord->translationZ;
    }
    *(vu32 *)0x4000500 = 1;
    *(vu32 *)0x4000480 = layerRenderState.packedVertexColor;
    quadIndexInGroup = 0;
    goto inner_cond;
inner_body:
    vertexColors = quadVertexData.vertexColors;
    {
        BOOL quadVisible;
        u8 visibilityBitIndex = quadRecord->visibilityBitIndex;
        if (layer->fc6[visibilityBitIndex / 8] & (1 << (visibilityBitIndex % 8))) {
            quadVisible = 0;
            goto done;
        }
        if (layer->viewAngleIndex != 0 || layer->viewScaleFx12 < 0x1000) {
            quadVisible = 1;
            goto done;
        }
        quadBounds.left = quadRecord->left;
        quadBounds.top = quadRecord->top;
        quadBounds.right = quadRecord->right;
        quadBounds.bottom = quadRecord->bottom;
        if (layer->viewAngleIndex != 0) goto one;
        if (Map_IntersectsViewportRectangle(layer, &quadBounds) == 0) {
            quadVisible = 0;
            goto done;
        }
    one:
        quadVisible = 1;
    done:
        if (quadVisible) {
            sourceVertexRecord = quadRecord;
            vertexPosition = quadVertexData.vertexPositions;
            textureCoordinate = quadVertexData.textureCoordinates;
            vertexBuildIndex = 0;
            goto mcond;
        mbody:
            vertexColors[vertexBuildIndex] = packedVertexColor;
            textureCoordinate->x = ((s16 *)sourceVertexRecord)[3] << 12;
            textureCoordinate->y = ((s16 *)sourceVertexRecord)[4] << 12;
            textureCoordinate->z = 0x1000;
            vertexPosition->x = ((s16 *)sourceVertexRecord)[0];
            vertexPosition->y = ((s16 *)sourceVertexRecord)[1];
            vertexBuildIndex++;
            textureCoordinate++;
            vertexPosition++;
            sourceVertexRecord = (MapBatchQuadRecordView *)((u8 *)sourceVertexRecord + 12);
        mcond:
            if (vertexBuildIndex < 4) goto mbody;
            vertexEmitIndex = 0;
            goto ccond;
        cbody:
            *(vu32 *)0x4000488 = pack(textureCoordinates[vertexEmitIndex].y, textureCoordinates[vertexEmitIndex].x);
            vertexZWord = quadRecord->vertexZ;
            *(vu32 *)0x400048c = *(u16 *)((u8 *)vertexPositions + vertexEmitIndex * 6) | (*(u16 *)((u8 *)vertexPositions + vertexEmitIndex * 6 + 2) << 16);
            *(vu32 *)0x400048c = vertexZWord;
            vertexEmitIndex++;
        ccond:
            if (vertexEmitIndex < 4) goto cbody;
        }
    }
    quadIndexInGroup++;
    quadRecord++;
inner_cond:
    if (quadIndexInGroup < layer->cnt[translationGroupIndex]) goto inner_body;
    *(vu32 *)0x4000504 = 0;
    translationGroupIndex++;
outer_cond:
    if (translationGroupIndex < layer->translationGroupCount) goto outer_body;
    *(vu32 *)0x4000448 = 1;
    return 0;
}
