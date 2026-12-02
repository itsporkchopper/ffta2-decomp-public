#include "graphics_quad_transform.h"
#include "graphics_command_storage.h"
#include "graphics_quad_material.h"
#include "graphics_submission_control.h"
#include "graphics_overlay_view_tables.h"

typedef struct {
    u32 commandAddress;
    u32 commandByteCount;
    u32 depthSortKey;
} GraphicsCommandRecord;

typedef struct {
    u32 commandAddress;
    u32 commandByteCount;
    u32 depthSortKey;
    u32 submissionType;
} GraphicsTypedCommandRecord;

typedef struct GraphicsCommandContext {
    u32 commandBufferStartAddress;
    u32 commandBufferByteCapacity;
    u32 commandWriteAddress;
    GraphicsCommandRecord *untypedRecords;
    u32 untypedRecordCapacity;
    u32 untypedRecordCount;
    GraphicsTypedCommandRecord *typedRecords;
    u32 typedRecordCapacity;
    u32 typedRecordCount;
} GraphicsCommandContext;

extern GraphicsCommandContext *gGraphicsCommandContext;
extern GraphicsCommandTemplate gGraphicsCommandTemplateHeader;
extern GraphicsCommandTrailerWords gGraphicsCommandTrailer;
extern GraphicsProjectionMatrix gGraphicsDefaultProjectionMatrix;
extern GraphicsProjectionMatrix gGraphicsProjectionScratchMatrix;

extern u16 gGraphicsToonTable[32];
extern u16 gGraphicsNormalizedFirstColumn[3];
extern u16 gGraphicsNormalizedSecondColumn[3];
extern s32 gGraphicsNormalizedThirdColumn[3];

void Graphics_ReleaseCommandContext(void);

extern void MATH_QSort(void *base, u32 n, u32 size, void *cmp, void *buf);
extern s32 Graphics_CompareCommandSortKeysDescending(s32 *firstCommand, s32 *secondCommand);
extern s32 Graphics_CompareCommandSortKeysAscending(s32 *firstCommand, s32 *secondCommand);

void Graphics_SortCommandLists(void) {
    u8 sortWorkspace[0x40];
    MATH_QSort(gGraphicsCommandContext->untypedRecords, gGraphicsCommandContext->untypedRecordCount, 0xc, Graphics_CompareCommandSortKeysDescending, sortWorkspace);
    MATH_QSort(gGraphicsCommandContext->typedRecords, gGraphicsCommandContext->typedRecordCount, 0x10, Graphics_CompareCommandSortKeysAscending, sortWorkspace);
}

extern void DC_FlushRange(u32, u32);
extern void MI_SendGXCommand(s32, u32, u32);

#pragma opt_strength_reduction off
#pragma opt_lifetimes off
#pragma opt_loop_invariants off
void Graphics_SortAndSubmitCommandLists(void)
{
    u32 recordIndex;
    GraphicsTypedCommandRecord *firstPassRecord;
    GraphicsTypedCommandRecord *lastPassRecord;
    vu32 *matrixCommandRegisters = (vu32 *)0x4000440;
    u32 z = 0;
    matrixCommandRegisters[0] = z;
    matrixCommandRegisters[5] = z;
    matrixCommandRegisters[0] = 2;
    matrixCommandRegisters[5] = z;
    Graphics_SortCommandLists();
    recordIndex = 0;
    goto c1;
b1:
    firstPassRecord = gGraphicsCommandContext->typedRecords + recordIndex;
    if (firstPassRecord->submissionType == 0x11) goto n1;
    DC_FlushRange(firstPassRecord->commandAddress, firstPassRecord->commandByteCount);
    MI_SendGXCommand(3, firstPassRecord->commandAddress, firstPassRecord->commandByteCount);
n1:
    recordIndex++;
c1:
    if (recordIndex < gGraphicsCommandContext->typedRecordCount) goto b1;
    recordIndex = 0;
    goto c2;
b2:
    DC_FlushRange(gGraphicsCommandContext->untypedRecords[recordIndex].commandAddress, gGraphicsCommandContext->untypedRecords[recordIndex].commandByteCount);
    MI_SendGXCommand(3, gGraphicsCommandContext->untypedRecords[recordIndex].commandAddress, gGraphicsCommandContext->untypedRecords[recordIndex].commandByteCount);
    recordIndex++;
c2:
    if (recordIndex < (*(GraphicsCommandContext *volatile *)&gGraphicsCommandContext)->untypedRecordCount) goto b2;
    recordIndex = 0;
    goto c3;
b3:
    lastPassRecord = gGraphicsCommandContext->typedRecords + recordIndex;
    if (lastPassRecord->submissionType == 0x12) goto n3;
    DC_FlushRange(lastPassRecord->commandAddress, lastPassRecord->commandByteCount);
    MI_SendGXCommand(3, lastPassRecord->commandAddress, lastPassRecord->commandByteCount);
n3:
    recordIndex++;
c3:
    if (recordIndex < gGraphicsCommandContext->typedRecordCount) goto b3;
}
#pragma opt_loop_invariants reset
#pragma opt_lifetimes reset
#pragma opt_strength_reduction reset

