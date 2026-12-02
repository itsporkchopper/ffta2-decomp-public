#include "ability_data.h"

extern s32 Ability_HasEffectType2A(s32 abilityId);
BOOL Ability_UsesUnitCenteredPlacementTiles(s32 a)
{
    AbilityDataRecord *abilityData = AbilityData_GetRecord(a);
    if (Ability_HasEffectType2A(a) == 0) return 0;
    return abilityData->areaKind == ABILITY_AREA_05;
}
