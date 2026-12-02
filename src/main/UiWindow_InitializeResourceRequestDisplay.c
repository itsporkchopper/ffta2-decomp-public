#include "types.h"
#pragma opt_strength_reduction off

typedef struct {
    u16 messageId;
    u16 nodeId;
} UiResourceDisplayTextBindingView;

typedef struct {
    u8 p0[0x18];
    u32 f18;
} UiResourceDisplayInstanceControlPrefixView;

typedef struct {
    u8 p0[4];
    u32 durationBits;
} UiDisplayNodeResourceDurationPrefixView;

typedef struct {
    u8 p0[2];
    u16 textureSizeUnits16;
    u8 p1[2];
    u16 paletteSizeUnits16;
} UiDisplayEntryResourceHeaderPrefixView;

typedef struct {
    u8 p0[8];
    u8 *taskData;
} UiResourceDisplayDrawTaskPrefixView;

typedef struct {
    u8 maxLineWidthByte;
    u8 pad[3];
    u32 encodedTextAddress;
    u32 reserved;
    u32 d;
} UiResourceDisplaySelectedMessageView;

typedef struct {
    u8 p0[0x7c];
    u8 p1[6];
    u8 f82;
    u8 p2[0x20];
    u8 requestLifecycleState;
    s32 fa4;
    u32 fa8_0 : 6;
    u32 displayStorageReleased : 1;
    u32 fa8_r : 25;
    void *textureAllocation;
    void *paletteAllocation;
    u8 textEntryCount;
    u8 pb5;
    UiResourceDisplayTextBindingView textBindingsPrefix[1];
    u8 pe[0x12];
    u32 elapsedTimeBits;
    u32 durationBits;
    u8 pd4[8];
    UiResourceDisplayInstanceControlPrefixView *displayInstance;
    u8 *textLineList;
    UiResourceDisplayDrawTaskPrefixView *drawTask;
    void *resourceLoadObject;
} UiResourceDisplayInitializationWindowView;

extern void *ResourceLoad_GetPayloadByIndex(void *resourceLoadObject, s32 payloadIndex);
extern void *Heap_AllocById(s32 heapId, s32 byteCount);
extern s32 Graphics_CalculateDisplayPaletteBufferSize(void *nodeResource, void *entryResource);
extern s32 Graphics_CalculateDisplayInstanceStorageSize(void *nodeResource, void *entryResource);
extern s32 Text_GetLineListBufferSize(s32 entryCount);
extern void *Mem_AllocFromHeap(s32 heapId, s32 byteCount, s32 unusedParameter, s32 fromFront);
extern void MI_CpuFill8(void *destination, s32 fillValue, s32 byteCount);
extern void Text_InitLineList(void *lineList, s32 entryCount, s32 taskHeapId);
extern void Graphics_InitializeDisplayInstance(void *displayInstance, void *nodeResource, void *entryResource, void *textureAllocation, void *paletteAllocation);
extern void Graphics_ExchangeDisplayLineList(void *displayInstance, void *lineList);
extern void *Graphics_FindDisplayInstanceNode(void *displayInstance, s32 nodeId);
extern void EventScript_ReadSelectedMessageRecord(UiResourceDisplaySelectedMessageView *messageRecord);
extern void Text_SetLineListEntry(void *displayInstance, void *displayNode, u32 encodedTextAddress, u32 glyphBuildArgument, s32 glyphPaletteIndex, s32 lineWidth);
extern void Text_SetLineListEntryFromMessage(void *displayInstance, void *displayNode, s32 messageId, s32 glyphPaletteIndex);
extern UiResourceDisplayDrawTaskPrefixView *Task_Create(s32 heapId, void *taskCallback, s32 stackByteCount, s32 taskId);
extern void UiWindow_DrawResourceRequestTask(void);

void UiWindow_InitializeResourceRequestDisplay(UiResourceDisplayInitializationWindowView *window)
{
    UiResourceDisplaySelectedMessageView selectedMessage;
    UiDisplayNodeResourceDurationPrefixView *nodeResource;
    UiDisplayEntryResourceHeaderPrefixView *entryResource;
    s32 f = 0;
    s32 r7;
    s32 lineListByteCount;
    s32 displayStorageByteCount;
    u8 *r8;
    s32 textEntryIndex;
    nodeResource = ResourceLoad_GetPayloadByIndex(window->resourceLoadObject, f);
    entryResource = ResourceLoad_GetPayloadByIndex(window->resourceLoadObject, 1);
    window->durationBits = nodeResource->durationBits;
    window->elapsedTimeBits = f;
    window->textureAllocation = Heap_AllocById(1, entryResource->textureSizeUnits16 << 4);
    r7 = Graphics_CalculateDisplayPaletteBufferSize(nodeResource, entryResource);
    r7 += entryResource->paletteSizeUnits16 << 4;
    window->paletteAllocation = Heap_AllocById(9, r7);
    r7 = Graphics_CalculateDisplayInstanceStorageSize(nodeResource, entryResource);
    if (r7 & 3) {
        r7 += 4 - (r7 & 3);
    }
    lineListByteCount = 0;
    if (window->textEntryCount != 0) {
        lineListByteCount = Text_GetLineListBufferSize(window->textEntryCount);
        f = 1;
    }
    displayStorageByteCount = r7 + lineListByteCount;
    r8 = Mem_AllocFromHeap(6, displayStorageByteCount >= 0 ? displayStorageByteCount : -displayStorageByteCount, 5, 1);
    MI_CpuFill8(r8, 0, displayStorageByteCount);
    window->displayInstance = (UiResourceDisplayInstanceControlPrefixView *)r8;
    window->textLineList = 0;
    if (f) {
        window->textLineList = (u8 *)window->displayInstance + r7;
        Text_InitLineList(window->textLineList, window->textEntryCount, 3);
    }
    Graphics_InitializeDisplayInstance(window->displayInstance, nodeResource, entryResource, window->textureAllocation, window->paletteAllocation);
    if (f) {
        Graphics_ExchangeDisplayLineList(window->displayInstance, window->textLineList);
        textEntryIndex = 0;
        goto cond;
    body:
        if (window->textBindingsPrefix[textEntryIndex].messageId != 0xffff) {
            r8 = Graphics_FindDisplayInstanceNode(window->displayInstance, window->textBindingsPrefix[textEntryIndex].nodeId);
            if (r8 != 0) {
                if (window->textBindingsPrefix[textEntryIndex].messageId == 0xfffe) {
                    EventScript_ReadSelectedMessageRecord(&selectedMessage);
                    Text_SetLineListEntry(window->displayInstance, r8, selectedMessage.encodedTextAddress, selectedMessage.reserved, 0, selectedMessage.maxLineWidthByte);
                } else {
                    Text_SetLineListEntryFromMessage(window->displayInstance, r8, window->textBindingsPrefix[textEntryIndex].messageId, 0);
                }
            }
        }
        textEntryIndex++;
    cond:
        if (textEntryIndex < window->textEntryCount) {
            goto body;
        }
    }
    window->displayInstance->f18 = window->f82;
    window->drawTask = Task_Create(3, UiWindow_DrawResourceRequestTask, 0, 0xb5);
    window->drawTask->taskData = (u8 *)&window->textEntryCount;
    window->requestLifecycleState = 1;
    window->fa4 = window->fa4;
    window->displayStorageReleased = 0;
}
