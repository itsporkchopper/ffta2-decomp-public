#include "types.h"
extern u32 Unit_GetProperty(u8 *o, u32 m);
extern u8 *SystemData_GetRAbilityEntry(s32 id);
extern u8 *SystemData_GetPAbilityEntry(s32 id);
extern u8 *AbilityData_GetRecord(s32 id);
static inline BOOL z(u8 *unit) {
    return Unit_GetProperty(unit, 6) == 0;
}
static inline BOOL fl(u8 *unit, s32 i) {
    if (i < 0) i = 0;
    else if (i > 0xc7) i = 0xc7;
    return (((u8 *)(unit + i))[0x52] & 0x80) != 0;
}
BOOL Unit_HasLearnedAbility(u8 *unit, s32 id) {
    u8 *a = 0;
    u8 *b = 0;
    u8 *abilityRecord = 0;
    s32 progressIndex;
    u32 unitDataGroupId;
    if (z(unit)) return 0;
    if (id >= 0x336 && id <= 0x336 + 0x1c) {
        a = SystemData_GetRAbilityEntry(id);
    } else if (id >= 0x353 && id <= 0x353 + 0x27) {
        b = SystemData_GetPAbilityEntry(id);
    } else {
        abilityRecord = AbilityData_GetRecord(id);
    }
    if (a != 0) {
        progressIndex = a[1];
    } else if (b != 0) {
        progressIndex = b[1];
    } else if (abilityRecord != 0) {
        unitDataGroupId = Unit_GetProperty(unit, 5) & 0xff;
        if (abilityRecord[0x24] != 0) {
            if (unitDataGroupId != abilityRecord[0x24]) return 0;
            if (fl(unit, abilityRecord[0x25])) return 1;
        }
        if (abilityRecord[0x26] != 0) {
            if (unitDataGroupId != abilityRecord[0x26]) return 0;
            if (fl(unit, abilityRecord[0x27])) return 1;
        }
        if (abilityRecord[0x28] != 0) {
            if (unitDataGroupId != abilityRecord[0x28]) return 0;
            if (fl(unit, abilityRecord[0x29])) return 1;
        }
        if (abilityRecord[0x2a] != 0) {
            if (unitDataGroupId != abilityRecord[0x2a]) return 0;
            if (fl(unit, abilityRecord[0x2b])) return 1;
        }
        if (abilityRecord[0x2c] != 0) {
            if (unitDataGroupId != abilityRecord[0x2c]) return 0;
            if (fl(unit, abilityRecord[0x2d])) return 1;
        }
        if (abilityRecord[0x2e] != 0) {
            if (unitDataGroupId != abilityRecord[0x2e]) return 0;
            if (fl(unit, abilityRecord[0x2f])) return 1;
        }
        return 0;
    }
    return fl(unit, progressIndex);
}
