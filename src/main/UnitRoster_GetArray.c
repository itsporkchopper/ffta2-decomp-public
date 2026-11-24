#include "types.h"
extern u8 *SaveData_GetMainBlock(void);
u8 *UnitRoster_GetArray(void)
{
    return SaveData_GetMainBlock() + 0x80;
}
