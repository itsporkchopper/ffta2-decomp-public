#include "entry_data.h"
#include "entry_state.h"
extern MenuWidgetSavedEntryRecord *MenuWidget_GetSavedEntryRecord(u32 entryId);
extern void MenuWidget_UpdateEntryMappedFlagsAndBytes(u32 entryId, u32 mappingSelector, s32 setMapping);
extern void MenuWidget_TransitionEntryState(u32 entryId, u32 newState, u32 sceneEntryParameters);
void MenuWidget_InitializeEntryMemberEvaluationCountdown(u32 entryId, u32 dayCountdown)
{
    MenuWidgetSavedEntryRecord *savedEntryRecord = MenuWidget_GetSavedEntryRecord(entryId);
    MenuEntryDefinition *entryDefinition = SystemData_GetMenuEntryDefinition(entryId);
    MenuWidget_UpdateEntryMappedFlagsAndBytes(entryId, entryDefinition->locationNodeId, 0);
    savedEntryRecord->countdown = dayCountdown;
    MenuWidget_TransitionEntryState(entryId, 7, 0);
}
