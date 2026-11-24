#include "types.h"
extern u16 *ItemData_GetRecord();
BOOL func_02048b6c(void)
{
    return *ItemData_GetRecord() == 0x11;
}
