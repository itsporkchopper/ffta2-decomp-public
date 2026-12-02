#include "graphics_quad_transform.h"
#include "graphics_quad_material.h"
#pragma opt_common_subs off
#pragma opt_loop_invariants off
#pragma opt_strength_reduction off
#pragma opt_lifetimes off

typedef struct { u8 pad[0xc]; s32 runtimeFlags; } MapRuntimeFlagsPrefixView;
extern MapRuntimeFlagsPrefixView *gMapControl;
extern void Graphics_QueueVertexColoredTexturedQuad(GraphicsQuadMaterial *, const s32 *, const GraphicsPositionVector *, void *, void *, void *, s32);

typedef struct {
    u8 alpha; u8 pad1[3]; u32 polygonId; u32 polygonMode; u32 polygonMiscFlags;
} MapLayerQuadSubmissionOptions;

typedef struct { u16 x, y, z; } MapLayerQuadVertexPosition;
typedef struct { s32 x, y, z; } MapLayerQuadTextureCoordinate;
typedef struct {
    MapLayerQuadVertexPosition vertexPositions[4];
    u16 vertexColors[4];
    MapLayerQuadTextureCoordinate textureCoordinates[4];
} MapLayerQuadVertexData;

void Map_SubmitLayerQuad(MapLayerQuadVertexData *quadVertexData, GraphicsQuadMaterial *material, const s32 *transformMatrix, const GraphicsPositionVector *translation, MapLayerQuadSubmissionOptions *submissionOptions)
{
    s32 polygonId;
    s32 i;
    u32 vertexZ;
    if (material != 0) {
        polygonId = 1;
        if (submissionOptions != 0) {
            material->polygonAlpha = submissionOptions->alpha;
            polygonId = submissionOptions->polygonId;
        }
        if (((s32)((u32)gMapControl->runtimeFlags << 21) >> 31) == 0) {
            Graphics_QueueVertexColoredTexturedQuad(material, transformMatrix, translation, quadVertexData, (u8 *)quadVertexData + 0x18, (u8 *)quadVertexData + 0x20, polygonId);
            return;
        }
        *(vu32 *)0x40004a8 = (material->textureBaseByteOffset >> 3) | (material->textureFormat << 26) | (material->textureCoordinateGenerationMode << 30) | (material->textureWidthCode << 20)
            | (material->textureHeightCode << 23) | (material->textureRepeatMode << 16) | (material->textureFlipMode << 18) | (material->transparentPaletteZero << 29);
        *(vu32 *)0x40004ac = material->paletteBaseByteOffset >> (4 - (material->paletteAddressFormat == 2));
        if (submissionOptions != 0) {
            *(vu32 *)0x40004a4 = submissionOptions->polygonMiscFlags | (submissionOptions->polygonMode << 4 | 0xc0) | (polygonId << 24) | (submissionOptions->alpha << 16);
        }
        *(vu32 *)0x4000500 = 1;
        i = 0;
        goto cond1;
    body1:
        *(vu32 *)0x4000480 = quadVertexData->vertexColors[i];
        { s16 textureV = quadVertexData->textureCoordinates[i].y >> 8; s16 textureU = quadVertexData->textureCoordinates[i].x >> 8; *(vu32 *)0x4000488 = (u16)textureU | ((u32)(u16)textureV << 16); }
        vertexZ = quadVertexData->vertexPositions[i].z;
        *(vu32 *)0x400048c = quadVertexData->vertexPositions[i].x | (quadVertexData->vertexPositions[i].y << 16);
        *(vu32 *)0x400048c = vertexZ;
        i++;
    cond1:
        if (i < 4) goto body1;
        *(vu32 *)0x4000504 = 0;
    } else {
        if (submissionOptions != 0) {
            *(vu32 *)0x40004a4 = submissionOptions->polygonMiscFlags | (submissionOptions->polygonMode << 4 | 0xc0) | (submissionOptions->polygonId << 24) | (submissionOptions->alpha << 16);
        }
        *(vu32 *)0x4000500 = 1;
        i = 0;
        goto cond2;
    body2:
        *(vu32 *)0x4000480 = quadVertexData->vertexColors[i];
        { s16 textureV = quadVertexData->textureCoordinates[i].y >> 8; s16 textureU = quadVertexData->textureCoordinates[i].x >> 8; *(vu32 *)0x4000488 = (u16)textureU | ((u32)(u16)textureV << 16); }
        vertexZ = quadVertexData->vertexPositions[i].z;
        *(vu32 *)0x400048c = quadVertexData->vertexPositions[i].x | (quadVertexData->vertexPositions[i].y << 16);
        *(vu32 *)0x400048c = vertexZ;
        i++;
    cond2:
        if (i < 4) goto body2;
        *(vu32 *)0x4000504 = 0;
    }
}
