#include "map_layer_quad.h"
#include "map_layer_render_state.h"
#include "map_layer_resources.h"

extern void Map_SubmitLayerQuad(void *, GraphicsQuadMaterial *, const s32 *, const GraphicsPositionVector *, void *);
extern BOOL Map_IntersectsViewportRectangle(void *, void *);

typedef struct { s16 left, top, right, bottom; } MapIndividualQuadBounds;
typedef struct { u8 alpha; u8 p1[3]; u32 polygonId, polygonMode, polygonMiscFlags; } MapIndividualQuadSubmissionOptions;
typedef struct { s16 x, y, z; } MapIndividualQuadVertexPosition;
typedef struct { s32 x, y, z; } MapIndividualQuadWordVectorCarrier;
typedef struct { MapIndividualQuadVertexPosition vertexPositions[4]; u16 vertexColors[4]; MapIndividualQuadWordVectorCarrier textureCoordinates[4]; } MapLayerQuadVertexData;
typedef struct { s16 a, b; u8 p[2]; s16 c, d; s16 e; } Q;
typedef struct {
    s16 c0, c2, c4;
    struct { s16 x, y, p, q, r, s; } pt[4];
} Dummy;


typedef struct {
    u8 pad0[0x10];
    s32 viewScaleFx12;
    u16 viewAngle;
    u16 batchedQuadCount;
    u8 pad18[0x2c - 0x18];
    u8 paletteGroupCount;
    u8 pad2d;
    u16 individualQuadsPerPaletteGroup[(0xa8 - 0x2e) / 2];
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
    GraphicsQuadMaterial texturedDrawState;
    MapLayerRenderState layerRenderState;
    MapIndividualQuadSubmissionOptions quadSubmissionOptions;
    MapIndividualQuadBounds quadBounds;
    MapLayerTextureTable *textureTable;
    MapLayerPaletteTable *paletteTable;
    MapLayerQuadSection *quadSection;
    u16 *g;
    MapLayerQuad *quadRecord;
    s16 vertexZ;
    u16 packedVertexColor;
    s32 quadIndexInGroup, maximumVisibleTranslationZ;
    s32 vertexIndex;
    MapIndividualQuadWordVectorCarrier *textureCoordinate;
    MapIndividualQuadVertexPosition *vertexPosition;
    MapLayerQuadVertex *sourceVertexData;
    MapIndividualQuadSubmissionOptions *submissionOptions;
    GraphicsQuadMaterial *drawState;
    s32 quadGroupIndex;

    quadSection = (MapLayerQuadSection *)layer->quadSection;
    textureTable = (MapLayerTextureTable *)layer->textureSection;
    paletteTable = (MapLayerPaletteTable *)layer->paletteSection;
    maximumVisibleTranslationZ = 0;
    if (quadSection == 0 || textureTable == 0 || paletteTable == 0) return 0;
    submissionOptions = &quadSubmissionOptions;
    drawState = &texturedDrawState;
    quadSubmissionOptions.alpha = 0x1f;
    quadSubmissionOptions.polygonId = 1;
    quadSubmissionOptions.polygonMode = layer->polygonMode;
    quadSubmissionOptions.polygonMiscFlags = layer->fogEnabled ? 0x8000 : 0;
    Map_BuildLayerRenderState(&layerRenderState, layer);
    quadGroupIndex = 0;
    texturedDrawState.textureCoordinateGenerationMode = 1;
    texturedDrawState.textureRepeatMode = quadGroupIndex;
    texturedDrawState.textureFlipMode = quadGroupIndex;
    texturedDrawState.polygonMode = layer->polygonMode;
#ifndef __MWERKS__
    /* The queue gets layer fog from the shared override. */
    texturedDrawState.fogEnabled = 0;
#endif
    packedVertexColor = layerRenderState.packedVertexColor;
    quadRecord = &quadSection->quads[layer->batchedQuadCount];
    goto outer_cond;
outer_body:
    Map_ConfigureTextureImageParameters(drawState, &textureTable->entries[quadRecord->textureIndex], *(s32 *)((u8 *)layer + 0xb4));
    Map_SetGeometryPaletteSource(drawState, &paletteTable->entries[quadRecord->paletteIndex], layer->paletteAddressBase);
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
        quadBounds.left = quadRecord->vertices[0].x;
        quadBounds.top = quadRecord->vertices[0].y;
        quadBounds.right = quadRecord->vertices[2].x;
        quadBounds.bottom = quadRecord->vertices[2].y;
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
            sourceVertexData = quadRecord->vertices;
            vertexPosition = quadVertexData.vertexPositions;
            textureCoordinate = quadVertexData.textureCoordinates;
            quadSubmissionOptions.alpha = quadRecord->alpha;
            switch (quadRecord->vertexZMode) {
            case 0: vertexZ = quadRecord->vertices[0].z + 0x68; break;
            case 1: vertexZ = quadRecord->vertices[0].z + 0x48; break;
            case 2: vertexZ = 0x890; break;
            case 3: vertexZ = 0x20; break;
            }
            vertexIndex = 0;
            goto mcond;
        mbody:
            ((u16 *)((u8 *)&quadVertexData + 0x18))[vertexIndex] = packedVertexColor;
            textureCoordinate->x = sourceVertexData->textureU * 4096;
            textureCoordinate->y = sourceVertexData->textureV * 4096;
            textureCoordinate->z = 0x1000;
            vertexPosition->x = sourceVertexData->x;
            vertexPosition->y = sourceVertexData->y;
            vertexPosition->z = vertexZ;
            vertexIndex++;
            textureCoordinate++;
            vertexPosition++;
            sourceVertexData++;
        mcond:
            if (vertexIndex < 4) goto mbody;
            quadTranslationZ = quadRecord->translationZ;
            layerRenderState.translation.z = quadTranslationZ;
            if (quadTranslationZ > maximumVisibleTranslationZ) maximumVisibleTranslationZ = quadTranslationZ;
            submissionOptions->polygonId = (quadRecord->polygonIdSelector % 4) + 1;
            Map_SubmitLayerQuad(&quadVertexData, &texturedDrawState, layerRenderState.transformMatrix, &layerRenderState.translation, submissionOptions);
        }
    }
    quadIndexInGroup++;
    quadRecord++;
inner_cond:
    if (quadIndexInGroup < layer->individualQuadsPerPaletteGroup[quadGroupIndex]) goto inner_body;
    quadGroupIndex++;
outer_cond:
    if (quadGroupIndex < layer->paletteGroupCount) goto outer_body;
    return maximumVisibleTranslationZ;
}
