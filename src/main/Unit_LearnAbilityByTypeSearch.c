#include "types.h"

extern s32 Unit_GetProperty(s32 o, s32 n);
extern s32 UnitType_FindForAbility(u8 a, u8 b, s32 c);
extern void Unit_LearnAbility(s32 a, u16 b, s32 c, s32 d);

void Unit_LearnAbilityByTypeSearch(s32 unit, s32 abilityId)
{
    s32 unitDataGroupId = Unit_GetProperty(unit, 5);
    s32 templateId = Unit_GetProperty(unit, 4);
    s32 unitType = UnitType_FindForAbility(unitDataGroupId, templateId, abilityId);
    Unit_LearnAbility(unit, unitType | 0xf000, abilityId, 0);
}
