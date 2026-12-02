#include "types.h"

extern s32 Unit_GetProperty(s32 unit, s32 n);
extern s32 AbilityGroup_FindEntryIndexOrZero(s32 abilityId, s32 abilityGroupId);
extern s32 UnitType_FindAbilityEntryIndex(s32 abilityId, s32 unitType);
extern u8 *Unit_GetAbilityProgressPointer(s32 unit, s32 abilityId, s32 x, s32 unitType, u32 *w, s32 z, s32 one);

void Unit_SetAbilityLearned(s32 unit, s32 b, s32 abilityId, s32 kind, s32 learned)
{
    u32 learningLimit = 0;
    u8 *progressByte = 0;
    s32 entryIndex;

    if (abilityId == 0) {
        return;
    }
    if (kind == 0 && abilityId >= 1 && abilityId <= 0x335) {
        if (b & 0xf000) {
            entryIndex = UnitType_FindAbilityEntryIndex(abilityId, b & 0xff);
        } else {
            entryIndex = AbilityGroup_FindEntryIndexOrZero(abilityId, Unit_GetProperty(unit, b) & 0xff);
        }
        progressByte = Unit_GetAbilityProgressPointer(unit, abilityId, entryIndex, Unit_GetProperty(unit, 6) & 0xff, &learningLimit, 0, 1);
    } else if (kind == 1 && abilityId >= 0x336 && abilityId <= 0x352) {
        progressByte = Unit_GetAbilityProgressPointer(unit, abilityId, 0, Unit_GetProperty(unit, 6) & 0xff, &learningLimit, 0, 1);
    } else if (kind == 2 && abilityId >= 0x353 && abilityId <= 0x37a) {
        progressByte = Unit_GetAbilityProgressPointer(unit, abilityId, 0, Unit_GetProperty(unit, 6) & 0xff, &learningLimit, 0, 1);
    }
    if (progressByte == 0) {
        return;
    }
    if (learned != 0) {
        *progressByte = learningLimit | 0x80;
    } else {
        *progressByte = 0;
    }
}
