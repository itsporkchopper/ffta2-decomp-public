#pragma opt_propagation off
#pragma opt_lifetimes off
#include "types.h"

typedef struct KeyedVisualCurveRecord { u32 keyframeData; u32 pad[3]; } KeyedVisualCurveRecord;
typedef struct KeyedVisualStateView {
    u8 pad0[0xc];
    u32 fc;
    s32 visualVariantIndex;
    u8 pad14[0x1c - 0x14];
    KeyedVisualCurveRecord scalePhaseCurves[3];
    KeyedVisualCurveRecord xOffsetPhaseCurves[3];
    KeyedVisualCurveRecord yOffsetPhaseCurves[3];
    s32 scaleFx12;
    s32 xOffsetFx12;
    s32 yOffsetFx12;
    u8 packedPositionMode : 1;
    u8 phaseCurvesLoaded : 1;
    u8 removalRequested : 1;
} KeyedVisualStateView;
typedef struct KeyedVisualTaskContextPrefixView {
    u32 f0;
    u32 f4;
    KeyedVisualStateView *visualState;
    void (*yieldCallback)(s32);
} KeyedVisualTaskContextPrefixView;
typedef struct KeyedVisualTextureRectAccessView {
    u16 textureRectX, textureRectY, textureRectWidth, textureRectHeight;
    u8 pad[0x38 - 8];
    u32 w38;
} KeyedVisualTextureRectAccessView;
typedef struct KeyedVisualPaletteTexturePrefixView {
    u8 pad0[6];
    u8 b6;
    u8 pad7[0x12 - 7];
    u16 paletteByteCount;
} KeyedVisualPaletteTexturePrefixView;
typedef struct KeyedVisualDrawTexturePrefixView {
    u8 pad0[6];
    u8 textureFormat;
    u8 pad7[0x10 - 7];
    u8 textureWidthSizeCode;
    u8 textureHeightSizeCode;
    u8 pad12[0x38 - 0x12];
    u32 textureAddress;
} KeyedVisualDrawTexturePrefixView;

extern void *gMenuGraphicsIconAnimationIndexStorage;
extern char gMenuGraphicsKeyedVisualArchivePathStorage[];
extern char gMenuGraphicsKeyedVisualPaletteTextureKeyStorage[];
extern char gMenuGraphicsKeyedVisualDrawTextureKeyStorage[];
extern char gMenuGraphicsPairedKeyVisualDrawTextureKeyStorage[];
extern char gMenuGraphicsKeyedVisualListHead[];

extern u32 FileEntry_OpenPacked(void *, void *, s32, s32);
extern u32 FileEntry_GetSize(u32);
extern void *Mem_AllocSigned(s32, s32);
extern void FileEntry_StartRead(u32, void *, u32);
extern s32 FileEntry_IsDone(u32);
extern void FileEntry_Close(u32);
extern void MenuGraphics_ReadKeyedVisualPhaseCurves(void *, KeyedVisualStateView *, s32);
extern void Mem_FreeThunk(void *);
extern s32 Graphics_HasScenePaletteTransform(void);
extern void *UiTexture_FindByName(void *);
extern u32 UiTexture_GetPaletteAddress(void *, s32);
extern void TransferQueue_Push(s32, void *, u32, u32);
extern s32 GraphicsTransferQueue_ContainsTransfer(u32, void *);
extern s32 Color_CalculateLumaFx32(s32, s32, s32);
extern void Color_ConvertLumaChromaToBgr555(s32, s32, s32, u8 *, u8 *, u8 *);
extern void GraphicsTransfer_QueuePaletteBuffer(void *, u32, u32, s32);
extern void MenuGraphics_StepKeyedVisualCurves(KeyedVisualStateView *);
extern s32 Map_IsInitialized(void);
extern void Map_GetViewPosition(s16 *, s16 *);
extern KeyedVisualTextureRectAccessView *UiTexture_GetRect(void *, s32);
extern void UnitActor_GetRenderPositionByUnit(u32, s16 *);
extern void DList_RemoveAndFree(KeyedVisualStateView *, void *);

typedef struct KeyedVisualPaletteColorBytes { u8 b, g, r; } KeyedVisualPaletteColorBytes;

static inline u32 pk(s32 v)
{
    return (u16)(((v << 8) >> 16));
}

