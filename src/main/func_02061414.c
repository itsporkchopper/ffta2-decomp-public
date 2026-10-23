#include "types.h"

#pragma opt_strength_reduction off

extern s32 func_02011d18(s32 v);
extern u8 *func_020672ec(void);

s32 func_02061414(s32 id, s32 start)
{
    s32 i, t;
    if (start < 0) i = 0;
    else i = start;
    goto cond;
body:
    t = *(s32 *)(func_020672ec() + i * 4 + 0xc380);
    if (t == id) {
        if (start < 0) i += func_02011d18(start);
        return i;
    }
    i++;
cond:
    if (i < 0x18) goto body;
    return -1;
}
