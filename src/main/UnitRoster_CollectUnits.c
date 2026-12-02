#include "unit.h"
extern Unit *UnitRoster_GetArray(void);
extern u32 Unit_GetProperty(Unit *unit, u32 propertyId);
extern u32 Unit_TestFlagSafe(Unit *unit, u32 flagIndex);
extern s32 Unit_CompareAssignedNumbers(u32 *leftEntry, u32 *rightEntry);
extern void MI_CpuFill8(void *, u32, u32);
extern void Array_SortRecordsWithWorkspace(void *workspace, void *base, s32 recordSize, s32 recordCount, s32 (*compare)(u32 *, u32 *));
static inline BOOL z(Unit *unit) {
    return Unit_GetProperty(unit, 6) == 0;
}
static inline BOOL nz4(Unit *unit) {
    return Unit_GetProperty(unit, 4) != 0;
}
static inline BOOL has(Unit *unit, u32 flagMask) {
    return (Unit_GetProperty(unit, 8) & flagMask) != 0;
}
#pragma opt_strength_reduction off
#pragma opt_lifetimes off
s32 UnitRoster_CollectUnits(u32 *unitsOut, s32 max, s32 mode) {
    u32 sortableUnits[24];
    u8 sortScratch[100];
    Unit *unit;
    s32 i;
    s32 unitCount;
    s32 unitFlagsBits0And2And5Clear;
    s32 unitFlagsBits0And2Clear;
    unit = UnitRoster_GetArray();
    unitCount = 0;
    i = 0;
    goto cond;
body:
    if (z(unit)) goto next;
    unitFlagsBits0And2And5Clear = 0;
    unitFlagsBits0And2Clear = 0;
    if (!has(unit, 1)) {
        if (!has(unit, 4)) unitFlagsBits0And2Clear = 1;
    }
    if (unitFlagsBits0And2Clear != 0) {
        if (!has(unit, 0x20)) unitFlagsBits0And2And5Clear = 1;
    }
    if (unitFlagsBits0And2And5Clear == 0) goto next;
    if (mode == 0) {
        if (has(unit, 0x200)) goto next;
        if (Unit_TestFlagSafe(unit, 1) != 0) goto next;
    } else if (mode == 2) {
        if (nz4(unit)) goto next;
        if (has(unit, 0x200)) goto next;
    }
    if (unitsOut != 0) unitsOut[unitCount] = (u32)unit;
    unitCount++;
    if (unitCount > max) {
        unitCount = max;
        goto end;
    }
next:
    i++;
    unit++;
cond:
    if (i < max) goto body;
end:
    if (unitsOut != 0 && mode != 1) {
        if (unitCount > 2) {
            MI_CpuFill8(sortableUnits, 0, 0x60);
            if (unitCount > 0x18) unitCount = 0x18;
            i = 0;
            goto c1;
b1:
            sortableUnits[i] = unitsOut[i];
            i++;
c1:
            if (i < unitCount) goto b1;
            Array_SortRecordsWithWorkspace(sortScratch, sortableUnits, 4, unitCount, Unit_CompareAssignedNumbers);
            i = 0;
            goto c2;
b2:
            unitsOut[i] = sortableUnits[i];
            i++;
c2:
            if (i < unitCount) goto b2;
        }
    }
    return unitCount;
}
