#include "types.h"

typedef struct { u8 pad[0xa]; u8 b; } A;
typedef struct { u16 pad[7]; u16 baseBuyPrice; } B;
typedef struct { u16 baseBuyPrice; } C;

extern u8 *SaveData_GetUnitRosterBase(void);
extern A *SystemData_GetAdjustmentRecord(u32 a);
extern B *ItemData_GetRecord(u32 a);
extern C *SystemData_GetShopItemEntry(u32 a);
extern BOOL ItemMenu_IsAuctionPriceAdjustmentActive(void);

u32 ItemMenu_GetBuyPrice(u32 itemId)
{
    float priceScale;
    A *pricingRecord = SystemData_GetAdjustmentRecord(*(u8 *)(SaveData_GetUnitRosterBase() + 0x2000 + 0x5e8));
    if (pricingRecord == 0) priceScale = 1.0f;
    else priceScale = (float)(100 - pricingRecord->b) / 100.0f;
    priceScale *= (ItemMenu_IsAuctionPriceAdjustmentActive() != 0) ? 0.8f : 1.0f;
    {
        s32 inRange;
        if (itemId != 0 && itemId < 0x19c) inRange = 1; else inRange = 0;
        if (inRange != 0) {
            float price = (float)ItemData_GetRecord(itemId)->baseBuyPrice;
            price *= priceScale;
            return (u32)price;
        }
    }
    {
        s32 inRange;
        if (itemId >= 0x19c && itemId < 0x1af) inRange = 1; else inRange = 0;
        if (inRange == 0) return 0;
        {
            float price = (float)SystemData_GetShopItemEntry(itemId)->baseBuyPrice;
            price *= priceScale;
            return (u32)price;
        }
    }
}
