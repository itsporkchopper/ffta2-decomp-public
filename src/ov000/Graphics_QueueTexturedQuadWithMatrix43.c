#pragma opt_propagation off
#include "types.h"

typedef struct {
    u32 commandBufferStartAddress;
    u32 commandBufferByteCapacity;
    u32 commandWriteAddress;
} GraphicsMatrix43QuadCommandBufferPrefixView;

typedef struct {
    u32 commandTemplateWords[22];
} GraphicsMatrix43QuadTemplateCopyView;

typedef struct {
    u32 polygonMode;
    u8 polygonAlpha;
    u8 pad5[3];
    u32 fogEnabled;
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
} GraphicsMatrix43QuadMaterialView;

typedef struct {
    u32 materialCommandOpcodes;
    u32 polygonAttributes;
    u32 textureImageParameters;
    u32 paletteBaseOperand;
    u32 matrixAndBeginCommandOpcodes;
    u32 pad14[(0x44 - 0x14) / 4];
    s32 clipMatrixRow3X;
    s32 clipMatrixRow3Y;
    s32 clipMatrixRow3Z;
    u32 pad50;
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
} GraphicsMatrix43TexturedQuadCommand;

typedef struct {
    u32 positionTestX;
    u32 positionTestY;
    u32 positionTestZ;
} GraphicsMatrix43QuadPositionTestResult;

typedef struct { s32 x, y, z; } V3;
typedef struct { u32 endAndPopCommandOpcodes, matrixPopCount; } GraphicsMatrix43QuadTrailerWords;

#define pkm(hi, lo) ((u16)(s16)((lo) >> 8) | ((u32)(u16)(s16)((hi) >> 8) << 16))
static inline u32 pk(s32 textureTFx12, s32 textureSFx12)
{
    s16 packedTextureT = textureTFx12 >> 8;
    s16 packedTextureS = textureSFx12 >> 8;
    return (u16)packedTextureS | ((u32)(u16)packedTextureT << 16);
}

extern GraphicsMatrix43QuadCommandBufferPrefixView *gGraphicsCommandContext;
extern GraphicsMatrix43QuadTemplateCopyView gGraphicsCommandTemplateHeader;
extern u32 gGraphicsCommandTrailer[];
extern u32 gGraphicsForcedPolygonFogOverride;
extern u32 Graphics_AdvancePolygonId(void);
extern void G3_MultMtx43(u32);
extern u32 G3X_GetPositionTestResult(void *, void *);
extern u32 G3X_GetClipMtx(void *);
extern void Graphics_AppendCommandRecord(void *, u32, u32);

void Graphics_QueueTexturedQuadWithMatrix43(GraphicsMatrix43QuadMaterialView *material, u32 transformMatrix43, u16 *vertexPositions, u16 *vertexColors, s32 *textureCoordinatesFx12, u32 polygonId)
{
    GraphicsMatrix43TexturedQuadCommand *drawCommand;
    u32 fogAttributeMask;
    u32 resolvedPolygonId;
    u32 positionTestW;
    GraphicsMatrix43QuadPositionTestResult positionTestResult;

    if (material->polygonAlpha <= 1) return;
    drawCommand = (GraphicsMatrix43TexturedQuadCommand *)gGraphicsCommandContext->commandWriteAddress;
    gGraphicsCommandContext->commandWriteAddress = (u32)drawCommand + 0xa0;
    if (gGraphicsCommandContext->commandWriteAddress - gGraphicsCommandContext->commandBufferStartAddress > gGraphicsCommandContext->commandBufferByteCapacity) return;
    *(GraphicsMatrix43QuadTemplateCopyView *)drawCommand = gGraphicsCommandTemplateHeader;
    resolvedPolygonId = polygonId;
    fogAttributeMask = 0;
    if (gGraphicsForcedPolygonFogOverride == 0 && material->fogEnabled == 0) {} else fogAttributeMask = 0x8000;
    if (resolvedPolygonId == 0x20) resolvedPolygonId = Graphics_AdvancePolygonId();
    drawCommand->polygonAttributes = (material->polygonMode << 4) | 0xc0 | fogAttributeMask | (resolvedPolygonId << 24) | (material->polygonAlpha << 16);
    drawCommand->textureImageParameters = (material->textureBaseByteOffset >> 3) | (material->textureFormat << 26) | (material->textureCoordinateGenerationMode << 30) | (material->textureWidthCode << 20)
           | (material->textureHeightCode << 23) | (material->textureRepeatMode << 16) | (material->textureFlipMode << 18) | (material->transparentPaletteZero << 29);
    drawCommand->paletteBaseOperand = material->paletteBaseByteOffset >> (4 - (material->paletteAddressFormat == 2));
    if (transformMatrix43 != 0) {
        *(vu32 *)0x4000444 = 0;
        G3_MultMtx43(transformMatrix43);
    }
    { u32 firstVertexXHalfword, firstVertexYHalfword, firstVertexZHalfword; firstVertexZHalfword = vertexPositions[2]; firstVertexXHalfword = vertexPositions[0]; firstVertexYHalfword = vertexPositions[1];
    *(vu32 *)0x40005c4 = firstVertexXHalfword | (firstVertexYHalfword << 16);
    *(vu32 *)0x40005c4 = firstVertexZHalfword; }
    drawCommand->primitiveMode = 1;
    drawCommand->firstVertexCommandOpcodes = 0x22232220;
    drawCommand->middleVertexCommandOpcodes = 0x22232223;
    drawCommand->lastVertexCommandOpcode = 0x23;
    drawCommand->vertexColorBgr555 = vertexColors[0];
    drawCommand->vertex0PackedTextureCoordinates = pkm(textureCoordinatesFx12[1], textureCoordinatesFx12[0]);
    drawCommand->vertex0PackedXY = vertexPositions[0] | ((u32)vertexPositions[1] << 16);
    drawCommand->vertex0ZWord = vertexPositions[2];
    drawCommand->vertex1PackedTextureCoordinates = pkm(textureCoordinatesFx12[4], textureCoordinatesFx12[3]);
    drawCommand->vertex1PackedXY = vertexPositions[3] | ((u32)vertexPositions[4] << 16);
    drawCommand->vertex1ZWord = vertexPositions[5];
    drawCommand->vertex2PackedTextureCoordinates = pk(textureCoordinatesFx12[7], textureCoordinatesFx12[6]);
    drawCommand->vertex2PackedXY = vertexPositions[6] | ((u32)vertexPositions[7] << 16);
    drawCommand->vertex2ZWord = vertexPositions[8];
    drawCommand->vertex3PackedTextureCoordinates = pk(textureCoordinatesFx12[10], textureCoordinatesFx12[9]);
    drawCommand->vertex3PackedXY = vertexPositions[9] | ((u32)vertexPositions[10] << 16);
    drawCommand->vertex3ZWord = vertexPositions[11];
    *(GraphicsMatrix43QuadTrailerWords *)&drawCommand->endAndPopCommandOpcodes = *(GraphicsMatrix43QuadTrailerWords *)gGraphicsCommandTrailer;
    do { } while (G3X_GetPositionTestResult(&positionTestResult, &positionTestW) != 0);
    Graphics_AppendCommandRecord(drawCommand, 0xa0, positionTestResult.positionTestZ);
    do { } while (G3X_GetClipMtx((u8 *)drawCommand + 0x14) != 0);
    if (transformMatrix43 != 0) *(vu32 *)0x4000448 = 1;
}
