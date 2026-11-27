#include "types.h"
extern u8 *SaveData_GetUnitRosterBase(void);
u32 EventScript_QueryCurrency(void)
{
    return *(u32 *)(SaveData_GetUnitRosterBase() + 0x25dc);
}
