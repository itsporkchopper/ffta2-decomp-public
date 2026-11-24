#include "types.h"
extern u8 *SaveData_GetMainBlock(void);
u8 *func_020f4960(u32 i)
{
    if (i >= 0x80) return 0;
    return SaveData_GetMainBlock() + 0x290 + 0x3000 + i;
}
