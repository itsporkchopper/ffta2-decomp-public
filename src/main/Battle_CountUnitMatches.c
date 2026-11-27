#include "types.h"
#pragma opt_propagation off
#pragma opt_lifetimes off

typedef struct U U;

typedef struct {
    u32 pad : 14;
    s32 f : 1;
} W;

extern u32 Unit_GetProperty(U *u, u32 n);
extern s32 Unit_TestFlagSafe(U *u, u32 n);
extern U *BattleSlot_GetProperty(void *p, u32 n);
extern u8 *BattleSlot_GetArray(void);
extern W *SaveData_GetSecondaryBlockThunk(void);

static inline BOOL z6(U *unit)
{
    return Unit_GetProperty(unit, 6) == 0;
}

static inline BOOL nzb(u32 v)
{
    return v != 0;
}

static inline BOOL tm(U *unit, u32 m)
{
    return (Unit_GetProperty(unit, 8) & m) != 0;
}

static inline BOOL nz4(U *unit)
{
    return Unit_GetProperty(unit, 4) != 0;
}

s32 Battle_CountUnitMatches(u32 arg, s32 a1, s32 a2, s32 a3)
{
    u32 m10;
    u32 m1;
    u32 m4;
    u32 m2;
    u32 m8;
    u8 *battleSlot;
    U *unit;
    s32 cnt;
    s32 i;
    u32 r9;
    u32 r10;
    battleSlot = BattleSlot_GetArray();
    m4 = arg & 4;
    i = cnt = 0;
    m8 = arg & 8;
    m2 = arg & 2;
    m1 = arg & 1;
    m10 = arg & 0x10;
    goto cond;
body:
    unit = BattleSlot_GetProperty(battleSlot, 0x4a);
    if (z6(unit)) goto next;
    if (tm(unit, 0x40)) goto next;
    if (a1 != 0) {
        if (Unit_TestFlagSafe(unit, 1)) goto next;
    }
    if (a2 != 0) {
        r10 = r9 = 1;
        if (!Unit_TestFlagSafe(unit, 1)) {
            if (!Unit_TestFlagSafe(unit, 9)) r10 = 0;
        }
        if (!r10) {
            if (!Unit_TestFlagSafe(unit, 0xb)) r9 = 0;
        }
        if (nzb(r9)) goto next;
    }
    if (a3 != 0) {
        if (Unit_TestFlagSafe(unit, 2)) goto next;
    }
    if (m8 != 0) {
        if (tm(unit, 1)) {
            if (tm(unit, 2)) cnt++;
        }
    } else if (m2 != 0) {
        if (tm(unit, 1)) cnt++;
    }
    if (m4 != 0) {
        if (tm(unit, 4)) cnt++;
    }
    if (m1 != 0) {
        if (SaveData_GetSecondaryBlockThunk()->f) {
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
            if (r9 != 0) cnt++;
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
            if (r9 != 0) cnt++;
            }
        }
    }
s10:
    if (m10 != 0) {
        r9 = 0;
        if (tm(unit, 0x20)) {
            if (tm(unit, 0x80)) r9 = 1;
        }
        if (r9 != 0) cnt++;
    }
next:
    i++;
    battleSlot += 0x48;
cond:
    if (i < 0x12) goto body;
    return cnt;
}
