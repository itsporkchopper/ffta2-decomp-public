#include "types.h"
extern u8 *SaveData_GetMainBlock(void);
u8 *func_020d0be4(void)
{
    return SaveData_GetMainBlock() + 0x294 + 0x2400;
}
