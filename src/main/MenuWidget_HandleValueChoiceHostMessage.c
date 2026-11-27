#include "types.h"

typedef struct { u8 a, choiceEnabled; } MenuWidgetValueChoiceDataPairView;
typedef struct {
    u8 pad[0x7c];
    u8 widgetKind;
    u8 pad7d[3];
    s32 ready : 1;
    s32 closeRequested : 1;
    s32 closing : 1;
    s32 closed : 1;
    s32 f80_rest : 28;
    u8 resultCode;
    u8 pad85[3];
    MenuWidgetValueChoiceDataPairView *choiceData;
    void *choiceRequest;
} MenuWidgetValueChoiceHostView;
typedef struct { s32 kind; s32 argument; void *f8; } MenuWidgetValueChoiceHostEvent;
typedef struct { u8 initialChoiceValue; u8 pad[3]; MenuWidgetValueChoiceDataPairView *choiceData; } MenuWidgetValueChoiceHostInitArgs;
typedef struct {
    u8 pad0[4];
    s32 configuredWidthMode, configuredTransitionMode, placementAnchorMode, configuredFrameStyle;
    s16 placementOffsetX, placementOffsetY;
    u8 pad18[2];
    u8 visibleRowCount, initialChoiceIndex;
    u8 pad1c[4];
    s32 primaryTitleSelector, secondaryTitleSelector;
    u8 secondaryTitleRowIndex;
    u8 pad29[0xf];
    u8 minimumWidthPixels;
    u8 pad39[0x13];
    s16 choiceCount;
    u8 pad4e[2];
    void *callbackHost;
} MenuWidgetValueChoiceRequestParametersView;

extern void MI_CpuFill8(void *, s32, s32);
extern s32 UiWindow_FindChoiceIndexByValue(MenuWidgetValueChoiceDataPairView *, s32);
extern void *UiWindow_CreateChoiceRequest(void *);
extern void UiObj_SetRect(void *, s32, s32, s32, s32);
extern void UiObj_ShowTree(void *);
extern void UiWindow_OpenRequest(void *);
extern void UiWindow_SetRequestChoiceEnabled(void *, u32, s32);
extern s32 UiWindow_IsRequestReadyToAdvance(void *);
extern s32 UiWindow_IsRequestComplete(void *);
extern void UiObj_HideTree(void *);
extern void UiWindow_DestroyRequest(void *);
extern s32 Stub_ReturnZero(void *, s32);

#pragma opt_strength_reduction off
s32 MenuWidget_HandleValueChoiceHostMessage(MenuWidgetValueChoiceHostView *window, MenuWidgetValueChoiceHostEvent *message)
{
    MenuWidgetValueChoiceRequestParametersView requestParameters;
    MenuWidgetValueChoiceHostInitArgs *initializationArgs;
    s32 choiceIndex;
    s32 initialChoiceIndex;
    switch (message->kind) {
    case 1:
        initializationArgs = (MenuWidgetValueChoiceHostInitArgs *)message->argument;
        window->widgetKind = 1;
        *(s32 *)((u8 *)window + 0x80) = 0;
        window->resultCode = 0;
        window->choiceData = initializationArgs->choiceData;
        MI_CpuFill8(&requestParameters, 0, 0x54);
        requestParameters.choiceCount = window->choiceData->a;
        requestParameters.callbackHost = window;
        MI_CpuFill8(&requestParameters, 0, 0x4c);
        requestParameters.primaryTitleSelector = 0;
        requestParameters.secondaryTitleSelector = 0;
        requestParameters.configuredWidthMode = 1;
        requestParameters.configuredTransitionMode = 2;
        requestParameters.placementAnchorMode = 2;
        requestParameters.minimumWidthPixels = 0x48;
        requestParameters.placementOffsetY = -6;
        requestParameters.configuredFrameStyle = 0;
        requestParameters.placementOffsetX = 0;
        requestParameters.visibleRowCount = window->choiceData->a;
        requestParameters.primaryTitleSelector = 9;
        requestParameters.secondaryTitleSelector = 0xc;
        requestParameters.secondaryTitleRowIndex = 5;
        initialChoiceIndex = UiWindow_FindChoiceIndexByValue(window->choiceData, initializationArgs->initialChoiceValue);
        if (initialChoiceIndex == -1) initialChoiceIndex = 0;
        requestParameters.initialChoiceIndex = initialChoiceIndex;
        window->choiceRequest = UiWindow_CreateChoiceRequest(&requestParameters);
        UiObj_SetRect(window, 0, 0, 0x100, 0xc0);
        UiObj_ShowTree(window);
        break;
    case 3:
        UiWindow_OpenRequest(window->choiceRequest);
        choiceIndex = 0;
        goto c3;
    b3:
        UiWindow_SetRequestChoiceEnabled(window->choiceRequest, (u16)choiceIndex, window->choiceData[choiceIndex].choiceEnabled);
        choiceIndex++;
    c3:
        if (choiceIndex < window->choiceData->a) goto b3;
        break;
    case 8:
        if (!window->ready) {
            if (UiWindow_IsRequestReadyToAdvance(window->choiceRequest) != 0) window->ready = 1;
        }
        if (window->closeRequested) {
            if (UiWindow_IsRequestComplete(window->choiceRequest) != 0) {
                UiObj_HideTree(window);
                window->closeRequested = 0;
            }
        }
        break;
    case 14: {
        u16 *messageIdOut;
        MenuWidgetValueChoiceDataPairView *choiceData = window->choiceData;
        MenuWidgetValueChoiceDataPairView *choiceDataAtIndex = &choiceData[message->argument];
        messageIdOut = (u16 *)message->f8;
        *messageIdOut = choiceDataAtIndex[1].a + 0x42af;
        if (message->argument == 2) {
            if (window->choiceData[message->argument].choiceEnabled == 0) *messageIdOut = 0x42b6;
        }
        break;
    }
    case 16:
        if (window->resultCode == 0) {
            if (window->choiceData[message->argument].choiceEnabled != 0) window->resultCode = 1;
        }
        break;
    case 17:
        if (window->resultCode == 0) window->resultCode = 2;
        break;
    case 6:
        UiWindow_DestroyRequest(window->choiceRequest);
        window->closed = 1;
        break;
    case 0: case 2: case 4: case 5: case 7: case 9: case 10: case 11: case 12: case 13: case 15:
    default:
        return Stub_ReturnZero(window, 0);
    }
    return 0;
}
