#include "ability_data.h"

extern BOOL ItemData_IsTypeTwentyFour(u32 itemId);
u32 Battle_UsesTypeTwentyFourItemArrowCurve(u32 itemId, u32 abilityId)
{
    AbilityVisualEntry *abilityVisual;
    if (ItemData_IsTypeTwentyFour(itemId) == 0) return 0;
    abilityVisual = SystemData_GetAbilityVisualEntry(abilityId);
    if (abilityVisual->weaponAnimationOperation != 0xffff) return 0;
    return abilityVisual->hasItemEffect;
}
