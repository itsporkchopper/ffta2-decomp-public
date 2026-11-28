#include "types.h"
extern struct { u32 p; u32 f4; u32 f8; } gMenuWidgetDeferredCountdownEntryCount;
void MenuWidget_SetMessageImageListBuiltFlag(u32 messageImageListBuiltFlag)
{
    gMenuWidgetDeferredCountdownEntryCount.f8 = messageImageListBuiltFlag;
}
