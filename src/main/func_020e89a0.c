#include "types.h"
extern u32 SaveData_GetMainBlock(void);
u32 func_020e89a0(void)
{
    return SaveData_GetMainBlock() + 0x1ec + 0x2800;
}
