#include "types.h"

extern u8 *BattleSlot_GetArray(void);
extern u32 BattleSlot_GetProperty(void *r, s32 id);
extern u32 Unit_GetProperty(void *w, s32 id);
extern u32 Unit_TestFlagSafe(void *w, s32 id);
extern void MI_CpuFill8(void *p, s32 v, s32 n);
extern void Array_SortRecordsWithWorkspace(void *buf, void *base, s32 sz, s32 n, void *cmp);
extern s32 Unit_CompareBattleSlotIndices(void *a, void *b);

static inline BOOL isz(void *unit)
{
    return Unit_GetProperty(unit, 6) == 0;
}

static inline BOOL nzb(s32 a)
{
    switch (a) {
    default:
        return 1;
    case 0:
        return 0;
    }
}

static inline BOOL has(void *unit, u32 m)
{
    return (Unit_GetProperty(unit, 8) & m) != 0;
}

#pragma opt_lifetimes off
#pragma opt_common_subs off
u32 BattleSlot_FindBySelectionPolicy(s32 id)
{
    void *candidateUnits[18];
    u8 sortScratch[0x64];
    u8 *battleSlot;
    void *unit;
    s32 i;
    s32 n;
    s32 a;
    s32 b;

    battleSlot = BattleSlot_GetArray();
    n = 0;
    MI_CpuFill8(candidateUnits, 0, 0x48);
    i = 0;
    goto cond;
body:
    unit = (void *)BattleSlot_GetProperty(battleSlot, 0x4a);
    if (isz(unit)) {
        goto next;
    }
    if (id >= 0xfc) {
        a = 1;
        b = 1;
        if (Unit_TestFlagSafe(unit, 1) == 0) {
            if (Unit_TestFlagSafe(unit, 9) == 0) {
                b = 0;
            }
        }
        if (b == 0) {
            if (Unit_TestFlagSafe(unit, 0xb) == 0) {
                a = 0;
            }
        }
        if (nzb(a)) {
            goto next;
        }
    }
    switch (id - 0xf8) {
    case 1:
    case 4:
        if (!has(unit, 4)) {
            goto next;
        }
        if (has(unit, 1)) {
            goto next;
        }
        if (has(unit, 0x20)) {
            goto next;
        }
        return (u32)battleSlot;
    case 2:
    case 5:
        if (!has(unit, 1)) {
            goto next;
        }
        if (has(unit, 0x20)) {
            goto next;
        }
        if (has(unit, 4)) {
            goto next;
        }
        candidateUnits[n] = unit;
        n++;
        goto next;
    case 0:
    case 3:
    case 6:
        if (has(unit, 1)) {
            goto next;
        }
        if (has(unit, 0x20)) {
            goto next;
        }
        if (!has(unit, 4)) {
            candidateUnits[n] = unit;
            n++;
        }
        goto next;
    default:
        goto next;
    }
next:
    i++;
    battleSlot += 0x48;
cond:
    if (i < 0x12) goto body;
    if (n == 0) {
        return 0;
    }
    Array_SortRecordsWithWorkspace(sortScratch, candidateUnits, 4, n, Unit_CompareBattleSlotIndices);
    unit = 0;
    if (id == 0xfa || id == 0xfd) {
        i = 0;
        goto c1;
    b1:
        if (has(candidateUnits[i], 2)) {
            unit = candidateUnits[i];
            goto after1;
        }
        i++;
    c1:
        if (i < n) goto b1;
    }
after1:
    if (unit == 0 && id == 0xf8) {
        i = 0;
        goto c2;
    b2:
        if (nzb(Unit_GetProperty(candidateUnits[i], 4))) {
            unit = candidateUnits[i];
            goto after2;
        }
        i++;
    c2:
        if (i < n) goto b2;
    }
after2:
    if (unit == 0) {
        unit = candidateUnits[0];
    }
    return Unit_GetProperty(unit, 1);
}
