#include "types.h"

typedef struct {
    u32 pad0 : 24;
    s32 f24 : 1;
} AbilityListQueryView;

typedef struct {
    u8 pad[0x20];
    u32 pad20 : 10;
    u32 b10 : 1;
    u32 pad11 : 11;
    u32 b22 : 1;
    u32 b23 : 1;
} AbilityRecordView;

extern u32 Unit_GetProperty(void *w, s32 k);
extern s32 Unit_TestFlagSafe(void *w, u32 v);
extern AbilityRecordView *AbilityData_GetRecord(s32 id);
extern s32 Unit_TestAbilityLearningFilter(void *w, s32 id, s32 a, AbilityListQueryView *f, s32 *out);

static inline BOOL isz(void *unit)
{
    return Unit_GetProperty(unit, 6) == 0;
}

static inline BOOL c1(void *unit)
{
    return (Unit_GetProperty(unit, 8) & 1) != 0;
}

static inline BOOL c4(void *unit)
{
    return (Unit_GetProperty(unit, 8) & 4) != 0;
}

s32 Unit_TestAbilityRowInclusion(void *unit, s32 abilityId, s32 a, AbilityListQueryView *query, s32 *out)
{
    AbilityRecordView *abilityRecord;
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
                if (!abilityRecord->b10) {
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
                if (!abilityRecord->b10) {
                    return 0;
                }
            }
        }
        if (abilityRecord->b22) {
            if (!abilityRecord->b23) {
                return 1;
            }
        }
    }
    return Unit_TestAbilityLearningFilter(unit, abilityId, a, query, out);
}
