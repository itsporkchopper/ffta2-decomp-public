#include "types.h"

extern s32 Unit_GetProperty(s32 unit, s32 n);
extern s32 UnitType_FindForAbility(u8 unitDataGroupId, u8 templateId, s32 abilityId);
extern void Unit_LearnAbility(s32 unit, u16 k, s32 abilityId, s32 kind);

void Unit_LearnAbilityByTypeSearch(s32 unit, s32 abilityId)
{
    s32 unitDataGroupId = Unit_GetProperty(unit, 5);
    s32 templateId = Unit_GetProperty(unit, 4);
    s32 unitType = UnitType_FindForAbility(unitDataGroupId, templateId, abilityId);
    Unit_LearnAbility(unit, unitType | 0xf000, abilityId, 0);
}
