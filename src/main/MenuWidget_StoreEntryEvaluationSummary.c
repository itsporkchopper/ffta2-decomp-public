#include "types.h"
#include "entry_state.h"
extern MenuWidgetSavedEntryRecord *MenuWidget_GetSavedEntryRecord(u32 entryId);
extern s32 MenuWidget_IsEntryRecordInStatesSevenEightOrTwelve(MenuWidgetSavedEntryRecord *savedEntryRecord);
extern void MI_CpuCopy8(void *destination, void *sourceAddress, u32 byteCount);
void MenuWidget_StoreEntryEvaluationSummary(u32 entryId, u8 *source, u8 resultCode)
{
    MenuWidgetSavedEntryRecord *savedEntryRecord = MenuWidget_GetSavedEntryRecord(entryId);
    if (MenuWidget_IsEntryRecordInStatesSevenEightOrTwelve(savedEntryRecord) == 0) return;
    MI_CpuCopy8(source, &savedEntryRecord->evaluationSummary, 1);
    if (resultCode == 0) return;
    savedEntryRecord->resultCode = resultCode;
}
