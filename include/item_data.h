#ifndef FFTA2_ITEM_DATA_H
#define FFTA2_ITEM_DATA_H

#include "system_data.h"

/*
 * Item records. Item ids share one space: 1-411 equipment (table 16),
 * 412-430 consumables (table 17), 431-634 loot (table 18).
 * Field evidence: docs/formats/system-data.md.
 */

/* ItemDataRecord.type. */
enum ItemEquipmentType {
    ITEM_TYPE_00 = 0x00,
    ITEM_TYPE_01 = 0x01,
    ITEM_TYPE_02 = 0x02,
    ITEM_TYPE_03 = 0x03,
    ITEM_TYPE_04 = 0x04,
    ITEM_TYPE_05 = 0x05,
    ITEM_TYPE_06 = 0x06,
    ITEM_TYPE_07 = 0x07,
    ITEM_TYPE_08 = 0x08,
    ITEM_TYPE_09 = 0x09,
    ITEM_TYPE_0A = 0x0a,
    ITEM_TYPE_0B = 0x0b,
    ITEM_TYPE_0C = 0x0c,
    ITEM_TYPE_0D = 0x0d,
    ITEM_TYPE_0E = 0x0e,
    ITEM_TYPE_0F = 0x0f,
    ITEM_TYPE_10 = 0x10,
    ITEM_TYPE_11 = 0x11,
    ITEM_TYPE_12 = 0x12,
    ITEM_TYPE_13 = 0x13,
    ITEM_TYPE_14 = 0x14,
    ITEM_TYPE_15 = 0x15,
    ITEM_TYPE_16 = 0x16,
    ITEM_TYPE_17 = 0x17,
    ITEM_TYPE_18 = 0x18,
    ITEM_TYPE_19 = 0x19,
    ITEM_TYPE_1A = 0x1a,
    ITEM_TYPE_1B = 0x1b,
    ITEM_TYPE_1C = 0x1c,
    ITEM_TYPE_1D = 0x1d,
    ITEM_TYPE_1E = 0x1e,
    ITEM_TYPE_1F = 0x1f,
    ITEM_TYPE_20 = 0x20,
    ITEM_TYPE_21 = 0x21,
    ITEM_TYPE_22 = 0x22,
    ITEM_TYPE_23 = 0x23
};

/* ItemDataRecord.equipLocation. */
enum ItemEquipLocation {
    ITEM_LOCATION_00 = 0,
    ITEM_LOCATION_01 = 1,
    ITEM_LOCATION_02 = 2,
    ITEM_LOCATION_03 = 3,
    ITEM_LOCATION_04 = 4,
    ITEM_LOCATION_05 = 5,
    ITEM_LOCATION_06 = 6
};

/* Table 16: 412 x 40 bytes. */
typedef struct ItemDataRecord {
    u16 type;              /* 0x00 enum ItemEquipmentType */
    u16 sortKey;           /* 0x02 compared by the item sort comparators */
    u8 unk_04;            /* 0x04 */
    u8 unk_05;              /* 0x05 */
    u8 equipLocation;      /* 0x06 enum ItemEquipLocation */
    u8 unk_07;            /* 0x07 */
    u16 spriteId;          /* 0x08 */
    u16 attackEffectId;    /* 0x0a */
    u8 hitEffectId;        /* 0x0c */
    u8 hitSoundId;         /* 0x0d */
    u16 buyPrice;          /* 0x0e */
    u16 sellPrice;         /* 0x10 */
    u8 unk_12;        /* 0x12 */
    u8 unk_13;             /* 0x13 */
    u8 unk_14;            /* 0x14 */
    u8 unk_15;             /* 0x15 */
    u8 unk_16;         /* 0x16 */
    u8 unk_17;              /* 0x17 */
    u8 unk_18;            /* 0x18 */
    u8 unk_19;               /* 0x19 */
    u8 unk_1a;               /* 0x1a */
    u8 jobLabelIds[3];     /* 0x1b */
    u16 abilityIds[3];     /* 0x1e */
    union {                /* 0x24 */
        u8 bytes[4];
        struct {
            u8 flag00 : 1;
            u8 flag01 : 1;
            u8 flag02 : 1;
            u8 flag03 : 1;
            u8 flag04 : 1;
            u8 flag05 : 1;
            u8 flag06 : 1;
            u8 flag07 : 1;
            u8 flag08 : 1;
            u8 flag09 : 1;
            u8 flag10 : 1;
            u8 flag11 : 1;
            u8 flag12 : 1;
            u8 flag13 : 1;
            u8 unk_25_6 : 1;
            u8 unk_25_7 : 1;
        } bits;
    } flags;
} ItemDataRecord;
SYSTEM_DATA_ASSERT_SIZE(ItemDataRecord, 40);

