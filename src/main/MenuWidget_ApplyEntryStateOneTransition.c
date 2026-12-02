#include "entry_data.h"
extern void MenuWidget_TransitionEntryState(u32 entryId, u32 newState, u32 sceneEntryParameters);
extern void MenuWidget_StartEntryGroupDayCountdown(u32 entryId, s32 skipStateCheck);
void MenuWidget_ApplyEntryStateOneTransition(u32 entryId)
{
    MenuEntryDefinition *entryDefinition = SystemData_GetMenuEntryDefinition(entryId);
    MenuWidget_TransitionEntryState(entryId, 1, 0);
    if (entryDefinition->entryKind != 3) return;
    MenuWidget_StartEntryGroupDayCountdown(entryId, 0);
}
