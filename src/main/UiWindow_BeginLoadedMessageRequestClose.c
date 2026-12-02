#include "ui_object.h"

typedef struct {
    UiObj base;
    u8 p1[0x27];
    u8 requestLifecycleState;
    s32 fa4;
    u32 fa8_0 : 4;
    s32 closeImmediately : 1;
    u32 openingStatePollingEnabled : 1;
    u32 fa8_6 : 1;
    s32 fa8_7 : 1;
    u32 fa8_r : 24;
    void *fac;
    u32 fb0;
    u16 fb4;
    u8 pb6[2];
    u8 fb8[0xc];
    u8 fc4[0x18];
    s32 messageWindowId;
    void *fe0;
} UiLoadedMessageRequestWindowView;

extern void UiObj_HideTree(UiLoadedMessageRequestWindowView *treeCursor);
extern void UiWindow_SetLoadedRequestMessageId(UiLoadedMessageRequestWindowView *requestWindow, u32 messageId);
extern void Obj_RequestCloseIfNeeded(s32 windowId);
extern void UiWindow_FinalizeLoadedMessageRequest(UiLoadedMessageRequestWindowView *requestWindow);

void UiWindow_BeginLoadedMessageRequestClose(UiLoadedMessageRequestWindowView *requestWindow)
{
    if (requestWindow == 0) {
        return;
    }
    UiObj_HideTree(requestWindow);
    UiWindow_SetLoadedRequestMessageId(requestWindow, 0xffff);
    if (requestWindow->closeImmediately) {
        Obj_RequestCloseIfNeeded(requestWindow->messageWindowId);
        UiWindow_FinalizeLoadedMessageRequest(requestWindow);
        requestWindow->closeImmediately = 0;
    }
    requestWindow->openingStatePollingEnabled = 0;
    requestWindow->requestLifecycleState = 3;
}
