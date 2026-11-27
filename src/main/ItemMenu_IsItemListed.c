#include "types.h"
typedef struct { u16 a, b, c, d; } T;
extern s32 ItemMenu_GetItemCategory(void);
extern u32 EventScript_GetSavedEventState(void);
extern T *SystemData_GetShopItemEntry(u32 id);
extern s32 ItemMenu_GetItemListingFlag(u32 id);
s32 ItemMenu_IsItemListed(u16 itemId, s32 categoryIndex)
{
    u32 v;
    u32 w;
    T *itemRecord;
    if (categoryIndex != ItemMenu_GetItemCategory()) {
        return 0;
    }
    if (categoryIndex == 7) {
        v = EventScript_GetSavedEventState();
        itemRecord = SystemData_GetShopItemEntry(itemId);
        w = itemId; w += 0x55; w += 0xfe00; if (itemId == 0x19f || itemId == 0x1a0 || (u16)w <= 3) {
            return 0;
        }
        if (itemRecord->d == 0 || v >= itemRecord->d) {
            return 1;
        }
        return 0;
    }
    return ItemMenu_GetItemListingFlag(itemId);
}
