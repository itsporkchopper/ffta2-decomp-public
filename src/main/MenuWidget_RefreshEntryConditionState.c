#include "entry_data.h"
#include "entry_state.h"
extern MenuWidgetSavedEntryRecord *MenuWidget_GetSavedEntryRecord(u32 entryId);
extern s32 MenuWidget_HasNonzeroEntryRecordResultCode(MenuWidgetSavedEntryRecord *savedEntryRecord);
extern s32 MenuWidget_ClassifyEntryPrerequisites(u32 entryId);
extern void MenuWidget_TransitionEntryState(u32 entryId, u32 newState, u32 sceneEntryParameters);
extern s32 SaveData_GetFlag(u32 flagIndex);
extern void MenuWidget_BuildEntryGroupSummaryFromRecords(u32 entryId, void *summary);
extern void MenuWidget_ApplyEntryStateOneTransition(u32 entryId);
void MenuWidget_RefreshEntryConditionState(u32 entryId)
{
    MenuWidgetSavedEntryRecord *savedEntryRecord = MenuWidget_GetSavedEntryRecord(entryId);
    u16 groupSummary[14];
    MenuEntryDefinition *entryDefinition;
    SystemData_GetMenuEntryDefinition(entryId);
    switch (savedEntryRecord->state) {
    case 0:
        if (MenuWidget_ClassifyEntryPrerequisites(entryId) != 1) return;
        MenuWidget_ApplyEntryStateOneTransition(entryId);
        return;
    case 1:
        if (MenuWidget_HasNonzeroEntryRecordResultCode(savedEntryRecord) != 0) return;
        if (MenuWidget_ClassifyEntryPrerequisites(entryId) == 1) return;
        MenuWidget_TransitionEntryState(entryId, 0, 0);
        return;
    case 5: case 6: case 10: case 11:
        if (savedEntryRecord->resultCode != 2) return;
        MenuWidget_BuildEntryGroupSummaryFromRecords(entryId, groupSummary);
        entryDefinition = SystemData_GetMenuEntryDefinition(groupSummary[1]);
        if (entryDefinition->resultSaveFlagId == 0) return;
        if (SaveData_GetFlag(entryDefinition->resultSaveFlagId) == 0) return;
        savedEntryRecord->resultCode = 3;
        break;
    default:
        break;
    }
}
