#include "ability_data.h"
extern u32 Unit_GetProperty(u8 *unit, u32 propertyId);
static inline BOOL z(u8 *unit) {
    return Unit_GetProperty(unit, 6) == 0;
}
static inline BOOL fl(u8 *unit, s32 i) {
    if (i < 0) i = 0;
    else if (i > 0xc7) i = 0xc7;
    return (((u8 *)(unit + i))[0x52] & 0x80) != 0;
}
BOOL Unit_HasLearnedAbility(u8 *unit, s32 abilityId) {
    SPAbilityEntry *a = 0;
    SPAbilityEntry *b = 0;
    AbilityDataRecord *abilityRecord = 0;
    s32 progressIndex;
    u32 unitDataGroupId;
    if (z(unit)) return 0;
    if (abilityId >= 0x336 && abilityId <= 0x336 + 0x1c) {
        a = SystemData_GetRAbilityEntry(abilityId);
    } else if (abilityId >= 0x353 && abilityId <= 0x353 + 0x27) {
        b = SystemData_GetPAbilityEntry(abilityId);
    } else {
        abilityRecord = AbilityData_GetRecord(abilityId);
    }
    if (a != 0) {
        progressIndex = a->progressIndex;
    } else if (b != 0) {
        progressIndex = b->progressIndex;
    } else if (abilityRecord != 0) {
        unitDataGroupId = Unit_GetProperty(unit, 5) & 0xff;
        if (abilityRecord->learning[0].unk_00 != 0) {
            if (unitDataGroupId != abilityRecord->learning[0].unk_00) return 0;
            if (fl(unit, abilityRecord->learning[0].unk_01)) return 1;
        }
        if (abilityRecord->learning[1].unk_00 != 0) {
            if (unitDataGroupId != abilityRecord->learning[1].unk_00) return 0;
            if (fl(unit, abilityRecord->learning[1].unk_01)) return 1;
        }
        if (abilityRecord->learning[2].unk_00 != 0) {
            if (unitDataGroupId != abilityRecord->learning[2].unk_00) return 0;
            if (fl(unit, abilityRecord->learning[2].unk_01)) return 1;
        }
        if (abilityRecord->learning[3].unk_00 != 0) {
            if (unitDataGroupId != abilityRecord->learning[3].unk_00) return 0;
            if (fl(unit, abilityRecord->learning[3].unk_01)) return 1;
        }
        if (abilityRecord->learning[4].unk_00 != 0) {
            if (unitDataGroupId != abilityRecord->learning[4].unk_00) return 0;
            if (fl(unit, abilityRecord->learning[4].unk_01)) return 1;
        }
        if (abilityRecord->learning[5].unk_00 != 0) {
            if (unitDataGroupId != abilityRecord->learning[5].unk_00) return 0;
            if (fl(unit, abilityRecord->learning[5].unk_01)) return 1;
        }
        return 0;
    }
    return fl(unit, progressIndex);
}
