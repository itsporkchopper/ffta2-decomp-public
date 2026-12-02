#include "pad.h"
#include "menu_widget_timed_message_preset.h"
typedef struct {
    u8 pad0[0x7c];
    u8 state;
    u8 pad7d[3];
    s32 readyToAdvance : 1;
    s32 closeRequested : 1;
    s32 closing : 1;
    s32 closed : 1;
    u8 pad84[0x0];
    u8 presetIndex;
    u8 advanceReasonCode;
    u16 elapsedUpdateCount;
    u8 pageIndex;
    u8 pageCount;
    MenuWidgetTimedMessagePageCondition pageConditions[2];
    u8 pad9a[2];
    void *loadedMessageRequest;
} MenuWidgetTimedMessageHostView;
typedef struct { u16 initialMessageIdOverride; u16 pad; s32 openSoundSuppressed : 1; s32 closeSoundSuppressed : 1; } MenuWidgetTimedMessageHostOptions;
typedef struct { u8 presetIndex; u8 pad[3]; MenuWidgetTimedMessageHostOptions *options; } MenuWidgetTimedMessageHostInitArgs;
typedef struct { s32 type; MenuWidgetTimedMessageHostInitArgs *initializationArgs; } MenuWidgetTimedMessageHostEvent;
typedef struct {
    u32 placementMode;
    u16 verticalOffset;
    u16 pad6;
    u32 faceTextureEnabled;
    u32 textRevealDelayMode;
    u8 requestedWidthPixels;
    u8 pad11[3];
    u32 textAdvanceInputSuppressed : 1;
    u32 openSoundSuppressed : 1;
    u32 closeSoundSuppressed : 1;
    u32 pad14b : 29;
    u32 borrowedTextAddress;
    u32 borrowedTextMessageGroup;
    u16 messageId;
    u16 pad22;
    u32 pad24;
    void *faceTextureLoadParameters;
    MenuWidgetTimedMessageHostView *requestOwner;
} MenuWidgetTimedMessageRequestParameters;
typedef struct { u8 unitReferenceKind; u8 flipX; u8 pad[2]; s32 unit; } MenuWidgetTimedMessageFaceLoadParameters;
extern void MenuWidget_SetTimedMessageHostPreset(MenuWidgetTimedMessageHostView *, s32);
extern void MI_CpuFill8(void *, u32, u32);
extern s32 Battle_FindUnitByTemplate(s32);
extern void *UiWindow_CreateLoadedMessageRequest(void *);
extern void UiObj_SetRect(MenuWidgetTimedMessageHostView *, s32, s32, s32, s32);
extern void UiObj_ShowTree(MenuWidgetTimedMessageHostView *);
extern void UiWindow_OpenRequest(void *);
extern s32 UiWindow_IsRequestReadyToAdvance(void *);
extern s32 UiWindow_IsRequestComplete(void *);
extern void UiObj_HideTree(MenuWidgetTimedMessageHostView *);

extern u32 Touch_GetFlags(void);
extern s32 Touch_GetPos(u8 *, u8 *);
extern void UiWindow_DestroyRequest(void *);
extern s32 Stub_ReturnZero(MenuWidgetTimedMessageHostView *, s32);

s32 MenuWidget_HandleTimedMessageHostMessage(MenuWidgetTimedMessageHostView *host, MenuWidgetTimedMessageHostEvent *message)
{
    u8 touchCoordinatesYX[2];
    MenuWidgetTimedMessageFaceLoadParameters faceLoadParameters;
    MenuWidgetTimedMessageRequestParameters requestParameters;
    switch (message->type) {
    case 1: {
        MenuWidgetTimedMessageHostInitArgs *initializationArgs = message->initializationArgs;
        host->state = 0;
        *(u32 *)((u8 *)host + 0x80) = 0;
        MenuWidget_SetTimedMessageHostPreset(host, initializationArgs->presetIndex);
        if (initializationArgs->options != 0) {
            if (host->presetIndex == 2) host->pageConditions[0].messageId = initializationArgs->options->initialMessageIdOverride;
        }
        MI_CpuFill8(&requestParameters, 0, 0x30);
        MI_CpuFill8(&requestParameters, 0, 0x18);
        requestParameters.placementMode = 1;
        requestParameters.verticalOffset = 0x12;
        requestParameters.faceTextureEnabled = 1;
        requestParameters.textAdvanceInputSuppressed = 1;
        requestParameters.textRevealDelayMode = 1;
        requestParameters.requestedWidthPixels = 0xf8;
        if (initializationArgs->options != 0) {
            if (initializationArgs->options->openSoundSuppressed) requestParameters.openSoundSuppressed = 1;
            if (initializationArgs->options->closeSoundSuppressed) requestParameters.closeSoundSuppressed = 1;
        }
        requestParameters.messageId = host->pageConditions[0].messageId;
        requestParameters.requestOwner = host;
        faceLoadParameters.unitReferenceKind = 1;
        faceLoadParameters.flipX = 1;
        faceLoadParameters.unit = Battle_FindUnitByTemplate(0x19);
        requestParameters.faceTextureLoadParameters = &faceLoadParameters;
        host->loadedMessageRequest = UiWindow_CreateLoadedMessageRequest(&requestParameters);
        UiObj_SetRect(host, 0, 0, 0x100, 0xc0);
        UiObj_ShowTree(host);
        break;
    }
    case 3:
        UiWindow_OpenRequest(host->loadedMessageRequest);
        break;
    case 8:
        if (!host->readyToAdvance) {
            if (UiWindow_IsRequestReadyToAdvance(host->loadedMessageRequest) != 0) host->readyToAdvance = 1;
        }
        if (host->closed) break;
        if (host->closeRequested) {
            if (UiWindow_IsRequestComplete(host->loadedMessageRequest) != 0) {
                UiObj_HideTree(host);
                host->closeRequested = 0;
            }
            break;
        } else {
            s32 advanceReason;
            MenuWidgetTimedMessagePageCondition *pageCondition;
            u32 effectiveButtons;
            if (host->elapsedUpdateCount < 0xffff) host->elapsedUpdateCount = host->elapsedUpdateCount + 1;
            if (host->advanceReasonCode != 0) break;
            advanceReason = 0;
            pageCondition = &host->pageConditions[host->pageIndex];
            if (pageCondition->timeoutUpdateCount != 0) {
                if (host->elapsedUpdateCount >= pageCondition->timeoutUpdateCount) advanceReason = 1;
            }
            if (pageCondition->advanceButtonMask != 0) {
                if (host->elapsedUpdateCount >= pageCondition->inputDelayUpdateCount) {
                    effectiveButtons = Pad_GetPressed();
                    if (Touch_GetFlags() & 2) {
                        if (Touch_GetPos(&touchCoordinatesYX[1], &touchCoordinatesYX[0]) != 0) effectiveButtons = pageCondition->advanceButtonMask;
                    }
                    if (effectiveButtons & pageCondition->advanceButtonMask) advanceReason = 2;
                }
            }
            if (advanceReason != 0) host->advanceReasonCode = advanceReason;
            break;
        }
    case 6:
        UiWindow_DestroyRequest(host->loadedMessageRequest);
        host->closed = 1;
        break;
    default:
        return Stub_ReturnZero(host, 0);
    }
    return 0;
}
