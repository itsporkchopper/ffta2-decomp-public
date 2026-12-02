#include "unit.h"

extern u32 Unit_GetProperty(Unit *unit, s32 propertyId);
extern s32 Unit_HasResettableType(void *);
extern void Unit_ClearPrimaryAbilityLearning(void *, s32);
extern s32 Unit_GetDataProperty(void *, s32);
extern void BattleSlot_UpdateDerivedProperties(struct BattleSlot *slot);

static inline BOOL zero6(Unit *unit)
{
    return Unit_GetProperty(unit, 6) == 0;
}

Unit *Unit_ResetTypeAndBaseProperties(Unit *unit)
{
    struct BattleSlot *slot;
    if (zero6(unit)) return 0;
    if (Unit_HasResettableType(unit) == 0) return 0;
    Unit_ClearPrimaryAbilityLearning(unit, 1);
    unit->unitType = 0x34;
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
    slot = (struct BattleSlot *)Unit_GetProperty(unit, 1);
    if (slot != 0) BattleSlot_UpdateDerivedProperties(slot);
    return unit;
}
