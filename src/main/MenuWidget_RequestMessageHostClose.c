#include "types.h"
typedef struct {
    u8 pad0[0x7c];
    u8 state;
    u8 pad7d[3];
    u32 readyToAdvance : 1;
    u32 closeRequested : 1;
    s32 closing : 1;
    s32 closed : 1;
    u8 pad84[0x8];
    s32 choiceRequest;
    u8 pad90[0xc];
    s32 loadedMessageRequest;
} MenuWidgetMessageHostView;
extern void UiWindow_SetLoadedRequestMessageId(s32, s32);
extern void UiSequence_RequestAdvance(s32);
void MenuWidget_RequestMessageHostClose(MenuWidgetMessageHostView *host)
{
    if (host == 0) return;
    if (host->closing) return;
    if (host->closed) return;
    switch (host->state) {
    case 0:
        UiWindow_SetLoadedRequestMessageId(host->loadedMessageRequest, 0xffff);
        UiSequence_RequestAdvance(host->loadedMessageRequest);
        break;
    case 1:
        UiSequence_RequestAdvance(host->choiceRequest);
        break;
    case 2:
        break;
    }
    host->readyToAdvance = 0;
    host->closeRequested = 1;
    host->closing = 1;
}
