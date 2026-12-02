#include "ui_object.h"

typedef struct {
    UiObj base;
    u8 p1[0x27];
    u8 requestLifecycleState;
    s32 commandElapsedSteps;
    u32 fa8_0 : 4;
    s32 fa8_4 : 1;
    u32 fa8_5 : 1;
    u32 fa8_6 : 1;
    s32 fa8_7 : 1;
    u32 fa8_r : 24;
    void *borrowedTextAddress;
    u32 borrowedTextMessageGroup;
    u16 messageId;
    u8 pb6[2];
    u8 fb8[0xc];
    u8 messageWindowParameters[0x18];
    s32 messageWindowId;
    void *fe0;
} UiLoadedMessageRequestWindowView;

extern void EventMessage_InitBorrowedTextRecord(void *encodedText, u32 groupNumber, void *recordOut);
extern void Msg_CopyRecord(u16 messageId, void *buf);
extern s32 Obj_CreateSideSlidingMessageWindow(void *inputWindowParams, void *inputMessageRecord);
extern void Obj_RequestOpenById(s32 objectId);

void UiWindow_StartLoadedMessageRequest(UiLoadedMessageRequestWindowView *requestWindow)
{
    u8 messageRecord[16];
    s32 windowId;
    if (requestWindow->borrowedTextAddress != 0) {
        EventMessage_InitBorrowedTextRecord(requestWindow->borrowedTextAddress, requestWindow->borrowedTextMessageGroup, messageRecord);
    } else {
        Msg_CopyRecord(requestWindow->messageId, messageRecord);
    }
    windowId = Obj_CreateSideSlidingMessageWindow(requestWindow->messageWindowParameters, messageRecord);
    requestWindow->messageWindowId = windowId;
    Obj_RequestOpenById(windowId);
    requestWindow->requestLifecycleState = 1;
    requestWindow->commandElapsedSteps = 0;
    requestWindow->fa8_6 = 0;
}
