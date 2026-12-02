#include "types.h"

typedef struct {
    u8 p0[0x7c];
    u32 requestOwnerAddress;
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
    u8 framedWindowParameters[0x24];
    u8 queuedMessageIdCount;
    u8 pd1[0x23];
    s32 framedWindowId;
} UiTextRequestStateView;

typedef struct {
    u8 p0[0x24];
    u16 messageId;
    u8 p1[2];
    u32 requestOwnerAddress;
} UiTextRequestParametersView;

typedef struct {
    u32 cmd;
    UiTextRequestParametersView *initializationParameters;
} UiTextRequestMessage;

extern void UiWindow_ResetRequestState(UiTextRequestStateView *requestWindow);
extern void MI_CpuCopy8(void *sourceAddress, void *destination, s32 byteCount);
extern void UiWindow_QueueTextMessageId(UiTextRequestStateView *requestWindow, u16 messageId);
extern s32 Obj_GetStateById(s32 windowId);
extern void UiWindow_BeginTextRequestClose(UiTextRequestStateView *requestWindow);
extern void UiWindow_FinalizeTextRequest(UiTextRequestStateView *requestWindow);
extern void Obj_RequestCloseIfNeeded(s32 windowId);
extern void Obj_RequestCloseById(s32 windowId);
extern void Obj_DestroyById(s32 *objectIdAddress);

s32 UiWindow_HandleTextRequestMessage(UiTextRequestStateView *object, UiTextRequestMessage *message)
{
    UiTextRequestParametersView *requestParameters;
    s32 windowState;
    switch (message->cmd) {
    case 1:
        requestParameters = message->initializationParameters;
        UiWindow_ResetRequestState(object);
        MI_CpuCopy8(requestParameters, object->framedWindowParameters, 0x24);
        object->queuedMessageIdCount = 0;
        object->framedWindowId = -1;
        object->requestKind = 0x80;
        object->requestOwnerAddress = requestParameters->requestOwnerAddress;
        object->fa8_6 = 1;
        UiWindow_QueueTextMessageId(object, requestParameters->messageId);
        break;
    case 5:
        object->showTransitionComplete = 1;
        break;
    case 8:
        switch (object->requestState) {
        case 1:
            if (object->showTransitionComplete) {
                windowState = Obj_GetStateById(object->framedWindowId);
                if (windowState != 2 && windowState != 3) {
                    goto e1;
                }
                object->requestState = 2;
            e1:;
            }
            break;
        case 2:
            if (object->advanceRequested) {
                UiWindow_BeginTextRequestClose(object);
            }
            break;
        case 3:
            if (object->framedWindowId != -1) {
                windowState = Obj_GetStateById(object->framedWindowId);
                if (windowState != 5 && windowState != 6) {
                    goto e2;
                }
                UiWindow_FinalizeTextRequest(object);
            e2:;
            }
            break;
        }
        break;
    case 6:
        Obj_RequestCloseIfNeeded(object->framedWindowId);
        break;
    case 2:
        if (object->framedWindowId != -1) {
            Obj_RequestCloseById(object->framedWindowId);
            Obj_DestroyById(&object->framedWindowId);
            object->framedWindowId = -1;
        }
        break;
    }
    return 0;
}
