#include "entry_data.h"
#include "entry_state.h"
extern MenuWidgetSavedEntryRecord *MenuWidget_GetSavedEntryRecord(u32 entryId);
extern s32 MenuWidget_ResolveEntryDayCountdown(MenuEntryDefinition *entryDefinition, s32 flag);
extern void MenuWidget_ApplyEntryStateOneTransition(u32 entryId);
extern void MenuWidget_TransitionEntryState(u32 entryId, u32 newState, u32 sceneEntryParameters);
extern void MenuWidget_ClearTypeThreeSavedEntryRecord(u32 entryId);
void MenuWidget_ApplyEntryDayCountdown(u32 entryId, s32 flag)
{
    MenuWidgetSavedEntryRecord *savedEntryRecord = MenuWidget_GetSavedEntryRecord(entryId);
    s32 dayCountdown = MenuWidget_ResolveEntryDayCountdown(SystemData_GetMenuEntryDefinition(entryId), flag);
    savedEntryRecord->countdown = 0;
    if (dayCountdown == 0) {
        MenuWidget_ApplyEntryStateOneTransition(entryId);
        return;
    }
    if (dayCountdown == -1) {
        MenuWidget_TransitionEntryState(entryId, 0xd, 0);
        return;
    }
    if (dayCountdown == -2) {
        MenuWidget_ClearTypeThreeSavedEntryRecord(entryId);
        return;
    }
    MenuWidget_TransitionEntryState(entryId, 9, 0);
    savedEntryRecord->countdown = dayCountdown;
}
