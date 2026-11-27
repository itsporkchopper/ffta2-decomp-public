#include "types.h"

typedef struct UnitPropertyView {
    u32 battleSlot;
    u8 battleSlotIndexPlusOne, templateId, unitType, f7, assignedSelector, assignedNumber;
    u16 unitFlags;
    u16 nameMessageAndFlag;
    u8 fe, ff;
    u16 f10, f12;
    u8 f14;
    u8 pad15[3];
    u16 f18;
    u8 growthStage, f1b, f1c, f1d, f1e, f1f, f20, f21, f22, f23, f24, f25;
    u8 pad26[0x0e];
    u16 currentPrimaryResource, maximumPrimaryResource, currentSecondaryResource, maximumSecondaryResource, f3c, f3e, f40, f42;
    u8 equipmentItemStorage[10];
    u16 equippedRAbilityId, equippedPAbilityId;
} UnitPropertyView;

u32 Unit_GetProperty(UnitPropertyView *unit, s32 propertyId)
{
    if (unit == 0) {
        return 0;
    }
    if (propertyId < 0) {
        propertyId = 0;
    } else if (propertyId > 0x29) {
        propertyId = 0x29;
    }
    if (unit->unitFlags & 0x40) {
        if (propertyId > 0xd) {
            return 0;
        }
    }
    switch (propertyId) {
    case 1: return unit->battleSlot;
    case 2: return unit->battleSlotIndexPlusOne;
    case 3: return unit->assignedSelector;
    case 9: return unit->nameMessageAndFlag & 0x7fff;
    case 4: return unit->templateId;
    case 5: return unit->f7;
    case 6: return unit->unitType;
    case 7: return unit->assignedNumber;
    case 10: return unit->fe;
    case 11: return unit->ff;
    case 8: return unit->unitFlags;
    case 12: return unit->f10;
    case 13: return unit->f12;
    case 14: return unit->growthStage;
    case 15: return unit->f1b;
    case 16: return unit->f14;
    case 18: return unit->f18;
    case 17: return unit->f1c;
    case 19: return (u32)&unit->f1d;
    case 20: return unit->f1d;
    case 21: return unit->f1e;
    case 22: return unit->f1f;
    case 23: return unit->f20;
    case 24: return unit->f21;
    case 25: return unit->f22;
    case 26: return unit->f23;
    case 27: return unit->f24;
    case 28: return unit->f25;
    case 29: return unit->currentPrimaryResource;
    case 30: return unit->maximumPrimaryResource;
    case 31: return unit->currentSecondaryResource;
    case 32: return unit->maximumSecondaryResource;
    case 33: return unit->f3c;
    case 34: return unit->f3e;
    case 35: return unit->f40;
    case 36: return unit->f42;
    case 37: return (u32)unit->equipmentItemStorage;
    case 38: return (u32)unit + 0x4e;
    case 39: return (u32)unit + 0x28;
    case 40: return unit->equippedRAbilityId;
    case 41: return unit->equippedPAbilityId;
    }
    return 0;
}
