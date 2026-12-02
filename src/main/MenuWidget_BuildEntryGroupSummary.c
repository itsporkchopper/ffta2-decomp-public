#include "types.h"
extern s32 MenuWidget_BuildEntryGroupSummaryFromRecords(u16 entryId, void *summaryOut);
s32 MenuWidget_BuildEntryGroupSummary(u16 entryId, void *o)
{
    return MenuWidget_BuildEntryGroupSummaryFromRecords(entryId, o);
}