void Graphics_AppendCommandRecord(void *commandAddress, u32 commandByteCount, u32 depthSortKey) {
    GraphicsCommandContext *graphicsCommandContext = gGraphicsCommandContext;
    u32 recordIndex = graphicsCommandContext->untypedRecordCount;
    GraphicsCommandRecord *record;
#ifdef BUGFIX
    if (recordIndex >= graphicsCommandContext->untypedRecordCapacity) return;
#else
    //! @bug The queue rejects its final allocated slot.
    if (recordIndex + 1 >= graphicsCommandContext->untypedRecordCapacity) return;
#endif
    record = graphicsCommandContext->untypedRecords + recordIndex;
    graphicsCommandContext->untypedRecords[recordIndex].commandAddress = (u32)commandAddress;
    record->commandByteCount = commandByteCount;
    record->depthSortKey = depthSortKey;
    gGraphicsCommandContext->untypedRecordCount++;
}

void Graphics_AppendTypedCommandRecord(void *commandAddress, u32 commandByteCount, u32 depthSortKey, s32 layerIndex) {
    GraphicsCommandContext *graphicsCommandContext = gGraphicsCommandContext;
    u32 recordIndex = graphicsCommandContext->typedRecordCount;
    GraphicsTypedCommandRecord *record;
    GraphicsTypedCommandRecord *recordBase;
#ifdef BUGFIX
    if (recordIndex >= graphicsCommandContext->typedRecordCapacity) return;
#else
    //! @bug The queue rejects its final allocated slot.
    if (recordIndex + 1 >= graphicsCommandContext->typedRecordCapacity) return;
#endif
    recordBase = graphicsCommandContext->typedRecords;
    recordBase[recordIndex].commandAddress = (u32)commandAddress;
    record = recordBase + recordIndex;
    record->commandByteCount = commandByteCount;
    record->depthSortKey = depthSortKey;
    if (layerIndex < 2) record->submissionType = 0x11;
    else record->submissionType = 0x12;
    gGraphicsCommandContext->typedRecordCount++;
}

#pragma opt_propagation off

extern u8 gGraphicsCommandTemplateBody[];
extern u8 gGraphicsCenteredQuadProjectionMatrix[];
extern u8 gGraphicsOffsetQuadProjectionMatrix[];
extern u8 gGraphicsClippedQuadProjectionMatrix[];
extern u8 gGraphicsQuadViewMatrix[];
extern u8 gGraphicsDepthScaledViewMatrix[];
extern void *Mem_AllocSigned(s32, s32);
extern void MI_CpuFill8(void *, s32, s32);
extern void Oam_InitializeEffectStaging(s32, s32);
extern void G3i_OrthoW_(u32 topPlane, u32 bottomPlane, u32 leftPlane, u32 rightPlane, u32 nearPlane, u32 farPlane, u32 wScale, s32 loadToGeometry, void *projectionMatrixOut);
extern void G3i_LookAt_(void *, void *, void *, s32, void *);
extern void *Graphics_GetProjectionMatrixIfInitialized(void);
extern void G3_LoadMtx44(void *);
extern void MTX_ScaleApply43(void *, void *, s32, s32, s32);

