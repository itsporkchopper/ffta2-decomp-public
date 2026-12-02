#include "ability_data.h"
#include "unit.h"

typedef struct {
    u32 pad0 : 24;
    s32 f24 : 1;
} AbilityListQueryView;

extern u32 Unit_GetProperty(void *unit, s32 k);
extern s32 Unit_TestFlagSafe(void *unit, u32 flagIndex);
extern s32 Unit_TestAbilityLearningFilter(void *unit, s32 abilityId, s32 abilityEntryIndex, AbilityListQueryView *query, s32 *out);

static inline BOOL isz(void *unit)
{
    return Unit_GetProperty(unit, 6) == 0;
}

static inline BOOL c1(void *unit)
{
    return (Unit_GetProperty(unit, 8) & UNIT_FLAG_ENEMY_SIDE) != 0;
}

static inline BOOL c4(void *unit)
{
    return (Unit_GetProperty(unit, 8) & UNIT_FLAG_GUEST) != 0;
}

s32 Unit_TestAbilityRowInclusion(void *unit, s32 abilityId, s32 abilityEntryIndex, AbilityListQueryView *query, s32 *out)
{
    AbilityDataRecord *abilityRecord;
    s32 ok;

    if (isz(unit)) {
        return 0;
    }
    if (abilityId == 0) {
        return 0;
    }
    if (abilityId >= 1 && abilityId <= 0x335) {
        abilityRecord = AbilityData_GetRecord(abilityId);
        if (query->f24) {
            if (Unit_TestFlagSafe(unit, 0x21) || Unit_TestFlagSafe(unit, 0xb) || Unit_TestFlagSafe(unit, 0x20)) {
                return 0;
            }
            if (Unit_TestFlagSafe(unit, 0x1e) || Unit_TestFlagSafe(unit, 0x1d)) {
                if (!abilityRecord->flags.bits.flag10) {
                    return 0;
                }
            }
            ok = 1;
            if (!c1(unit)) {
                if (!c4(unit)) {
                    ok = 0;
                }
            }
            if (ok) {
                if (!abilityRecord->flags.bits.flag10) {
                    return 0;
                }
            }
        }
        if (abilityRecord->flags.bits.flag22) {
            if (!abilityRecord->flags.bits.unk_23) {
                return 1;
            }
        }
    }
    return Unit_TestAbilityLearningFilter(unit, abilityId, abilityEntryIndex, query, out);
}
