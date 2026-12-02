#include "types.h"

#pragma opt_lifetimes off

extern void Msg_GetString(u32, s32 *, s32 *);
extern u32 Msg_MeasureMaxLineWidth(u32, s32);

u8 UiWindow_CalculateConsecutiveMessageWidth(u16 firstMessageId, s32 messageCount)
{
    s32 i;
    u32 maxLineWidth;
    s32 a, b;
    u32 lineWidth;

    i = maxLineWidth = 0;
    goto cond;
body:
    Msg_GetString(firstMessageId, &a, &b);
    lineWidth = Msg_MeasureMaxLineWidth(firstMessageId, b);
    if (lineWidth > maxLineWidth) maxLineWidth = lineWidth;
    i++;
    firstMessageId = firstMessageId + 1;
cond:
    if (i < messageCount) goto body;
    maxLineWidth = (u16)(maxLineWidth + 12);
    if (maxLineWidth > 0xff) maxLineWidth = 0xff;
    return maxLineWidth;
}
