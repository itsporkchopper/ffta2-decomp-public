#include "types.h"
extern u8 *SaveData_GetMainBlock(void);
u8 *func_020d3a48(void)
{
    return SaveData_GetMainBlock() + 0x274 + 0x2400;
}
