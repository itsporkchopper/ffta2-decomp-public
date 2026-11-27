#include "types.h"

typedef struct {
    u32 commandBufferStartAddress;
    u32 commandBufferByteCapacity;
    u32 commandWriteAddress;
} GraphicsPrimitiveCommandBufferPrefixView;

typedef struct {
    u32 commandTemplateWords[22];
} GraphicsPrimitiveTemplateCopyView;

typedef struct {
    u32 polygonMode;
    u8 polygonAlpha;
    u8 pad5[7];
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
} GraphicsTexturedPrimitiveMaterialView;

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
} GraphicsTexturedFourVertexCommand;

typedef struct {
    u32 positionTestX;
    u32 positionTestY;
    u32 positionTestZ;
} GraphicsPositionTestResultWords;
typedef struct { u32 endAndPopCommandOpcodes, matrixPopCount; } GraphicsPrimitiveTrailerWords;

static inline u32 pk(s32 textureTFx12, s32 textureSFx12)
{
    s16 packedTextureT = textureTFx12 >> 8;
    s16 packedTextureS = textureSFx12 >> 8;
    return (u16)packedTextureS | ((u32)(u16)packedTextureT << 16);
}

extern GraphicsPrimitiveCommandBufferPrefixView *gGraphicsCommandContext;
extern GraphicsPrimitiveTemplateCopyView gGraphicsCommandTemplateHeader;
extern u32 gGraphicsCommandTrailer[];
extern u32 Graphics_AdvancePolygonId(void);
extern void MI_Copy64B(u32, void *);
extern u32 Scene_GetCurrentId(void);
extern u32 DualScreen3D_IsEnabled(void);
extern void Map_GetViewPosition(s16 *, s16 *);
extern double _dfltu(u32);
extern s32 _dneq(double, double);
extern void G3_MultMtx44(void *);
extern void G3_LoadMtx44(u32);
extern void G3_LoadMtx43(u32);
extern u32 G3X_GetPositionTestResult(void *, void *);
extern u32 G3X_GetClipMtx(void *);
extern void Graphics_AppendCommandRecord(void *, u32, u32);
extern u32 Graphics_GetProjectionMatrixStorage(void);

