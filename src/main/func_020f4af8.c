#include "types.h"
extern s32 func_020f49fc(u32 id);
extern u8 *func_020f4960(u32 id);
void func_020f4af8(u32 id)
{
    u32 i;
    u32 mx;
    switch (func_020f49fc(id)) {
    case 0:
    case 1:
    case 3:
        return;
    case 2:
    default:
        break;
    }
    i = mx = 0;
    goto cond;
body:
    {
        u32 v = *func_020f4960((u16)i);
        i++;
        if (v > mx) mx = v;
    }
cond:
    if ((s32)i < 0x80) goto body;
    if (mx < 0xff) mx = (u8)(mx + 1);
    *func_020f4960(id) = mx;
}
