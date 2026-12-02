#include "types.h"
extern void *MenuWidget_GetSavedEntryRecord(u32 entryId);
extern s32 MenuWidget_IsEntryRecordInStatesSevenEightOrTwelve(void *savedEntryRecord);
s32 MenuWidget_IsEntryInStatesSevenEightOrTwelve(u32 entryId)
{
    if (entryId >= 0x200) return 0;
    return MenuWidget_IsEntryRecordInStatesSevenEightOrTwelve(MenuWidget_GetSavedEntryRecord(entryId));
}
