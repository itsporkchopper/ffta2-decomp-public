#include "types.h"
extern struct { u32 p; u32 f4; u32 f8; } gMenuWidgetDeferredCountdownEntryCount;
extern void MenuWidget_AssignEligibleTextContentOrder(u32);
void MenuWidget_AssignEligibleTextContentOrderIfListGateClear(u32 x)
{
    if (gMenuWidgetDeferredCountdownEntryCount.f4 != 0) {
        return;
    }
    MenuWidget_AssignEligibleTextContentOrder(x);
}