/* Table 17: 19 x 8 bytes, item ids 412-430. */
typedef struct ShopItemEntry {
    u16 buyPrice;          /* 0x00 */
    u16 sellPrice;         /* 0x02 */
    u16 unk_04;            /* 0x04 */
    u16 minEventState;     /* 0x06 0 or <= EventScript_GetSavedEventState() */
} ShopItemEntry;
SYSTEM_DATA_ASSERT_SIZE(ShopItemEntry, 8);

/* Table 18: 204 x 8 bytes, item ids 431-634. */
typedef struct ExtendedItemRecord {
    u16 buyPrice;          /* 0x00 */
    u16 sellPrice;         /* 0x02 */
    u8 unk_04;           /* 0x04 */
    u8 unk_05;               /* 0x05 */
    u16 unk_06;            /* 0x06 */
} ExtendedItemRecord;
SYSTEM_DATA_ASSERT_SIZE(ExtendedItemRecord, 8);

/* Table 12: 128 x 20 bytes. */
typedef struct AdjustmentRecord {
    u8 unk_00[9];          /* 0x00 */
    u8 feeDiscountPercent; /* 0x09 MenuWidget_GetEntryRequiredAmount: fee * (100 - x) / 100 */
    u8 priceDiscountPercent;  /* 0x0a ItemMenu_GetBuyPrice: price * (100 - x) / 100 */
    u8 unk_0b[9];          /* 0x0b */
} AdjustmentRecord;
SYSTEM_DATA_ASSERT_SIZE(AdjustmentRecord, 20);

/* Table 24: 121 x 8 bytes. */
typedef struct UnitStockItemRecord {
    u16 itemIds[4];        /* 0x00 */
} UnitStockItemRecord;
SYSTEM_DATA_ASSERT_SIZE(UnitStockItemRecord, 8);

/* ShopRecipeGroupData.entries[]. */
typedef struct ShopRecipeGroupEntry {
    u16 itemId;            /* 0x00 */
    u8 indicatorGroup;     /* 0x02 1-based preview indicator group */
    u8 unk_03;             /* 0x03 */
} ShopRecipeGroupEntry;

/* Table 25: 106 x 44 bytes. */
typedef struct ShopRecipeGroupData {
    u16 unk_00;  /* 0x00 */
    u16 unk_02;   /* 0x02 */
    ShopRecipeGroupEntry entries[10]; /* 0x04 */
} ShopRecipeGroupData;
SYSTEM_DATA_ASSERT_SIZE(ShopRecipeGroupData, 44);

/* Table 26: 412 x 8 bytes, indexed by equipment item id. */
typedef struct ItemRecipeData {
    u16 ingredientIds[3];  /* 0x00 loot item ids, 0 = none */
    u16 unk_06;            /* 0x06 */
} ItemRecipeData;
SYSTEM_DATA_ASSERT_SIZE(ItemRecipeData, 8);

/* Table 45: 50 x 8 bytes. */
typedef struct ItemRewardSelectionRecord {
    u16 itemIds[4];        /* 0x00 */
} ItemRewardSelectionRecord;
SYSTEM_DATA_ASSERT_SIZE(ItemRewardSelectionRecord, 8);

ItemDataRecord *ItemData_GetRecord(s32 itemId);
ShopItemEntry *SystemData_GetShopItemEntry(s32 itemId);
ExtendedItemRecord *SystemData_GetExtendedItemRecord(s32 itemId);
AdjustmentRecord *SystemData_GetAdjustmentRecord(s32 idx);
UnitStockItemRecord *SystemData_GetUnitStockItemRecord(s32 idx);
ShopRecipeGroupData *Shop_GetRecipeGroupData(s32 idx);
ItemRecipeData *ItemRecipe_GetData(s32 itemId);
ItemRewardSelectionRecord *MenuWidget_GetItemRewardSelectionRecord(s32 idx);

#endif