void Graphics_QueueTexturedFourVertexPrimitive(GraphicsTexturedPrimitiveMaterialView *material, u32 transformMatrixAddress, u16 *vertexCoordinateHalfwords, u32 vertexColorBgr555, s32 *textureCoordinateTriples, u32 polygonId, u32 depthSortOffset, u32 a7, u8 *alphaMultiplierByte, u32 projectionMatrixAddress, u32 viewMatrixAddress, u32 primitiveMode)
{
    GraphicsTexturedFourVertexCommand *drawCommand;
    u32 restoreProjectionMatrix = 0;
    u32 resolvedPolygonId;
    s16 mapViewX, mapViewY;
    u32 positionTestW;
    GraphicsPositionTestResultWords positionTestResult;

    drawCommand = (GraphicsTexturedFourVertexCommand *)gGraphicsCommandContext->commandWriteAddress;
    gGraphicsCommandContext->commandWriteAddress = (u32)drawCommand + 0xa0;
    if (gGraphicsCommandContext->commandWriteAddress - gGraphicsCommandContext->commandBufferStartAddress > gGraphicsCommandContext->commandBufferByteCapacity) return;
    *(GraphicsPrimitiveTemplateCopyView *)drawCommand = gGraphicsCommandTemplateHeader;
    resolvedPolygonId = (polygonId == 0x20) ? Graphics_AdvancePolygonId() : polygonId;
    if (alphaMultiplierByte != 0) {
        material->polygonAlpha = (material->polygonAlpha * *alphaMultiplierByte) / 31;
    }
    if (material->polygonAlpha <= 1) return;
    if (material->polygonAlpha > 0x1f) material->polygonAlpha = 0x1f;
    drawCommand->polygonAttributes = (material->polygonMode << 4) | 0xc0 | ((u32)resolvedPolygonId << 24) | (material->polygonAlpha << 16);
    drawCommand->textureImageParameters = (material->textureBaseByteOffset >> 3) | (material->textureFormat << 26) | (material->textureCoordinateGenerationMode << 30) | (material->textureWidthCode << 20)
           | (material->textureHeightCode << 23) | (material->textureRepeatMode << 16) | (material->textureFlipMode << 18) | (material->transparentPaletteZero << 29);
    drawCommand->paletteBaseOperand = material->paletteBaseByteOffset >> (4 - (material->paletteAddressFormat == 2));
    MI_Copy64B(transformMatrixAddress, (u8 *)drawCommand + 0x14);
    if (projectionMatrixAddress == 0 && viewMatrixAddress == 0) {
        if (Scene_GetCurrentId() == 2 || Scene_GetCurrentId() == 3) {
            if (DualScreen3D_IsEnabled() == 0) {
                Map_GetViewPosition(&mapViewX, &mapViewY);
                drawCommand->matrixRow3X = (s32)((u32)drawCommand->matrixRow3X - (u32)(((mapViewX + 0x80) * 0x1000) / 100));
                drawCommand->matrixRow3Y = (s32)((u32)drawCommand->matrixRow3Y + (u32)(((mapViewY + 0x60) * 0x1000) / 100));
            } else {
                s32 matrixZWord = drawCommand->matrixRow3Z;
                if (_dfltu(matrixZWord) != 81920.0) {
                    drawCommand->matrixRow3Z = (s32)((u32)matrixZWord + 0xcccc);
                }
            }
        }
        *(vu32 *)0x4000444 = 0;
        G3_MultMtx44((u8 *)drawCommand + 0x14);
        { u32 firstVertexXHalfword = vertexCoordinateHalfwords[0], firstVertexYHalfword = vertexCoordinateHalfwords[1], firstVertexZHalfword = vertexCoordinateHalfwords[2];
        *(vu32 *)0x40005c4 = firstVertexXHalfword | (firstVertexYHalfword << 16);
        *(vu32 *)0x40005c4 = firstVertexZHalfword; }
    } else {
        *(vu32 *)0x4000444 = 0;
        *(vu32 *)0x4000440 = 0;
        G3_LoadMtx44(projectionMatrixAddress);
        *(vu32 *)0x4000440 = 2;
        *(vu32 *)0x4000444 = 0;
        G3_LoadMtx43(viewMatrixAddress);
        G3_MultMtx44((u8 *)drawCommand + 0x14);
        { u32 firstVertexXHalfword = vertexCoordinateHalfwords[0], firstVertexYHalfword = vertexCoordinateHalfwords[1], firstVertexZHalfword = vertexCoordinateHalfwords[2];
        *(vu32 *)0x40005c4 = firstVertexXHalfword | (firstVertexYHalfword << 16);
        *(vu32 *)0x40005c4 = firstVertexZHalfword; }
        restoreProjectionMatrix = 1;
    }
    drawCommand->primitiveMode = primitiveMode;
    drawCommand->firstVertexCommandOpcodes = 0x22232220;
    drawCommand->middleVertexCommandOpcodes = 0x22232223;
    drawCommand->lastVertexCommandOpcode = 0x23;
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
    drawCommand->vertex3PackedTextureCoordinates = pk(textureCoordinateTriples[10], textureCoordinateTriples[9]);
    drawCommand->vertex3PackedXY = vertexCoordinateHalfwords[9] | ((u32)vertexCoordinateHalfwords[10] << 16);
    drawCommand->vertex3ZWord = vertexCoordinateHalfwords[11];
    *(GraphicsPrimitiveTrailerWords *)&drawCommand->endAndPopCommandOpcodes = *(GraphicsPrimitiveTrailerWords *)gGraphicsCommandTrailer;
    do { } while (G3X_GetPositionTestResult(&positionTestResult, &positionTestW) != 0);
    Graphics_AppendCommandRecord(drawCommand, 0xa0, positionTestResult.positionTestZ - depthSortOffset);
    do { } while (G3X_GetClipMtx((u8 *)drawCommand + 0x14) != 0);
    *(vu32 *)0x4000448 = 1;
    if (restoreProjectionMatrix == 0) return;
    *(vu32 *)0x4000440 = 0;
    G3_LoadMtx44(Graphics_GetProjectionMatrixStorage());
    *(vu32 *)0x4000440 = 2;
}
