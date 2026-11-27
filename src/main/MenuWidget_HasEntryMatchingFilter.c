#include "types.h"
extern s32 MenuWidget_CollectFilteredEntryIds(u32 a, u32 b, u32 c);
BOOL MenuWidget_HasEntryMatchingFilter(u32 a)
{
    return MenuWidget_CollectFilteredEntryIds(a, 0, 1) == 1;
}
