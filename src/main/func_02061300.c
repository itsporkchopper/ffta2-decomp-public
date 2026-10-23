#include "types.h"

#pragma opt_strength_reduction off

extern s32 func_02011d18(s32 v);
extern u8 *func_020672ec(void);

void func_02061300(s32 *out, s32 start, s32 n)
{
    s32 i = 0;
    s32 cnt;
    if (start < 0) {
        cnt = func_02011d18(start);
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
    out[i] = *(s32 *)(func_020672ec() + start * 4 + 0xc380);
    start++;
    i++;
cond:
    if (i < n && start < 0x18) goto body;
}