void Graphics_InitializeCommandContext(void)
{
    GraphicsViewVector quadViewEyePosition;
    GraphicsViewVector quadViewTargetOrigin;
    GraphicsViewVector quadViewUpVector;
    GraphicsViewVector *viewTarget;
    GraphicsViewVector depthScaledViewEyePosition;
    GraphicsViewVector depthScaledViewTargetOrigin;
    GraphicsViewVector depthScaledViewUpVector;
    if (gGraphicsCommandContext != 0) return;
    Graphics_ReleaseCommandContext();
    gGraphicsCommandContext = Mem_AllocSigned(4, 0x24);
    gGraphicsCommandContext->commandBufferByteCapacity = 0x6400;
    gGraphicsCommandContext->commandBufferStartAddress = (u32)Mem_AllocSigned(4, gGraphicsCommandContext->commandBufferByteCapacity);
    gGraphicsCommandContext->commandWriteAddress = gGraphicsCommandContext->commandBufferStartAddress;
    gGraphicsCommandContext->untypedRecordCapacity = 0xa0;
    gGraphicsCommandContext->untypedRecords = Mem_AllocSigned(4, gGraphicsCommandContext->untypedRecordCapacity * 12);
    gGraphicsCommandContext->untypedRecordCount = 0;
    gGraphicsCommandContext->typedRecordCapacity = 0x40;
    gGraphicsCommandContext->typedRecords = Mem_AllocSigned(3, gGraphicsCommandContext->typedRecordCapacity << 4);
    gGraphicsCommandContext->typedRecordCount = 0;
    gGraphicsCommandTemplateHeader.materialCommandOpcodes = 0x2b2a29;
    gGraphicsCommandTemplateHeader.matrixAndBeginCommandOpcodes = 0x401811;
    gGraphicsCommandTemplateHeader.polygonAttributes = 0x1f00c0;
    gGraphicsCommandTemplateHeader.textureImageParameters = 0;
    gGraphicsCommandTemplateHeader.paletteBaseOperand = 0;
    MI_CpuFill8(gGraphicsCommandTemplateBody, 0, 0x40);
    gGraphicsCommandTemplateHeader.primitiveMode = 0;
    gGraphicsCommandTrailer.endAndPopCommandOpcodes = 0x1241;
    gGraphicsCommandTrailer.matrixPopCount = 1;
    Oam_InitializeEffectStaging(0, 0xc);
    G3i_OrthoW_(0x600, -0x600, -0x800, 0x800, 0, 0x80000, 0x1000, 1, &gGraphicsCenteredQuadProjectionMatrix[0]);
    G3i_OrthoW_(0x1200, 0x600, -0x800, 0x800, 0, 0x80000, 0x1000, 1, &gGraphicsOffsetQuadProjectionMatrix[0]);
    G3i_OrthoW_(-0x60, 0x60, -0x80, 0x80, 0, 0x80000, 0x1000, 1, &gGraphicsClippedQuadProjectionMatrix[0]);
    *(vu32 *)0x4000440 = 0;
    G3_LoadMtx44(Graphics_GetProjectionMatrixIfInitialized());
    quadViewEyePosition = gGraphicsQuadViewEyePosition[0];
    viewTarget = &quadViewTargetOrigin;
    viewTarget->x = 0;
    viewTarget->y = 0;
    viewTarget->z = 0;
    quadViewUpVector = gGraphicsQuadViewUpVector;
    *(vu32 *)0x4000440 = 2;
    *(vu32 *)0x4000444 = 0;
    G3i_LookAt_(&quadViewEyePosition, &quadViewUpVector, viewTarget, 1, &gGraphicsQuadViewMatrix[0]);
    *(vu32 *)0x4000448 = 1;
    G3i_OrthoW_(0xc00, -0xc00, -0x1000, 0x1000, 0, 0x80000, 0x1000, 1, gGraphicsDefaultProjectionMatrix.matrixWords);
    *(vu32 *)0x4000440 = 0;
    G3_LoadMtx44(Graphics_GetProjectionMatrixIfInitialized());
    depthScaledViewEyePosition = gGraphicsDepthScaledViewEyePosition;
    viewTarget = &depthScaledViewTargetOrigin;
    viewTarget->x = 0;
    viewTarget->y = 0;
    viewTarget->z = 0;
    depthScaledViewUpVector = gGraphicsDepthScaledViewUpVector;
    *(vu32 *)0x4000440 = 2;
    *(vu32 *)0x4000444 = 0;
    G3i_LookAt_(&depthScaledViewEyePosition, &depthScaledViewUpVector, viewTarget, 1, &gGraphicsDepthScaledViewMatrix[0]);
    *(vu32 *)0x4000448 = 1;
    MTX_ScaleApply43(gGraphicsDepthScaledViewMatrix, gGraphicsDepthScaledViewMatrix, 0x1000, 0x1000, 0x5000);
    MI_CpuFill8(&gGraphicsToonTable[0], 0, 0x40);
    gGraphicsForcedPolygonFogOverride.forcedPolygonFogOverride = 0;
}
#pragma opt_propagation reset

extern void Mem_FreeThunk(void *);
extern void Oam_ReleaseEffectStagingThunk(void);

void Graphics_ReleaseCommandContext(void) {
    if (gGraphicsCommandContext != NULL) {
        if (gGraphicsCommandContext->commandBufferStartAddress != 0) {
            Mem_FreeThunk((void *)gGraphicsCommandContext->commandBufferStartAddress);
        }
        if (gGraphicsCommandContext->untypedRecords != NULL) {
            Mem_FreeThunk(gGraphicsCommandContext->untypedRecords);
        }
        if (gGraphicsCommandContext->typedRecords != NULL) {
            Mem_FreeThunk(gGraphicsCommandContext->typedRecords);
        }
        Mem_FreeThunk(gGraphicsCommandContext);
    }
    Oam_ReleaseEffectStagingThunk();
}

extern void G3X_SetToonTable(void *);
extern void Oam_QueueEffectBufferAndSwap(void);

void Graphics_SubmitAndResetCommands(s32 swapBuffers) {
    Graphics_SortAndSubmitCommandLists();
    G3X_SetToonTable(gGraphicsToonTable);
    if (swapBuffers != 0) {
        *(vu32 *)0x4000540 = 1;
    }
    Oam_QueueEffectBufferAndSwap();
    gGraphicsCommandContext->commandWriteAddress = gGraphicsCommandContext->commandBufferStartAddress;
    gGraphicsCommandContext->untypedRecordCount = 0;
    gGraphicsCommandContext->typedRecordCount = 0;
}

typedef struct { s32 x, y, z; } GraphicsViewColumnVector;
extern void VEC_Normalize(GraphicsViewColumnVector *, GraphicsViewColumnVector *);

static inline void set(GraphicsViewColumnVector *columnVector, s32 x, s32 y, s32 z) {
    columnVector->x = x;
    columnVector->y = y;
    columnVector->z = z;
}

