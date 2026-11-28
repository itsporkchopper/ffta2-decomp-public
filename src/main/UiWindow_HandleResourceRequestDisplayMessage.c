#include "types.h"
extern void UiWindow_ResetRequestState(void *);
extern void MI_CpuFill8(void *, s32, s32);
extern void *ResourceLoad_Start(void *, s32, void *);
extern void UiWindow_InitializeResourceRequestDisplay(void *);
extern void Task_Kill(void *);
extern void UiObj_HideTree(void *);
extern void Text_ReleaseLineList(void *);
extern void Mem_Free(void *);
extern void Heap_FreeById(s32, void *);
extern void ResourceLoad_RequestDestroy(void *);
extern float _fadd(float, float);

typedef struct { s32 closeRequested : 1; s32 paused : 1; s32 loopEnabled : 1; u32 r : 29; } UiResourceDisplayPlaybackFlagView;
typedef struct { u32 lo : 1; s32 advanceRequested : 1; u32 mid : 3; u32 showComplete : 1; u32 displayStorageReleased : 1; s32 initializationPending : 1; s32 resourceLoadComplete : 1; u32 r : 23; } UiResourceDisplayRequestFlagView;
#pragma opt_strength_reduction off
typedef struct { u16 a, b; } P;
typedef struct { u8 nodeResourceType, nodeAllocationHeapId; u32 nodeResourcePathFormatAddress; u8 entryResourceType, entryAllocationHeapId; u32 entryResourcePathFormatAddress; } UiResourceDisplayLoadDescriptorPair;

typedef struct {
    u8 pad0[0x78]; u32 f78; u32 f7c; u8 requestKind; u8 pad1[0x22]; u8 requestLifecycleState; u8 pad2[4];
    UiResourceDisplayRequestFlagView requestFlags; s32 textureAllocationAddress; s32 paletteAllocationAddress; u8 textEntryCount; u8 pad3[0x13];
    UiResourceDisplayPlaybackFlagView playbackFlags; float elapsedTime; float duration; float loopStartTime; float loopEndTime; void *displayInstance; void *textLineList; void *drawTask; void *resourceLoadObject;
} UiResourceDisplayMessageWindowView;

s32 UiWindow_HandleResourceRequestDisplayMessage(UiResourceDisplayMessageWindowView *window, u32 *message) {
    switch (message[0]) {
    case 1: {
        u8 *creationArgs = (u8 *)message[1];
        s32 textBindingIndex;
        UiWindow_ResetRequestState(window);
        window->textureAllocationAddress = -1;
        window->paletteAllocationAddress = -1;
        MI_CpuFill8((u8 *)window + 0xb4, 0, 0x30);
        window->drawTask = 0;
        window->textEntryCount = creationArgs[8];
        textBindingIndex = 0;
        goto c1;
    b1:
        {
            u8 *textBindingSourceBase = creationArgs + textBindingIndex * 4;
            u8 *textBindingDestinationBase = (u8 *)window + textBindingIndex * 4;
            textBindingIndex++;
            *(u16 *)(textBindingDestinationBase + 0xb6) = *(u16 *)(textBindingSourceBase + 0xa);
            *(u16 *)(textBindingDestinationBase + 0xb8) = *(u16 *)(textBindingSourceBase + 0xc);
        }
    c1:
        if (textBindingIndex < creationArgs[8]) goto b1;
        window->requestKind = 0x84;
        window->f7c = *(u32 *)(creationArgs + 0x1c);
        window->requestFlags.displayStorageReleased = 1;
        {
            UiResourceDisplayLoadDescriptorPair loadDescriptors;
            loadDescriptors.nodeResourceType = 7;
            loadDescriptors.nodeAllocationHeapId = 0xff;
            loadDescriptors.nodeResourcePathFormatAddress = *(u32 *)creationArgs;
            loadDescriptors.entryAllocationHeapId = 0xff;
            loadDescriptors.entryResourceType = 7;
            loadDescriptors.entryResourcePathFormatAddress = *(u32 *)(creationArgs + 4);
            window->resourceLoadObject = ResourceLoad_Start(&loadDescriptors, 2, window);
        }
        break;
    }
    case 7:
        window->requestFlags.resourceLoadComplete = 1;
        break;
    case 5:
        window->requestFlags.showComplete = 1;
        break;
    case 8:
        if (window->requestFlags.initializationPending) {
            if (window->requestFlags.resourceLoadComplete) {
                UiWindow_InitializeResourceRequestDisplay(window);
                window->requestFlags.initializationPending = 0;
            }
            break;
        }
        if (window->requestFlags.advanceRequested) {
            window->playbackFlags.closeRequested = 1;
            window->requestFlags.advanceRequested = 0;
        }
        if (window->elapsedTime >= window->duration) {
            if (window->playbackFlags.closeRequested == 0) window->playbackFlags.closeRequested = 1;
        }
        if (window->playbackFlags.closeRequested) {
            if (window->drawTask) {
                Task_Kill(window->drawTask);
                window->drawTask = 0;
            }
            if (window != 0) window->f78 |= 0x80;
            UiObj_HideTree(window);
            window->requestFlags.showComplete = 0;
            window->requestLifecycleState = 3;
            break;
        }
        if (window->playbackFlags.paused) break;
        window->elapsedTime = _fadd(window->elapsedTime, 0.016666668f);
        if (window->playbackFlags.loopEnabled) {
            if (window->loopEndTime == -1.0f) window->loopEndTime = window->duration;
            if (window->elapsedTime >= window->loopEndTime) window->elapsedTime = window->loopStartTime;
        }
        if (window->elapsedTime >= window->duration) window->elapsedTime = window->duration;
        break;
    case 6:
        if (window->textLineList) {
            Text_ReleaseLineList(window->textLineList);
            window->textLineList = 0;
        }
        if (window->displayInstance) {
            Mem_Free(window->displayInstance);
            window->displayInstance = 0;
        }
        if (window->textureAllocationAddress != -1) {
            Heap_FreeById(1, &window->textureAllocationAddress);
            window->textureAllocationAddress = -1;
        }
        if (window->paletteAllocationAddress != -1) {
            Heap_FreeById(9, &window->paletteAllocationAddress);
            window->paletteAllocationAddress = -1;
        }
        if (window->resourceLoadObject) {
            ResourceLoad_RequestDestroy(window->resourceLoadObject);
            window->resourceLoadObject = 0;
        }
        window->requestFlags.displayStorageReleased = 1;
        window->requestLifecycleState = 0x80;
        break;
    case 0: case 2: case 3: case 4:
    default:
        break;
    }
    return 0;
}
