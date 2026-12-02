#include "ability_data.h"

BOOL Ability_IsReflectable(s32 abilityId) {
    return AbilityData_GetRecord(abilityId)->flags.bits.flag07 != 0;
}
