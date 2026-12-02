#include "menu_widget_flow.h"
#include "obj_window.h"

typedef struct {
    MenuWidgetObject widget;
    u8 resultCode;
    u8 pad85[3];
    MenuWidgetGridContentChoiceList *choiceData;
    void *choiceRequest;
} MenuWidgetValueChoiceHostView;
typedef struct { s32 kind; s32 argument; void *outputAddress; } MenuWidgetValueChoiceHostEvent;
typedef struct { u8 initialChoiceValue; u8 pad[3]; MenuWidgetGridContentChoiceList *choiceData; } MenuWidgetValueChoiceHostInitArgs;
typedef struct {
    ObjListWindowCreateInfo listWindow;
    s16 choiceCount;
    u8 pad4e[2];
    void *callbackHost;
} MenuWidgetValueChoiceRequestParametersView;

extern void MI_CpuFill8(void *, s32, s32);
extern s32 UiWindow_FindChoiceIndexByValue(MenuWidgetGridContentChoiceList *, s32);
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
        window->widget.kind = 1;
        window->widget.lifecycleWord = 0;
        window->resultCode = 0;
        window->choiceData = initializationArgs->choiceData;
        MI_CpuFill8(&requestParameters, 0, 0x54);
        requestParameters.choiceCount = window->choiceData->choiceCount;
        requestParameters.callbackHost = window;
        MI_CpuFill8(&requestParameters, 0, 0x4c);
        requestParameters.listWindow.primaryTitleSelector = 0;
        requestParameters.listWindow.secondaryTitleSelector = 0;
        requestParameters.listWindow.widthMode = 1;
        requestParameters.listWindow.transitionMode = 2;
        requestParameters.listWindow.placementCornerMode = 2;
        requestParameters.listWindow.minimumWidthPixels = 0x48;
        requestParameters.listWindow.yOffsetPixels = -6;
        requestParameters.listWindow.frameStyle = 0;
        requestParameters.listWindow.xOffsetPixels = 0;
        requestParameters.listWindow.visibleRowCount = window->choiceData->choiceCount;
        requestParameters.listWindow.primaryTitleSelector = 9;
        requestParameters.listWindow.secondaryTitleSelector = 0xc;
        requestParameters.listWindow.secondaryTitleRowIndex = 5;
        initialChoiceIndex = UiWindow_FindChoiceIndexByValue(window->choiceData, initializationArgs->initialChoiceValue);
        if (initialChoiceIndex == -1) initialChoiceIndex = 0;
        requestParameters.listWindow.initialChoice = initialChoiceIndex;
        window->choiceRequest = UiWindow_CreateChoiceRequest(&requestParameters);
        UiObj_SetRect(window, 0, 0, 0x100, 0xc0);
        UiObj_ShowTree(window);
        break;
    case 3:
        UiWindow_OpenRequest(window->choiceRequest);
        choiceIndex = 0;
        goto c3;
    b3:
        UiWindow_SetRequestChoiceEnabled(window->choiceRequest, (u16)choiceIndex, window->choiceData->choices[choiceIndex].enabled);
        choiceIndex++;
    c3:
        if (choiceIndex < window->choiceData->choiceCount) goto b3;
        break;
    case 8:
        if (!window->widget.lifecycleFlags.ready) {
            if (UiWindow_IsRequestReadyToAdvance(window->choiceRequest) != 0) window->widget.lifecycleFlags.ready = 1;
        }
        if (window->widget.lifecycleFlags.closeRequested) {
            if (UiWindow_IsRequestComplete(window->choiceRequest) != 0) {
                UiObj_HideTree(window);
                window->widget.lifecycleFlags.closeRequested = 0;
            }
        }
        break;
    case 14: {
        u16 *messageIdOut;
        MenuWidgetGridContentChoiceList *choiceData = window->choiceData;
        MenuWidgetGridContentChoice *choiceDataAtIndex = &choiceData->choices[message->argument];
        messageIdOut = (u16 *)message->outputAddress;
        *messageIdOut = choiceDataAtIndex->choiceTypeCode + 0x42af;
        if (message->argument == 2) {
            if (window->choiceData->choices[message->argument].enabled == 0) *messageIdOut = 0x42b6;
        }
        break;
    }
    case 16:
        if (window->resultCode == 0) {
            if (window->choiceData->choices[message->argument].enabled != 0) window->resultCode = 1;
        }
        break;
    case 17:
        if (window->resultCode == 0) window->resultCode = 2;
        break;
    case 6:
        UiWindow_DestroyRequest(window->choiceRequest);
        window->widget.lifecycleFlags.closed = 1;
        break;
    case 0: case 2: case 4: case 5: case 7: case 9: case 10: case 11: case 12: case 13: case 15:
    default:
        return Stub_ReturnZero(window, 0);
    }
    return 0;
}
