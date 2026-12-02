#include "save_data.h"
extern SaveMainBlock *SaveData_GetMainBlock(void);
u8 *UnitRoster_GetArray(void)
{
    return (u8 *)SaveData_GetMainBlock()->roster;
}
