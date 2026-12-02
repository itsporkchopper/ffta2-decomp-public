#include "save_data.h"
#pragma opt_propagation off
#pragma opt_lifetimes off

typedef struct UnitHandle UnitHandle;

extern u32 Unit_GetProperty(UnitHandle *unit, u32 propertyId);
extern s32 Unit_TestFlagSafe(UnitHandle *unit, u32 flagIndex);
extern UnitHandle *BattleSlot_GetProperty(void *battleSlot, u32 propertyId);
extern BattleSlot *BattleSlot_GetArray(void);
extern SaveSecondaryBlock *SaveData_GetSecondaryBlockThunk(void);

static inline BOOL z6(UnitHandle *unit)
{
    return Unit_GetProperty(unit, 6) == 0;
}

static inline BOOL nzb(u32 value)
{
    return value != 0;
}

static inline BOOL tm(UnitHandle *unit, u32 flagMask)
{
    return (Unit_GetProperty(unit, 8) & flagMask) != 0;
}

static inline BOOL nz4(UnitHandle *unit)
{
    return Unit_GetProperty(unit, 4) != 0;
}

s32 Battle_CountUnitMatches(u32 matchMask, s32 excludeKoUnits, s32 excludeKoOrFlag0x9Or0xbUnits, s32 excludeFlag2Units)
{
    u32 matchMask0x10;
    u32 matchMask0x1;
    u32 matchMask0x4;
    u32 matchMask0x2;
    u32 matchMask0x8;
    BattleSlot *battleSlot;
    UnitHandle *unit;
    s32 matchCount;
    s32 i;
    u32 r9;
    u32 r10;
    battleSlot = BattleSlot_GetArray();
    matchMask0x4 = matchMask & 4;
    i = matchCount = 0;
    matchMask0x8 = matchMask & 8;
    matchMask0x2 = matchMask & 2;
    matchMask0x1 = matchMask & 1;
    matchMask0x10 = matchMask & 0x10;
    goto cond;
body:
    unit = BattleSlot_GetProperty(battleSlot, 0x4a);
    if (z6(unit)) goto next;
    if (tm(unit, 0x40)) goto next;
    if (excludeKoUnits != 0) {
        if (Unit_TestFlagSafe(unit, 1)) goto next;
    }
    if (excludeKoOrFlag0x9Or0xbUnits != 0) {
        r10 = r9 = 1;
        if (!Unit_TestFlagSafe(unit, 1)) {
            if (!Unit_TestFlagSafe(unit, 9)) r10 = 0;
        }
        if (!r10) {
            if (!Unit_TestFlagSafe(unit, 0xb)) r9 = 0;
        }
        if (nzb(r9)) goto next;
    }
    if (excludeFlag2Units != 0) {
        if (Unit_TestFlagSafe(unit, 2)) goto next;
    }
    if (matchMask0x8 != 0) {
        if (tm(unit, 1)) {
            if (tm(unit, 2)) matchCount++;
        }
    } else if (matchMask0x2 != 0) {
        if (tm(unit, 1)) matchCount++;
    }
    if (matchMask0x4 != 0) {
        if (tm(unit, 4)) matchCount++;
    }
    if (matchMask0x1 != 0) {
        if (SaveData_GetSecondaryBlockThunk()->controlFlags.bit14) {
            if (nz4(unit)) goto s10;
            {
            r9 = 0;
            r10 = 0;
            if (!tm(unit, 1)) {
                if (!tm(unit, 4)) r10 = 1;
            }
            if (r10) {
                if (!tm(unit, 0x20)) r9 = 1;
            }
            if (r9 != 0) matchCount++;
            }
        } else {
            {
            r9 = 0;
            r10 = 0;
            if (!tm(unit, 1)) {
                if (!tm(unit, 4)) r10 = 1;
            }
            if (r10) {
                if (!tm(unit, 0x20)) r9 = 1;
            }
            if (r9 != 0) matchCount++;
            }
        }
    }
s10:
    if (matchMask0x10 != 0) {
        r9 = 0;
        if (tm(unit, 0x20)) {
            if (tm(unit, 0x80)) r9 = 1;
        }
        if (r9 != 0) matchCount++;
    }
next:
    i++;
    battleSlot++;
cond:
    if (i < 0x12) goto body;
    return matchCount;
}
