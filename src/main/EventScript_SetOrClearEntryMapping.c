#include "types.h"

extern void MenuWidget_ClearEntryMappingIfAllowed(u32 entryId);
extern void MenuWidget_SetEntryMappingIfAllowed(u32 entryId, u32 mappingSelector);

void EventScript_SetOrClearEntryMapping(s32 entryId, s32 mappingSelector)
{
    if (entryId == 0) return;
    if (mappingSelector == 0xff) {
        MenuWidget_ClearEntryMappingIfAllowed(entryId);
    } else {
        MenuWidget_SetEntryMappingIfAllowed(entryId, mappingSelector);
    }
}