void Graphics_StoreNormalizedViewColumns(s32 *viewMatrix) {
    GraphicsViewColumnVector columnVector;
    set(&columnVector, viewMatrix[0], viewMatrix[3], viewMatrix[6]);
    VEC_Normalize(&columnVector, &columnVector);
    gGraphicsNormalizedFirstColumn[0] = columnVector.x;
    gGraphicsNormalizedFirstColumn[1] = columnVector.y;
    gGraphicsNormalizedFirstColumn[2] = columnVector.z;
    set(&columnVector, viewMatrix[1], viewMatrix[4], viewMatrix[7]);
    VEC_Normalize(&columnVector, &columnVector);
    gGraphicsNormalizedSecondColumn[0] = columnVector.x;
    gGraphicsNormalizedSecondColumn[1] = columnVector.y;
    gGraphicsNormalizedSecondColumn[2] = columnVector.z;
    set(&columnVector, viewMatrix[2], viewMatrix[5], viewMatrix[8]);
    VEC_Normalize(&columnVector, &columnVector);
    gGraphicsNormalizedThirdColumn[0] = columnVector.x;
    gGraphicsNormalizedThirdColumn[1] = columnVector.y;
    gGraphicsNormalizedThirdColumn[2] = columnVector.z;
}

u16 *Graphics_GetNormalizedFirstColumn(void) {
    return gGraphicsNormalizedFirstColumn;
}

u16 *Graphics_GetNormalizedSecondColumn(void) {
    return gGraphicsNormalizedSecondColumn;
}

s32 *Graphics_GetNormalizedThirdColumn(void) {
    return gGraphicsNormalizedThirdColumn;
}

extern void GraphicsTransferQueue_FreeDeferredSources(void);

void GraphicsTransferQueue_FreeDeferredSourcesTask(void) {
    GraphicsTransferQueue_FreeDeferredSources();
}

extern u32 gGraphicsBufferSwapPendingState;

u32 Graphics_GetBufferSwapPending(void) {
    return gGraphicsBufferSwapPendingState;
}

void Graphics_SetBufferSwapPending(u32 bufferSwapPending) {
    gGraphicsBufferSwapPendingState = bufferSwapPending;
}

void Graphics_RequestBufferSwap(void) {
    *(vu32 *)0x4000540 = 1;
    gGraphicsBufferSwapPendingState = 1;
}



u8 Graphics_AdvancePolygonId(void);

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
    u32 vertex0Color;
    u32 vertex0TextureCoordinates;
    u32 vertex0PositionXY;
    u32 vertex0PositionZ;
    u32 vertex1Color;
    u32 f70;
    u32 vertex1TextureCoordinates;
    u32 vertex1PositionXY;
    u32 vertex1PositionZ;
    u32 vertex2Color;
    u32 vertex2TextureCoordinates;
    u32 f88;
    u32 vertex2PositionXY;
    u32 vertex2PositionZ;
    u32 vertex3Color;
    u32 vertex3TextureCoordinates;
    u32 vertex3PositionXY;
    u32 vertex3PositionZ;
    u32 endAndPopCommandOpcodes;
    u32 fa8;
} GraphicsVertexColoredQuadCommandView;

typedef struct {
    u32 positionTestX;
    u32 positionTestY;
    u32 positionTestZ;
} GraphicsPositionTestResult;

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

typedef struct { u8 translationXYBytes[8]; u32 translationZ; } GraphicsOrthographicQuadTranslationView;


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

typedef struct { u8 pad[8]; u32 translationZ; } GraphicsQuadTranslationView;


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
} GraphicsSolidPrimitiveMaterialView;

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

extern BOOL DualScreen3D_GetSwapParity(void);
extern GraphicsClippedTexturedQuad *Graphics_SubtractRectsFromTexturedQuad(GraphicsClippedTexturedQuad *sourceQuad, GraphicsQuadExclusionRect *exclusionRectangles, s32 exclusionRectCount, GraphicsClippedTexturedQuad *outputQuads);
extern double _dflt(s32);
extern double _dfltu(u32);
extern s32 _dneq(double, double);
extern u32 DualScreen3D_IsEnabled(void);
extern u32 G3X_GetClipMtx(void *);
extern u32 G3X_GetPositionTestResult(void *, void *);
extern u32 Scene_GetCurrentId(void);
extern void *Graphics_GetProjectionMatrixStorage(void);
extern void G3_LoadMtx43(void *viewMatrix);
extern void G3_MultMtx43(u32);
extern void G3_MultMtx44(void *);
extern void G3_MultTransMtx33(void *matrix, u32 *translationVector);
extern void MI_Copy64B(void *source, void *destination);
extern void Map_GetViewPosition(s16 *, s16 *);

#pragma opt_propagation off

#define pkm(hi, lo) ((u16)(s16)((lo) >> 8) | ((u32)(u16)(s16)((hi) >> 8) << 16))
static inline u32 Graphics_PackTextureCoordinates(s32 hi, s32 lo)
{
    s16 h = hi >> 8;
    s16 l = lo >> 8;
    return (u16)l | ((u32)(u16)h << 16);
}

