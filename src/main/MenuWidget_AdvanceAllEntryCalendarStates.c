#include "entry_data.h"
#include "save_data.h"
extern SaveMainBlock *SaveData_GetMainBlock(void);
extern void MenuWidget_UpdateEntryStateForCalendarDay(u32 entryId);
extern void MenuWidget_RefreshEntryConditionState(u32 entryId);
void MenuWidget_AdvanceAllEntryCalendarStates(void)
{
    SaveDeferredEntryState *deferredEntryState = &SaveData_GetMainBlock()->deferredEntryState;
    u32 i;
    if (SystemData_GetTable(SYSTEM_DATA_MENU_ENTRY) == 0) {
        deferredEntryState->pendingCalendarAdvanceCount++;
        return;
    }
    i = 0;
    goto c0;
b0:
    MenuWidget_UpdateEntryStateForCalendarDay((u16)i);
    i++;
c0:
    if ((s32)i < 0x200) goto b0;
    i = 0;
    goto c1;
b1:
    MenuWidget_RefreshEntryConditionState((u16)i);
    i++;
c1:
    if ((s32)i < 0x200) goto b1;
}
