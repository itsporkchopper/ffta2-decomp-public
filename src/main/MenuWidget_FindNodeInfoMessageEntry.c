#include "types.h"
extern u32 MenuWidget_FindFirstEntryMappedToValue(u32, s32);
extern s32 MenuWidget_GetSavedEntryState(u32);
u32 MenuWidget_FindNodeInfoMessageEntry(u32 x)
{
    u32 r = MenuWidget_FindFirstEntryMappedToValue(x, 1);
    if (r == 0xffff) {
        return 0xffff;
    }
    if (MenuWidget_GetSavedEntryState(r) != 3) {
        return 0xffff;
    }
    if (r != MenuWidget_FindFirstEntryMappedToValue(x, 0)) {
        r = 0xffff;
    }
    return r;
}
