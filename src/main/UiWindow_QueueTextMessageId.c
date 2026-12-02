#include "types.h"

void UiWindow_QueueTextMessageId(u8 *requestWindow, u16 messageId)
{
    if (requestWindow == 0) return;
    if (requestWindow[0x80] == 0x80 && *(s32 *)(requestWindow + 0xf4) == -1) {
        u32 queuedMessageCount = requestWindow[0xd0];
        if (queuedMessageCount < 0x10) {
            *(u16 *)(requestWindow + 0xd2 + queuedMessageCount * 2) = messageId;
            requestWindow[0xd0] = requestWindow[0xd0] + 1;
        }
    }
}
