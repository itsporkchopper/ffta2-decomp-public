#include "types.h"
extern struct { u32 p; u32 f4; u32 f8; } gMenuWidgetDeferredCountdownEntryCount;
void MenuWidget_SetMessageImageListBuiltFlag(u32 v)
{
    gMenuWidgetDeferredCountdownEntryCount.f8 = v;
}
