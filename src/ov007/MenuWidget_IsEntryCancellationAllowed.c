#include "entry_data.h"

extern u8 gMenuWidgetResourceSource[];

u32 MenuWidget_IsEntryCancellationAllowed(u32 entryId, u32 checkGlobalGate)
{
    MenuEntryDefinition *entryDefinition;
    if (checkGlobalGate != 0 && gMenuWidgetResourceSource[0] != 0) {
        return 0;
    }
    entryDefinition = SystemData_GetMenuEntryDefinition(entryId);
    if (entryDefinition == 0) {
        return 0;
    }
    return entryDefinition->entryKind != 1;
}
