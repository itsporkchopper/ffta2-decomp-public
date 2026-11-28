#include "types.h"

typedef struct { u16 textureOffsetBlocks16, textureSizeBlocks16, paletteOffsetBlocks16, paletteSizeBlocks16; } BattleIndicatorImageResourceHeaderView;
typedef struct { u8 pad[0xc]; void (*yieldCallback)(s32); } BattleIndicatorResourceYieldContextView;
typedef struct {
    u8 pad[0x6d0];
    BattleIndicatorImageResourceHeaderView *imageResource;
    BattleIndicatorImageResourceHeaderView *entryImageResource;
    s32 f6d8, f6dc;
    s32 textureHeapAddress, paletteHeapAddress, entryPaletteHeapAddress;
} BattleIndicatorResourceStatePrefixView;

extern const char gBattleVisualIndicatorResourcePathFormatStorage[];
extern const s32 gBattleVisualIndicatorResourceNames[];
extern void MI_CpuFill8(void *destination, s32 fillByte, s32 byteCount);
extern s32 Language_GetResourceCode(void);
extern void OS_SPrintf(char *destination, const char *pathFormat, s32 languageCodeAddress, s32 resourceNameAddress);
extern s32 File_OpenForRead(char *path, u32 *byteCountOut, BattleIndicatorResourceYieldContextView *yieldContext);
extern s32 Mem_AllocHeap5Tail(u32 byteCount);
extern void FileEntry_StartRead(s32 fileEntryAddress, s32 destinationAddress, u32 byteCount);
extern s32 FileEntry_PollAndCloseArray(s32 *fileEntries, s32 entryCount);
extern s32 Heap_AllocById(s32 heapId, s32 byteCount);
extern void Graphics_QueueDisplayTextureUpload(BattleIndicatorImageResourceHeaderView *imageResource, s32 textureDestinationAddress);
extern void Graphics_QueueDisplayPaletteUpload(BattleIndicatorImageResourceHeaderView *imageResource, s32 paletteDestinationAddress);
extern s32 BattleVisual_AcquireDisplayResource(BattleIndicatorResourceStatePrefixView *displayContext, s32 resourceEntryIndex);

s32 BattleVisual_LoadIndicatorDisplayResources(BattleIndicatorResourceStatePrefixView *displayContext, BattleIndicatorResourceYieldContextView *yieldContext)
{
    u32 byteCount;
    s32 fileEntries[8];
    char resourcePath[0x30];
    s32 resourceIndex;
    s32 resourceBufferAddress;

    MI_CpuFill8(displayContext, 0, 0x6ec);
    resourceIndex = 0;
    goto cond;
body:
    OS_SPrintf(resourcePath, gBattleVisualIndicatorResourcePathFormatStorage, Language_GetResourceCode(), gBattleVisualIndicatorResourceNames[resourceIndex]);
    fileEntries[resourceIndex] = File_OpenForRead(resourcePath, &byteCount, yieldContext);
    resourceBufferAddress = Mem_AllocHeap5Tail(byteCount);
    FileEntry_StartRead(fileEntries[resourceIndex], resourceBufferAddress, byteCount);
    ((s32 *)((u8 *)displayContext + 0x6bc))[resourceIndex] = resourceBufferAddress;
    resourceIndex++;
cond:
    if (resourceIndex < 8) goto body;
    for (;;) {
        if (FileEntry_PollAndCloseArray(fileEntries, 8) != 0) break;
        yieldContext->yieldCallback(1);
    }
    byteCount = displayContext->imageResource->textureSizeBlocks16 << 4;
    displayContext->textureHeapAddress = Heap_AllocById(8, byteCount);
    Graphics_QueueDisplayTextureUpload(displayContext->imageResource, displayContext->textureHeapAddress);
    byteCount = displayContext->imageResource->paletteSizeBlocks16 << 4;
    displayContext->paletteHeapAddress = Heap_AllocById(9, byteCount);
    Graphics_QueueDisplayPaletteUpload(displayContext->imageResource, displayContext->paletteHeapAddress);
    byteCount = displayContext->entryImageResource->paletteSizeBlocks16 << 4;
    displayContext->entryPaletteHeapAddress = Heap_AllocById(9, byteCount);
    Graphics_QueueDisplayPaletteUpload(displayContext->entryImageResource, displayContext->entryPaletteHeapAddress);
    return BattleVisual_AcquireDisplayResource(displayContext, 0x54);
}
