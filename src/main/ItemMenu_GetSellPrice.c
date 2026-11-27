#include "types.h"

typedef struct { u16 f0; u16 f2; u16 pad[6]; u16 baseSellPrice; } E;
typedef struct { u16 f0; u16 baseSellPrice; } R;
extern E *ItemData_GetRecord(u32);
extern R *SystemData_GetShopItemEntry(u32);
extern R *SystemData_GetExtendedItemRecord(u32);
extern s32 ItemMenu_IsAuctionPriceAdjustmentActive(u32);
#pragma opt_lifetimes off

u32 ItemMenu_GetSellPrice(u32 itemId)
{
    float priceScale;
    float price;
    s32 inRange;
    if (ItemMenu_IsAuctionPriceAdjustmentActive(itemId) != 0) priceScale = 1.2f; else priceScale = 1.0f;
    if (itemId != 0 && itemId < 0x19c) inRange = 1; else inRange = 0;
    if (inRange != 0) {
        price = (float)ItemData_GetRecord(itemId)->baseSellPrice;
        price *= priceScale;
        return (u32)price;
    }
    if (itemId >= 0x19c && itemId < 0x1af) inRange = 1; else inRange = 0;
    if (inRange != 0) {
        price = (float)SystemData_GetShopItemEntry(itemId)->baseSellPrice;
        price *= priceScale;
        return (u32)price;
    }
    if (itemId >= 0x1af && itemId < 0x1af + 0xcc) inRange = 1; else inRange = 0;
    if (inRange == 0) return 0;
    price = (float)SystemData_GetExtendedItemRecord(itemId)->baseSellPrice;
    price *= priceScale;
    return (u32)price;
}
