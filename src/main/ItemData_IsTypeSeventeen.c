#include "types.h"
extern u16 *ItemData_GetRecord();
BOOL ItemData_IsTypeSeventeen(void)
{
    return *ItemData_GetRecord() == 0x11;
}
