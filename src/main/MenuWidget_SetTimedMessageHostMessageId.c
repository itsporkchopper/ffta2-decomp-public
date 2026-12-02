#include "types.h"
typedef struct { u16 a, b, c, d; } MenuWidgetTimedMessagePageCondition;
typedef struct {
    u8 pad0[0x7c];
    u8 state;
    u8 pad7d[0xb];
    u8 pageIndex;
    u8 pageCount;
    MenuWidgetTimedMessagePageCondition pageConditions[2];
    u8 pad9a[2];
    void *loadedMessageRequest;
} MenuWidgetTimedMessageHostView;
extern void UiWindow_SetLoadedRequestMessageId(void *, u32);
void MenuWidget_SetTimedMessageHostMessageId(MenuWidgetTimedMessageHostView *host, u16 messageId)
{
    u16 *pageMessageId;
    if (host == 0) return;
    if (host->state != 0) return;
    if (host->loadedMessageRequest == 0) return;
    pageMessageId = (u16 *)((u8 *)((MenuWidgetTimedMessagePageCondition *)host + host->pageIndex) + 0x8a);
    if (messageId == *pageMessageId) return;
    *pageMessageId = messageId;
    UiWindow_SetLoadedRequestMessageId(host->loadedMessageRequest, messageId);
}
