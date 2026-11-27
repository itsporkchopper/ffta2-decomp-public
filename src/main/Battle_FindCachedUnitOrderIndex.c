#include "types.h"

#pragma opt_strength_reduction off

extern s32 abs(s32 v);
extern u8 *Battle_GetContext(void);

s32 Battle_FindCachedUnitOrderIndex(s32 id, s32 start)
{
    s32 i, t;
    if (start < 0) i = 0;
    else i = start;
    goto cond;
body:
    t = *(s32 *)(Battle_GetContext() + i * 4 + 0xc380);
    if (t == id) {
        if (start < 0) i += abs(start);
        return i;
    }
    i++;
cond:
    if (i < 0x18) goto body;
    return -1;
}
