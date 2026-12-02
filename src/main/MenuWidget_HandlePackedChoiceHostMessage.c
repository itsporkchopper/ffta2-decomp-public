#pragma opt_strength_reduction off
#include "types.h"
typedef struct { u8 p0; u8 p1; u8 choiceEnabled : 1; u8 choiceTypeAndLabelOffset : 7; u8 p3; u16 timedMessageId; } MenuWidgetPackedChoiceStrideView;
typedef struct {
    u8 pad0[0x7c];
    u8 state;
    u8 pad7d[3];
    s32 choiceRequestReadyToAdvance : 1;
    s32 hideWhenChoiceRequestCompletes : 1;
    s32 f80_2 : 1;
    s32 closed : 1;
    u8 pad84[0x0];
    u8 resultCode;
    u8 pad85[3];
    MenuWidgetPackedChoiceStrideView *choiceTable;
    void *choiceRequest;
    void *timedMessageHost;
} MenuWidgetPackedChoiceHostView;
typedef struct { s32 type; s32 argument; s32 outputAddress; } MenuWidgetPackedChoiceHostEvent;
typedef struct { u8 initialChoiceType; u8 pad[3]; MenuWidgetPackedChoiceStrideView *choiceTable; void *timedMessageHost; } MenuWidgetPackedChoiceHostInitArguments;
typedef struct {
    u32 listLayoutMode;
    u32 widthCalculationMode;
    u32 visibilityTransitionMode;
    u32 placementAnchorMode;
    u32 frameStyleSelector;
    u16 windowXOffset;
    s16 windowYOffset;
    u8 pad18[2];
    u8 visibleChoiceRowCount;
    u8 initialChoiceIndex;
    u8 pad1c[4];
    u32 primaryTitleSelector;
    u32 secondaryTitleSelector;
    u8 pad28[0x10];
    u8 minimumWidthPixels;
    u8 pad39[0xf];
    u32 listWindowFlags;
    u16 choiceCount;
    u16 pad4e;
    MenuWidgetPackedChoiceHostView *callbackHost;
} MenuWidgetPackedChoiceRequestParameters;
extern s32 SaveData_GetFlag(s32);
extern void MI_CpuFill8(void *, u32, u32);
extern s32 MenuWidget_FindPackedChoiceIndexByType(MenuWidgetPackedChoiceStrideView *, u32);
extern void *UiWindow_CreateChoiceRequest(void *);
extern void UiObj_SetRect(MenuWidgetPackedChoiceHostView *, s32, s32, s32, s32);
extern void UiObj_ShowTree(MenuWidgetPackedChoiceHostView *);
extern void UiWindow_OpenRequest(void *);
extern void UiWindow_SetRequestChoiceEnabled(void *, u32, u32);
extern s32 UiWindow_IsRequestReadyToAdvance(void *);
extern s32 UiWindow_IsRequestComplete(void *);
extern void UiObj_HideTree(MenuWidgetPackedChoiceHostView *);
extern void MenuWidget_SetTimedMessageHostMessageId(void *, u32);
extern void Sound_PlayMenuEffect(s32);
extern void UiWindow_DestroyRequest(void *);
extern s32 Stub_ReturnZero(MenuWidgetPackedChoiceHostView *, s32);

static inline BOOL chk39(void) { return SaveData_GetFlag(0x39) != 0; }
s32 MenuWidget_HandlePackedChoiceHostMessage(MenuWidgetPackedChoiceHostView *host, MenuWidgetPackedChoiceHostEvent *message)
{
    MenuWidgetPackedChoiceRequestParameters choiceRequestParameters;
    switch (message->type) {
    case 1: {
        MenuWidgetPackedChoiceHostInitArguments *initArguments = (MenuWidgetPackedChoiceHostInitArguments *)message->argument;
        MenuWidgetPackedChoiceStrideView *choiceTable;
        s32 initialChoiceIndex;
        s32 zero;
        s32 b;
        host->state = 1;
        *(u32 *)((u8 *)host + 0x80) = 0;
        host->resultCode = 0;
        host->choiceTable = initArguments->choiceTable;
        choiceTable = host->choiceTable;
        choiceRequestParameters.choiceCount = *(u8 *)choiceTable;
        choiceRequestParameters.callbackHost = host;
        MI_CpuFill8(&choiceRequestParameters, 0, 0x4c);
        zero = 0;
        choiceRequestParameters.primaryTitleSelector = zero;
        choiceRequestParameters.secondaryTitleSelector = zero;
        choiceRequestParameters.widthCalculationMode = 1;
        choiceRequestParameters.visibilityTransitionMode = 2;
        choiceRequestParameters.minimumWidthPixels = 0x48;
        choiceRequestParameters.frameStyleSelector = zero;
        choiceRequestParameters.placementAnchorMode = 2;
        choiceRequestParameters.windowXOffset = zero;
        choiceRequestParameters.windowYOffset = -6;
        choiceRequestParameters.visibleChoiceRowCount = *(u8 *)host->choiceTable;
        choiceRequestParameters.initialChoiceIndex = zero;
        choiceRequestParameters.primaryTitleSelector = 8;
        if (SaveData_GetFlag(0x39) != 0 ? 1 : zero) choiceRequestParameters.listWindowFlags |= 8;
        initialChoiceIndex = MenuWidget_FindPackedChoiceIndexByType(host->choiceTable, initArguments->initialChoiceType);
        if (initialChoiceIndex == -1) initialChoiceIndex = 0;
        choiceRequestParameters.initialChoiceIndex = initialChoiceIndex;
        host->choiceRequest = UiWindow_CreateChoiceRequest(&choiceRequestParameters);
        host->timedMessageHost = initArguments->timedMessageHost;
        UiObj_SetRect(host, 0, 0, 0x100, 0xc0);
        UiObj_ShowTree(host);
        break;
    }
    case 3: {
        s32 choiceIndex;
        UiWindow_OpenRequest(host->choiceRequest);
        choiceIndex = 0;
        goto c3;
    b3:
        UiWindow_SetRequestChoiceEnabled(host->choiceRequest, (u16)choiceIndex, host->choiceTable[choiceIndex].choiceEnabled);
        choiceIndex++;
    c3:
        if (choiceIndex < *(u8 *)host->choiceTable) goto b3;
        break;
    }
    case 8:
        if (!host->choiceRequestReadyToAdvance) {
            if (UiWindow_IsRequestReadyToAdvance(host->choiceRequest) != 0) host->choiceRequestReadyToAdvance = 1;
        }
        if (host->hideWhenChoiceRequestCompletes) {
            if (UiWindow_IsRequestComplete(host->choiceRequest) != 0) {
                UiObj_HideTree(host);
                host->hideWhenChoiceRequestCompletes = 0;
            }
        }
        break;
    case 14:
        *(u16 *)message->outputAddress = host->choiceTable[message->argument].choiceTypeAndLabelOffset + 0x4269;
        break;
    case 15:
        MenuWidget_SetTimedMessageHostMessageId(host->timedMessageHost, host->choiceTable[message->argument].timedMessageId);
        break;
    case 16:
        if (host->choiceTable[message->argument].choiceEnabled) host->resultCode = 1;
        break;
    case 17:
        if (!chk39()) {
            host->resultCode = 2;
        } else {
            Sound_PlayMenuEffect(10);
        }
        break;
    case 6:
        UiWindow_DestroyRequest(host->choiceRequest);
        host->closed = 1;
        break;
    default:
        return Stub_ReturnZero(host, 0);
    }
    return 0;
}
