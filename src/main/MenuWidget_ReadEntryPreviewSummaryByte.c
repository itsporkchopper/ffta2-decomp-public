#include "entry_data.h"
#include "entry_state.h"
typedef struct { u8 indicatorCount : 3; } MenuWidgetEntryEvaluationSummary;
extern MenuWidgetSavedEntryRecord *MenuWidget_GetSavedEntryRecord(u32 entryId);
extern s32 MenuWidget_IsEntryRecordInStatesSevenEightOrTwelve(MenuWidgetSavedEntryRecord *savedEntryRecord);
extern void MI_CpuCopy8(void *src, void *dst, u32 byteCount);
void MenuWidget_ReadEntryPreviewSummaryByte(u32 entryId, MenuWidgetEntryEvaluationSummary *summaryOut)
{
    MenuWidgetSavedEntryRecord *savedEntryRecord = MenuWidget_GetSavedEntryRecord(entryId);
    if (MenuWidget_IsEntryRecordInStatesSevenEightOrTwelve(savedEntryRecord) == 0) return;
    MI_CpuCopy8(&savedEntryRecord->evaluationSummary, summaryOut, 1);
    if (SystemData_GetTable(SYSTEM_DATA_MENU_ENTRY) == 0) return;
    summaryOut->indicatorCount = SystemData_GetMenuEntryDefinition(entryId)->indicatorCount;
}
