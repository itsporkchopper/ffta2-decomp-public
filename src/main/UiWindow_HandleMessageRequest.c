#include "pad.h"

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
    u16 messageId;
    u16 advanceButtonMask;
    u16 minimumAdvanceFrames;
    u16 advanceFrameCount;
    u16 lastChoiceIndex;
    u16 fb6;
    u8 framedWindowParameters[0x24];
    s32 messageWindowId;
    s32 choiceCallbacksEnabled : 1;
    s32 cancelCallbackSuppressed : 1;
    s32 fe0_2 : 1;
    s32 fe0_r : 29;
} UiMessageRequestStateView;

typedef struct {
    u8 p0[0x24];
    u16 messageId;
    u8 p1[2];
    u32 callbackHostAddress;
    u16 advanceButtonMask;
    u16 minimumAdvanceFrames;
    s32 choiceCallbacksEnabled : 1;
    s32 cancelCallbackSuppressed : 1;
    s32 f30_2 : 1;
    s32 f30_r : 29;
} UiMessageRequestParametersView;

typedef struct {
    u32 cmd;
    UiMessageRequestParametersView *initializationParameters;
} UiMessageRequestMessage;

typedef struct {
    u32 cmd;
    u32 choiceIndex;
} UiMessageRequestChoiceCallback;

typedef struct {
    u8 touchY;
    u8 touchX;
    u8 pad[2];
    UiMessageRequestChoiceCallback choiceCallback;
    u32 pad2;
    UiMessageRequestChoiceCallback initialChoiceCallback;
    u32 pad3;
} UiMessageRequestCallbackWorkspace;

extern void UiWindow_ResetRequestState(UiMessageRequestStateView *requestWindow);
extern void MI_CpuCopy8(void *src, void *dst, s32 n);
extern s32 Obj_GetStateById(s32 windowId);
extern s32 Obj_GetChoiceIndexById(s32 windowId);
extern void UiObj_CallHandler(u32 object, void *message);
extern void UiWindow_BeginMessageRequestClose(UiMessageRequestStateView *requestWindow);
extern void UiWindow_FinalizeMessageRequest(UiMessageRequestStateView *requestWindow);
extern void Obj_RequestCloseIfNeeded(s32 windowId);
extern void Obj_RequestCloseById(s32 windowId);
extern void Obj_DestroyById(s32 *objectIdInOut);
extern s32 Touch_GetFlags(void);
extern void UiWindow_SetRequestMessageId(UiMessageRequestStateView *requestAddress, u16 newMessageId);
extern s32 UiWindow_IsRequestReadyToAdvance(UiMessageRequestStateView *requestAddress);

extern s32 Touch_GetPos(u8 *touchXOut, u8 *touchYOut);
extern void UiSequence_RequestAdvance(UiMessageRequestStateView *requestAddress);

