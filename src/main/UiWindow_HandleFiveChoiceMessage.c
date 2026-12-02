#include "types.h"

typedef struct { u8 childRequestIndex, delayFrames; } UiFiveChoiceChildSequenceStep;

typedef struct {
    u32 messageId;
    u32 f4;
    u32 f8;
} UiFiveChoiceWindowMessage;

typedef struct {
    u8 pad[0x7c];
    u8 choiceGroupIndex;
    u8 pad7d;
    u16 choiceGroupMessageOffset;
    void *resourceLoadRequest;
} UiFiveChoiceWindowStateView;

typedef struct {
    u32 sizeMode, verticalAnchorMode, transitionMode, frameStyle;
    s16 xPosition, yPosition;
    u8 widthParameterPixels, heightParameterPixels;
    u32 titleSelector;
    u32 revealDelayMode;
    u32 creationControlBits;
} UiFiveChoiceTextWindowParameters;

typedef struct {
    u32 f0, widthCalculationMode, transitionMode, fc, frameStyle;
    s16 h14;
    s16 yPosition;
    s16 widthParameterPixels;
    u8 visibleRowCount, initialChoiceIndex;
    u8 pad1c[4];
    u32 primaryTitleSelector;
    u32 secondaryTitleSelector;
    u8 pad28[0x48 - 0x28];
    u32 f48;
} UiFiveChoiceListWindowParameters;

typedef struct { u32 pad[4]; void *fiveChoiceWindow; } UiFiveChoiceRegistryView;
typedef struct { u32 pad; s32 fiveChoiceIndex; } UiFiveChoiceSharedResultView;

extern UiFiveChoiceRegistryView gUiWindows;
extern UiFiveChoiceSharedResultView gUiWindowSharedTextChoiceAndSequenceStorage;
extern const u8 gUiWindowFiveChoiceResourceLoadDescriptors[];

extern void *ResourceLoad_Start(const void *descriptorAddress, s32 descriptorCount, void *receiver);
extern void ResourceLoad_RequestDestroy(void *loadGroup);
extern void UiObj_SetRect(void *object, u16 x, u16 y, s32 width, u16 height);
extern void UiObj_ShowTree(void *treeCursor);
extern void UiObj_RequestDestroy(void *object);
extern u32 Stub_ReturnZero(void *o, s32 v);
extern void UiWindow_CreateChildRequestSequenceHost(void *callbackHost, void *sequenceSpec);
extern u32 UiWindow_CalculateConsecutiveMessageWidth(u16 firstMessageId, s32 messageCount);
extern void MI_CpuFill8(void *destination, s32 fillValue, s32 byteCount);

