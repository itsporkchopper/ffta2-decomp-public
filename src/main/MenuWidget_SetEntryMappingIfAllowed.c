#include "types.h"
extern void *func_020f21b8();
extern s32 MenuWidget_IsEntryRecordInStatesSevenEightOrTwelve();
extern void MenuWidget_UpdateEntryMappedFlagsAndBytes(u32, u32, s32);
void MenuWidget_SetEntryMappingIfAllowed(u32 a, u32 b)
{
    func_020f21b8();
    if (MenuWidget_IsEntryRecordInStatesSevenEightOrTwelve() != 0) {
        return;
    }
    MenuWidget_UpdateEntryMappedFlagsAndBytes(a, b, 1);
}
