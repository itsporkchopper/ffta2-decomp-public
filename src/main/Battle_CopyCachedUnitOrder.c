#include "types.h"

#pragma opt_strength_reduction off

extern s32 abs(s32 v);
extern u8 *Battle_GetContext(void);

void Battle_CopyCachedUnitOrder(s32 *out, s32 start, s32 n)
{
    s32 i = 0;
    s32 cnt;
    if (start < 0) {
        cnt = abs(start);
        goto c0;
b0:
        out[i] = 0;
        i++;
c0:
        if (i < cnt) goto b0;
    }
    if (start < 0) start = 0;
    goto cond;
body:
    out[i] = *(s32 *)(Battle_GetContext() + start * 4 + 0xc380);
    start++;
    i++;
cond:
    if (i < n && start < 0x18) goto body;
}
