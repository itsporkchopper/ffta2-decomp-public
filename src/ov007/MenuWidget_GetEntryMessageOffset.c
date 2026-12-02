#include "types.h"
extern u32 MenuWidget_FindEntryMessageOffset(u32 entryId);
u32 MenuWidget_GetEntryMessageOffset(u32 entryId)
{
    return MenuWidget_FindEntryMessageOffset(entryId);
}
