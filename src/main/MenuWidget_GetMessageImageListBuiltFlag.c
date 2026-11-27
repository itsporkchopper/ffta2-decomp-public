#include "types.h"
extern struct { u32 p; u32 f4; u32 f8; } gMenuWidgetDeferredCountdownEntryCount;
u32 MenuWidget_GetMessageImageListBuiltFlag(void)
{
    return gMenuWidgetDeferredCountdownEntryCount.f8;
}
