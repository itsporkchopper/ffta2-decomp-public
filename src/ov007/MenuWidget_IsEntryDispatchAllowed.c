#include "entry_data.h"

u32 MenuWidget_IsEntryDispatchAllowed(u32 entryId)
{
    MenuEntryDefinition *entryDefinition = SystemData_GetMenuEntryDefinition(entryId);
    if (entryDefinition == 0) {
        return 0;
    }
    if (entryDefinition->dispatchAllowed == 0) {
        return 0;
    }
    return entryDefinition->entryKind == 2;
}
