#include "battle_slot.h"

extern BattleSlot *BattleSlot_GetArray(void);
extern u32 BattleSlot_GetProperty(void *battleSlot, s32 propertyId);
extern u32 Unit_GetProperty(void *unit, s32 propertyId);
extern u32 Unit_TestFlagSafe(void *unit, s32 flagIndex);
extern void MI_CpuFill8(void *destination, s32 fillValue, s32 byteCount);
extern void Array_SortRecordsWithWorkspace(void *workspace, void *base, s32 recordSize, s32 recordCount, void *compare);
extern s32 Unit_CompareBattleSlotIndices(void *leftUnitEntry, void *rightUnitEntry);

static inline BOOL isz(void *unit)
{
    return Unit_GetProperty(unit, 6) == 0;
}

static inline BOOL nzb(s32 value)
{
    switch (value) {
    default:
        return 1;
    case 0:
        return 0;
    }
}

static inline BOOL has(void *unit, u32 flagMask)
{
    return (Unit_GetProperty(unit, 8) & flagMask) != 0;
}

#pragma opt_lifetimes off
#pragma opt_common_subs off
u32 BattleSlot_FindBySelectionPolicy(s32 selector)
{
    void *candidateUnits[18];
    u8 sortScratch[0x64];
    BattleSlot *battleSlot;
    void *unit;
    s32 i;
    s32 candidateUnitCount;
    s32 koOrFlag0x9Or0xbSet;
    s32 koOrFlag0x9Set;

    battleSlot = BattleSlot_GetArray();
    candidateUnitCount = 0;
    MI_CpuFill8(candidateUnits, 0, 0x48);
    i = 0;
    goto cond;
body:
    unit = (void *)BattleSlot_GetProperty(battleSlot, 0x4a);
    if (isz(unit)) {
        goto next;
    }
    if (selector >= 0xfc) {
        koOrFlag0x9Or0xbSet = 1;
        koOrFlag0x9Set = 1;
        if (Unit_TestFlagSafe(unit, 1) == 0) {
            if (Unit_TestFlagSafe(unit, 9) == 0) {
                koOrFlag0x9Set = 0;
            }
        }
        if (koOrFlag0x9Set == 0) {
            if (Unit_TestFlagSafe(unit, 0xb) == 0) {
                koOrFlag0x9Or0xbSet = 0;
            }
        }
        if (nzb(koOrFlag0x9Or0xbSet)) {
            goto next;
        }
    }
    switch (selector - 0xf8) {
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
        candidateUnits[candidateUnitCount] = unit;
        candidateUnitCount++;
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
            candidateUnits[candidateUnitCount] = unit;
            candidateUnitCount++;
        }
        goto next;
    default:
        goto next;
    }
next:
    i++;
    battleSlot++;
cond:
    if (i < 0x12) goto body;
    if (candidateUnitCount == 0) {
        return 0;
    }
    Array_SortRecordsWithWorkspace(sortScratch, candidateUnits, 4, candidateUnitCount, Unit_CompareBattleSlotIndices);
    unit = 0;
    if (selector == 0xfa || selector == 0xfd) {
        i = 0;
        goto c1;
    b1:
        if (has(candidateUnits[i], 2)) {
            unit = candidateUnits[i];
            goto after1;
        }
        i++;
    c1:
        if (i < candidateUnitCount) goto b1;
    }
after1:
    if (unit == 0 && selector == 0xf8) {
        i = 0;
        goto c2;
    b2:
        if (nzb(Unit_GetProperty(candidateUnits[i], 4))) {
            unit = candidateUnits[i];
            goto after2;
        }
        i++;
    c2:
        if (i < candidateUnitCount) goto b2;
    }
after2:
    if (unit == 0) {
        unit = candidateUnits[0];
    }
    return Unit_GetProperty(unit, 1);
}
