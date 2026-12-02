#include "ability_data.h"

BOOL Ability_PrefersActorCenteredTargetSelection(s32 abilityId) {
    switch (AbilityData_GetRecord(abilityId)->areaKind) {
    case ABILITY_AREA_04: case ABILITY_AREA_05: case ABILITY_AREA_08: case ABILITY_AREA_0B:
        return 1;
    default:
        return 0;
    }
}
