#include "types.h"

extern u8 gMenuWidgetResourceSource[];
extern u8 *SystemData_GetMenuEntryDefinition(u32 entryId);

u32 MenuWidget_IsEntryCancellationAllowed(u32 entryId, u32 checkGlobalGate)
{
    u8 *entryDefinition;
    if (checkGlobalGate != 0 && gMenuWidgetResourceSource[0] != 0) {
        return 0;
    }
    entryDefinition = SystemData_GetMenuEntryDefinition(entryId);
    if (entryDefinition == 0) {
        return 0;
    }
    return entryDefinition[0] != 1;
}
