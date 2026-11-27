#include "types.h"

extern void Msg_GetString(u32 id, u32 *a, u32 *b);
extern u32 Msg_MeasureMaxLineWidth(u32 id, u32 v);

u8 MenuWidget_CalculateMessageRequestWidth(u16 id, s32 n)
{
    u32 b, a;
    s32 i;
    u32 max;
    u32 w;
    i = max = 0;
    goto cond;
body:
    Msg_GetString(id, &b, &a);
    w = Msg_MeasureMaxLineWidth(id, a);
    if (w > max) {
        max = w;
    }
    i++;
    id++;
cond:
    if (i < n) goto body;
    max += 12; max &= 0xffff;
    if (max > 0xff) {
        max = 0xff;
    }
    return max;
}
