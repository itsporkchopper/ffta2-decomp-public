#include "types.h"
extern struct { u32 p; u32 f4; u32 messageImageListBuiltFlag; } gMenuWidgetDeferredCountdownEntryCount;
u32 MenuWidget_GetMessageImageListBuiltFlag(void)
{
    return gMenuWidgetDeferredCountdownEntryCount.messageImageListBuiltFlag;
}
