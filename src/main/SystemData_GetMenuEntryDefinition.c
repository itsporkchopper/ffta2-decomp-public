#include "entry_data.h"

MenuEntryDefinition *SystemData_GetMenuEntryDefinition(s32 idx)
{
    MenuEntryDefinition *t = SystemData_GetTable(SYSTEM_DATA_MENU_ENTRY);
    if (t == 0) {
        return 0;
    }
    if (idx < 0) {
        idx = 0;
    } else if (idx > 511) {
        idx = 511;
    }
    return &t[idx];
}
