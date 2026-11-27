#include "types.h"
extern u8 *SaveData_GetMainBlock(void);
u8 *SaveData_GetUnitRosterBase(void)
{
    return SaveData_GetMainBlock() + 0x80;
}
