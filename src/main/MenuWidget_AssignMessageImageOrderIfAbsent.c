#include "types.h"
extern u8 *MenuWidget_GetMessageImageOrderStorage(u32 messageImageId);
s32 MenuWidget_AssignMessageImageOrderIfAbsent(u32 messageImageId)
{
    u32 i;
    u32 mx;
    u8 *messageImageOrderStorage;
    i = mx = 0;
    goto cond;
body:
    {
        u32 order = *MenuWidget_GetMessageImageOrderStorage((u16)i);
        i++;
        if (order > mx) mx = order;
    }
cond:
    if ((s32)i < 0x80) goto body;
    if (mx < 0xff) mx = (u8)(mx + 1);
    messageImageOrderStorage = MenuWidget_GetMessageImageOrderStorage(messageImageId);
    if (*messageImageOrderStorage != 0) return 0;
    *messageImageOrderStorage = mx;
    return 1;
}
