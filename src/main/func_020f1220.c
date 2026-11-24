#include "types.h"
extern u8 *SaveData_GetMainBlock();
u8 *func_020f1220(void)
{
    return SaveData_GetMainBlock() + 0x3c + 0x1c00;
}
