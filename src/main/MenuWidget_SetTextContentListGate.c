#include "types.h"
extern struct { u32 p; u32 f4; u32 f8; } gMenuWidgetDeferredCountdownEntryCount;
void MenuWidget_SetTextContentListGate(u32 textContentListGate)
{
    gMenuWidgetDeferredCountdownEntryCount.f4 = textContentListGate;
}