s32 UiWindow_HandleMessageRequest(UiMessageRequestStateView *request, UiMessageRequestMessage *message)
{
    UiMessageRequestCallbackWorkspace callbackWorkspace;
    UiMessageRequestParametersView *requestParameters;
    s32 r;
    u32 advanceInputMask;
    switch (message->cmd) {
    case 1:
        requestParameters = message->initializationParameters;
        UiWindow_ResetRequestState(request);
        request->messageId = 0xffff;
        MI_CpuCopy8(requestParameters, request->framedWindowParameters, 0x24);
        request->messageWindowId = -1;
        request->requestKind = 0x82;
        request->callbackHostAddress = requestParameters->callbackHostAddress;
        request->advanceButtonMask = requestParameters->advanceButtonMask;
        request->minimumAdvanceFrames = requestParameters->minimumAdvanceFrames;
        request->advanceFrameCount = 0;
        request->lastChoiceIndex = 0;
        request->choiceCallbacksEnabled = requestParameters->choiceCallbacksEnabled;
        request->cancelCallbackSuppressed = requestParameters->cancelCallbackSuppressed;
        request->fe0_2 = requestParameters->f30_2;
        request->fa8_6 = 1;
        if (request->choiceCallbacksEnabled) {
            *(u32 *)(request->framedWindowParameters + 0x20) |= 2;
        }
        UiWindow_SetRequestMessageId(request, requestParameters->messageId);
        break;
    case 5:
        request->showTransitionComplete = 1;
        break;
    case 8:
        switch (request->requestState) {
        case 1:
            if (request->showTransitionComplete) {
                r = Obj_GetStateById(request->messageWindowId);
                if (r == 2) {
                    request->requestState = 2;
                    if (request->choiceCallbacksEnabled && request->callbackHostAddress != 0) {
                        callbackWorkspace.initialChoiceCallback.cmd = 0xf;
                        callbackWorkspace.initialChoiceCallback.choiceIndex = request->lastChoiceIndex;
                        UiObj_CallHandler(request->callbackHostAddress, &callbackWorkspace.initialChoiceCallback);
                    }
                }
            }
            break;
        case 2:
            if (request->fe0_2) {
                r = Obj_GetStateById(request->messageWindowId);
                if (r == 4) {
                    request->requestState = 3;
                }
            } else {
                if (request->advanceFrameCount < request->minimumAdvanceFrames) {
                    request->advanceFrameCount++;
                }
                if (request->advanceRequested) {
                    UiWindow_BeginMessageRequestClose(request);
                } else if (request->choiceCallbacksEnabled && request->callbackHostAddress != 0) {
                    r = Obj_GetChoiceIndexById(request->messageWindowId);
                    callbackWorkspace.choiceCallback.choiceIndex = r;
                    if (r != request->lastChoiceIndex) {
                        request->lastChoiceIndex = r;
                        callbackWorkspace.choiceCallback.cmd = 0xf;
                        UiObj_CallHandler(request->callbackHostAddress, &callbackWorkspace.choiceCallback);
                    }
                    r = Obj_GetStateById(request->messageWindowId);
                    callbackWorkspace.choiceCallback.cmd = 0;
                    switch (r) {
                    case 7:
                    case 8:
                        callbackWorkspace.choiceCallback.cmd = 0x10;
                        break;
                    case 9:
                        if (!request->cancelCallbackSuppressed) {
                            callbackWorkspace.choiceCallback.cmd = 0x11;
                        }
                        break;
                    }
                    if (callbackWorkspace.choiceCallback.cmd != 0) {
                        UiObj_CallHandler(request->callbackHostAddress, &callbackWorkspace.choiceCallback);
                        UiWindow_BeginMessageRequestClose(request);
                    }
                }
            }
            break;
        case 3:
            if (request->messageWindowId != -1) {
                r = Obj_GetStateById(request->messageWindowId);
                if (r != 5 && r != 6) {
                    goto e2;
                }
                UiWindow_FinalizeMessageRequest(request);
            e2:;
            }
            break;
        }
        break;
    case 12:
        if (!request->fe0_2) {
            if (request->advanceButtonMask != 0) {
                if (UiWindow_IsRequestReadyToAdvance(request) != 0) {
                    if (request->advanceFrameCount >= request->minimumAdvanceFrames) {
                        advanceInputMask = Pad_GetPressed();
                        if (Touch_GetFlags() & 2) {
                            if (Touch_GetPos(&callbackWorkspace.touchX, &callbackWorkspace.touchY) != 0) {
                                advanceInputMask = request->advanceButtonMask;
                            }
                        }
                        if (advanceInputMask & request->advanceButtonMask) {
                            UiSequence_RequestAdvance(request);
                        }
                    }
                }
            }
        }
        break;
    case 6:
        if (!request->choiceCallbacksEnabled) {
            Obj_RequestCloseIfNeeded(request->messageWindowId);
        }
        break;
    case 2:
        if (request->messageWindowId != -1) {
            Obj_RequestCloseById(request->messageWindowId);
            Obj_DestroyById(&request->messageWindowId);
            request->messageWindowId = -1;
        }
        break;
    }
    return 0;
}
