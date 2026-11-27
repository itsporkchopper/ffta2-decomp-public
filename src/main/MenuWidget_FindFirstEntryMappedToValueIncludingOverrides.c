#include "types.h"
extern s32 MenuWidget_FindFirstEntryMappedToValue(u32, s32);
s32 MenuWidget_FindFirstEntryMappedToValueIncludingOverrides(u32 x)
{
    return MenuWidget_FindFirstEntryMappedToValue(x, 1);
}
