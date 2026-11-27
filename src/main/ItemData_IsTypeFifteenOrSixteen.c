#include "types.h"
extern u16 *ItemData_GetRecord();
BOOL ItemData_IsTypeFifteenOrSixteen(void)
{
    u16 v = *ItemData_GetRecord();
    s32 f = 1;
    if (v != 0xf && v != 0x10) f = 0;
    return f != 0;
}
