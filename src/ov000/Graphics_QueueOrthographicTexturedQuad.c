#include "types.h"
#pragma opt_propagation off

typedef struct {
    u32 commandBufferStartAddress;
    u32 commandBufferByteCapacity;
    u32 commandWriteAddress;
} GraphicsOrthographicQuadCommandBufferPrefixView;

typedef struct {
    u32 commandTemplateWords[22];
} GraphicsOrthographicQuadTemplateCopyView;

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
} GraphicsOrthographicQuadMaterialView;

typedef struct {
    u32 materialCommandOpcodes;
    u32 polygonAttributes;
    u32 textureImageParameters;
    u32 paletteBaseOperand;
    u32 matrixAndBeginCommandOpcodes;
    u32 clipMatrixFirstTwelveWords[(0x44 - 0x14) / 4];
    s32 clipMatrixRow3X;
    s32 clipMatrixRow3Y;
    s32 clipMatrixRow3Z;
    u32 clipMatrixRow3W;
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
} GraphicsOrthographicTexturedQuadCommand;

typedef struct {
    u32 a;
    u32 b;
    u32 c;
} Tmp;

typedef struct { s32 x, y, z; } V3;
typedef struct { u32 endAndPopCommandOpcodes, matrixPopCount; } GraphicsOrthographicQuadTrailerWords;

#define pk(hi, lo) ((u16)(s16)((lo) >> 8) | ((u32)(u16)(s16)((hi) >> 8) << 16))

typedef struct { u8 translationXYBytes[8]; u32 translationZ; } GraphicsOrthographicQuadTranslationView;
extern GraphicsOrthographicQuadCommandBufferPrefixView *gGraphicsCommandContext;
extern GraphicsOrthographicQuadTemplateCopyView gGraphicsCommandTemplateHeader;
extern u32 gGraphicsCommandTrailer[];
typedef struct { u32 depthOffsets[4]; } GraphicsOrthographicQuadDepthOffsetTableView;
extern GraphicsOrthographicQuadDepthOffsetTableView gGraphicsOrthographicQuadDepthOffsets;
extern u8 gGraphicsOffsetQuadProjectionMatrix[];
extern u8 gGraphicsCenteredQuadProjectionMatrix[];
extern u8 gGraphicsQuadViewMatrix[];
extern u32 Graphics_AdvancePolygonId(void);
extern BOOL DualScreen3D_IsEnabled(void);
extern BOOL DualScreen3D_GetSwapParity(void);
extern void G3_LoadMtx44(void *);
extern void G3_LoadMtx43(void *);
extern void G3_MultTransMtx33(u32, GraphicsOrthographicQuadTranslationView *);
extern void *Graphics_GetProjectionMatrixStorage(void);
extern u32 G3X_GetClipMtx(void *);
extern void Graphics_AppendTypedCommandRecord(void *, u32, u32, u32);

