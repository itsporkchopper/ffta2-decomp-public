#include "types.h"
#pragma opt_propagation off

typedef struct {
    u32 bufferBase;
    u32 bufferByteCapacity;
    u32 bufferCursor;
} GraphicsCommandBufferPrefix;

typedef struct {
    u32 w[22];
} Blk;

typedef struct {
    u32 polygonMode;
    u8 alpha;
    u8 pad5[3];
    u32 fogEnabled;
    u32 textureFormat;
    u32 f10;
    u32 textureWidthCode;
    u32 textureHeightCode;
    u32 f1c;
    u32 f20;
    u32 f24;
    u32 textureAddress;
    u32 paletteFormat;
    u32 paletteAddress;
} GraphicsQuadMaterialView;

typedef struct {
    u32 f0;
    u32 polygonAttributes;
    u32 textureImageParameters;
    u32 paletteBaseParameter;
    u32 f10;
    u32 pad14[(0x44 - 0x14) / 4];
    s32 matrixTranslationX;
    s32 matrixTranslationY;
    s32 matrixTranslationZ;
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
    u32 fa0;
    u32 fa4;
    u32 fa8;
} GraphicsVertexColoredQuadCommandView;

typedef struct {
    u32 positionTestX;
    u32 positionTestY;
    u32 positionTestZ;
} GraphicsPositionTestResult;

typedef struct { s32 x, y, z; } V3;
typedef struct { u32 a, b; } P8;

#define pkm(hi, lo) ((u16)(s16)((lo) >> 8) | ((u32)(u16)(s16)((hi) >> 8) << 16))
static inline u32 pk(s32 hi, s32 lo)
{
    s16 h = hi >> 8;
    s16 l = lo >> 8;
    return (u16)l | ((u32)(u16)h << 16);
}

extern u32 *gGraphicsVertexColoredTexturedQuadSubmissionGate;
extern GraphicsCommandBufferPrefix *gGraphicsCommandContext;
extern Blk gGraphicsCommandTemplateHeader;
extern u32 gGraphicsCommandTrailer[];
extern u32 gGraphicsForcedPolygonFogOverride;
extern u32 Graphics_AdvancePolygonId(void);
extern void MTX_Copy33To44_(u32, void *);
extern void G3_MultMtx44(void *);
extern u32 G3X_GetPositionTestResult(void *, void *);
extern u32 G3X_GetClipMtx(void *);
extern void Graphics_AppendCommandRecord(void *, u32, u32);

void Graphics_QueueVertexColoredTexturedQuad(GraphicsQuadMaterialView *material, u32 transformMatrix, V3 *translation, u16 *vertexPositions, u16 *vertexColors, s32 *textureCoordinates, u32 polygonId)
{
    GraphicsVertexColoredQuadCommandView *drawCommand;
    u32 fogAttributeMask;
    u32 resolvedPolygonId;
    u32 positionTestW;
    GraphicsPositionTestResult positionTestResult;

    if (gGraphicsVertexColoredTexturedQuadSubmissionGate == 0) return;
    drawCommand = (GraphicsVertexColoredQuadCommandView *)gGraphicsCommandContext->bufferCursor;
    gGraphicsCommandContext->bufferCursor = (u32)drawCommand + 0xac;
    if (gGraphicsCommandContext->bufferCursor - gGraphicsCommandContext->bufferBase > gGraphicsCommandContext->bufferByteCapacity) return;
    *(Blk *)drawCommand = gGraphicsCommandTemplateHeader;
    resolvedPolygonId = polygonId;
    fogAttributeMask = 0;
    if (gGraphicsForcedPolygonFogOverride == 0 && material->fogEnabled == 0) {} else fogAttributeMask = 0x8000;
    if (resolvedPolygonId == 0x20) resolvedPolygonId = Graphics_AdvancePolygonId();
    drawCommand->polygonAttributes = (material->polygonMode << 4) | 0xc0 | fogAttributeMask | (resolvedPolygonId << 24) | (material->alpha << 16);
    drawCommand->textureImageParameters = (material->textureAddress >> 3) | (material->textureFormat << 26) | (material->f10 << 30) | (material->textureWidthCode << 20)
           | (material->textureHeightCode << 23) | (material->f1c << 16) | (material->f20 << 18) | (material->f24 << 29);
    drawCommand->paletteBaseParameter = material->paletteAddress >> (4 - (material->paletteFormat == 2));
    MTX_Copy33To44_(transformMatrix, (u8 *)drawCommand + 0x14);
    drawCommand->matrixTranslationX = translation->x;
    drawCommand->matrixTranslationY = translation->y;
    drawCommand->matrixTranslationZ = translation->z;
    *(vu32 *)0x4000444 = 0;
    G3_MultMtx44((u8 *)drawCommand + 0x14);
    { u32 firstVertexX, firstVertexY, firstVertexZ; firstVertexZ = vertexPositions[2]; firstVertexX = vertexPositions[0]; firstVertexY = vertexPositions[1];
    *(vu32 *)0x40005c4 = firstVertexX | (firstVertexY << 16);
    *(vu32 *)0x40005c4 = firstVertexZ; }
    drawCommand->f54 = 1;
    drawCommand->f58 = 0x20232220;
    drawCommand->f70 = 0x22202322;
    drawCommand->f88 = 0x23222023;
    drawCommand->f5c = vertexColors[0];
    drawCommand->f60 = pkm(textureCoordinates[1], textureCoordinates[0]);
    drawCommand->f64 = vertexPositions[0] | ((u32)vertexPositions[1] << 16);
    drawCommand->f68 = vertexPositions[2];
    drawCommand->f6c = vertexColors[1];
    drawCommand->f74 = pkm(textureCoordinates[4], textureCoordinates[3]);
    drawCommand->f78 = vertexPositions[3] | ((u32)vertexPositions[4] << 16);
    drawCommand->f7c = vertexPositions[5];
    drawCommand->f80 = vertexColors[2];
    drawCommand->f84 = pk(textureCoordinates[7], textureCoordinates[6]);
    drawCommand->f8c = vertexPositions[6] | ((u32)vertexPositions[7] << 16);
    drawCommand->f90 = vertexPositions[8];
    drawCommand->f94 = vertexColors[3];
    drawCommand->f98 = pk(textureCoordinates[10], textureCoordinates[9]);
    drawCommand->f9c = vertexPositions[9] | ((u32)vertexPositions[10] << 16);
    drawCommand->fa0 = vertexPositions[11];
    *(P8 *)&drawCommand->fa4 = *(P8 *)gGraphicsCommandTrailer;
    do { } while (G3X_GetPositionTestResult(&positionTestResult, &positionTestW) != 0);
    Graphics_AppendCommandRecord(drawCommand, 0xac, positionTestResult.positionTestZ);
    do { } while (G3X_GetClipMtx((u8 *)drawCommand + 0x14) != 0);
    *(vu32 *)0x4000448 = 1;
}