#pragma opt_propagation off
u32 UiWindow_HandleFiveChoiceMessage(UiFiveChoiceWindowStateView *window, UiFiveChoiceWindowMessage *message)
{
    switch (message->messageId) {
    case 1:
        window->choiceGroupIndex = message->f4;
        window->choiceGroupMessageOffset = window->choiceGroupIndex * 5;
        window->resourceLoadRequest = ResourceLoad_Start(gUiWindowFiveChoiceResourceLoadDescriptors, 2, window);
        UiObj_SetRect(window, 0, 0, 0x100, 0xc0);
        { s32 k = -1; UiFiveChoiceRegistryView *uiFiveChoiceRegistry = &gUiWindows; UiFiveChoiceSharedResultView *uiFiveChoiceSharedResult = &gUiWindowSharedTextChoiceAndSequenceStorage; uiFiveChoiceRegistry->fiveChoiceWindow = window; uiFiveChoiceSharedResult->fiveChoiceIndex = k; }
        break;
    case 7: {
        struct { u8 stepCount; UiFiveChoiceChildSequenceStep openSteps[3]; UiFiveChoiceChildSequenceStep closeSteps[3]; } sequenceSpec;
        sequenceSpec.stepCount = 0;
        sequenceSpec.openSteps[sequenceSpec.stepCount].childRequestIndex = 0;
        sequenceSpec.openSteps[sequenceSpec.stepCount].delayFrames = 0;
        sequenceSpec.closeSteps[sequenceSpec.stepCount].childRequestIndex = 0;
        sequenceSpec.closeSteps[sequenceSpec.stepCount].delayFrames = 0;
        sequenceSpec.stepCount++;
        sequenceSpec.openSteps[sequenceSpec.stepCount].childRequestIndex = 1;
        sequenceSpec.openSteps[sequenceSpec.stepCount].delayFrames = 15;
        sequenceSpec.closeSteps[sequenceSpec.stepCount].childRequestIndex = 1;
        sequenceSpec.closeSteps[sequenceSpec.stepCount].delayFrames = 0;
        sequenceSpec.stepCount++;
        sequenceSpec.openSteps[sequenceSpec.stepCount].childRequestIndex = 2;
        sequenceSpec.openSteps[sequenceSpec.stepCount].delayFrames = 15;
        sequenceSpec.closeSteps[sequenceSpec.stepCount].childRequestIndex = 2;
        sequenceSpec.closeSteps[sequenceSpec.stepCount].delayFrames = 0;
        sequenceSpec.stepCount++;
        UiWindow_CreateChildRequestSequenceHost(window, &sequenceSpec);
        UiObj_ShowTree(window);
        break;
    }
    case 18: {
        switch (message->f4) {
        case 0: {
            UiFiveChoiceTextWindowParameters *promptTextParameters = (UiFiveChoiceTextWindowParameters *)message->f8;
            MI_CpuFill8(promptTextParameters, 0, 0x24);
            promptTextParameters->sizeMode = 1;
            promptTextParameters->verticalAnchorMode = 0;
            promptTextParameters->transitionMode = 0;
            promptTextParameters->frameStyle = 0;
            promptTextParameters->titleSelector = 0;
            promptTextParameters->revealDelayMode = 1;
            promptTextParameters->creationControlBits |= 8;
            promptTextParameters->xPosition = 0x7fff;
            promptTextParameters->yPosition = 0x7fff;
            promptTextParameters->verticalAnchorMode = 0;
            promptTextParameters->transitionMode = 1;
            promptTextParameters->sizeMode = 2;
            promptTextParameters->widthParameterPixels = 0xc8;
            promptTextParameters->heightParameterPixels = 0x18;
            promptTextParameters->yPosition = 8;
            promptTextParameters->creationControlBits |= 6;
            return 0xb00b;
        }
        case 1: {
            UiFiveChoiceListWindowParameters *choiceListParameters = (UiFiveChoiceListWindowParameters *)message->f8;
            MI_CpuFill8(choiceListParameters, 0, 0x4c);
            choiceListParameters->primaryTitleSelector = 0;
            choiceListParameters->secondaryTitleSelector = 0;
            choiceListParameters->widthCalculationMode = 3;
            choiceListParameters->transitionMode = 3;
            choiceListParameters->frameStyle = 2;
            choiceListParameters->widthParameterPixels = 0x90;
            choiceListParameters->yPosition = 8;
            choiceListParameters->yPosition += 0x18;
            choiceListParameters->yPosition += 4;
            choiceListParameters->visibleRowCount = 5;
            choiceListParameters->initialChoiceIndex = 0;
            choiceListParameters->f48 |= 2;
            return 5;
        }
        case 2: {
            UiFiveChoiceTextWindowParameters *detailTextParameters = (UiFiveChoiceTextWindowParameters *)message->f8;
            u32 choiceLabelWidthPixels;
            MI_CpuFill8(detailTextParameters, 0, 0x24);
            detailTextParameters->sizeMode = 1;
            detailTextParameters->verticalAnchorMode = 0;
            detailTextParameters->transitionMode = 0;
            detailTextParameters->frameStyle = 0;
            detailTextParameters->titleSelector = 0;
            detailTextParameters->revealDelayMode = 1;
            detailTextParameters->creationControlBits |= 8;
            detailTextParameters->xPosition = 0x7fff;
            detailTextParameters->yPosition = 0x7fff;
            detailTextParameters->transitionMode = 1;
            detailTextParameters->verticalAnchorMode = 2;
            detailTextParameters->sizeMode = 0;
            choiceLabelWidthPixels = UiWindow_CalculateConsecutiveMessageWidth((u16)(window->choiceGroupMessageOffset + 0x42bf), 5);
            { u32 choiceLabelWidthByte = choiceLabelWidthPixels & 0xff; detailTextParameters->widthParameterPixels = choiceLabelWidthPixels; if (choiceLabelWidthByte < 0xfc) detailTextParameters->widthParameterPixels = 0xfc; }
            detailTextParameters->heightParameterPixels = 0x38;
            detailTextParameters->yPosition = -8;
            detailTextParameters->creationControlBits |= 2;
            return window->choiceGroupMessageOffset + 0xb00c;
        }
        }
        break;
    }
    case 14:
        *(u16 *)message->f8 = window->choiceGroupMessageOffset + 0x42bf + message->f4;
        break;
    case 15:
        gUiWindowSharedTextChoiceAndSequenceStorage.fiveChoiceIndex = message->f4;
        return window->choiceGroupMessageOffset + 0xb00c + message->f4;
    case 16:
        gUiWindowSharedTextChoiceAndSequenceStorage.fiveChoiceIndex = message->f4;
        UiObj_RequestDestroy(window);
        return 1;
    case 17:
        return 0;
    case 2:
        if (window->resourceLoadRequest != 0) {
            ResourceLoad_RequestDestroy(window->resourceLoadRequest);
            window->resourceLoadRequest = 0;
        }
        gUiWindows.fiveChoiceWindow = 0;
        break;
    default:
        return Stub_ReturnZero(window, 0);
    }
    return 0;
}
