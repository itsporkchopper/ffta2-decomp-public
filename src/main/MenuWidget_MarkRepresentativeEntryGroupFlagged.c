#pragma opt_propagation off
#include "menu_widget_kinds.h"
extern s32 MenuWidget_BuildEntryGroupSummaryFromRecords(u32 entryId, MenuWidgetEntryGroupSummary *summary);
extern s32 SaveData_GetFlag(u32 flagIndex);
extern void SaveData_SetFlag(u32 flagIndex, u32 flagValue);
s32 MenuWidget_MarkRepresentativeEntryGroupFlagged(u32 entryId)
{
    MenuWidgetEntryGroupSummary summary;
    s32 entryCount;
    s32 i;
    s32 entryFlagWasClear;
    u32 one;
    u16 *entryIds;
    entryFlagWasClear = 0;
    entryCount = MenuWidget_BuildEntryGroupSummaryFromRecords(entryId, &summary);
    if (SaveData_GetFlag((u16)(entryId + 0x2e0)) == 0) entryFlagWasClear = 1;
    if (entryId != summary.representativeEntryId) return 0;
    i = 0;
    entryIds = summary.entryIds;
    one = 1;
    goto cond;
body:
    SaveData_SetFlag((u16)(entryIds[i] + 0x2e0), one);
    i++;
cond:
    if (i < entryCount) goto body;
    return entryFlagWasClear;
}
