#include "unit.h"

extern u32 Unit_GetProperty(Unit *unit, s32 propertyId);
extern s32 Unit_GetDataProperty(void *, s32);
extern void Unit_LearnAbility(void *, s32, s32, s32);
extern void BattleSlot_UpdateDerivedProperties(struct BattleSlot *slot);

static inline BOOL zero6(Unit *unit)
{
    return Unit_GetProperty(unit, 6) == 0;
}

Unit *Unit_ApplyMappedTypeFromSource(Unit *unit, void *sourceUnit)
{
    s32 mappedUnitType = 0x9d;
    s32 mappedTypeAbilityId;
    struct BattleSlot *slot;
    if (zero6(unit) || zero6(sourceUnit)) return 0;
    switch (Unit_GetProperty(sourceUnit, 6)) {
    case 0x5c: mappedUnitType = 0x9d; break;
    case 0x5d: mappedUnitType = 0x9e; break;
    case 0x5e: mappedUnitType = 0x9f; break;
    case 0x5f: mappedUnitType = 0xa0; break;
    case 0x60: mappedUnitType = 0xa1; break;
    case 0x61: mappedUnitType = 0xa2; break;
    }
    unit->unitType = mappedUnitType;
    unit->labelMessageId = Unit_GetDataProperty(unit, 0x4d);
    unit->helpContentKey = Unit_GetDataProperty(unit, 0x4e);
    unit->primaryAbilityGroupId = Unit_GetDataProperty(unit, 0x7a);
    unit->elementAffinity[0] = 1;
    unit->elementAffinity[1] = Unit_GetDataProperty(unit, 0x6d);
    unit->elementAffinity[2] = Unit_GetDataProperty(unit, 0x6e);
    unit->elementAffinity[3] = Unit_GetDataProperty(unit, 0x6f);
    unit->elementAffinity[4] = Unit_GetDataProperty(unit, 0x70);
    unit->elementAffinity[5] = Unit_GetDataProperty(unit, 0x71);
    unit->elementAffinity[6] = Unit_GetDataProperty(unit, 0x72);
    unit->elementAffinity[7] = Unit_GetDataProperty(unit, 0x73);
    unit->elementAffinity[8] = Unit_GetDataProperty(unit, 0x74);
    Unit_LearnAbility(unit, 0xa, 0x180, 0);
    Unit_LearnAbility(unit, 0xa, 0x184, 0);
    Unit_LearnAbility(unit, 0xa, 0x187, 0);
    mappedTypeAbilityId = 0;
    switch (mappedUnitType) {
    case 0x9e: mappedTypeAbilityId = 0x183; break;
    case 0x9f: mappedTypeAbilityId = 0x182; break;
    case 0xa0: mappedTypeAbilityId = 0x181; break;
    case 0xa1: mappedTypeAbilityId = 0x186; break;
    case 0xa2: mappedTypeAbilityId = 0x185; break;
    }
    if (mappedTypeAbilityId != 0) Unit_LearnAbility(unit, 0xa, mappedTypeAbilityId, 0);
    slot = (struct BattleSlot *)Unit_GetProperty(unit, 1);
    if (slot != 0) BattleSlot_UpdateDerivedProperties(slot);
    return unit;
}
