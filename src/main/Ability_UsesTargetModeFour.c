#include "ability_data.h"

BOOL Ability_UsesTargetModeFour(s32 abilityId) {
    switch (AbilityData_GetRecord(abilityId)->areaKind) {
    case ABILITY_AREA_04:
        return 1;
    default:
        return 0;
    }
}
