#include "types.h"
extern u16 *ItemData_GetRecord();
BOOL func_02048b50(void)
{
    return *ItemData_GetRecord() == 0x18;
}
