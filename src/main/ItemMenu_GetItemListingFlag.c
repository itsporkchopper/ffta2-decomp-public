#include "save_data.h"
extern u8 *SaveData_GetUnitRosterBase(void);
extern s32 BitArray_Test(void *p, u32 n);
s32 ItemMenu_GetItemListingFlag(u32 itemId)
{
    u8 *unitRosterBase = SaveData_GetUnitRosterBase();
    if (itemId > 0x19b) itemId = 0x19b;
    return BitArray_Test(SAVE_ROSTER_FIELD_ADDRESS(unitRosterBase, itemListingFlags), itemId);
}
