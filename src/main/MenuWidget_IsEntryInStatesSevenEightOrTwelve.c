#include "types.h"
extern void *MenuWidget_GetSavedEntryRecord(u32 id);
extern s32 MenuWidget_IsEntryRecordInStatesSevenEightOrTwelve(void *r);
s32 MenuWidget_IsEntryInStatesSevenEightOrTwelve(u32 id)
{
    if (id >= 0x200) return 0;
    return MenuWidget_IsEntryRecordInStatesSevenEightOrTwelve(MenuWidget_GetSavedEntryRecord(id));
}
