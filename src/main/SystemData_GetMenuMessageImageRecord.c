#include "entry_data.h"

MenuMessageImageRecord *SystemData_GetMenuMessageImageRecord(s32 idx)
{
    MenuMessageImageRecord *t = SystemData_GetTable(SYSTEM_DATA_MENU_MESSAGE_IMAGE);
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
