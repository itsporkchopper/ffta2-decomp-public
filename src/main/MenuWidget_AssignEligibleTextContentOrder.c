#include "types.h"
extern s32 MenuWidget_GetTextContentState(u32 textContentId);
extern u8 *MenuWidget_GetTextContentOrderStorage(u32 textContentId);
void MenuWidget_AssignEligibleTextContentOrder(u32 textContentId)
{
    u32 i;
    u32 mx;
    switch (MenuWidget_GetTextContentState(textContentId)) {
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
        u32 order = *MenuWidget_GetTextContentOrderStorage((u16)i);
        i++;
        if (order > mx) mx = order;
    }
cond:
    if ((s32)i < 0x80) goto body;
    if (mx < 0xff) mx = (u8)(mx + 1);
    *MenuWidget_GetTextContentOrderStorage(textContentId) = mx;
}