#define REG(a) (*(vu32 *)(a))
static inline void TC(s32 textureUFx12, s32 textureVFx12) { REG(0x4000488) = (u32)(u16)(s16)(textureUFx12 >> 8) | ((u32)(u16)(s16)(textureVFx12 >> 8) << 16); }
static inline void Vtx(s16 x, s16 y, s16 z) { REG(0x400048c) = (u32)(u16)x | ((u32)(u16)y << 16); REG(0x400048c) = (u32)(u16)z; }
static inline void Trans(s32 x, s32 y, s32 z) { REG(0x4000470) = x; REG(0x4000470) = y; REG(0x4000470) = z; }
static inline void Scale(s32 x, s32 y, s32 z) { REG(0x400046c) = x; REG(0x400046c) = y; REG(0x400046c) = z; }

void MenuGraphics_RunKeyedVisualTask(KeyedVisualTaskContextPrefixView *taskContext)
{
    u32 curveFileHandles[3];
    u32 curveFileByteCounts[3];
    void *curveFileBuffers[3];
    struct { KeyedVisualPaletteColorBytes paletteColor; s16 mapViewY; s16 mapViewX; s16 bf[4]; } drawWorkspace;
    s32 i;
    s32 noPendingReads;
    s32 red, green, blue;
    u32 curveFileByteCount;
    u32 fileHandle;
    void *p;
    u32 textureWidthCode;
    u16 halfRectWidth;
    u16 halfRectHeight;
    u32 paletteAddress;
    u32 paletteByteCount;
    u16 *paletteBuffer;
    void *curveFileBuffer;

    void *animationArchiveIndexData = gMenuGraphicsIconAnimationIndexStorage;
    char *animationArchivePath = gMenuGraphicsKeyedVisualArchivePathStorage;
    switch (taskContext->visualState->visualVariantIndex) {
    case 0:
        curveFileHandles[0] = FileEntry_OpenPacked(animationArchiveIndexData, animationArchivePath, 0, 1);
        curveFileHandles[1] = FileEntry_OpenPacked(animationArchiveIndexData, animationArchivePath, 1, 1);
        curveFileHandles[2] = FileEntry_OpenPacked(animationArchiveIndexData, animationArchivePath, 2, 1);
        break;
    case 1:
        curveFileHandles[0] = FileEntry_OpenPacked(animationArchiveIndexData, animationArchivePath, 3, 1);
        curveFileHandles[1] = FileEntry_OpenPacked(animationArchiveIndexData, animationArchivePath, 4, 1);
        curveFileHandles[2] = FileEntry_OpenPacked(animationArchiveIndexData, animationArchivePath, 5, 1);
        break;
    case 2:
        curveFileHandles[0] = FileEntry_OpenPacked(animationArchiveIndexData, animationArchivePath, 6, 1);
        curveFileHandles[1] = FileEntry_OpenPacked(animationArchiveIndexData, animationArchivePath, 7, 1);
        curveFileHandles[2] = FileEntry_OpenPacked(animationArchiveIndexData, animationArchivePath, 8, 1);
        break;
    case 3:
        curveFileHandles[0] = FileEntry_OpenPacked(animationArchiveIndexData, animationArchivePath, 9, 1);
        curveFileHandles[1] = FileEntry_OpenPacked(animationArchiveIndexData, animationArchivePath, 10, 1);
        curveFileHandles[2] = FileEntry_OpenPacked(animationArchiveIndexData, animationArchivePath, 11, 1);
        break;
    case 4:
        curveFileHandles[0] = FileEntry_OpenPacked(animationArchiveIndexData, animationArchivePath, 12, 1);
        curveFileHandles[1] = FileEntry_OpenPacked(animationArchiveIndexData, animationArchivePath, 13, 1);
        curveFileHandles[2] = FileEntry_OpenPacked(animationArchiveIndexData, animationArchivePath, 14, 1);
        break;
    case 5:
        curveFileHandles[0] = FileEntry_OpenPacked(animationArchiveIndexData, animationArchivePath, 15, 1);
        curveFileHandles[1] = FileEntry_OpenPacked(animationArchiveIndexData, animationArchivePath, 16, 1);
        curveFileHandles[2] = FileEntry_OpenPacked(animationArchiveIndexData, animationArchivePath, 17, 1);
        break;
    }
    i = 0;
    goto c1;
b1:
    fileHandle = curveFileHandles[i];
    curveFileByteCount = curveFileByteCounts[i] = FileEntry_GetSize(fileHandle);
    curveFileBuffers[i] = Mem_AllocSigned(5, curveFileByteCount);
    FileEntry_StartRead(fileHandle, curveFileBuffers[i], curveFileByteCount);
    i++;
c1:
    if (i < 3) goto b1;
w0:
    noPendingReads = 1;
    i = 0;
    goto c2;
b2:
    fileHandle = curveFileHandles[i];
    if (fileHandle != 0) {
        if (FileEntry_IsDone(fileHandle) == 0) {
            noPendingReads = 0;
            goto n2;
        }
    }
    if (fileHandle != 0) {
        FileEntry_Close(fileHandle);
        curveFileHandles[i] = 0;
    }
n2:
    i++;
c2:
    if (i < 3) goto b2;
    if (noPendingReads == 0) {
        taskContext->yieldCallback(1);
        goto w0;
    }
    i = 0;
    goto c3;
b3:
    if (curveFileHandles[i] != 0) FileEntry_Close(curveFileHandles[i]);
    curveFileBuffer = curveFileBuffers[i];
    MenuGraphics_ReadKeyedVisualPhaseCurves(curveFileBuffer, taskContext->visualState, i);
    Mem_FreeThunk(curveFileBuffer);
    i++;
c3:
    if (i < 3) goto b3;
    taskContext->visualState->phaseCurvesLoaded = 1;
    if (Graphics_HasScenePaletteTransform() != 0 && taskContext->visualState->packedPositionMode == 0) {
        KeyedVisualPaletteTexturePrefixView *paletteTexture = UiTexture_FindByName(gMenuGraphicsKeyedVisualPaletteTextureKeyStorage);
        paletteAddress = UiTexture_GetPaletteAddress(paletteTexture, 0);
        paletteByteCount = *(u16 *)((u8 *)paletteTexture + 0x12);
        paletteBuffer = Mem_AllocSigned(5, paletteByteCount);
        TransferQueue_Push(0x24, paletteBuffer, paletteAddress + 0x6894000, paletteByteCount);
        goto cw;
    bw:
        taskContext->yieldCallback(1);
    cw:
        if (GraphicsTransferQueue_ContainsTransfer(paletteAddress + 0x6894000, paletteBuffer) != 0) goto bw;
        i = 0;
        goto c4;
    b4:
        red = ((volatile u16 *)paletteBuffer)[i] & 0x1f;
        drawWorkspace.paletteColor.r = red;
        green = ((((volatile u16 *)paletteBuffer)[i] & 0x3e0) >> 5) & 0xff;
        drawWorkspace.paletteColor.g = green;
        blue = ((((volatile u16 *)paletteBuffer)[i] & 0x7c00) >> 10) & 0xff;
        drawWorkspace.paletteColor.b = blue;
        Color_ConvertLumaChromaToBgr555(Color_CalculateLumaFx32(red, green, blue), -0x2d2b, 0x1bbb, &drawWorkspace.paletteColor.r, &drawWorkspace.paletteColor.g, &drawWorkspace.paletteColor.b);
        paletteBuffer[i] = drawWorkspace.paletteColor.r | (drawWorkspace.paletteColor.g << 5) | (drawWorkspace.paletteColor.b << 10);
        i++;
    c4:
        if (i < (paletteByteCount >> 1)) goto b4;
        GraphicsTransfer_QueuePaletteBuffer(paletteBuffer, paletteAddress, paletteByteCount, 1);
    }
    goto cl;
bl:
    {
        KeyedVisualTextureRectAccessView *textureRect;
        s32 drawDepth;
        drawWorkspace.mapViewX = 0;
        drawWorkspace.mapViewY = 0;
        {
            u32 textureFormat;
            u32 textureHeightCode;
            u32 textureAddress;
            KeyedVisualDrawTexturePrefixView *drawTexture;
            u32 drawPaletteAddress;
            if (taskContext->visualState->packedPositionMode == 0) drawTexture = UiTexture_FindByName(gMenuGraphicsKeyedVisualDrawTextureKeyStorage);
            else drawTexture = UiTexture_FindByName(gMenuGraphicsPairedKeyVisualDrawTextureKeyStorage);
            textureWidthCode = drawTexture->textureWidthSizeCode;
            textureFormat = drawTexture->textureFormat;
            textureHeightCode = drawTexture->textureHeightSizeCode;
            textureAddress = drawTexture->textureAddress;
            drawPaletteAddress = UiTexture_GetPaletteAddress(drawTexture, 0);
            MenuGraphics_StepKeyedVisualCurves(taskContext->visualState);
            if (taskContext->visualState->packedPositionMode == 0) {
                if (Map_IsInitialized() != 0) Map_GetViewPosition(&drawWorkspace.mapViewX, &drawWorkspace.mapViewY);
            }
            *(vu32 *)0x40004a8 = (textureAddress >> 3) | (textureFormat << 26) | 0x40000000 | (textureWidthCode << 20) | (textureHeightCode << 23) | 0x20000000;
            *(vu32 *)0x40004a4 = 0x1f1f00c0;
            *(vu32 *)0x4000480 = 0x7fff;
            *(vu32 *)0x4000500 = 1;
            *(vu32 *)0x40004ac = drawPaletteAddress >> (4 - (textureFormat == 2));
            if (taskContext->visualState->packedPositionMode == 0) textureRect = UiTexture_GetRect(drawTexture, taskContext->visualState->visualVariantIndex);
            else textureRect = UiTexture_GetRect(drawTexture, taskContext->visualState->visualVariantIndex - 3);
        }
        {
            u32 textureUStartFx12;
            u32 rectWidth;
            u32 rectHeight;
            u32 textureVStartFx12;
            s32 uniformScaleFx12;
            rectWidth = textureRect ? textureRect->textureRectWidth : 0;
            rectHeight = textureRect ? textureRect->textureRectHeight : 0;
            textureUStartFx12 = (textureRect ? textureRect->textureRectX : 0) << 12;
            textureVStartFx12 = (textureRect ? textureRect->textureRectY : 0) << 12;
            halfRectWidth = rectWidth >> 1;
            halfRectHeight = rectHeight >> 1;
            if (taskContext->visualState->packedPositionMode == 0) {
                UnitActor_GetRenderPositionByUnit(taskContext->visualState->fc, drawWorkspace.bf);
                drawDepth = -0xa000;
            } else {
                u32 packedPosition = taskContext->visualState->fc;
                drawDepth = 0;
                drawWorkspace.bf[1] = packedPosition;
                drawWorkspace.bf[0] = (packedPosition & 0xffff0000) >> 16;
            }
            REG(0x4000444) = 0;
            Trans(drawWorkspace.bf[0] - drawWorkspace.mapViewX + (taskContext->visualState->xOffsetFx12 >> 12), drawWorkspace.bf[1] - drawWorkspace.mapViewY - (taskContext->visualState->yOffsetFx12 >> 12), drawDepth);
            uniformScaleFx12 = taskContext->visualState->scaleFx12; Scale(uniformScaleFx12, uniformScaleFx12, 0x1000);
            TC(textureUStartFx12, textureVStartFx12);
            Vtx(-halfRectWidth, -halfRectHeight, 0);
            TC(textureUStartFx12, textureVStartFx12 + (rectHeight << 12));
            Vtx(-halfRectWidth, halfRectHeight, 0);
            TC(textureUStartFx12 + (rectWidth << 12), textureVStartFx12 + (rectHeight << 12));
            Vtx(halfRectWidth, halfRectHeight, 0);
            TC(textureUStartFx12 + (rectWidth << 12), textureVStartFx12);
            Vtx(halfRectWidth, -halfRectHeight, 0);
            *(vu32 *)0x4000448 = 1;
            *(vu32 *)0x4000504 = 0;
        }
        taskContext->yieldCallback(1);
    }
cl:
    if (taskContext->visualState->removalRequested == 0) goto bl;
    i = 0;
    goto c5;
b5:
    if (taskContext->visualState->scalePhaseCurves[i].keyframeData != 0) Mem_FreeThunk((void *)taskContext->visualState->scalePhaseCurves[i].keyframeData);
    if (taskContext->visualState->xOffsetPhaseCurves[i].keyframeData != 0) Mem_FreeThunk((void *)taskContext->visualState->xOffsetPhaseCurves[i].keyframeData);
    if (taskContext->visualState->yOffsetPhaseCurves[i].keyframeData != 0) Mem_FreeThunk((void *)taskContext->visualState->yOffsetPhaseCurves[i].keyframeData);
    i++;
c5:
    if (i < 3) goto b5;
    DList_RemoveAndFree(taskContext->visualState, gMenuGraphicsKeyedVisualListHead);
}
