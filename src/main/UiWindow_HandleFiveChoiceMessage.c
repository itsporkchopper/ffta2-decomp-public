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
    u32 f0, f4, f8, fc;
    s16 xPosition, yPosition;
    u8 widthParameterPixels, heightParameterPixels;
    u32 f18_;
    u32 f1c;
    u32 f20;
} UiFiveChoiceTextWindowParameters;

typedef struct {
    u32 f0, f4, f8, fc, f10;
    s16 h14;
    s16 yPosition;
    s16 widthParameterPixels;
    u8 visibleRowCount, initialChoiceIndex;
    u8 pad1c[4];
    u32 f20;
    u32 f24;
    u8 pad28[0x48 - 0x28];
    u32 f48;
} UiFiveChoiceListWindowParameters;

typedef struct { u32 pad[4]; void *fiveChoiceWindow; } UiFiveChoiceRegistryView;
typedef struct { u32 pad; s32 fiveChoiceIndex; } UiFiveChoiceSharedResultView;

extern UiFiveChoiceRegistryView gUiWindows;
extern UiFiveChoiceSharedResultView gUiWindowSharedTextChoiceAndSequenceStorage;
extern const u8 gUiWindowFiveChoiceResourceLoadDescriptors[];

extern void *ResourceLoad_Start(const void *a, s32 b, void *c);
extern void ResourceLoad_RequestDestroy(void *p);
extern void UiObj_SetRect(void *o, u16 a, u16 b, s32 c, u16 d);
extern void UiObj_ShowTree(void *o);
extern void UiObj_RequestDestroy(void *o);
extern u32 Stub_ReturnZero(void *o, s32 v);
extern void UiWindow_CreateChildRequestSequenceHost(void *o, void *p);
extern u32 UiWindow_CalculateConsecutiveMessageWidth(u16 a, s32 b);
extern void MI_CpuFill8(void *p, s32 v, s32 n);

#pragma opt_propagation off
u32 UiWindow_HandleFiveChoiceMessage(UiFiveChoiceWindowStateView *window, UiFiveChoiceWindowMessage *message)
{
    switch (message->messageId) {
    case 1:
        window->choiceGroupIndex = message->f4;
        window->choiceGroupMessageOffset = window->choiceGroupIndex * 5;
        window->resourceLoadRequest = ResourceLoad_Start(gUiWindowFiveChoiceResourceLoadDescriptors, 2, window);
        UiObj_SetRect(window, 0, 0, 0x100, 0xc0);
        { s32 k = -1; UiFiveChoiceRegistryView *g = &gUiWindows; UiFiveChoiceSharedResultView *h = &gUiWindowSharedTextChoiceAndSequenceStorage; g->fiveChoiceWindow = window; h->fiveChoiceIndex = k; }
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
            promptTextParameters->f0 = 1;
            promptTextParameters->f4 = 0;
            promptTextParameters->f8 = 0;
            promptTextParameters->fc = 0;
            promptTextParameters->f18_ = 0;
            promptTextParameters->f1c = 1;
            promptTextParameters->f20 |= 8;
            promptTextParameters->xPosition = 0x7fff;
            promptTextParameters->yPosition = 0x7fff;
            promptTextParameters->f4 = 0;
            promptTextParameters->f8 = 1;
            promptTextParameters->f0 = 2;
            promptTextParameters->widthParameterPixels = 0xc8;
            promptTextParameters->heightParameterPixels = 0x18;
            promptTextParameters->yPosition = 8;
            promptTextParameters->f20 |= 6;
            return 0xb00b;
        }
        case 1: {
            UiFiveChoiceListWindowParameters *choiceListParameters = (UiFiveChoiceListWindowParameters *)message->f8;
            MI_CpuFill8(choiceListParameters, 0, 0x4c);
            choiceListParameters->f20 = 0;
            choiceListParameters->f24 = 0;
            choiceListParameters->f4 = 3;
            choiceListParameters->f8 = 3;
            choiceListParameters->f10 = 2;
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
            detailTextParameters->f0 = 1;
            detailTextParameters->f4 = 0;
            detailTextParameters->f8 = 0;
            detailTextParameters->fc = 0;
            detailTextParameters->f18_ = 0;
            detailTextParameters->f1c = 1;
            detailTextParameters->f20 |= 8;
            detailTextParameters->xPosition = 0x7fff;
            detailTextParameters->yPosition = 0x7fff;
            detailTextParameters->f8 = 1;
            detailTextParameters->f4 = 2;
            detailTextParameters->f0 = 0;
            choiceLabelWidthPixels = UiWindow_CalculateConsecutiveMessageWidth((u16)(window->choiceGroupMessageOffset + 0x42bf), 5);
            { u32 choiceLabelWidthByte = choiceLabelWidthPixels & 0xff; detailTextParameters->widthParameterPixels = choiceLabelWidthPixels; if (choiceLabelWidthByte < 0xfc) detailTextParameters->widthParameterPixels = 0xfc; }
            detailTextParameters->heightParameterPixels = 0x38;
            detailTextParameters->yPosition = -8;
            detailTextParameters->f20 |= 2;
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
