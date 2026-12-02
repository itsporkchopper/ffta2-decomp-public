#include "types.h"
extern void *MenuWidget_GetSavedEntryRecord(u32 entryId);
extern s32 MenuWidget_HasNonzeroEntryRecordResultCode(void *savedEntryRecord);
s32 MenuWidget_HasNonzeroEntryResultCode(u32 entryId)
{
    if (entryId >= 0x200) return 0;
    return MenuWidget_HasNonzeroEntryRecordResultCode(MenuWidget_GetSavedEntryRecord(entryId));
}
