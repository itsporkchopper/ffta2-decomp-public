#include "entry_data.h"
#include "entry_state.h"
#include "menu_widget_kinds.h"
#pragma opt_strength_reduction off
#pragma opt_loop_invariants off
extern MenuWidgetSavedEntryRecord *MenuWidget_GetSavedEntryRecord(u32 entryId);
extern void SaveData_SetFlag(u32 flagIndex, u32 flagValue);
extern s32 MenuWidget_BuildEntryGroupSummaryFromRecords(u32 entryId, MenuWidgetEntryGroupSummary *summary);
extern void MenuWidget_InitializeEntryGroupMemberDayCountdown(u32 entryId, u32 countdownDays, s32 mapLocationNode);
void MenuWidget_StartEntryGroupDayCountdown(u32 entryId, s32 skipStateCheck)
{
    MenuWidgetEntryGroupSummary summary;
    MenuWidgetSavedEntryRecord *savedEntryRecord; MenuEntryDefinition *entryDefinition; s32 entryCount, k;
    savedEntryRecord = MenuWidget_GetSavedEntryRecord(entryId);
    entryDefinition = SystemData_GetMenuEntryDefinition(entryId);
    if (savedEntryRecord->state == 3) return;
    if (skipStateCheck == 0) {
        if (savedEntryRecord->state != 1 && savedEntryRecord->state != 2) return;
    }
    if (entryDefinition->entryKind == 5) return;
    if (entryDefinition->resultSaveFlagId != 0) SaveData_SetFlag(entryDefinition->resultSaveFlagId, 0);
    entryCount = MenuWidget_BuildEntryGroupSummaryFromRecords(entryId, &summary);
    k = 0;
    goto c0;
b0:
    {
        s32 mapLocationNode = 1;
        if (summary.flags.additionalFlag != 0) {
            if (summary.representativeEntryId != summary.entryIds[k]) mapLocationNode = 0;
        }
        MenuWidget_InitializeEntryGroupMemberDayCountdown(summary.entryIds[k], entryDefinition->durationDays, mapLocationNode);
        k++;
    }
c0:
    if (k < entryCount) goto b0;
}
