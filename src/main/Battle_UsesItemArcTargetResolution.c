#include "ability_data.h"

extern BOOL ItemData_IsTypeFifteenOrSixteen(u32 itemId);
u32 Battle_UsesItemArcTargetResolution(u32 weaponItemId, u32 abilityId)
{
    AbilityVisualEntry *abilityVisual;
    if (ItemData_IsTypeFifteenOrSixteen(weaponItemId) == 0) return 0;
    abilityVisual = SystemData_GetAbilityVisualEntry(abilityId);
    if (abilityVisual->weaponAnimationOperation != 0xffff && abilityVisual->weaponAnimationOperation != 0xfffd) return 0;
    if (abilityVisual->scriptId == 0x22) return 0;
    return abilityVisual->hasItemEffect;
}
