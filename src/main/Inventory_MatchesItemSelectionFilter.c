#include "item_data.h"
s32 Inventory_MatchesItemSelectionFilter(u32 itemId, u32 selectionFilter)
{
    ItemDataRecord *itemData = ItemData_GetRecord(itemId);
    s32 matches = 1;
    switch (selectionFilter - 0x81) {
    case 0: matches = itemData->flags.bits.flag07; break;
    case 1: matches = itemData->flags.bits.flag08; break;
    case 2: matches = itemData->flags.bits.flag09; break;
    case 3: matches = itemData->flags.bits.flag10; break;
    case 4: matches = itemData->flags.bits.flag11 + itemData->flags.bits.flag07; break;
    case 5: matches = itemData->flags.bits.flag12; break;
    }
    return matches != 0;
}
