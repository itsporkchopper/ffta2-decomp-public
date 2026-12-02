#include "types.h"
extern void *MenuWidget_GetSavedEntryRecord(u32 entryId);
extern s32 MenuWidget_IsEntryRecordInStatesFiveSixEightTenToTwelveOrFourteen(void *savedEntryRecord);
s32 MenuWidget_IsEntryInStatesFiveSixEightTenToTwelveOrFourteen(u32 entryId)
{
    if (entryId >= 0x200) return 0;
    return MenuWidget_IsEntryRecordInStatesFiveSixEightTenToTwelveOrFourteen(MenuWidget_GetSavedEntryRecord(entryId));
}
