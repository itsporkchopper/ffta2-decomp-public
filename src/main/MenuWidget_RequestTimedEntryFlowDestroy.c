#include "types.h"
extern u8 *gMenuWidgetTimedEntryFlowState;
extern void UiObj_RequestDestroy(u8 *);
void MenuWidget_RequestTimedEntryFlowDestroy(void)
{
    if (gMenuWidgetTimedEntryFlowState == 0) return;
    UiObj_RequestDestroy(gMenuWidgetTimedEntryFlowState);
}
