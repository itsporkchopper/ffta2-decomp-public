#include "types.h"
extern void MenuWidget_BuildEntryGroupSummaryFromRecords(u32 entryId, void *summaryOut);
u32 MenuWidget_GetEntryGroupRepresentativeId(u32 entryId)
{
    u16 groupSummary[14];
    MenuWidget_BuildEntryGroupSummaryFromRecords(entryId, groupSummary);
    return groupSummary[1];
}
