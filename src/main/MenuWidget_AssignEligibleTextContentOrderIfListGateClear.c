#include "types.h"
extern struct { u32 p; u32 textContentListGate; u32 f8; } gMenuWidgetDeferredCountdownEntryCount;
extern void MenuWidget_AssignEligibleTextContentOrder(u32);
void MenuWidget_AssignEligibleTextContentOrderIfListGateClear(u32 textContentId)
{
    if (gMenuWidgetDeferredCountdownEntryCount.textContentListGate != 0) {
        return;
    }
    MenuWidget_AssignEligibleTextContentOrder(textContentId);
}