void Graphics_QueueVertexColoredTexturedQuad(GraphicsQuadMaterial *material, const s32 *transformMatrix, const GraphicsPositionVector *translation, u16 *vertexPositions, u16 *vertexColors, s32 *textureCoordinates, u32 polygonId)
{
    GraphicsVertexColoredQuadCommandView *drawCommand;
    u32 fogAttributeMask;
    u32 resolvedPolygonId;
    u32 positionTestW;
    GraphicsPositionTestResult positionTestResult;

    if (gGraphicsVertexColoredTexturedQuadSubmissionGate == 0) return;
    drawCommand = (GraphicsVertexColoredQuadCommandView *)gGraphicsCommandContext->commandWriteAddress;
    gGraphicsCommandContext->commandWriteAddress = (u32)drawCommand + 0xac;
    if (gGraphicsCommandContext->commandWriteAddress - gGraphicsCommandContext->commandBufferStartAddress > gGraphicsCommandContext->commandBufferByteCapacity) return;
    *(GraphicsCommandTemplate *)drawCommand = gGraphicsCommandTemplateHeader;
    resolvedPolygonId = polygonId;
    fogAttributeMask = 0;
    if (gGraphicsForcedPolygonFogOverride.forcedPolygonFogOverride == 0 && material->fogEnabled == 0) {} else fogAttributeMask = 0x8000;
    if (resolvedPolygonId == 0x20) resolvedPolygonId = Graphics_AdvancePolygonId();
    drawCommand->polygonAttributes = (material->polygonMode << 4) | 0xc0 | fogAttributeMask | (resolvedPolygonId << 24) | (material->polygonAlpha << 16);
    drawCommand->textureImageParameters = (material->textureBaseByteOffset >> 3) | (material->textureFormat << 26) | (material->textureCoordinateGenerationMode << 30) | (material->textureWidthCode << 20)
           | (material->textureHeightCode << 23) | (material->textureRepeatMode << 16) | (material->textureFlipMode << 18) | (material->transparentPaletteZero << 29);
    drawCommand->paletteBaseParameter = material->paletteBaseByteOffset >> (4 - (material->paletteAddressFormat == 2));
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
    drawCommand->vertex0Color = vertexColors[0];
    drawCommand->vertex0TextureCoordinates = pkm(textureCoordinates[1], textureCoordinates[0]);
    drawCommand->vertex0PositionXY = vertexPositions[0] | ((u32)vertexPositions[1] << 16);
    drawCommand->vertex0PositionZ = vertexPositions[2];
    drawCommand->vertex1Color = vertexColors[1];
    drawCommand->vertex1TextureCoordinates = pkm(textureCoordinates[4], textureCoordinates[3]);
    drawCommand->vertex1PositionXY = vertexPositions[3] | ((u32)vertexPositions[4] << 16);
    drawCommand->vertex1PositionZ = vertexPositions[5];
    drawCommand->vertex2Color = vertexColors[2];
    drawCommand->vertex2TextureCoordinates = Graphics_PackTextureCoordinates(textureCoordinates[7], textureCoordinates[6]);
    drawCommand->vertex2PositionXY = vertexPositions[6] | ((u32)vertexPositions[7] << 16);
    drawCommand->vertex2PositionZ = vertexPositions[8];
    drawCommand->vertex3Color = vertexColors[3];
    drawCommand->vertex3TextureCoordinates = Graphics_PackTextureCoordinates(textureCoordinates[10], textureCoordinates[9]);
    drawCommand->vertex3PositionXY = vertexPositions[9] | ((u32)vertexPositions[10] << 16);
    drawCommand->vertex3PositionZ = vertexPositions[11];
    *(GraphicsCommandTrailerWords *)&drawCommand->endAndPopCommandOpcodes = gGraphicsCommandTrailer;
    do { } while (G3X_GetPositionTestResult(&positionTestResult, &positionTestW) != 0);
    Graphics_AppendCommandRecord(drawCommand, 0xac, positionTestResult.positionTestZ);
    do { } while (G3X_GetClipMtx((u8 *)drawCommand + 0x14) != 0);
    *(vu32 *)0x4000448 = 1;
}
#pragma opt_propagation reset

#pragma opt_propagation off

#define pkm(hi, lo) ((u16)(s16)((lo) >> 8) | ((u32)(u16)(s16)((hi) >> 8) << 16))

void Graphics_QueueTexturedQuadWithMatrix43(GraphicsQuadMaterial *material, u32 transformMatrix43, u16 *vertexPositions, u16 *vertexColors, s32 *textureCoordinatesFx12, u32 polygonId)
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
    *(GraphicsCommandTemplate *)drawCommand = gGraphicsCommandTemplateHeader;
    resolvedPolygonId = polygonId;
    fogAttributeMask = 0;
    if (gGraphicsForcedPolygonFogOverride.forcedPolygonFogOverride == 0 && material->fogEnabled == 0) {} else fogAttributeMask = 0x8000;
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
    drawCommand->vertex2PackedTextureCoordinates = Graphics_PackTextureCoordinates(textureCoordinatesFx12[7], textureCoordinatesFx12[6]);
    drawCommand->vertex2PackedXY = vertexPositions[6] | ((u32)vertexPositions[7] << 16);
    drawCommand->vertex2ZWord = vertexPositions[8];
    drawCommand->vertex3PackedTextureCoordinates = Graphics_PackTextureCoordinates(textureCoordinatesFx12[10], textureCoordinatesFx12[9]);
    drawCommand->vertex3PackedXY = vertexPositions[9] | ((u32)vertexPositions[10] << 16);
    drawCommand->vertex3ZWord = vertexPositions[11];
    *(GraphicsCommandTrailerWords *)&drawCommand->endAndPopCommandOpcodes = gGraphicsCommandTrailer;
    do { } while (G3X_GetPositionTestResult(&positionTestResult, &positionTestW) != 0);
    Graphics_AppendCommandRecord(drawCommand, 0xa0, positionTestResult.positionTestZ);
    do { } while (G3X_GetClipMtx((u8 *)drawCommand + 0x14) != 0);
    if (transformMatrix43 != 0) *(vu32 *)0x4000448 = 1;
}
#pragma opt_propagation reset

