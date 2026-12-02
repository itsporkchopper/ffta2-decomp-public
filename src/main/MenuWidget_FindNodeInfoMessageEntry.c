#include "types.h"
extern u32 MenuWidget_FindFirstEntryMappedToValue(u32, s32);
extern s32 MenuWidget_GetSavedEntryState(u32);
u32 MenuWidget_FindNodeInfoMessageEntry(u32 locationNodeId)
{
    u32 entryId = MenuWidget_FindFirstEntryMappedToValue(locationNodeId, 1);
    if (entryId == 0xffff) {
        return 0xffff;
    }
    if (MenuWidget_GetSavedEntryState(entryId) != 3) {
        return 0xffff;
    }
    if (entryId != MenuWidget_FindFirstEntryMappedToValue(locationNodeId, 0)) {
        entryId = 0xffff;
    }
    return entryId;
}
