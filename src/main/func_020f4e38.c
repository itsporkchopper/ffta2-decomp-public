#include "types.h"
extern u8 *func_020f4b70(u32 id);
s32 func_020f4e38(u32 id)
{
    u32 i;
    u32 mx;
    u8 *p;
    i = mx = 0;
    goto cond;
body:
    {
        u32 v = *func_020f4b70((u16)i);
        i++;
        if (v > mx) mx = v;
    }
cond:
    if ((s32)i < 0x80) goto body;
    if (mx < 0xff) mx = (u8)(mx + 1);
    p = func_020f4b70(id);
    if (*p != 0) return 0;
    *p = mx;
    return 1;
}