#pragma opt_propagation off

#define pk(hi, lo) ((u16)(s16)((lo) >> 8) | ((u32)(u16)(s16)((hi) >> 8) << 16))

void Graphics_QueueOrthographicTexturedQuad(GraphicsQuadMaterial *material, u32 linearTransformMatrixAddress, GraphicsOrthographicQuadTranslationView *translationVector, s32 quadWidth, s16 quadHeight, u16 vertexColorBgr555, s32 *textureCoordinateTriples, u32 depthLayerIndex)
{
    GraphicsQuadDepthOffsetTable depthOffsetTable;
    GraphicsOrthographicTexturedQuadCommand *drawCommand;
    s16 halfWidth;
    s16 halfHeight;
    depthOffsetTable = gGraphicsOrthographicQuadDepthOffsets[0];
    drawCommand = (GraphicsOrthographicTexturedQuadCommand *)gGraphicsCommandContext->commandWriteAddress;
    gGraphicsCommandContext->commandWriteAddress = (u32)drawCommand + 0xa0;
    if (gGraphicsCommandContext->commandWriteAddress - gGraphicsCommandContext->commandBufferStartAddress > gGraphicsCommandContext->commandBufferByteCapacity) return;
    *(GraphicsCommandTemplate *)drawCommand = *(&gGraphicsCommandTemplateHeader);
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
    translationVector->translationZ += depthOffsetTable.values[depthLayerIndex];
    G3_MultTransMtx33((void *)linearTransformMatrixAddress, (u32 *)translationVector);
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
    *(GraphicsCommandTrailerWords *)&drawCommand->endAndPopCommandOpcodes = gGraphicsCommandTrailer;
    Graphics_AppendTypedCommandRecord(drawCommand, 0xa0, translationVector->translationZ, depthLayerIndex);
    do { } while (G3X_GetClipMtx((u8 *)drawCommand + 0x14) != 0);
    *(vu32 *)0x4000448 = 1;
    *(vu32 *)0x4000440 = 0;
    G3_LoadMtx44(Graphics_GetProjectionMatrixStorage());
    *(vu32 *)0x4000440 = 2;
    *(vu32 *)0x4000448 = 1;
}
#pragma opt_propagation reset

#define PK(v) ((u32)(u16)((s32)((u32)(v) << 8) >> 16) << 16)
#define PL(v) ((u32)((s32)((u32)(v) << 8) >> 16) << 16 >> 16)

#pragma opt_strength_reduction off
#pragma opt_loop_invariants off
void Graphics_QueueOrthographicTexturedQuadWithRectExclusions(GraphicsQuadMaterial *material, u32 transformMatrix, GraphicsQuadTranslationView *translation, s32 halfWidth, s16 halfHeight, u16 vertexColor, GraphicsQuadTextureCoordinateView *textureCoordinates, u32 layerIndex, GraphicsQuadExclusionRect *exclusionRects, u8 exclusionCount)
{
    GraphicsQuadDepthOffsetTable layerDepthOffsets;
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
    matrixScratchCommand = (GraphicsClippedQuadCommandView *)gGraphicsCommandContext->commandWriteAddress;
    gGraphicsCommandContext->commandWriteAddress = (u32)matrixScratchCommand + 0xa0;
    if (gGraphicsCommandContext->commandWriteAddress - gGraphicsCommandContext->commandBufferStartAddress > gGraphicsCommandContext->commandBufferByteCapacity) return;
    *(vu32 *)0x4000440 = 0;
    G3_LoadMtx44(gGraphicsClippedQuadProjectionMatrix);
    *(vu32 *)0x4000440 = 2;
    *(vu32 *)0x4000444 = 0;
    G3_LoadMtx43(gGraphicsQuadViewMatrix);
    translation->translationZ += layerDepthOffsets.values[layerIndex];
    G3_MultTransMtx33((void *)transformMatrix, (u32 *)translation);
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
        drawCommand = (GraphicsClippedQuadCommandView *)gGraphicsCommandContext->commandWriteAddress;
        gGraphicsCommandContext->commandWriteAddress = (u32)drawCommand + 0xa0;
        if (gGraphicsCommandContext->commandWriteAddress - gGraphicsCommandContext->commandBufferStartAddress > gGraphicsCommandContext->commandBufferByteCapacity) return;
        *(GraphicsCommandTemplate *)drawCommand = *(&gGraphicsCommandTemplateHeader);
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
        drawCommand->vertex0PackedTextureCoordinates = Graphics_PackTextureCoordinates(clippedQuad->textureV[0], clippedQuad->textureU[0]);
        drawCommand->vertex0PackedXY = (u16)clippedQuad->vertexX[0] | ((u32)(u16)clippedQuad->vertexY[0] << 16);
        drawCommand->vertex0ZWord = 0;
        drawCommand->vertex1PackedTextureCoordinates = Graphics_PackTextureCoordinates(clippedQuad->textureV[1], clippedQuad->textureU[1]);
        drawCommand->vertex1PackedXY = (u16)clippedQuad->vertexX[1] | ((u32)(u16)clippedQuad->vertexY[1] << 16);
        drawCommand->vertex1ZWord = 0;
        drawCommand->vertex2PackedTextureCoordinates = Graphics_PackTextureCoordinates(clippedQuad->textureV[2], clippedQuad->textureU[2]);
        drawCommand->vertex2PackedXY = (u16)clippedQuad->vertexX[2] | ((u32)(u16)clippedQuad->vertexY[2] << 16);
        drawCommand->vertex2ZWord = 0;
        drawCommand->vertex3PackedTextureCoordinates = Graphics_PackTextureCoordinates(clippedQuad->textureV[3], clippedQuad->textureU[3]);
        drawCommand->vertex3PackedXY = (u16)clippedQuad->vertexX[3] | ((u32)(u16)clippedQuad->vertexY[3] << 16);
        drawCommand->vertex3ZWord = 0;
        *(GraphicsCommandTrailerWords *)&drawCommand->endAndPopCommandOpcodes = gGraphicsCommandTrailer;
        Graphics_AppendTypedCommandRecord(drawCommand, 0xa0, translation->translationZ, layerIndex);
        clippedQuad++;
    }
