#include "save_data.h"
extern u8 *SaveData_GetUnitRosterBase(void);
extern void BitArray_Set(void *bitArray, u32 n, u32 v);
void ItemMenu_SetItemListingFlag(u32 itemId, u32 enabled)
{
    u8 *unitRosterBase = SaveData_GetUnitRosterBase();
    if (itemId > 0x19b) itemId = 0x19b;
    BitArray_Set(SAVE_ROSTER_FIELD_ADDRESS(unitRosterBase, itemListingFlags), itemId, enabled);
}
