#include "types.h"
extern struct { u32 p; u32 f4; u32 messageImageListBuiltFlag; } gMenuWidgetDeferredCountdownEntryCount;
extern s32 MenuWidget_GetMessageImageState(u32 messageImageId);
extern void MenuWidget_AssignMessageImageOrderIfAbsent(u32);
void MenuWidget_AssignEligibleMessageImageOrder(u32 messageImageId)
{
    switch (MenuWidget_GetMessageImageState(messageImageId)) {
    default:
        return;
    case 2:
        break;
    }
    if (gMenuWidgetDeferredCountdownEntryCount.messageImageListBuiltFlag != 0) {
        return;
    }
    MenuWidget_AssignMessageImageOrderIfAbsent(messageImageId);
}
