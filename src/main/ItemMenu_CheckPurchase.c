#include "save_data.h"

extern u8 *SaveData_GetUnitRosterBase(void);

u32 ItemMenu_CheckPurchase(u32 a, u32 unitPrice, u32 ownedQuantity)
{
    if (unitPrice > SAVE_MAIN_BLOCK_FROM_ROSTER(SaveData_GetUnitRosterBase())->gil) return 1;
    if (ownedQuantity >= 0x63) return 2;
    return 0;
}
