#include "types.h"
typedef struct {
    u8 pad[0x80];
    u8 requestKind;
    u8 pad2[0xa3 - 0x81];
    u8 requestLifecycleState;
    u8 pad3[0xac - 0xa4];
    u16 messageId;
    u8 pad4[0xdc - 0xae];
    s32 messageWindowId;
} UiMessageRequestWindowView;
extern void Obj_ClearWindowTextById(s32 objectId);
extern void Msg_CopyRecord(u32 messageId, void *buf);
extern void Obj_SetWindowTextById(s32 objectId, void *buf);
void UiWindow_SetRequestMessageId(UiMessageRequestWindowView *requestAddress, u32 newMessageId)
{
    u8 messageRecord[16];
    if (requestAddress == 0) {
        return;
    }
    if (requestAddress->requestKind != 0x82) {
        return;
    }
    if (requestAddress->requestLifecycleState != 0 && requestAddress->messageWindowId != -1) {
        if (requestAddress->messageId != 0xffff) {
            Obj_ClearWindowTextById(requestAddress->messageWindowId);
        }
        if (newMessageId != 0xffff) {
            Msg_CopyRecord(newMessageId, messageRecord);
            Obj_SetWindowTextById(requestAddress->messageWindowId, messageRecord);
        }
    }
    requestAddress->messageId = newMessageId;
}
