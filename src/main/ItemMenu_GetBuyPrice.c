#include "item_data.h"
#include "save_data.h"
extern u8 *SaveData_GetUnitRosterBase(void);
extern BOOL ItemMenu_IsAuctionPriceAdjustmentActive(void);

u32 ItemMenu_GetBuyPrice(u32 itemId)
{
    float priceScale;
    AdjustmentRecord *pricingRecord = SystemData_GetAdjustmentRecord(SAVE_MAIN_BLOCK_FROM_ROSTER(SaveData_GetUnitRosterBase())->counterAdjustmentRecordId);
    if (pricingRecord == 0) priceScale = 1.0f;
    else priceScale = (float)(100 - pricingRecord->priceDiscountPercent) / 100.0f;
    priceScale *= (ItemMenu_IsAuctionPriceAdjustmentActive() != 0) ? 0.8f : 1.0f;
    {
        s32 inRange;
        if (itemId != 0 && itemId < 0x19c) inRange = 1; else inRange = 0;
        if (inRange != 0) {
            float price = (float)ItemData_GetRecord(itemId)->buyPrice;
            price *= priceScale;
            return (u32)price;
        }
    }
    {
        s32 inRange;
        if (itemId >= 0x19c && itemId < 0x1af) inRange = 1; else inRange = 0;
        if (inRange == 0) return 0;
        {
            float price = (float)SystemData_GetShopItemEntry(itemId)->buyPrice;
            price *= priceScale;
            return (u32)price;
        }
    }
}
