#include "types.h"

#pragma opt_lifetimes off

extern void Msg_GetString(u32, s32 *, s32 *);
extern u32 Msg_MeasureMaxLineWidth(u32, s32);

u8 UiWindow_CalculateConsecutiveMessageWidth(u16 id, s32 n)
{
    s32 i;
    u32 mx;
    s32 a, b;
    u32 v;

    i = mx = 0;
    goto cond;
body:
    Msg_GetString(id, &a, &b);
    v = Msg_MeasureMaxLineWidth(id, b);
    if (v > mx) mx = v;
    i++;
    id = id + 1;
cond:
    if (i < n) goto body;
    mx = (u16)(mx + 12);
    if (mx > 0xff) mx = 0xff;
    return mx;
}
