#include "entry_data.h"
#include "entry_state.h"
extern MenuWidgetSavedEntryRecord *MenuWidget_GetSavedEntryRecord(u32 entryId);
extern void MenuWidget_TransitionEntryState(u32 entryId, u32 newState, u32 sceneEntryParameters);
void MenuWidget_StartEntryCountdown(u32 entryId)
{
    MenuWidgetSavedEntryRecord *savedEntryRecord = MenuWidget_GetSavedEntryRecord(entryId);
    MenuEntryDefinition *entryDefinition = SystemData_GetMenuEntryDefinition(entryId);
    if (savedEntryRecord->state != 1) return;
    MenuWidget_TransitionEntryState(entryId, 2, 0);
    savedEntryRecord->resultCode = 1;
    savedEntryRecord->countdown = entryDefinition->countdownStart;
}
