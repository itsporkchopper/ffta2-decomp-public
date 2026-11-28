#include "types.h"

typedef struct {
    u32 bufferBase;
    u32 bufferByteCapacity;
    u32 bufferCursor;
} GraphicsCommandBufferPrefix;

typedef struct {
    u32 commandTemplateWords[22];
} GraphicsClippedQuadTemplateCopyView;

typedef struct {
    u32 polygonMode;
    u8 polygonAlpha;
    u8 pad5[3];
    u32 f8;
    u32 textureFormat;
    u32 textureCoordinateGenerationMode;
    u32 textureWidthCode;
    u32 textureHeightCode;
    u32 textureRepeatMode;
    u32 textureFlipMode;
    u32 transparentPaletteZero;
    u32 textureBaseByteOffset;
    u32 paletteAddressFormat;
    u32 paletteBaseByteOffset;
} GraphicsQuadMaterialView;

typedef struct {
    u32 materialCommandOpcodes;
    u32 polygonAttributes;
    u32 textureImageParameters;
    u32 paletteBaseOperand;
    u32 matrixAndBeginCommandOpcodes;
    u32 matrixFirstTwelveWords[(0x44 - 0x14) / 4];
    s32 matrixRow3X;
    s32 matrixRow3Y;
    s32 matrixRow3Z;
    u32 matrixRow3W;
    u32 primitiveMode;
    u32 firstVertexCommandOpcodes;
    u32 vertexColorBgr555;
    u32 vertex0PackedTextureCoordinates;
    u32 vertex0PackedXY;
    u32 vertex0ZWord;
    u32 vertex1PackedTextureCoordinates;
    u32 middleVertexCommandOpcodes;
    u32 vertex1PackedXY;
    u32 vertex1ZWord;
    u32 vertex2PackedTextureCoordinates;
    u32 vertex2PackedXY;
    u32 vertex2ZWord;
    u32 vertex3PackedTextureCoordinates;
    u32 lastVertexCommandOpcode;
    u32 vertex3PackedXY;
    u32 vertex3ZWord;
    u32 endAndPopCommandOpcodes;
    u32 matrixPopCount;
} GraphicsClippedQuadCommandView;

typedef struct { s16 x0, y0, x1, y1; } GraphicsQuadExclusionRect;
typedef struct { s16 vertexX[4]; s16 vertexY[4]; s32 textureU[4]; s32 textureV[4]; } GraphicsClippedTexturedQuad;
typedef struct { s32 x, y, z; } GraphicsQuadCornerPosition;
typedef struct { u32 u, v, w; } GraphicsQuadTextureCoordinateView;

#define PK(v) ((u32)(u16)((s32)((u32)(v) << 8) >> 16) << 16)
#define PL(v) ((u32)((s32)((u32)(v) << 8) >> 16) << 16 >> 16)

static inline u32 pk(s32 textureTFx12, s32 textureSFx12)
{
    s16 packedTextureT = textureTFx12 >> 8;
    s16 packedTextureS = textureSFx12 >> 8;
    return (u16)packedTextureS | ((u32)(u16)packedTextureT << 16);
}
typedef struct { u32 endAndPopCommandOpcodes, matrixPopCount; } GraphicsClippedQuadTrailerWords;
typedef struct { u8 pad[8]; u32 translationZ; } GraphicsQuadTranslationView;
extern GraphicsCommandBufferPrefix *gGraphicsCommandContext;
extern GraphicsClippedQuadTemplateCopyView gGraphicsCommandTemplateHeader;
extern u32 gGraphicsCommandTrailer[];
typedef struct { u32 depthOffsetWords[4]; } GraphicsLayerDepthOffsets;
extern GraphicsLayerDepthOffsets gGraphicsClippedQuadDepthOffsets;
extern u8 gGraphicsClippedQuadProjectionMatrix[];
extern u8 gGraphicsQuadViewMatrix[];
extern u32 Graphics_AdvancePolygonId(void);
extern void G3_LoadMtx44(void *);
extern void G3_LoadMtx43(void *);
extern void G3_MultTransMtx33(u32, GraphicsQuadTranslationView *);
extern void *Graphics_GetProjectionMatrixStorage(void);
extern u32 G3X_GetClipMtx(void *);
extern void MI_Copy64B(void *, void *);
extern void Graphics_AppendTypedCommandRecord(void *, u32, u32, u32);
extern GraphicsClippedTexturedQuad *Graphics_SubtractRectsFromTexturedQuad(GraphicsClippedTexturedQuad *sourceQuad, GraphicsQuadExclusionRect *exclusionRectangles, s32 exclusionRectCount, GraphicsClippedTexturedQuad *outputQuads);

