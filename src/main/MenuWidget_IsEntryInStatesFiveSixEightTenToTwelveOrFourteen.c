#include "types.h"
extern void *MenuWidget_GetSavedEntryRecord(u32 id);
extern s32 MenuWidget_IsEntryRecordInStatesFiveSixEightTenToTwelveOrFourteen(void *r);
s32 MenuWidget_IsEntryInStatesFiveSixEightTenToTwelveOrFourteen(u32 id)
{
    if (id >= 0x200) return 0;
    return MenuWidget_IsEntryRecordInStatesFiveSixEightTenToTwelveOrFourteen(MenuWidget_GetSavedEntryRecord(id));
}
