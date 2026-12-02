#include "map_layer_quad.h"
#include "map_layer_render_state.h"
#include "map_layer_resources.h"
#pragma opt_lifetimes off
#pragma opt_strength_reduction off
#pragma opt_common_subs off

extern BOOL Map_IntersectsViewportRectangle(void *, void *);

typedef struct { s16 left, top, right, bottom; } MapBatchViewportRect16;
typedef struct { s16 x, y, z; } MapBatchVertexPosition16;
typedef struct { s32 x, y, z; } MapBatchTextureVectorWords;
typedef struct { MapBatchVertexPosition16 vertexPositions[4]; u16 vertexColors[4]; MapBatchTextureVectorWords textureCoordinates[4]; } MapBatchQuadVertexData;


typedef struct {
    u8 pad0[0x10];
    s32 viewScaleFx12;
    u16 viewAngleIndex;
    u8 pad16[2];
    u8 translationGroupCount;
    u8 pad19;
    u16 groupQuadCounts[(0xa8 - 0x1a) / 2];
    s32 flag : 1;
    s32 pada8 : 31;
    u32 polygonMode;
    u32 layerColorRgba;
    u32 textureBaseOffset;
    u8 padb8[0xc0 - 0xb8];
    u16 paletteBaseOffset;
    u8 padc2[4];
    u8 quadGroupHiddenBits[10];
    u8 *quadTableData;
    u8 padd4[4];
    u8 *textureTableData;
    u8 *paletteTableData;
} MapBatchLayerContextView;

static inline u32 pack(s32 textureTFx12, s32 textureSFx12) { s16 packedTextureT = textureTFx12 >> 8; s16 packedTextureS = textureSFx12 >> 8; return (u16)packedTextureS | ((u16)packedTextureT << 16); }
s32 Map_DrawBatchedLayerQuads(MapBatchLayerContextView *layer)
{
    MapBatchQuadVertexData quadVertexData;
    MapLayerRenderState layerRenderState;
    MapBatchViewportRect16 quadBounds;
    MapLayerTextureTable *textureTable;
    MapLayerPaletteTable *paletteTable;
    MapLayerQuadSection *quadSection;
    MapLayerQuad *quadRecord;
    MapBatchVertexPosition16 *vertexPositions;
    MapBatchTextureVectorWords *textureCoordinates;
    u16 packedVertexColor;
    u16 *vertexColors;
    s32 quadIndexInGroup, previousTranslationZ, translationGroupIndex;
    s32 vertexBuildIndex, vertexEmitIndex, groupTranslationZ;
    MapBatchTextureVectorWords *textureCoordinate;
    MapBatchVertexPosition16 *vertexPosition;
    MapLayerQuadVertex *sourceVertexRecord;
    u32 vertexZWord;

    quadSection = (MapLayerQuadSection *)layer->quadTableData;
    textureTable = (MapLayerTextureTable *)layer->textureTableData;
    paletteTable = (MapLayerPaletteTable *)layer->paletteTableData;
    vertexPositions = quadVertexData.vertexPositions;
    textureCoordinates = quadVertexData.textureCoordinates;
    if (quadSection == 0 || textureTable == 0 || paletteTable == 0) return 0;
    Map_BuildLayerRenderState(&layerRenderState, layer);
    packedVertexColor = layerRenderState.packedVertexColor;
    { u32 optionalPolygonAttributeBits = layer->flag ? 0x8000 : 0; u32 basePolygonAttributeBits = (layer->polygonMode << 4) | 0xc0; *(vu32 *)0x40004a4 = (optionalPolygonAttributeBits | basePolygonAttributeBits) | 0x1f0000 | 0x1000000; }
    previousTranslationZ = 0;
    *(vu32 *)0x4000444 = 0;
    *(vu32 *)0x400046c = 0x1000;
    *(vu32 *)0x400046c = 0x1000;
    *(vu32 *)0x400046c = 0x80000;
    quadRecord = quadSection->quads;
    Map_ConfigureTextureImageParameters((void *)previousTranslationZ, &textureTable->entries[quadRecord->textureIndex], layer->textureBaseOffset);
    Map_SetGeometryPaletteSource(0, &paletteTable->entries[quadRecord->paletteIndex], layer->paletteBaseOffset);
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
        if (layer->quadGroupHiddenBits[visibilityBitIndex / 8] & (1 << (visibilityBitIndex % 8))) {
            quadVisible = 0;
            goto done;
        }
        if (layer->viewAngleIndex != 0 || layer->viewScaleFx12 < 0x1000) {
            quadVisible = 1;
            goto done;
        }
        quadBounds.left = quadRecord->vertices[0].x;
        quadBounds.top = quadRecord->vertices[0].y;
        quadBounds.right = quadRecord->vertices[2].x;
        quadBounds.bottom = quadRecord->vertices[2].y;
        if (layer->viewAngleIndex != 0) goto one;
        if (Map_IntersectsViewportRectangle(layer, &quadBounds) == 0) {
            quadVisible = 0;
            goto done;
        }
    one:
        quadVisible = 1;
    done:
        if (quadVisible) {
            sourceVertexRecord = quadRecord->vertices;
            vertexPosition = quadVertexData.vertexPositions;
            textureCoordinate = quadVertexData.textureCoordinates;
            vertexBuildIndex = 0;
            goto mcond;
        mbody:
            vertexColors[vertexBuildIndex] = packedVertexColor;
            textureCoordinate->x = sourceVertexRecord->textureU << 12;
            textureCoordinate->y = sourceVertexRecord->textureV << 12;
            textureCoordinate->z = 0x1000;
            vertexPosition->x = sourceVertexRecord->x;
            vertexPosition->y = sourceVertexRecord->y;
            vertexBuildIndex++;
            textureCoordinate++;
            vertexPosition++;
            sourceVertexRecord++;
        mcond:
            if (vertexBuildIndex < 4) goto mbody;
            vertexEmitIndex = 0;
            goto ccond;
        cbody:
            *(vu32 *)0x4000488 = pack(textureCoordinates[vertexEmitIndex].y, textureCoordinates[vertexEmitIndex].x);
            vertexZWord = quadRecord->cachedVertexZ;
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
    if (quadIndexInGroup < layer->groupQuadCounts[translationGroupIndex]) goto inner_body;
    *(vu32 *)0x4000504 = 0;
    translationGroupIndex++;
outer_cond:
    if (translationGroupIndex < layer->translationGroupCount) goto outer_body;
    *(vu32 *)0x4000448 = 1;
    return 0;
}
