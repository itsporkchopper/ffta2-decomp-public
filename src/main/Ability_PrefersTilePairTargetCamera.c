#include "ability_data.h"

BOOL Ability_PrefersTilePairTargetCamera(s32 abilityId)
{
    AbilityVisualEntry *abilityVisual = SystemData_GetAbilityVisualEntry(abilityId);
    if (abilityVisual->scriptId == 0x11) return 1;
    return abilityVisual->magicResourceId == 0;
}
