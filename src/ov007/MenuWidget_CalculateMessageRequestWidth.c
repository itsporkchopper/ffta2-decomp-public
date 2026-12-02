#include "types.h"

extern void Msg_GetString(u32 messageId, u32 *textAddressOut, u32 *out2);
extern u32 Msg_MeasureMaxLineWidth(u32 messageId, u32 arg);

u8 MenuWidget_CalculateMessageRequestWidth(u16 messageId, s32 messageCount)
{
    u32 textAddress, a;
    s32 i;
    u32 maxWidth;
    u32 lineWidth;
    i = maxWidth = 0;
    goto cond;
body:
    Msg_GetString(messageId, &textAddress, &a);
    lineWidth = Msg_MeasureMaxLineWidth(messageId, a);
    if (lineWidth > maxWidth) {
        maxWidth = lineWidth;
    }
    i++;
    messageId++;
cond:
    if (i < messageCount) goto body;
    maxWidth += 12; maxWidth &= 0xffff;
    if (maxWidth > 0xff) {
        maxWidth = 0xff;
    }
    return maxWidth;
}