wc:
    if (clippedQuad != clippedQuadEnd) goto wb;
}
#pragma opt_loop_invariants reset
#pragma opt_strength_reduction reset

void Graphics_QueueMapRelativeTexturedTriangle(GraphicsQuadMaterial *material, u32 linearTransformMatrixAddress, s32 *translationVector, u16 *vertexCoordinateHalfwords, u16 vertexColorBgr555, s32 *textureCoordinateTriples, u32 polygonId, u32 depthSortOffset)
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
    *(GraphicsCommandTemplate *)drawCommand = gGraphicsCommandTemplateHeader;
    resolvedPolygonId = polygonId;
    if (resolvedPolygonId == 0x20) resolvedPolygonId = Graphics_AdvancePolygonId();
    drawCommand->polygonAttributes = (material->polygonMode << 4) | 0xc0 | (resolvedPolygonId << 24) | (material->polygonAlpha << 16);
    drawCommand->textureImageParameters = (material->textureBaseByteOffset >> 3) | (material->textureFormat << 26) | (material->textureCoordinateGenerationMode << 30) | (material->textureWidthCode << 20)
           | (material->textureHeightCode << 23) | (material->textureRepeatMode << 16) | (material->textureFlipMode << 18) | (material->transparentPaletteZero << 29);
    drawCommand->paletteBaseOperand = material->paletteBaseByteOffset >> (4 - (material->paletteAddressFormat == 2));
    MTX_Copy33To44_((const s32 *)linearTransformMatrixAddress, (u8 *)drawCommand + 0x14);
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
    drawCommand->vertex0PackedTextureCoordinates = Graphics_PackTextureCoordinates(textureCoordinateTriples[1], textureCoordinateTriples[0]);
    drawCommand->vertex0PackedXY = vertexCoordinateHalfwords[0] | ((u32)vertexCoordinateHalfwords[1] << 16);
    drawCommand->vertex0ZWord = vertexCoordinateHalfwords[2];
    drawCommand->vertex1PackedTextureCoordinates = Graphics_PackTextureCoordinates(textureCoordinateTriples[4], textureCoordinateTriples[3]);
    drawCommand->vertex1PackedXY = vertexCoordinateHalfwords[3] | ((u32)vertexCoordinateHalfwords[4] << 16);
    drawCommand->vertex1ZWord = vertexCoordinateHalfwords[5];
    drawCommand->vertex2PackedTextureCoordinates = Graphics_PackTextureCoordinates(textureCoordinateTriples[7], textureCoordinateTriples[6]);
    drawCommand->vertex2PackedXY = vertexCoordinateHalfwords[6] | ((u32)vertexCoordinateHalfwords[7] << 16);
    drawCommand->vertex2ZWord = vertexCoordinateHalfwords[8];
    *(GraphicsCommandTrailerWords *)&drawCommand->endAndPopCommandOpcodes = gGraphicsCommandTrailer;
    do { } while (G3X_GetPositionTestResult(&positionTestResult, &positionTestW) != 0);
    Graphics_AppendCommandRecord(drawCommand, 0x90, positionTestResult.positionTestZ - depthSortOffset);
    do { } while (G3X_GetClipMtx((u8 *)drawCommand + 0x14) != 0);
    *(vu32 *)0x4000448 = 1;
}

#pragma opt_propagation off

static inline u32 Graphics_PackSolidVertexCoordinates(s32 hi, s32 lo)
{
    s32 h = (hi << 8) >> 16;
    s32 l = (lo << 8) >> 16;
    return ((u32)(u16)h << 16) | (u16)l;
}

