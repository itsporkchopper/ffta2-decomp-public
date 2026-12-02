#include "types.h"
extern s32 MenuWidget_CollectFilteredEntryIds(u32 flags, u32 list, u32 limit);
BOOL MenuWidget_HasEntryMatchingFilter(u32 filterFlags)
{
    return MenuWidget_CollectFilteredEntryIds(filterFlags, 0, 1) == 1;
}
