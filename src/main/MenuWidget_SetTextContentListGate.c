#include "types.h"
extern struct { u32 p; u32 textContentListGate; u32 f8; } gMenuWidgetDeferredCountdownEntryCount;
void MenuWidget_SetTextContentListGate(u32 textContentListGate)
{
    gMenuWidgetDeferredCountdownEntryCount.textContentListGate = textContentListGate;
}
