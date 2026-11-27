#include "types.h"

extern u8 *SystemData_GetMenuEntryDefinition(void);

u32 MenuWidget_IsEntryDispatchAllowed(void)
{
    u8 *p = SystemData_GetMenuEntryDefinition();
    if (p == 0) {
        return 0;
    }
    if (p[0x2a] == 0) {
        return 0;
    }
    return p[0] == 2;
}
