#include "menu_widget_timed_message_preset.h"
typedef struct {
    u8 pad0[0x7c];
    u8 state;
    u8 pad7d[3];
    s32 readyToAdvance : 1;
    u8 pad84[0x0];
    u8 presetIndex;
    u8 pad85[3];
    u8 pageIndex;
} MenuWidgetTimedMessageHostView;
u32 MenuWidget_GetTimedMessageHostResultCode(MenuWidgetTimedMessageHostView *host)
{
    if (host == 0) return 0xc;
    if (host->state != 0) return 0xc;
    if (!host->readyToAdvance) return 0xc;
    if (host->pageIndex >= 2) return 0xc;
    return gMenuWidgetTimedMessageResultCodes[host->pageIndex][host->presetIndex];
}
