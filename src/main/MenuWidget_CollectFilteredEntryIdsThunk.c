#include "types.h"
extern u32 MenuWidget_CollectFilteredEntryIds(u32 flags, u16 *list, u32 limit);
s32 MenuWidget_CollectFilteredEntryIdsThunk(u32 flags, u16 *list, u32 limit)
{
    return MenuWidget_CollectFilteredEntryIds(flags, list, limit);
}
