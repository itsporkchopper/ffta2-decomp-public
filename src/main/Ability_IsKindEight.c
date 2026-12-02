#include "ability_data.h"

BOOL Ability_IsKindEight(s32 abilityId) { return AbilityData_GetRecord(abilityId)->unk_0f == ABILITY_MENU_08; }
