#include "types.h"
extern void *MenuWidget_GetSavedEntryRecord();
extern s32 MenuWidget_IsEntryRecordInStatesSevenEightOrTwelve();
extern void MenuWidget_UpdateEntryMappedFlagsAndBytes(u32, u32, s32);
void MenuWidget_SetEntryMappingIfAllowed(u32 a, u32 b)
{
    MenuWidget_GetSavedEntryRecord();
    if (MenuWidget_IsEntryRecordInStatesSevenEightOrTwelve() != 0) {
        return;
    }
    MenuWidget_UpdateEntryMappedFlagsAndBytes(a, b, 1);
}
