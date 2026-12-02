#include "entry_data.h"

MenuTextContentRecord *SystemData_GetMenuTextContentRecord(s32 idx)
{
    MenuTextContentRecord *t = SystemData_GetTable(SYSTEM_DATA_MENU_TEXT_CONTENT);
    if (t == 0) {
        return 0;
    }
    if (idx < 0) {
        idx = 0;
    } else if (idx > 127) {
        idx = 127;
    }
    return &t[idx];
}
