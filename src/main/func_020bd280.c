#include "types.h"
extern u8 *SaveData_GetMainBlock(void);
u8 *func_020bd280(void)
{
    return SaveData_GetMainBlock() + 0x80;
}