#pragma opt_strength_reduction off
#pragma opt_loop_invariants off
void Graphics_QueueOrthographicTexturedQuadWithRectExclusions(GraphicsQuadMaterialView *material, u32 transformMatrix, GraphicsQuadTranslationView *translation, s32 halfWidth, s16 halfHeight, u16 vertexColor, GraphicsQuadTextureCoordinateView *textureCoordinates, u32 layerIndex, GraphicsQuadExclusionRect *exclusionRects, u8 exclusionCount)
{
    GraphicsLayerDepthOffsets layerDepthOffsets;
    u32 negatedQuadHalfWidth;
    s32 quadHalfHeight;
    s32 quadHalfWidth;
    u32 negatedQuadHalfHeight;
    GraphicsQuadCornerPosition quadCorners[4];
    GraphicsClippedQuadCommandView *matrixScratchCommand;
    GraphicsClippedTexturedQuad *clippedQuad;
    GraphicsClippedQuadCommandView *drawCommand;
    GraphicsClippedTexturedQuad clippedQuads[20];
    GraphicsClippedTexturedQuad *clippedQuadEnd;
    GraphicsClippedTexturedQuad inputQuad;
    s32 cornerIndex;

    layerDepthOffsets = gGraphicsClippedQuadDepthOffsets;
    matrixScratchCommand = (GraphicsClippedQuadCommandView *)gGraphicsCommandContext->bufferCursor;
    gGraphicsCommandContext->bufferCursor = (u32)matrixScratchCommand + 0xa0;
    if (gGraphicsCommandContext->bufferCursor - gGraphicsCommandContext->bufferBase > gGraphicsCommandContext->bufferByteCapacity) return;
    *(vu32 *)0x4000440 = 0;
    G3_LoadMtx44(gGraphicsClippedQuadProjectionMatrix);
    *(vu32 *)0x4000440 = 2;
    *(vu32 *)0x4000444 = 0;
    G3_LoadMtx43(gGraphicsQuadViewMatrix);
    translation->translationZ += layerDepthOffsets.depthOffsetWords[layerIndex];
    G3_MultTransMtx33(transformMatrix, translation);
    do { } while (G3X_GetClipMtx((u8 *)matrixScratchCommand + 0x14) != 0);
    *(vu32 *)0x4000448 = 1;
    *(vu32 *)0x4000440 = 0;
    G3_LoadMtx44(Graphics_GetProjectionMatrixStorage());
    *(vu32 *)0x4000440 = 2;
    quadHalfWidth = halfWidth >> 5;
    negatedQuadHalfWidth = -quadHalfWidth;
    quadHalfHeight = halfHeight >> 5;
    negatedQuadHalfHeight = -quadHalfHeight;
    quadCorners[0].x = negatedQuadHalfWidth;
    quadCorners[1].x = negatedQuadHalfWidth;
    quadCorners[0].y = negatedQuadHalfHeight;
    quadCorners[0].z = 0;
    quadCorners[1].y = quadHalfHeight;
    quadCorners[1].z = 0;
    quadCorners[2].x = quadHalfWidth;
    quadCorners[2].y = quadHalfHeight;
    quadCorners[2].z = 0;
    quadCorners[3].x = quadHalfWidth;
    quadCorners[3].y = negatedQuadHalfHeight;
    quadCorners[3].z = 0;
    cornerIndex = 0;
    goto lc;
lb:
    inputQuad.vertexX[cornerIndex] = quadCorners[cornerIndex].x;
    inputQuad.vertexY[cornerIndex] = quadCorners[cornerIndex].y;
    inputQuad.textureU[cornerIndex] = textureCoordinates[cornerIndex].u;
    inputQuad.textureV[cornerIndex] = textureCoordinates[cornerIndex].v;
    cornerIndex++;
lc:
    if (cornerIndex < 4) goto lb;
    clippedQuad = clippedQuads;
    clippedQuadEnd = Graphics_SubtractRectsFromTexturedQuad(&inputQuad, exclusionRects, exclusionCount, clippedQuad);
    goto wc;
wb:
    {
        drawCommand = (GraphicsClippedQuadCommandView *)gGraphicsCommandContext->bufferCursor;
        gGraphicsCommandContext->bufferCursor = (u32)drawCommand + 0xa0;
        if (gGraphicsCommandContext->bufferCursor - gGraphicsCommandContext->bufferBase > gGraphicsCommandContext->bufferByteCapacity) return;
        *(GraphicsClippedQuadTemplateCopyView *)drawCommand = *(&gGraphicsCommandTemplateHeader);
        drawCommand->polygonAttributes = (material->polygonMode << 4) | 0xc0 | (Graphics_AdvancePolygonId() << 24) | (material->polygonAlpha << 16);
        drawCommand->textureImageParameters = (material->textureBaseByteOffset >> 3) | (material->textureFormat << 26) | (material->textureCoordinateGenerationMode << 30) | (material->textureWidthCode << 20)
               | (material->textureHeightCode << 23) | (material->textureRepeatMode << 16) | (material->textureFlipMode << 18) | (material->transparentPaletteZero << 29);
        drawCommand->paletteBaseOperand = material->paletteBaseByteOffset >> (4 - (material->paletteAddressFormat == 2));
        MI_Copy64B((u8 *)matrixScratchCommand + 0x14, (u8 *)drawCommand + 0x14);
        drawCommand->primitiveMode = 1;
        drawCommand->firstVertexCommandOpcodes = 0x22232220;
        drawCommand->middleVertexCommandOpcodes = 0x22232223;
        drawCommand->lastVertexCommandOpcode = 0x23;
        drawCommand->vertexColorBgr555 = vertexColor;
        drawCommand->vertex0PackedTextureCoordinates = pk(clippedQuad->textureV[0], clippedQuad->textureU[0]);
        drawCommand->vertex0PackedXY = (u16)clippedQuad->vertexX[0] | ((u32)(u16)clippedQuad->vertexY[0] << 16);
        drawCommand->vertex0ZWord = 0;
        drawCommand->vertex1PackedTextureCoordinates = pk(clippedQuad->textureV[1], clippedQuad->textureU[1]);
        drawCommand->vertex1PackedXY = (u16)clippedQuad->vertexX[1] | ((u32)(u16)clippedQuad->vertexY[1] << 16);
        drawCommand->vertex1ZWord = 0;
        drawCommand->vertex2PackedTextureCoordinates = pk(clippedQuad->textureV[2], clippedQuad->textureU[2]);
        drawCommand->vertex2PackedXY = (u16)clippedQuad->vertexX[2] | ((u32)(u16)clippedQuad->vertexY[2] << 16);
        drawCommand->vertex2ZWord = 0;
        drawCommand->vertex3PackedTextureCoordinates = pk(clippedQuad->textureV[3], clippedQuad->textureU[3]);
        drawCommand->vertex3PackedXY = (u16)clippedQuad->vertexX[3] | ((u32)(u16)clippedQuad->vertexY[3] << 16);
        drawCommand->vertex3ZWord = 0;
        *(GraphicsClippedQuadTrailerWords *)&drawCommand->endAndPopCommandOpcodes = *(GraphicsClippedQuadTrailerWords *)gGraphicsCommandTrailer;
        Graphics_AppendTypedCommandRecord(drawCommand, 0xa0, translation->translationZ, layerIndex);
        clippedQuad++;
    }
wc:
    if (clippedQuad != clippedQuadEnd) goto wb;
}
