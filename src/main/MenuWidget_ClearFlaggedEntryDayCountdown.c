#include "entry_state.h"
extern s32 SaveData_GetFlag(u32);
extern s32 MenuWidget_GetSavedEntryState(u32);
extern void MenuWidget_TransitionEntryState(u32, s32, s32);
extern MenuWidgetSavedEntryRecord *MenuWidget_GetSavedEntryRecord(u32);
void MenuWidget_ClearFlaggedEntryDayCountdown(u32 entryId)
{
    if (entryId >= 0x200) {
        return;
    }
    if (SaveData_GetFlag((u16)(entryId + 0x2e0)) == 0) {
        return;
    }
    if (MenuWidget_GetSavedEntryState(entryId) != 9) {
        return;
    }
    MenuWidget_TransitionEntryState(entryId, 0xd, 0);
    MenuWidget_GetSavedEntryRecord(entryId)->countdown = 0;
}
