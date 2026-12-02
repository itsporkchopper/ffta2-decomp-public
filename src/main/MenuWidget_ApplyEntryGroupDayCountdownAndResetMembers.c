#include "menu_widget_kinds.h"
#pragma opt_strength_reduction off
extern void *MenuWidget_GetSavedEntryRecord(u32 entryId);
extern s32 MenuWidget_BuildEntryGroupSummaryFromRecords(u32 entryId, MenuWidgetEntryGroupSummary *summary);
extern void MenuWidget_ApplyEntryDayCountdown(u32 entryId, s32 flag);
extern void MenuWidget_ClearEntryUnitAssignments(u32 entryId);
extern void MenuWidget_TransitionEntryState(u32 entryId, u32 newState, u32 sceneEntryParameters);
void MenuWidget_ApplyEntryGroupDayCountdownAndResetMembers(u32 entryId, s32 v)
{
    MenuWidgetEntryGroupSummary summary;
    u16 *memberEntryIds;
    s32 entryCount, k;
    MenuWidget_GetSavedEntryRecord(entryId);
    entryCount = MenuWidget_BuildEntryGroupSummaryFromRecords(entryId, &summary);
    if (entryId != summary.representativeEntryId) return;
    MenuWidget_ApplyEntryDayCountdown(entryId, v);
    k = 0;
    goto c0;
b0:
    memberEntryIds = summary.entryIds;
    MenuWidget_ClearEntryUnitAssignments(memberEntryIds[k]);
    if (entryId != memberEntryIds[k]) MenuWidget_TransitionEntryState(memberEntryIds[k], 0, 0);
    k++;
c0:
    if (k < entryCount) goto b0;
}
