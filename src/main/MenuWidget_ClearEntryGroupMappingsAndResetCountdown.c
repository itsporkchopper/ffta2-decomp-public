#include "entry_data.h"
#include "menu_widget_kinds.h"
#pragma opt_strength_reduction off
extern void *MenuWidget_GetSavedEntryRecord(u32 entryId);
extern s32 MenuWidget_IsEntryRecordInStatesThreeToEightOrTenToTwelve(void *savedEntryRecord);
extern s32 MenuWidget_BuildEntryGroupSummaryFromRecords(u32 entryId, MenuWidgetEntryGroupSummary *summary);
extern void MenuWidget_ClearEntryMappingsAndApplyGroupSaveOperations(u32 entryId, s32 flag, s32 applySaveOperations);
extern void MenuWidget_ApplyEntryGroupDayCountdownAndResetMembers(u32 entryId, s32 v);
void MenuWidget_ClearEntryGroupMappingsAndResetCountdown(u32 entryId)
{
    MenuWidgetEntryGroupSummary summary;
    u16 *memberEntryIds;
    s32 k;
    void *savedEntryRecord;
    MenuEntryDefinition *entryDefinition;
    savedEntryRecord = MenuWidget_GetSavedEntryRecord(entryId);
    entryDefinition = SystemData_GetMenuEntryDefinition(entryId);
    if (MenuWidget_IsEntryRecordInStatesThreeToEightOrTenToTwelve(savedEntryRecord) == 0 || entryDefinition->entryKind == 5) return;
    MenuWidget_BuildEntryGroupSummaryFromRecords(entryId, &summary);
    k = 0;
    memberEntryIds = summary.entryIds;
    goto c0;
b0:
    MenuWidget_ClearEntryMappingsAndApplyGroupSaveOperations(memberEntryIds[k], 0, 1);
    k++;
c0:
    if (k < summary.entryCount) goto b0;
    MenuWidget_ApplyEntryGroupDayCountdownAndResetMembers(entryId, 0);
}
