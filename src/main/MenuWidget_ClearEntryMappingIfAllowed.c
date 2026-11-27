#include "types.h"
extern u8 *MenuWidget_GetSavedEntryRecord();
extern s32 MenuWidget_IsEntryRecordInStatesSevenEightOrTwelve();
extern void MenuWidget_UpdateEntryMappedFlagsAndBytes(u32, u32, s32);
void MenuWidget_ClearEntryMappingIfAllowed(u32 a)
{
    u8 *p = MenuWidget_GetSavedEntryRecord();
    if (MenuWidget_IsEntryRecordInStatesSevenEightOrTwelve() != 0) {
        return;
    }
    MenuWidget_UpdateEntryMappedFlagsAndBytes(a, p[3], 0);
}
