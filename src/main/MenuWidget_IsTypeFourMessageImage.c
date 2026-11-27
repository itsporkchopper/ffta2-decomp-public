#include "types.h"
extern u8 *SystemData_GetMenuMessageImageRecord(u32);
BOOL MenuWidget_IsTypeFourMessageImage(u32 x)
{
    if (x >= 0x80) {
        return 0;
    }
    return SystemData_GetMenuMessageImageRecord(x)[4] == 4;
}
