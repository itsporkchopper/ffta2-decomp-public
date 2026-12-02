#include "types.h"
extern BOOL Ability_HasDefendOperation(s32 abilityId);
extern BOOL Ability_HasNoDamageOperation(s32 abilityId);
extern BOOL Ability_HasCounterOperation(s32 abilityId);
BOOL Ability_HasDefendNoDamageOrCounterOperation(s32 abilityId) {
    if (Ability_HasDefendOperation(abilityId) != 0) return 1;
    if (Ability_HasNoDamageOperation(abilityId) != 0) return 1;
    if (Ability_HasCounterOperation(abilityId) != 0) return 1;
    return 0;
}
