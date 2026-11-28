#include "types.h"

typedef struct {
    u32 commandBufferStartAddress;
    u32 commandBufferByteCapacity;
    u32 commandWriteAddress;
} GraphicsTriangleCommandBufferPrefixView;

typedef struct {
    u32 commandTemplateWords[22];
} GraphicsTriangleTemplateCopyView;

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
} GraphicsTriangleMaterialView;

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
    u32 remainingVertexCommandOpcodes;
    u32 vertex1PackedXY;
    u32 vertex1ZWord;
    u32 vertex2PackedTextureCoordinates;
    u32 vertex2PackedXY;
    u32 vertex2ZWord;
    u32 endAndPopCommandOpcodes;
    u32 matrixPopCount;
    u32 f90;
    u32 f94;
    u32 f98;
    u32 f9c;
} GraphicsMapRelativeTriangleCommandView;

typedef struct {
    u32 positionTestX;
    u32 positionTestY;
    u32 positionTestZ;
} GraphicsTrianglePositionTestResult;

typedef struct { s32 x, y, z; } V3;
typedef struct { u32 endAndPopCommandOpcodes, matrixPopCount; } GraphicsTriangleTrailerWords;

static inline u32 pk(s32 textureTFx12, s32 textureSFx12)
{
    s16 packedTextureT = textureTFx12 >> 8;
    s16 packedTextureS = textureSFx12 >> 8;
    return (u16)packedTextureS | ((u32)(u16)packedTextureT << 16);
}

extern GraphicsTriangleCommandBufferPrefixView *gGraphicsCommandContext;
extern GraphicsTriangleTemplateCopyView gGraphicsCommandTemplateHeader;
extern u32 gGraphicsCommandTrailer[];
extern u32 Graphics_AdvancePolygonId(void);
extern void MTX_Copy33To44_(u32, void *);
extern void Map_GetViewPosition(s16 *, s16 *);
extern u32 DualScreen3D_IsEnabled(void);
extern double _dflt(s32);
extern void G3_MultMtx44(void *);
extern u32 G3X_GetPositionTestResult(void *, void *);
extern u32 G3X_GetClipMtx(void *);
extern void Graphics_AppendCommandRecord(void *, u32, u32);

void Graphics_QueueMapRelativeTexturedTriangle(GraphicsTriangleMaterialView *material, u32 linearTransformMatrixAddress, s32 *translationVector, u16 *vertexCoordinateHalfwords, u16 vertexColorBgr555, s32 *textureCoordinateTriples, u32 polygonId, u32 depthSortOffset)
{
    GraphicsMapRelativeTriangleCommandView *drawCommand;
    s16 mapViewX, mapViewY;
    s32 translationZWord;
    u32 resolvedPolygonId;
    u32 positionTestW;
    GraphicsTrianglePositionTestResult positionTestResult;

    drawCommand = (GraphicsMapRelativeTriangleCommandView *)gGraphicsCommandContext->commandWriteAddress;
    gGraphicsCommandContext->commandWriteAddress = (u32)drawCommand + 0x90;
    if (gGraphicsCommandContext->commandWriteAddress - gGraphicsCommandContext->commandBufferStartAddress > gGraphicsCommandContext->commandBufferByteCapacity) return;
    *(GraphicsTriangleTemplateCopyView *)drawCommand = gGraphicsCommandTemplateHeader;
    resolvedPolygonId = polygonId;
    if (resolvedPolygonId == 0x20) resolvedPolygonId = Graphics_AdvancePolygonId();
    drawCommand->polygonAttributes = (material->polygonMode << 4) | 0xc0 | (resolvedPolygonId << 24) | (material->polygonAlpha << 16);
    drawCommand->textureImageParameters = (material->textureBaseByteOffset >> 3) | (material->textureFormat << 26) | (material->textureCoordinateGenerationMode << 30) | (material->textureWidthCode << 20)
           | (material->textureHeightCode << 23) | (material->textureRepeatMode << 16) | (material->textureFlipMode << 18) | (material->transparentPaletteZero << 29);
    drawCommand->paletteBaseOperand = material->paletteBaseByteOffset >> (4 - (material->paletteAddressFormat == 2));
    MTX_Copy33To44_(linearTransformMatrixAddress, (u8 *)drawCommand + 0x14);
    Map_GetViewPosition(&mapViewX, &mapViewY);
    translationVector[0] = (s32)((u32)translationVector[0] - (u32)(((mapViewX + 0x80) * 0x1000) / 100));
    translationVector[1] = (s32)((u32)translationVector[1] + (u32)(((mapViewY + 0x60) * 0x1000) / 100));
    drawCommand->matrixRow3X = translationVector[0];
    drawCommand->matrixRow3Y = translationVector[1];
    if (DualScreen3D_IsEnabled() != 0) {
        translationZWord = translationVector[2];
        if (_dflt(translationZWord) == 81920.0) goto plain;
        goto add;
    }
plain:
    drawCommand->matrixRow3Z = translationVector[2];
    goto done;
add:
    drawCommand->matrixRow3Z = (s32)((u32)translationZWord + 0xcccc);
done:
    *(vu32 *)0x4000444 = 0;
    G3_MultMtx44((u8 *)drawCommand + 0x14);
    { u32 firstVertexXHalfword = vertexCoordinateHalfwords[0], firstVertexYHalfword = vertexCoordinateHalfwords[1], firstVertexZHalfword = vertexCoordinateHalfwords[2];
    *(vu32 *)0x40005c4 = firstVertexXHalfword | (firstVertexYHalfword << 16);
    *(vu32 *)0x40005c4 = firstVertexZHalfword; }
    drawCommand->firstVertexCommandOpcodes = 0x22232220;
    drawCommand->remainingVertexCommandOpcodes = 0x232223;
    drawCommand->vertexColorBgr555 = vertexColorBgr555;
    drawCommand->vertex0PackedTextureCoordinates = pk(textureCoordinateTriples[1], textureCoordinateTriples[0]);
    drawCommand->vertex0PackedXY = vertexCoordinateHalfwords[0] | ((u32)vertexCoordinateHalfwords[1] << 16);
    drawCommand->vertex0ZWord = vertexCoordinateHalfwords[2];
    drawCommand->vertex1PackedTextureCoordinates = pk(textureCoordinateTriples[4], textureCoordinateTriples[3]);
    drawCommand->vertex1PackedXY = vertexCoordinateHalfwords[3] | ((u32)vertexCoordinateHalfwords[4] << 16);
    drawCommand->vertex1ZWord = vertexCoordinateHalfwords[5];
    drawCommand->vertex2PackedTextureCoordinates = pk(textureCoordinateTriples[7], textureCoordinateTriples[6]);
    drawCommand->vertex2PackedXY = vertexCoordinateHalfwords[6] | ((u32)vertexCoordinateHalfwords[7] << 16);
    drawCommand->vertex2ZWord = vertexCoordinateHalfwords[8];
    *(GraphicsTriangleTrailerWords *)&drawCommand->endAndPopCommandOpcodes = *(GraphicsTriangleTrailerWords *)gGraphicsCommandTrailer;
    do { } while (G3X_GetPositionTestResult(&positionTestResult, &positionTestW) != 0);
    Graphics_AppendCommandRecord(drawCommand, 0x90, positionTestResult.positionTestZ - depthSortOffset);
    do { } while (G3X_GetClipMtx((u8 *)drawCommand + 0x14) != 0);
    *(vu32 *)0x4000448 = 1;
}
