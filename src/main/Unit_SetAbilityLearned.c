#include "types.h"

extern s32 Unit_GetProperty(s32 o, s32 n);
extern s32 AbilityGroup_FindEntryIndexOrZero(s32 a, s32 b);
extern s32 UnitType_FindAbilityEntryIndex(s32 a, s32 b);
extern u8 *Unit_GetAbilityProgressPointer(s32 a, s32 id, s32 x, s32 t, u32 *w, s32 z, s32 one);

void Unit_SetAbilityLearned(s32 unit, s32 b, s32 id, s32 kind, s32 learned)
{
    u32 learningLimit = 0;
    u8 *progressByte = 0;
    s32 entryIndex;

    if (id == 0) {
        return;
    }
    if (kind == 0 && id >= 1 && id <= 0x335) {
        if (b & 0xf000) {
            entryIndex = UnitType_FindAbilityEntryIndex(id, b & 0xff);
        } else {
            entryIndex = AbilityGroup_FindEntryIndexOrZero(id, Unit_GetProperty(unit, b) & 0xff);
        }
        progressByte = Unit_GetAbilityProgressPointer(unit, id, entryIndex, Unit_GetProperty(unit, 6) & 0xff, &learningLimit, 0, 1);
    } else if (kind == 1 && id >= 0x336 && id <= 0x352) {
        progressByte = Unit_GetAbilityProgressPointer(unit, id, 0, Unit_GetProperty(unit, 6) & 0xff, &learningLimit, 0, 1);
    } else if (kind == 2 && id >= 0x353 && id <= 0x37a) {
        progressByte = Unit_GetAbilityProgressPointer(unit, id, 0, Unit_GetProperty(unit, 6) & 0xff, &learningLimit, 0, 1);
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
