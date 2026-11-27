#include "types.h"
extern u8 *MenuWidget_GetMessageImageOrderStorage(u32 id);
s32 MenuWidget_AssignMessageImageOrderIfAbsent(u32 id)
{
    u32 i;
    u32 mx;
    u8 *p;
    i = mx = 0;
    goto cond;
body:
    {
        u32 v = *MenuWidget_GetMessageImageOrderStorage((u16)i);
        i++;
        if (v > mx) mx = v;
    }
cond:
    if ((s32)i < 0x80) goto body;
    if (mx < 0xff) mx = (u8)(mx + 1);
    p = MenuWidget_GetMessageImageOrderStorage(id);
    if (*p != 0) return 0;
    *p = mx;
    return 1;
}
