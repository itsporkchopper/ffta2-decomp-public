#include "entry_data.h"
#include "entry_state.h"
extern MenuWidgetSavedEntryRecord *MenuWidget_GetSavedEntryRecord(u32 entryId);
extern void MenuWidget_UpdateEntryMappedFlagsAndBytes(u32 entryId, u32 mappingSelector, s32 setMapping);
extern void MenuWidget_TransitionEntryState(u32 entryId, u32 newState, u32 sceneEntryParameters);
void MenuWidget_InitializeEntryGroupMemberDayCountdown(u32 entryId, u32 dayCountdown, s32 setMapping)
{
    MenuWidgetSavedEntryRecord *savedEntryRecord = MenuWidget_GetSavedEntryRecord(entryId);
    MenuEntryDefinition *entryDefinition = SystemData_GetMenuEntryDefinition(entryId);
    if (setMapping != 0) MenuWidget_UpdateEntryMappedFlagsAndBytes(entryId, entryDefinition->locationNodeId, 1);
    savedEntryRecord->countdown = dayCountdown;
    MenuWidget_TransitionEntryState(entryId, 3, 0);
    savedEntryRecord->resultCode = 1;
}
