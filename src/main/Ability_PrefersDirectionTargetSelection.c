#include "ability_data.h"

BOOL Ability_PrefersDirectionTargetSelection(s32 abilityId) {
    switch (AbilityData_GetRecord(abilityId)->areaKind) {
    case ABILITY_AREA_01: case ABILITY_AREA_02: case ABILITY_AREA_06: case ABILITY_AREA_09:
    case ABILITY_AREA_0A: case ABILITY_AREA_10: case ABILITY_AREA_11:
        return 1;
    default:
        return 0;
    }
}
