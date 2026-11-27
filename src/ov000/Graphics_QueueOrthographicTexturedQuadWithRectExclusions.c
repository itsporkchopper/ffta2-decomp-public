#include "types.h"

typedef struct {
    u32 bufferBase;
    u32 bufferByteCapacity;
    u32 bufferCursor;
} GraphicsCommandBufferPrefix;

typedef struct {
    u32 w[22];
} Blk;

typedef struct {
    u32 f0;
    u8 b4;
    u8 pad5[3];
    u32 f8;
    u32 fc;
    u32 f10;
    u32 f14;
    u32 f18;
    u32 f1c;
    u32 f20;
    u32 f24;
    u32 f28;
    u32 f2c;
    u32 f30;
} GraphicsQuadMaterialView;

typedef struct {
    u32 f0;
    u32 f4;
    u32 f8;
    u32 fc;
    u32 f10;
    u32 pad14[(0x44 - 0x14) / 4];
    s32 f44;
    s32 f48;
    s32 f4c;
    u32 pad50;
    u32 f54;
    u32 f58;
    u32 f5c;
    u32 f60;
    u32 f64;
    u32 f68;
    u32 f6c;
    u32 f70;
    u32 f74;
    u32 f78;
    u32 f7c;
    u32 f80;
    u32 f84;
    u32 f88;
    u32 f8c;
    u32 f90;
    u32 f94;
    u32 f98;
    u32 f9c;
} GraphicsClippedQuadCommandView;

typedef struct { s16 x0, y0, x1, y1; } GraphicsQuadExclusionRect;
typedef struct { s16 vertexX[4]; s16 vertexY[4]; s32 textureU[4]; s32 textureV[4]; } GraphicsClippedTexturedQuad;
typedef struct { s32 x, y, z; } GraphicsQuadCornerPosition;
typedef struct { u32 u, v, w; } GraphicsQuadTextureCoordinateView;

#define PK(v) ((u32)(u16)((s32)((u32)(v) << 8) >> 16) << 16)
#define PL(v) ((u32)((s32)((u32)(v) << 8) >> 16) << 16 >> 16)

static inline u32 pk(s32 hi, s32 lo)
{
    s16 h = hi >> 8;
    s16 l = lo >> 8;
    return (u16)l | ((u32)(u16)h << 16);
}
typedef struct { u32 a, b; } P8;
typedef struct { u8 pad[8]; u32 translationZ; } GraphicsQuadTranslationView;
extern GraphicsCommandBufferPrefix *gGraphicsCommandContext;
extern Blk gGraphicsCommandTemplateHeader;
extern u32 gGraphicsCommandTrailer[];
typedef struct { u32 w[4]; } GraphicsLayerDepthOffsets;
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
extern GraphicsClippedTexturedQuad *Graphics_SubtractRectsFromTexturedQuad(GraphicsClippedTexturedQuad *q, GraphicsQuadExclusionRect *rects, s32 n, GraphicsClippedTexturedQuad *out);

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
    translation->translationZ += layerDepthOffsets.w[layerIndex];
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
        *(Blk *)drawCommand = *(&gGraphicsCommandTemplateHeader);
        drawCommand->f4 = (material->f0 << 4) | 0xc0 | (Graphics_AdvancePolygonId() << 24) | (material->b4 << 16);
        drawCommand->f8 = (material->f28 >> 3) | (material->fc << 26) | (material->f10 << 30) | (material->f14 << 20)
               | (material->f18 << 23) | (material->f1c << 16) | (material->f20 << 18) | (material->f24 << 29);
        drawCommand->fc = material->f30 >> (4 - (material->f2c == 2));
        MI_Copy64B((u8 *)matrixScratchCommand + 0x14, (u8 *)drawCommand + 0x14);
        drawCommand->f54 = 1;
        drawCommand->f58 = 0x22232220;
        drawCommand->f70 = 0x22232223;
        drawCommand->f8c = 0x23;
        drawCommand->f5c = vertexColor;
        drawCommand->f60 = pk(clippedQuad->textureV[0], clippedQuad->textureU[0]);
        drawCommand->f64 = (u16)clippedQuad->vertexX[0] | ((u32)(u16)clippedQuad->vertexY[0] << 16);
        drawCommand->f68 = 0;
        drawCommand->f6c = pk(clippedQuad->textureV[1], clippedQuad->textureU[1]);
        drawCommand->f74 = (u16)clippedQuad->vertexX[1] | ((u32)(u16)clippedQuad->vertexY[1] << 16);
        drawCommand->f78 = 0;
        drawCommand->f7c = pk(clippedQuad->textureV[2], clippedQuad->textureU[2]);
        drawCommand->f80 = (u16)clippedQuad->vertexX[2] | ((u32)(u16)clippedQuad->vertexY[2] << 16);
        drawCommand->f84 = 0;
        drawCommand->f88 = pk(clippedQuad->textureV[3], clippedQuad->textureU[3]);
        drawCommand->f90 = (u16)clippedQuad->vertexX[3] | ((u32)(u16)clippedQuad->vertexY[3] << 16);
        drawCommand->f94 = 0;
        *(P8 *)&drawCommand->f98 = *(P8 *)gGraphicsCommandTrailer;
        Graphics_AppendTypedCommandRecord(drawCommand, 0xa0, translation->translationZ, layerIndex);
        clippedQuad++;
    }
wc:
    if (clippedQuad != clippedQuadEnd) goto wb;
}
