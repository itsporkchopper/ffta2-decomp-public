#include "types.h"
extern u8 *gMenuWidgetTimedEntryFlowState;
extern void MenuWidget_HandleTimedEntryFlowMessage();
extern void UiObj_Create(s32, s32, void *, s32);
void MenuWidget_CreateTimedEntryFlowIfAbsent(void)
{
    if (gMenuWidgetTimedEntryFlowState != 0) return;
    UiObj_Create(0, 0xe4, MenuWidget_HandleTimedEntryFlowMessage, 0);
}
