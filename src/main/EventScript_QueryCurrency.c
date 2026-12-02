#include "save_data.h"
extern u8 *SaveData_GetUnitRosterBase(void);
u32 EventScript_QueryCurrency(void)
{
    return SAVE_MAIN_BLOCK_FROM_ROSTER(SaveData_GetUnitRosterBase())->gil;
}
