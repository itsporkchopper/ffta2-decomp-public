#include "types.h"
typedef struct {
    u16 templateAndUnitType, growthStageBounds, nameMessageIdOverride, labelMessageIdOverride, helpContentKeyOverride, fa, fc;
    u16 fe, f10, f12, f14, f16, f18, f1a, f1c, f1e, f20, f22;
    u8 pad24[0xe];
    u8 f32, f33, f34, f35, f36, f37, f38, f39, f3a;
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
    case 3: return eventTemplateRecord->f34;
    case 4: return eventTemplateRecord->f35;
    case 5: return eventTemplateRecord->f36;
    case 6: return eventTemplateRecord->f37;
    case 7: return eventTemplateRecord->f38;
    case 8: return eventTemplateRecord->f39;
    case 9: return eventTemplateRecord->f3b_1;
    case 10: return eventTemplateRecord->fe;
    case 11: return eventTemplateRecord->f10;
    case 12: return eventTemplateRecord->f12;
    case 13: return eventTemplateRecord->f14;
    case 14: return eventTemplateRecord->f16;
    case 15: return eventTemplateRecord->f18;
    case 16: return eventTemplateRecord->f1c;
    case 17: return eventTemplateRecord->f1e;
    case 18: return eventTemplateRecord->f20;
    case 19: return eventTemplateRecord->f22;
    default: return 0;
    }
}
