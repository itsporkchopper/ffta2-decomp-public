#include "types.h"
typedef struct {
    u8 pad[0x80];
    u8 requestKind;
    u8 pad2[0xa3 - 0x81];
    u8 requestState;
    u8 pad3[0xac - 0xa4];
    void *borrowedTextAddress;
    s32 borrowedTextMessageGroup;
    u16 messageId;
    u8 pad4[0xdc - 0xb6];
    s32 messageWindowId;
} LoadedMessageRequestView;
extern void Obj_ClearWindowTextById(s32 objectId);
extern void EventMessage_InitBorrowedTextRecord(void *encodedText, s32 groupNumber, void *buf);
extern void Obj_SetWindowTextById(s32 objectId, void *buf);
void UiWindow_SetLoadedRequestBorrowedText(LoadedMessageRequestView *requestWindow, void *borrowedTextAddress, s32 borrowedTextMessageGroup)
{
    u8 buf[16];
    if (requestWindow == 0) {
        return;
    }
    if (requestWindow->requestKind != 0x83) {
        return;
    }
    if (requestWindow->requestState != 0 && requestWindow->messageWindowId != -1) {
        if (!(requestWindow->borrowedTextAddress == 0 && requestWindow->messageId == 0xffff)) {
            Obj_ClearWindowTextById(requestWindow->messageWindowId);
        }
        if (borrowedTextAddress != 0) {
            EventMessage_InitBorrowedTextRecord(borrowedTextAddress, borrowedTextMessageGroup, buf);
            Obj_SetWindowTextById(requestWindow->messageWindowId, buf);
        }
    }
    requestWindow->borrowedTextAddress = borrowedTextAddress;
    requestWindow->borrowedTextMessageGroup = borrowedTextMessageGroup;
    requestWindow->messageId = 0xffff;
}