void Graphics_QueueSolidFourVertexPrimitive(GraphicsSolidPrimitiveMaterialView *material, u32 transformMatrixAddress, u16 *vertexCoordinateHalfwords, u32 vertexColorBgr555, u32 polygonId, u32 depthSortOffset, u32 projectionMatrixAddress, u32 viewMatrixAddress, u32 primitiveMode)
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
    *(GraphicsCommandTemplate *)drawCommand = gGraphicsCommandTemplateHeader;
    resolvedPolygonId = (polygonId == 0x20) ? Graphics_AdvancePolygonId() : polygonId;
    if (material->polygonAlpha <= 1) return;
    if (material->polygonAlpha > 0x1f) material->polygonAlpha = 0x1f;
    drawCommand->polygonAttributes = (resolvedPolygonId << 24) | 0xc0 | (material->polygonAlpha << 16);
    MI_Copy64B((void *)transformMatrixAddress, (u8 *)drawCommand + 0x14);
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
        G3_LoadMtx44((void *)projectionMatrixAddress);
        *(vu32 *)0x4000440 = 2;
        *(vu32 *)0x4000444 = 0;
        G3_LoadMtx43((void *)viewMatrixAddress);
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
    { u32 endAndPopCommandOpcodes = gGraphicsCommandTrailer.endAndPopCommandOpcodes; u32 matrixPopCount = gGraphicsCommandTrailer.matrixPopCount;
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
#pragma opt_propagation reset

void Graphics_QueueTexturedFourVertexPrimitive(GraphicsTexturedPrimitiveMaterialView *material, u32 transformMatrixAddress, u16 *vertexCoordinateHalfwords, u32 vertexColorBgr555, s32 *textureCoordinateTriples, u32 polygonId, u32 depthSortOffset, u32 s4c, u8 *alphaMultiplierByte, u32 projectionMatrixAddress, u32 viewMatrixAddress, u32 primitiveMode)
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
    *(GraphicsCommandTemplate *)drawCommand = gGraphicsCommandTemplateHeader;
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
    MI_Copy64B((void *)transformMatrixAddress, (u8 *)drawCommand + 0x14);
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
        G3_LoadMtx44((void *)projectionMatrixAddress);
        *(vu32 *)0x4000440 = 2;
        *(vu32 *)0x4000444 = 0;
        G3_LoadMtx43((void *)viewMatrixAddress);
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
    drawCommand->vertex0PackedTextureCoordinates = Graphics_PackTextureCoordinates(textureCoordinateTriples[1], textureCoordinateTriples[0]);
    drawCommand->vertex0PackedXY = vertexCoordinateHalfwords[0] | ((u32)vertexCoordinateHalfwords[1] << 16);
    drawCommand->vertex0ZWord = vertexCoordinateHalfwords[2];
    drawCommand->vertex1PackedTextureCoordinates = Graphics_PackTextureCoordinates(textureCoordinateTriples[4], textureCoordinateTriples[3]);
    drawCommand->vertex1PackedXY = vertexCoordinateHalfwords[3] | ((u32)vertexCoordinateHalfwords[4] << 16);
    drawCommand->vertex1ZWord = vertexCoordinateHalfwords[5];
    drawCommand->vertex2PackedTextureCoordinates = Graphics_PackTextureCoordinates(textureCoordinateTriples[7], textureCoordinateTriples[6]);
    drawCommand->vertex2PackedXY = vertexCoordinateHalfwords[6] | ((u32)vertexCoordinateHalfwords[7] << 16);
    drawCommand->vertex2ZWord = vertexCoordinateHalfwords[8];
    drawCommand->vertex3PackedTextureCoordinates = Graphics_PackTextureCoordinates(textureCoordinateTriples[10], textureCoordinateTriples[9]);
    drawCommand->vertex3PackedXY = vertexCoordinateHalfwords[9] | ((u32)vertexCoordinateHalfwords[10] << 16);
    drawCommand->vertex3ZWord = vertexCoordinateHalfwords[11];
    *(GraphicsCommandTrailerWords *)&drawCommand->endAndPopCommandOpcodes = gGraphicsCommandTrailer;
    do { } while (G3X_GetPositionTestResult(&positionTestResult, &positionTestW) != 0);
    Graphics_AppendCommandRecord(drawCommand, 0xa0, positionTestResult.positionTestZ - depthSortOffset);
    do { } while (G3X_GetClipMtx((u8 *)drawCommand + 0x14) != 0);
    *(vu32 *)0x4000448 = 1;
    if (restoreProjectionMatrix == 0) return;
    *(vu32 *)0x4000440 = 0;
    G3_LoadMtx44(Graphics_GetProjectionMatrixStorage());
    *(vu32 *)0x4000440 = 2;
}

u8 Graphics_AdvancePolygonId(void)
{
    gGraphicsPolygonIdCounter.polygonId++;
    if (gGraphicsPolygonIdCounter.polygonId == 0x40) {
        gGraphicsPolygonIdCounter.polygonId = 0x21;
    }
    return gGraphicsPolygonIdCounter.polygonId;
}

GraphicsProjectionMatrix *Graphics_GetProjectionMatrix(void)
{
    if (DualScreen3D_IsEnabled()) {
        if (!DualScreen3D_GetSwapParity()) {
            G3i_OrthoW_(0x2400, 0xc00, -0x1000, 0x1000, 0, 0x80000, 0x1000, 1, gGraphicsProjectionScratchMatrix.matrixWords);
        } else {
            gGraphicsProjectionScratchMatrix = gGraphicsDefaultProjectionMatrix;
        }
        return &gGraphicsProjectionScratchMatrix;
    }
    return &gGraphicsDefaultProjectionMatrix;
}

u8 *Graphics_GetDepthScaledViewMatrix(void)
{
    return gGraphicsDepthScaledViewMatrix;
}

void Graphics_SetToonTableEntry(u32 toonTableIndex, u16 toonTableEntry)
{
    gGraphicsToonTable[toonTableIndex] = toonTableEntry;
}
