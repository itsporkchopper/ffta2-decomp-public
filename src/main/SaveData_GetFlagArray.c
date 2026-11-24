#include "types.h"
extern u8 *SaveData_GetMainBlock(void);
u8 *SaveData_GetFlagArray(void)
{
    return SaveData_GetMainBlock() + 0x294 + 0x2400;
}
