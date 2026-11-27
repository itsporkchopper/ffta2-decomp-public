#include "types.h"
extern struct { u32 p; u32 f4; u32 f8; } gMenuWidgetDeferredCountdownEntryCount;
void MenuWidget_SetTextContentListGate(u32 v)
{
    gMenuWidgetDeferredCountdownEntryCount.f4 = v;
}
