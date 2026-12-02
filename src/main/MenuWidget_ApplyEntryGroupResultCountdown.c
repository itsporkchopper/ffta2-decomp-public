#include "types.h"
extern void MenuWidget_GetSavedEntryRecord(u32 entryId);
extern void MenuWidget_BuildEntryGroupSummaryFromRecords(u32, void *);
extern void MenuWidget_ApplyEntryGroupDayCountdownAndResetMembers(u32, s32);
void MenuWidget_ApplyEntryGroupResultCountdown(u32 entryId)
{
    u8 groupSummary[0x1c];
    s32 hasResultCodeTwoOrThree;
    MenuWidget_GetSavedEntryRecord(entryId);
    hasResultCodeTwoOrThree = 0;
    MenuWidget_BuildEntryGroupSummaryFromRecords(entryId, groupSummary);
    if (groupSummary[0x18] != 2) {
        if (groupSummary[0x18] != 3) goto no;
    }
    hasResultCodeTwoOrThree = 1;
no:
    MenuWidget_ApplyEntryGroupDayCountdownAndResetMembers(entryId, hasResultCodeTwoOrThree);
}
