#include "unit.h"

u32 Unit_GetProperty(Unit *unit, s32 propertyId)
{
    if (unit == 0) {
        return 0;
    }
    if (propertyId < 0) {
        propertyId = 0;
    } else if (propertyId > 0x29) {
        propertyId = 0x29;
    }
    if (unit->flags & 0x40) {
        if (propertyId > 0xd) {
            return 0;
        }
    }
    switch (propertyId) {
    case 1: return (u32)unit->battleSlot;
    case 2: return unit->battleSlotNumber;
    case 3: return unit->assignedSelector;
    case 9: return unit->nameMessageAndFlag & 0x7fff;
    case 4: return unit->templateId;
    case 5: return unit->race;
    case 6: return unit->unitType;
    case 7: return unit->assignedNumber;
    case 10: return unit->primaryAbilityGroupId;
    case 11: return unit->secondaryAbilityGroupId;
    case 8: return unit->flags;
    case 12: return unit->labelMessageId;
    case 13: return unit->helpContentKey;
    case 14: return unit->level;
    case 15: return unit->experience;
    case 16: return unit->mvpValue;
    case 18: return unit->assignedEntryId;
    case 17: return unit->readinessIncrement;
    case 19: return (u32)unit->elementAffinity;
    case 20: return unit->elementAffinity[0];
    case 21: return unit->elementAffinity[1];
    case 22: return unit->elementAffinity[2];
    case 23: return unit->elementAffinity[3];
    case 24: return unit->elementAffinity[4];
    case 25: return unit->elementAffinity[5];
    case 26: return unit->elementAffinity[6];
    case 27: return unit->elementAffinity[7];
    case 28: return unit->elementAffinity[8];
    case 29: return unit->currentPrimaryResource;
    case 30: return unit->maximumPrimaryResource;
    case 31: return unit->currentSecondaryResource;
    case 32: return unit->maximumSecondaryResource;
    case 33: return unit->attack;
    case 34: return unit->defense;
    case 35: return unit->magick;
    case 36: return unit->resistance;
    case 37: return (u32)unit->equippedItemIds;
    case 38: return (u32)&unit->equippedRAbilityId;
    case 39: return (u32)unit->flagBits;
    case 40: return unit->equippedRAbilityId;
    case 41: return unit->equippedPAbilityId;
    }
    return 0;
}
