#include "ability_data.h"

extern s32 Ability_HasEffectOperation0F(s32 abilityId);
BOOL Ability_HasOperation0FWithTargetModeNineteen(s32 a)
{
    if (Ability_HasEffectOperation0F(a) == 0) return 0;
    return AbilityData_GetRecord(a)->areaKind == ABILITY_AREA_13;
}
