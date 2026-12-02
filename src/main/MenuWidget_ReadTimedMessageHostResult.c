#include "types.h"
typedef struct {
    u8 pad0[0x7c];
    u8 state;
    u8 pad7d[8];
    u8 advanceReasonCode;
} MenuWidgetTimedMessageHostView;
extern u32 MenuWidget_GetTimedMessageHostResultCode(MenuWidgetTimedMessageHostView *);
s32 MenuWidget_ReadTimedMessageHostResult(MenuWidgetTimedMessageHostView *host, u8 *resultOut)
{
    if (host->state != 0) return 0;
    if (host->advanceReasonCode != 0) {
        if (resultOut != 0) {
            resultOut[0] = host->advanceReasonCode;
            resultOut[1] = MenuWidget_GetTimedMessageHostResultCode(host);
        }
        return 1;
    }
    return 0;
}
