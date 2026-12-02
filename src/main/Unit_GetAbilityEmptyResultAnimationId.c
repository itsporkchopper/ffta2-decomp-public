#include "ability_data.h"

extern s32 Unit_TestFlagSafe(u32 unit, s32 k);
extern s32 Unit_TestFlag(u32 unit, s32 k);
u32 Unit_GetAbilityEmptyResultAnimationId(u32 o, s32 k)
{
    AbilityVisualEntry *abilityVisual = SystemData_GetAbilityVisualEntry(k);
    if (Unit_TestFlagSafe(o, 2) != 0) return 0xff;
    if (Unit_TestFlag(o, 9) != 0 || Unit_TestFlag(o, 0x18) != 0) return 0xff;
    return abilityVisual->resultAnimationId;
}
