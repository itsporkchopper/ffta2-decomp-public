#include "menu_widget_kinds.h"
extern s32 MenuWidget_BuildEntryGroupSummaryFromRecords(u32 entryId, MenuWidgetEntryGroupSummary *summaryOut);
extern void MenuWidget_ClearEntryMappingsAndApplyGroupSaveOperations(u32 entryId, s32 flag, s32 applySaveOperations);
void MenuWidget_ApplyEntryGroupStateSaveOperations(u32 entryId)
{
    MenuWidgetEntryGroupSummary groupSummary;
    s32 resultCodeNotFourToSix = 1;
    MenuWidget_BuildEntryGroupSummaryFromRecords(entryId, &groupSummary);
    if (groupSummary.flags.containsIneligibleEntry != 0) return;
    if (groupSummary.resultCode != 4 && groupSummary.resultCode != 5 && groupSummary.resultCode != 6) goto go;
    resultCodeNotFourToSix = 0;
go:
    MenuWidget_ClearEntryMappingsAndApplyGroupSaveOperations(groupSummary.representativeEntryId, resultCodeNotFourToSix, 1);
}
