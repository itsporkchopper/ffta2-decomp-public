#include "types.h"

extern u8 *SystemData_GetMenuEntryDefinition(void);

u32 MenuWidget_IsEntryDispatchAllowed(void)
{
    u8 *entryDefinition = SystemData_GetMenuEntryDefinition();
    if (entryDefinition == 0) {
        return 0;
    }
    if (entryDefinition[0x2a] == 0) {
        return 0;
    }
    return entryDefinition[0] == 2;
}
