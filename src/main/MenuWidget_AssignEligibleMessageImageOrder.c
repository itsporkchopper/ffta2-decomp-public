#include "types.h"
extern struct { u32 p; u32 f4; u32 f8; } gMenuWidgetDeferredCountdownEntryCount;
extern s32 MenuWidget_GetMessageImageState();
extern void MenuWidget_AssignMessageImageOrderIfAbsent(u32);
void MenuWidget_AssignEligibleMessageImageOrder(u32 x)
{
    switch (MenuWidget_GetMessageImageState()) {
    default:
        return;
    case 2:
        break;
    }
    if (gMenuWidgetDeferredCountdownEntryCount.f8 != 0) {
        return;
    }
    MenuWidget_AssignMessageImageOrderIfAbsent(x);
}
