#include "entry_data.h"
BOOL MenuWidget_IsTypeFourMessageImage(u32 x)
{
    if (x >= 0x80) {
        return 0;
    }
    return SystemData_GetMenuMessageImageRecord(x)->category == 4;
}
