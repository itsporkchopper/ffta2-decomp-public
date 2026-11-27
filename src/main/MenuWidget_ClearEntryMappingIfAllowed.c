#include "types.h"
extern u8 *func_020f21b8();
extern s32 func_020f2330();
extern void MenuWidget_UpdateEntryMappedFlagsAndBytes(u32, u32, s32);
void MenuWidget_ClearEntryMappingIfAllowed(u32 a)
{
    u8 *p = func_020f21b8();
    if (func_020f2330() != 0) {
        return;
    }
    MenuWidget_UpdateEntryMappedFlagsAndBytes(a, p[3], 0);
}
