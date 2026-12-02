#include "types.h"
typedef struct { u16 messageId, b, c, d; } MenuWidgetTimedMessagePageCondition;
typedef struct {
    u8 pad0[0x7c];
    u8 state;
    u8 pad7d[8];
    u8 advanceReasonCode;
    u16 elapsedUpdateCount;
    u8 pageIndex;
    u8 pageCount;
    MenuWidgetTimedMessagePageCondition pageConditions[2];
    u8 pad9a[2];
    void *loadedMessageRequest;
} MenuWidgetTimedMessageHostView;
extern void UiWindow_SetLoadedRequestMessageId(void *, u32);
s32 MenuWidget_AdvanceTimedMessageHostPage(MenuWidgetTimedMessageHostView *host)
{
    if (host->state != 0) return 0;
    if (host->pageIndex == host->pageCount) return 1;
    host->pageIndex++;
    if (host->pageIndex == host->pageCount) return 1;
    if (host->loadedMessageRequest != 0) UiWindow_SetLoadedRequestMessageId(host->loadedMessageRequest, host->pageConditions[host->pageIndex].messageId);
    host->advanceReasonCode = 0;
    host->elapsedUpdateCount = 0;
    return 0;
}
