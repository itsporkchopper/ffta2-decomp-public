#include "ui_object.h"

typedef struct {
    UiObj base;
    u8 p1[0x27];
    u8 requestState;
    s32 commandElapsedSteps;
    u32 fa8_0 : 6;
    u32 fa8_6 : 1;
    u32 fa8_r : 25;
    u16 messageId;
    u8 pae[0xa];
    u8 framedWindowParameters[0x24];
    s32 messageWindowId;
} QueuedMessageRequestView;

extern void Msg_CopyRecord(u16 messageId, void *buf);
extern s32 Obj_CreateMessageWindow(void *windowParameters, void *textInput);
extern void Obj_RequestOpenById(s32 objectId);
extern void UiObj_ShowTree(void *treeCursor);

void UiWindow_OpenQueuedMessageRequest(QueuedMessageRequestView *requestWindow)
{
    u8 messageTextRecord[16];
    s32 windowId;
    if (requestWindow->messageId == 0xffff) {
        return;
    }
    Msg_CopyRecord(requestWindow->messageId, messageTextRecord);
    windowId = Obj_CreateMessageWindow(requestWindow->framedWindowParameters, messageTextRecord);
    requestWindow->messageWindowId = windowId;
    Obj_RequestOpenById(windowId);
    requestWindow->requestState = 1;
    requestWindow->commandElapsedSteps = 0;
    requestWindow->fa8_6 = 0;
    if (requestWindow != 0) {
        requestWindow->base.dispatchSuppressed = 0;
    }
    UiObj_ShowTree(requestWindow);
}
