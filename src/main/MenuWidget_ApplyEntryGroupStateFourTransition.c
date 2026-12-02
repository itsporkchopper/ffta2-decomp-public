#include "entry_data.h"
#include "entry_state.h"
#include "menu_widget_kinds.h"
#pragma opt_strength_reduction off
extern MenuWidgetSavedEntryRecord *MenuWidget_GetSavedEntryRecord(u32 entryId);
extern s32 MenuWidget_IsEntryStateFour(MenuWidgetSavedEntryRecord *savedEntryRecord);
extern s32 MenuWidget_IsEntryRecordInStatesFiveSixEightTenToTwelveOrFourteen(MenuWidgetSavedEntryRecord *savedEntryRecord);
extern s32 MenuWidget_BuildEntryGroupSummaryFromRecords(u32 entryId, MenuWidgetEntryGroupSummary *summaryOut);
extern void MenuWidget_UpdateEntryMappedFlagsAndBytes(u32 entryId, u32 mappingSelector, s32 setMapping);
extern void MenuWidget_TransitionEntryState(u32 entryId, u32 newState, u32 sceneEntryParameters);
extern void MenuWidget_PackEntryGroupSaveOperations(u32 entryId, void *packedOperations);
extern void MenuWidget_ApplyPackedEntryGroupSaveOperations(void *packedOperations, s32 useFirstOperationPair);
extern void MenuWidget_ApplyEntryGroupDayCountdownAndResetMembers(u32 entryId, s32 v);
void MenuWidget_ApplyEntryGroupStateFourTransition(u32 entryId)
{
    MenuWidgetEntryGroupSummary groupSummary;
    u8 packedOperations[0x24];
    u16 *memberEntryIds;
    MenuEntryDefinition *entryDefinition;
    MenuWidgetSavedEntryRecord *savedEntryRecord;
    s32 entryCount, k;
    MenuWidget_GetSavedEntryRecord(entryId);
    entryDefinition = SystemData_GetMenuEntryDefinition(entryId);
    entryCount = MenuWidget_BuildEntryGroupSummaryFromRecords(entryId, &groupSummary);
    k = 0;
    memberEntryIds = groupSummary.entryIds;
    goto c0;
b0:
    savedEntryRecord = MenuWidget_GetSavedEntryRecord(memberEntryIds[k]);
    if (MenuWidget_IsEntryStateFour(savedEntryRecord) == 0) {
        if (MenuWidget_IsEntryRecordInStatesFiveSixEightTenToTwelveOrFourteen(savedEntryRecord) == 0) MenuWidget_UpdateEntryMappedFlagsAndBytes(memberEntryIds[k], savedEntryRecord->mappingSelector, 0);
        MenuWidget_TransitionEntryState(memberEntryIds[k], 4, 0);
        savedEntryRecord->resultCode = 4;
        if (groupSummary.representativeEntryId == memberEntryIds[k]) {
            MenuWidget_PackEntryGroupSaveOperations(groupSummary.representativeEntryId, packedOperations);
            MenuWidget_ApplyPackedEntryGroupSaveOperations(packedOperations, 0);
        }
    }
    k++;
c0:
    if (k < entryCount) goto b0;
    if (entryDefinition->entryKind != 3) return;
    MenuWidget_ApplyEntryGroupDayCountdownAndResetMembers(entryId, 0);
}
