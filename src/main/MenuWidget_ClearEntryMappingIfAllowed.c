#include "types.h"
extern u8 *func_020f21b8();
extern s32 MenuWidget_IsEntryRecordInStatesSevenEightOrTwelve();
extern void MenuWidget_UpdateEntryMappedFlagsAndBytes(u32, u32, s32);
void MenuWidget_ClearEntryMappingIfAllowed(u32 a)
{
    u8 *p = func_020f21b8();
    if (MenuWidget_IsEntryRecordInStatesSevenEightOrTwelve() != 0) {
        return;
    }
    MenuWidget_UpdateEntryMappedFlagsAndBytes(a, p[3], 0);
}