void Graphics_QueueOrthographicTexturedQuad(GraphicsOrthographicQuadMaterialView *material, u32 linearTransformMatrixAddress, GraphicsOrthographicQuadTranslationView *translationVector, s32 quadWidth, s16 quadHeight, u16 vertexColorBgr555, s32 *textureCoordinateTriples, u32 depthLayerIndex)
{
    GraphicsOrthographicQuadDepthOffsetTableView depthOffsetTable;
    GraphicsOrthographicTexturedQuadCommand *drawCommand;
    s16 halfWidth;
    s16 halfHeight;
    depthOffsetTable = gGraphicsOrthographicQuadDepthOffsets;
    drawCommand = (GraphicsOrthographicTexturedQuadCommand *)gGraphicsCommandContext->commandWriteAddress;
    gGraphicsCommandContext->commandWriteAddress = (u32)drawCommand + 0xa0;
    if (gGraphicsCommandContext->commandWriteAddress - gGraphicsCommandContext->commandBufferStartAddress > gGraphicsCommandContext->commandBufferByteCapacity) return;
    *(GraphicsOrthographicQuadTemplateCopyView *)drawCommand = *(&gGraphicsCommandTemplateHeader);
    drawCommand->polygonAttributes = (material->polygonMode << 4) | 0xc0 | (Graphics_AdvancePolygonId() << 24) | (material->polygonAlpha << 16);
    drawCommand->textureImageParameters = (material->textureBaseByteOffset >> 3) | (material->textureFormat << 26) | (material->textureCoordinateGenerationMode << 30) | (material->textureWidthCode << 20)
           | (material->textureHeightCode << 23) | (material->textureRepeatMode << 16) | (material->textureFlipMode << 18) | (material->transparentPaletteZero << 29);
    drawCommand->paletteBaseOperand = material->paletteBaseByteOffset >> (4 - (material->paletteAddressFormat == 2));
    *(vu32 *)0x4000444 = 0;
    *(vu32 *)0x4000440 = 0;
    if (DualScreen3D_IsEnabled() && !DualScreen3D_GetSwapParity()) G3_LoadMtx44(gGraphicsOffsetQuadProjectionMatrix);
    else G3_LoadMtx44(gGraphicsCenteredQuadProjectionMatrix);
    *(vu32 *)0x4000440 = 2;
    *(vu32 *)0x4000444 = 0;
    G3_LoadMtx43(gGraphicsQuadViewMatrix);
    translationVector->translationZ += depthOffsetTable.depthOffsets[depthLayerIndex];
    G3_MultTransMtx33(linearTransformMatrixAddress, translationVector);
    drawCommand->primitiveMode = 1;
    halfWidth = (s16)((((s64)quadWidth * 0x800) + 0x800) >> 12);
    halfHeight = (s16)((((s64)quadHeight * 0x800) + 0x800) >> 12);
    drawCommand->firstVertexCommandOpcodes = 0x22232220;
    drawCommand->middleVertexCommandOpcodes = 0x22232223;
    drawCommand->lastVertexCommandOpcode = 0x23;
    drawCommand->vertexColorBgr555 = vertexColorBgr555;
    drawCommand->vertex0PackedTextureCoordinates = pk(textureCoordinateTriples[1], textureCoordinateTriples[0]);
    drawCommand->vertex0PackedXY = (u16)(-halfWidth) | ((u32)(u16)halfHeight << 16);
    drawCommand->vertex0ZWord = 0;
    drawCommand->vertex1PackedTextureCoordinates = pk(textureCoordinateTriples[4], textureCoordinateTriples[3]);
    drawCommand->vertex1PackedXY = (u16)(-halfWidth) | ((u32)(u16)(-halfHeight) << 16);
    drawCommand->vertex1ZWord = 0;
    drawCommand->vertex2PackedTextureCoordinates = pk(textureCoordinateTriples[7], textureCoordinateTriples[6]);
    drawCommand->vertex2PackedXY = (u16)halfWidth | ((u32)(u16)(-halfHeight) << 16);
    drawCommand->vertex2ZWord = 0;
    drawCommand->vertex3PackedTextureCoordinates = pk(textureCoordinateTriples[10], textureCoordinateTriples[9]);
    drawCommand->vertex3PackedXY = (u16)halfWidth | ((u32)(u16)halfHeight << 16);
    drawCommand->vertex3ZWord = 0;
    *(GraphicsOrthographicQuadTrailerWords *)&drawCommand->endAndPopCommandOpcodes = *(GraphicsOrthographicQuadTrailerWords *)gGraphicsCommandTrailer;
    Graphics_AppendTypedCommandRecord(drawCommand, 0xa0, translationVector->translationZ, depthLayerIndex);
    do { } while (G3X_GetClipMtx((u8 *)drawCommand + 0x14) != 0);
    *(vu32 *)0x4000448 = 1;
    *(vu32 *)0x4000440 = 0;
    G3_LoadMtx44(Graphics_GetProjectionMatrixStorage());
    *(vu32 *)0x4000440 = 2;
    *(vu32 *)0x4000448 = 1;
}
