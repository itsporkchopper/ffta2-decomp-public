#include "ability_data.h"

extern s32 Unit_TestFlagSafe(u32 unit, s32 k);
extern u32 Unit_GetDataProperty(u32 unit, s32 k);
extern s32 Unit_TestFlag(u32 unit, s32 k);
u32 Unit_GetAbilityResultAnimationId(u32 o, s32 k)
{
    AbilityVisualEntry *abilityVisual = SystemData_GetAbilityVisualEntry(k);
    AbilityDataRecord *abilityData = AbilityData_GetRecord(k);
    if (Unit_TestFlagSafe(o, 2) != 0) return 0xff;
    if (Unit_GetDataProperty(o, 0x8b) != 0) {
        if (abilityData->flags.bits.flag02) return 0x13;
    }
    if (Unit_TestFlag(o, 9) != 0 || Unit_TestFlag(o, 0x18) != 0) {
        if (abilityVisual->reactionAnimationId != 0x13) return 0xff;
    }
    return abilityVisual->reactionAnimationId;
}
