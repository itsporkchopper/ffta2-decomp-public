#include "item_data.h"

s32 ItemMenu_CanSellItem(u32 itemId)
{
    s32 inRange;
    if (itemId != 0 && itemId < 0x19c) inRange = 1; else inRange = 0;
    if (inRange != 0) {
        ItemDataRecord *itemRecord = ItemData_GetRecord(itemId);
        if (itemRecord != 0) {
            if (itemRecord->flags.bits.flag04 == 1) return 1;
        }
        return 0;
    }
    if (itemId >= 0x1af && itemId < 0x1af + 0xcc) inRange = 1; else inRange = 0;
    if (inRange != 0) {
        ExtendedItemRecord *extendedItemRecord = SystemData_GetExtendedItemRecord(itemId);
        if (extendedItemRecord != 0) {
            if (extendedItemRecord->sellPrice == 0) return 0;
        }
        return 1;
    }
    return 1;
}
