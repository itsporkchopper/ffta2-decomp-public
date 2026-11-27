#include "types.h"
extern u8 *SystemData_GetMenuMessageImageRecord(u32);
BOOL func_020f6028(u32 x)
{
    if (x >= 0x80) {
        return 0;
    }
    return SystemData_GetMenuMessageImageRecord(x)[4] == 4;
}
