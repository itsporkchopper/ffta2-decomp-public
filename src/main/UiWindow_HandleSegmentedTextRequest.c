#include "types.h"
typedef struct { u8 pad[4]; s16 originX; s16 originY; u16 width; u16 height; } UiSegmentedTextLayoutHeaderView;
typedef struct { s32 messageId; u8 *payload; u32 layoutResourceAddress; } UiSegmentedTextMessage;
typedef struct { u8 pad[0x18]; u32 segmentedTextAddress; u32 textVariantIndex; u8 pad2[8]; u32 choiceFaceLoadParametersAddress; u32 requestOwnerAddress; } UiSegmentedTextRequestParametersView;
typedef struct { u8 pad[0x7c]; u32 requestOwnerAddress; u8 requestKind; u8 pad1[0x22]; u8 requestState; u8 pad2[4]; u32 requestFlags; u8 pad3[8]; s32 firstVariantGroupSelected; u8 pad4[0x20]; u32 resourceLoadObjectAddress; } UiSegmentedTextRequestWindowView;
typedef struct { s32 b0:1; s32 advanceRequested:1; s32 pad:5; s32 showPending:1; s32 resourceLoadReady:1; } UiSegmentedTextRequestFlagView;
typedef struct { u16 descriptorHalfwords[8]; } UiSegmentedTextTransitionPair;
typedef struct { u8 resourceType; u8 allocationHeapId; u8 pad[2]; void *parameters; } UiSegmentedFaceLoadDescriptor;
extern const u8 gUiWindowSegmentedTextTransitionPreset[];
extern void UiWindow_ResetRequestState();
extern void MI_CpuCopy8(void *src, void *dst, u32 byteCount);
extern u32 ResourceLoad_Start(UiSegmentedFaceLoadDescriptor *loadDescriptors, s32 descriptorCount, void *completionReceiver);
extern UiSegmentedTextLayoutHeaderView *UiElements_BuildFromLayout(void *elementStorage, u32 layoutResourceAddress, s32 layoutId, void *parentObject);
extern void UiWindow_SetSegmentedTextVariant(UiSegmentedTextRequestWindowView *requestWindow, u32 segmentedTextAddress, u32 textVariantIndex);
extern void UiObj_SetRect(void *object, s32 xPosition, s32 yPosition, u32 width, u32 height);
extern void UiObj_ConfigureTransitions(void *object, void *transitionDescriptors);
extern void UiObj_SetVisible(void *object, s32 visible);
extern void UiObj_InstallPairedRectListDrawCallback(UiSegmentedTextRequestWindowView *requestWindow);
extern void Sound_PlayMenuExtEffect(s32 sequenceId);
extern void UiObj_ShowTree(UiSegmentedTextRequestWindowView *object);
extern void UiObj_HideTree(UiSegmentedTextRequestWindowView *object);
extern void ResourceLoad_RequestDestroy(u32 resourceLoadObjectAddress);
s32 UiWindow_HandleSegmentedTextRequest(UiSegmentedTextRequestWindowView *window, UiSegmentedTextMessage *message)
{
    UiSegmentedTextTransitionPair transitionPreset;
    UiSegmentedFaceLoadDescriptor faceLoadDescriptor;
    UiSegmentedTextRequestParametersView *requestParameters;
    UiSegmentedTextLayoutHeaderView *layoutHeader;
    u32 layoutResourceAddress;
    u32 f;
    switch (message->messageId) {
    case 1:
        requestParameters = (UiSegmentedTextRequestParametersView *)message->payload;
        UiWindow_ResetRequestState();
        MI_CpuCopy8(requestParameters, (u8 *)window + 0xc0, 0x18);
        window->requestKind = 0x85;
        window->requestOwnerAddress = requestParameters->requestOwnerAddress;
        if (*(u32 *)((u8 *)window + 0xc8) != 0) {
            MI_CpuCopy8((void *)requestParameters->choiceFaceLoadParametersAddress, (u8 *)window + 0xb8, 8);
            faceLoadDescriptor.resourceType = 5;
            faceLoadDescriptor.allocationHeapId = 0xff;
            faceLoadDescriptor.parameters = (u8 *)window + 0xb8;
            window->resourceLoadObjectAddress = ResourceLoad_Start(&faceLoadDescriptor, 1, window);
        } else {
            window->resourceLoadObjectAddress = 0;
            window->requestFlags |= 0x100;
        }
        layoutResourceAddress = message->layoutResourceAddress;
        if (window == 0) layoutHeader = 0;
        else layoutHeader = UiElements_BuildFromLayout((u8 *)window + 0x24, layoutResourceAddress, 0, window);
        UiWindow_SetSegmentedTextVariant(window, requestParameters->segmentedTextAddress, requestParameters->textVariantIndex);
        UiObj_SetRect(window, layoutHeader->originX, layoutHeader->originY, layoutHeader->width, layoutHeader->height);
        transitionPreset = *(UiSegmentedTextTransitionPair *)gUiWindowSegmentedTextTransitionPreset;
        UiObj_ConfigureTransitions(window, &transitionPreset);
        UiObj_SetVisible(window, 0);
        window->requestFlags |= 0x80;
        break;
    case 7:
        UiObj_InstallPairedRectListDrawCallback(window);
        window->requestFlags |= 0x100;
        break;
    case 5:
        window->requestState = 2;
        break;
    case 8:
        if (((UiSegmentedTextRequestFlagView *)&window->requestFlags)->showPending) {
            if (((UiSegmentedTextRequestFlagView *)&window->requestFlags)->resourceLoadReady == 0) break;
            Sound_PlayMenuExtEffect(window->firstVariantGroupSelected != 0 ? 0x16 : 0x17);
            UiObj_ShowTree(window);
            window->requestFlags &= ~0x80;
        }
        if (window->requestState == 2 && ((UiSegmentedTextRequestFlagView *)&window->requestFlags)->advanceRequested) {
            UiObj_HideTree(window);
            window->requestState = 3;
        }
        break;
    case 6:
        window->requestState = 0x80;
        break;
    case 2:
        if (window->resourceLoadObjectAddress != 0) {
            ResourceLoad_RequestDestroy(window->resourceLoadObjectAddress);
            window->resourceLoadObjectAddress = 0;
        }
        break;
    }
    return 0;
}
