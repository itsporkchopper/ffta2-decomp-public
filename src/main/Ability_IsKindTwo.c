#include "ability_data.h"

BOOL Ability_IsKindTwo(s32 abilityId) {
    return AbilityData_GetRecord(abilityId)->unk_0f == ABILITY_MENU_02;
}
