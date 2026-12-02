#include "types.h"
typedef struct {
    u16 templateAndUnitType, growthStageBounds, nameMessageIdOverride, labelMessageIdOverride, helpContentKeyOverride, fa, fc;
    u16 abilityInventorySlot0, abilityInventorySlot1, abilityInventorySlot2, abilityInventorySlot3, abilityInventorySlot4, abilityInventorySlot5, f1a, abilityInventorySlot6, abilityInventorySlot7, abilityInventorySlot8, abilityInventorySlot9;
    u8 pad24[0xe];
    u8 f32, f33, summaryRowStockRecordId0, summaryRowStockRecordId1, summaryRowStockRecordId2, summaryRowStockRecordId3, summaryRowStockRecordId4, summaryRowStockRecordId5, f3a;
    u8 f3b_0 : 1;
    u8 f3b_1 : 1;
} UnitEventTemplatePropertyRecordView;
extern u8 *ResourceLoad_GetEntryTemplateData(void *a);
extern u32 Unit_GetBattleSlotProperty(void *unit, u32 propertyId);
u32 Unit_GetEventTemplateProperty(void *unit, u32 propertyId) {
    u8 *entryTemplateData = ResourceLoad_GetEntryTemplateData(unit);
    u32 eventTemplateIndexPlusOne = Unit_GetBattleSlotProperty(unit, 0x3f) & 0xff;
    UnitEventTemplatePropertyRecordView *eventTemplateRecord;
    if (entryTemplateData == 0 || eventTemplateIndexPlusOne == 0) return 0;
    eventTemplateRecord = (UnitEventTemplatePropertyRecordView *)(entryTemplateData + (eventTemplateIndexPlusOne - 1) * 0x3c);
    switch (propertyId) {
    case 1: return eventTemplateRecord->f32;
    case 2: return eventTemplateRecord->f33;
    case 3: return eventTemplateRecord->summaryRowStockRecordId0;
    case 4: return eventTemplateRecord->summaryRowStockRecordId1;
    case 5: return eventTemplateRecord->summaryRowStockRecordId2;
    case 6: return eventTemplateRecord->summaryRowStockRecordId3;
    case 7: return eventTemplateRecord->summaryRowStockRecordId4;
    case 8: return eventTemplateRecord->summaryRowStockRecordId5;
    case 9: return eventTemplateRecord->f3b_1;
    case 10: return eventTemplateRecord->abilityInventorySlot0;
    case 11: return eventTemplateRecord->abilityInventorySlot1;
    case 12: return eventTemplateRecord->abilityInventorySlot2;
    case 13: return eventTemplateRecord->abilityInventorySlot3;
    case 14: return eventTemplateRecord->abilityInventorySlot4;
    case 15: return eventTemplateRecord->abilityInventorySlot5;
    case 16: return eventTemplateRecord->abilityInventorySlot6;
    case 17: return eventTemplateRecord->abilityInventorySlot7;
    case 18: return eventTemplateRecord->abilityInventorySlot8;
    case 19: return eventTemplateRecord->abilityInventorySlot9;
    default: return 0;
    }
}
