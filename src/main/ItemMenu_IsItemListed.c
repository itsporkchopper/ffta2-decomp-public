#include "item_data.h"
extern s32 ItemMenu_GetItemCategory(u32 itemId);
extern u32 EventScript_GetSavedEventState(void);
extern s32 ItemMenu_GetItemListingFlag(u32 n);
s32 ItemMenu_IsItemListed(u16 itemId, s32 categoryIndex)
{
    u32 savedEventState;
    u32 w;
    ShopItemEntry *itemRecord;
    if (categoryIndex != ItemMenu_GetItemCategory(itemId)) {
        return 0;
    }
    if (categoryIndex == 7) {
        savedEventState = EventScript_GetSavedEventState();
        itemRecord = SystemData_GetShopItemEntry(itemId);
        w = itemId; w += 0x55; w += 0xfe00; if (itemId == 0x19f || itemId == 0x1a0 || (u16)w <= 3) {
            return 0;
        }
        if (itemRecord->minEventState == 0 || savedEventState >= itemRecord->minEventState) {
            return 1;
        }
        return 0;
    }
    return ItemMenu_GetItemListingFlag(itemId);
}
