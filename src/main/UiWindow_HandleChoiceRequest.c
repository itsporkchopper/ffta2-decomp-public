#include "types.h"

typedef struct {
    u8 p0[0x7c];
    u32 callbackHostAddress;
    u8 requestKind;
    u8 p1[0x22];
    u8 requestState;
    s32 fa4;
    u32 fa8_0 : 1;
    s32 advanceRequested : 1;
    u32 fa8_2 : 3;
    s32 showTransitionComplete : 1;
    u32 fa8_6 : 1;
    u32 fa8_r : 25;
    u8 listWindowParameters[0x4c];
    u16 choiceCount;
    u16 lastChoiceIndex;
    u8 cancelTextPanelId;
    u8 pfd[3];
    s32 listWindowId;
} UiChoiceRequestStateView;

typedef struct {
    u8 p0[0x1b];
    u8 initialChoiceIndex;
    u8 p1[0x30];
    u16 choiceCount;
    u8 cancelTextPanelId;
    u8 p2;
    u32 callbackHostAddress;
} UiChoiceRequestParametersView;

typedef struct {
    u32 cmd;
    UiChoiceRequestParametersView *initializationParameters;
} UiChoiceRequestMessage;

typedef struct {
    u32 cmd;
    u32 choiceIndex;
    u32 resultFlags;
} UiChoiceRequestCallback;

typedef struct {
    u32 cmd;
    u32 a;
} Req2;

extern void UiWindow_ResetRequestState(UiChoiceRequestStateView *requestWindow);
extern void MI_CpuCopy8(void *src, void *dst, s32 n);
extern s32 Obj_GetStateById(s32 windowId);
extern void Obj_SetCurrentById(s32 objectId);
extern s32 Obj_GetChoiceIndexById(s32 windowId);
extern void UiObj_CallHandler(u32 object, void *message);
extern void UiWindow_BeginChoiceRequestClose(UiChoiceRequestStateView *requestWindow);
extern void UiWindow_FinalizeChoiceRequest(UiChoiceRequestStateView *requestWindow);
extern void Obj_RequestCloseIfNeeded(s32 windowId);
extern void Obj_RequestCloseById(s32 windowId);
extern void Obj_DestroyById(s32 *objectIdInOut);
extern s32 Touch_GetFlags(void);
extern s32 UiTextPanel_GetTouchStateById(s32 panelId);
extern void Sound_PlayMenuEffect(s32 effectId);

s32 UiWindow_HandleChoiceRequest(UiChoiceRequestStateView *request, UiChoiceRequestMessage *message)
{
    UiChoiceRequestCallback initialChoiceCallback;
    UiChoiceRequestCallback choiceCallback;
    UiChoiceRequestParametersView *requestParameters;
    s32 effectiveWindowState;
    s32 selectedChoiceIndex;
    switch (message->cmd) {
    case 1:
        requestParameters = message->initializationParameters;
        UiWindow_ResetRequestState(request);
        MI_CpuCopy8(requestParameters, request->listWindowParameters, 0x4c);
        request->choiceCount = requestParameters->choiceCount;
        request->lastChoiceIndex = requestParameters->initialChoiceIndex;
        request->listWindowId = -1;
        request->cancelTextPanelId = requestParameters->cancelTextPanelId;
        request->requestKind = 0x81;
        request->callbackHostAddress = requestParameters->callbackHostAddress;
        request->fa8_6 = 1;
        break;
    case 5:
        request->showTransitionComplete = 1;
        break;
    case 8:
        switch (request->requestState) {
        case 1:
            if (request->showTransitionComplete) {
                effectiveWindowState = Obj_GetStateById(request->listWindowId);
                if (effectiveWindowState != 2 && effectiveWindowState != 3) {
                    goto e1;
                }
                Obj_SetCurrentById(request->listWindowId);
                if (request->callbackHostAddress != 0) {
                    initialChoiceCallback.cmd = 0xf;
                    initialChoiceCallback.choiceIndex = request->lastChoiceIndex;
                    UiObj_CallHandler(request->callbackHostAddress, &initialChoiceCallback);
                }
                request->requestState = 2;
            e1:;
            }
            break;
        case 2:
            if (request->advanceRequested) {
                UiWindow_BeginChoiceRequestClose(request);
            } else if (request->callbackHostAddress != 0) {
                selectedChoiceIndex = Obj_GetChoiceIndexById(request->listWindowId);
                choiceCallback.choiceIndex = selectedChoiceIndex;
                choiceCallback.resultFlags = 0;
                if (selectedChoiceIndex != request->lastChoiceIndex) {
                    request->lastChoiceIndex = selectedChoiceIndex;
                    choiceCallback.cmd = 0xf;
                    UiObj_CallHandler(request->callbackHostAddress, &choiceCallback);
                }
                effectiveWindowState = Obj_GetStateById(request->listWindowId);
                if (request->cancelTextPanelId != 0 && effectiveWindowState == 3) {
                    if (Touch_GetFlags() & 2) {
                        if (UiTextPanel_GetTouchStateById(request->cancelTextPanelId) == 3) {
                            Sound_PlayMenuEffect(4);
                            effectiveWindowState = 9;
                        }
                    }
                }
                choiceCallback.cmd = 0;
                switch (effectiveWindowState) {
                case 9:
                    choiceCallback.cmd = 0x11;
                    break;
                case 8:
                    choiceCallback.resultFlags |= 1;
                case 7:
                    choiceCallback.cmd = 0x10;
                    break;
                }
                if (choiceCallback.cmd != 0) {
                    UiObj_CallHandler(request->callbackHostAddress, &choiceCallback);
                }
            }
            break;
        case 3:
            if (request->listWindowId != -1) {
                effectiveWindowState = Obj_GetStateById(request->listWindowId);
                if (effectiveWindowState != 5 && effectiveWindowState != 6) {
                    goto e2;
                }
                UiWindow_FinalizeChoiceRequest(request);
            e2:;
            }
            break;
        }
        break;
    case 6:
        Obj_RequestCloseIfNeeded(request->listWindowId);
        break;
    case 2:
        if (request->listWindowId != -1) {
            Obj_RequestCloseById(request->listWindowId);
            Obj_DestroyById(&request->listWindowId);
            request->listWindowId = -1;
        }
        break;
    }
    return 0;
}
