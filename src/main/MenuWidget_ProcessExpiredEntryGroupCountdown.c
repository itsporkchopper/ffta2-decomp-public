#include "entry_state.h"
#include "menu_widget_kinds.h"

#pragma opt_strength_reduction off
extern MenuWidgetSavedEntryRecord *MenuWidget_GetSavedEntryRecord(u32 entryId);
extern s32 MenuWidget_IsEntryRecordInStatesSevenEightOrTwelve(MenuWidgetSavedEntryRecord *savedEntryRecord);
extern s32 MenuWidget_BuildEntryGroupSummaryFromRecords(u32 entryId, MenuWidgetEntryGroupSummary *summary);
extern void MenuWidget_TransitionEntryState(u32 entryId, u32 newState, u32 sceneEntryParameters);
extern void MenuWidget_ApplyEntryGroupStateSaveOperations(u32 entryId);
void MenuWidget_ProcessExpiredEntryGroupCountdown(u32 entryId, s32 applySaveOperations)
{
    MenuWidgetEntryGroupSummary summary;
    u16 *memberEntryIds; s32 entryCount, k;
    MenuWidget_GetSavedEntryRecord(entryId)->mappingSelector = 0;
    MenuWidget_TransitionEntryState(entryId, 0xc, 0);
    entryCount = MenuWidget_BuildEntryGroupSummaryFromRecords(entryId, &summary);
    if (summary.flags.containsIneligibleEntry == 0) {
        k = 0;
        memberEntryIds = summary.entryIds;
        goto c;
b:
        if (MenuWidget_IsEntryRecordInStatesSevenEightOrTwelve(MenuWidget_GetSavedEntryRecord(memberEntryIds[k])) != 0) MenuWidget_TransitionEntryState(memberEntryIds[k], 8, 0);
        k++;
c:
        if (k < entryCount) goto b;
    }
    if (applySaveOperations == 0) return;
    MenuWidget_ApplyEntryGroupStateSaveOperations(entryId);
}
