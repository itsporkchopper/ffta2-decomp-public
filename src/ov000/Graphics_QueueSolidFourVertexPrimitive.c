#include "types.h"
#pragma opt_propagation off

typedef struct {
    u32 commandBufferStartAddress;
    u32 commandBufferByteCapacity;
    u32 commandWriteAddress;
} GraphicsSolidPrimitiveCommandBufferPrefixView;

typedef struct {
    u32 commandTemplateWords[22];
} GraphicsSolidPrimitiveTemplateCopyView;

typedef struct {
    u32 f0;
    u8 polygonAlpha;
    u8 pad5[7];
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
} Src;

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
    u32 vertex0PackedXY;
    u32 vertex0ZWord;
    u32 vertex1PackedXY;
    u32 vertex1ZWord;
    u32 vertex2PackedXY;
    u32 vertex2ZWord;
    u32 lastVertexCommandOpcode;
    u32 vertex3PackedXY;
    u32 vertex3ZWord;
    u32 endAndPopCommandOpcodes;
    u32 matrixPopCount;
    u32 f8c;
    u32 f90;
    u32 f94;
    u32 f98;
    u32 f9c;
} GraphicsSolidFourVertexCommandView;

typedef struct {
    u32 positionTestX;
    u32 positionTestY;
    u32 positionTestZ;
} GraphicsSolidPositionTestResultWords;

static inline u32 pk(s32 hi, s32 lo)
{
    s32 h = (hi << 8) >> 16;
    s32 l = (lo << 8) >> 16;
    return ((u32)(u16)h << 16) | (u16)l;
}

extern GraphicsSolidPrimitiveCommandBufferPrefixView *gGraphicsCommandContext;
extern GraphicsSolidPrimitiveTemplateCopyView gGraphicsCommandTemplateHeader;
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

void Graphics_QueueSolidFourVertexPrimitive(Src *material, u32 transformMatrixAddress, u16 *vertexCoordinateHalfwords, u32 vertexColorBgr555, u32 polygonId, u32 depthSortOffset, u32 projectionMatrixAddress, u32 viewMatrixAddress, u32 primitiveMode)
{
    GraphicsSolidFourVertexCommandView *drawCommand;
    u32 restoreProjectionMatrix = 0;
    u32 resolvedPolygonId;
    s16 mapViewX, mapViewY;
    u32 positionTestW;
    GraphicsSolidPositionTestResultWords positionTestResult;

    drawCommand = (GraphicsSolidFourVertexCommandView *)gGraphicsCommandContext->commandWriteAddress;
    gGraphicsCommandContext->commandWriteAddress = (u32)drawCommand + 0x8c;
    if (gGraphicsCommandContext->commandWriteAddress - gGraphicsCommandContext->commandBufferStartAddress > gGraphicsCommandContext->commandBufferByteCapacity) return;
    *(GraphicsSolidPrimitiveTemplateCopyView *)drawCommand = gGraphicsCommandTemplateHeader;
    resolvedPolygonId = (polygonId == 0x20) ? Graphics_AdvancePolygonId() : polygonId;
    if (material->polygonAlpha <= 1) return;
    if (material->polygonAlpha > 0x1f) material->polygonAlpha = 0x1f;
    drawCommand->polygonAttributes = (resolvedPolygonId << 24) | 0xc0 | (material->polygonAlpha << 16);
    MI_Copy64B(transformMatrixAddress, (u8 *)drawCommand + 0x14);
    if (projectionMatrixAddress == 0 && viewMatrixAddress == 0) {
        if (Scene_GetCurrentId() == 2 || Scene_GetCurrentId() == 3) {
            if (DualScreen3D_IsEnabled() == 0) {
                Map_GetViewPosition(&mapViewX, &mapViewY);
                drawCommand->matrixRow3X -= ((mapViewX + 0x80) << 12) / 100;
                drawCommand->matrixRow3Y += ((mapViewY + 0x60) << 12) / 100;
            } else {
                s32 matrixZWord = drawCommand->matrixRow3Z;
                if (_dfltu(matrixZWord) != 81920.0) {
                    drawCommand->matrixRow3Z = matrixZWord + 0xcccc;
                }
            }
        }
        *(vu32 *)0x4000444 = 0;
        G3_MultMtx44((u8 *)drawCommand + 0x14);
        { u32 positionTestInputZ = vertexCoordinateHalfwords[2]; u32 positionTestInputX = vertexCoordinateHalfwords[0]; u32 positionTestInputY = vertexCoordinateHalfwords[1];
        *(vu32 *)0x40005c4 = positionTestInputX | (positionTestInputY << 16);
        *(vu32 *)0x40005c4 = positionTestInputZ; }
    } else {
        *(vu32 *)0x4000444 = 0;
        *(vu32 *)0x4000440 = 0;
        G3_LoadMtx44(projectionMatrixAddress);
        *(vu32 *)0x4000440 = 2;
        *(vu32 *)0x4000444 = 0;
        G3_LoadMtx43(viewMatrixAddress);
        G3_MultMtx44((u8 *)drawCommand + 0x14);
        { u32 positionTestInputZ = vertexCoordinateHalfwords[2]; u32 positionTestInputX = vertexCoordinateHalfwords[0]; u32 positionTestInputY = vertexCoordinateHalfwords[1];
        *(vu32 *)0x40005c4 = positionTestInputX | (positionTestInputY << 16);
        *(vu32 *)0x40005c4 = positionTestInputZ; }
        restoreProjectionMatrix = 1;
    }
    drawCommand->primitiveMode = primitiveMode;
    drawCommand->firstVertexCommandOpcodes = 0x23232320;
    drawCommand->lastVertexCommandOpcode = 0x23;
    drawCommand->vertexColorBgr555 = vertexColorBgr555;
    drawCommand->vertex0PackedXY = vertexCoordinateHalfwords[0] | (vertexCoordinateHalfwords[1] << 16);
    drawCommand->vertex0ZWord = vertexCoordinateHalfwords[2];
    drawCommand->vertex1PackedXY = vertexCoordinateHalfwords[3] | (vertexCoordinateHalfwords[4] << 16);
    drawCommand->vertex1ZWord = vertexCoordinateHalfwords[5];
    drawCommand->vertex2PackedXY = vertexCoordinateHalfwords[6] | (vertexCoordinateHalfwords[7] << 16);
    drawCommand->vertex2ZWord = vertexCoordinateHalfwords[8];
    drawCommand->vertex3PackedXY = vertexCoordinateHalfwords[9] | (vertexCoordinateHalfwords[10] << 16);
    drawCommand->vertex3ZWord = vertexCoordinateHalfwords[11];
    { u32 endAndPopCommandOpcodes = gGraphicsCommandTrailer[0]; u32 matrixPopCount = gGraphicsCommandTrailer[1];
    drawCommand->endAndPopCommandOpcodes = endAndPopCommandOpcodes;
    drawCommand->matrixPopCount = matrixPopCount; }
    do { } while (G3X_GetPositionTestResult(&positionTestResult, &positionTestW) != 0);
    Graphics_AppendCommandRecord(drawCommand, 0x8c, positionTestResult.positionTestZ - depthSortOffset);
    do { } while (G3X_GetClipMtx((u8 *)drawCommand + 0x14) != 0);
    *(vu32 *)0x4000448 = 1;
    if (restoreProjectionMatrix == 0) return;
    *(vu32 *)0x4000440 = 0;
    G3_LoadMtx44(Graphics_GetProjectionMatrixStorage());
    *(vu32 *)0x4000440 = 2;
}
