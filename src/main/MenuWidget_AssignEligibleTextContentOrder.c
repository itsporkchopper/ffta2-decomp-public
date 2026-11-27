#include "types.h"
extern s32 MenuWidget_GetTextContentState(u32 id);
extern u8 *MenuWidget_GetTextContentOrderStorage(u32 id);
void MenuWidget_AssignEligibleTextContentOrder(u32 id)
{
    u32 i;
    u32 mx;
    switch (MenuWidget_GetTextContentState(id)) {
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
        u32 v = *MenuWidget_GetTextContentOrderStorage((u16)i);
        i++;
        if (v > mx) mx = v;
    }
cond:
    if ((s32)i < 0x80) goto body;
    if (mx < 0xff) mx = (u8)(mx + 1);
    *MenuWidget_GetTextContentOrderStorage(id) = mx;
}
