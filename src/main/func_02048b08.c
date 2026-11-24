#include "types.h"
extern u8 *ItemData_GetRecord();
BOOL func_02048b08(void)
{
    return ItemData_GetRecord()[0x12] == 0x44;
}
