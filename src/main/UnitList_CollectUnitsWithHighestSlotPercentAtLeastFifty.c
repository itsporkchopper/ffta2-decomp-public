#include "battle_slot.h"
extern BattleSlot *BattleSlot_GetArray(void);
extern u32 BattleSlot_GetProperty(BattleSlot *battleSlot, u32 propertyId);
extern u32 Unit_GetProperty(u32 unit, u32 propertyId);
extern s32 Unit_GetBattleSlotProperty(u32 unit, u32 propertyId);
extern void MI_CpuFill8(void *, u32, u32);
static inline BOOL z(u32 unit) {
    return Unit_GetProperty(unit, 6) == 0;
}
static inline BOOL has(u32 unit, u32 flagMask) {
    return (Unit_GetProperty(unit, 8) & flagMask) != 0;
}
#pragma opt_strength_reduction off
#pragma opt_lifetimes off
s32 UnitList_CollectUnitsWithHighestSlotPercentAtLeastFifty(u32 *unitsOut, s32 max) {
    u32 candidateUnits[12];
    s32 unitFlagsBits0And2And5Clear;
    BattleSlot *battleSlot;
    u32 unit;
    s32 candidateCount;
    s32 unitCount;
    s32 i;
    s32 highestSlotPercent;
    s32 unitFlagsBits0And2Clear;
    battleSlot = BattleSlot_GetArray();
    candidateCount = 0;
    unitCount = 0;
    highestSlotPercent = -1;
    MI_CpuFill8(candidateUnits, 0, 0x30);
    if (max > 12) max = 12;
    i = 0;
    goto cond;
body:
    unit = BattleSlot_GetProperty(battleSlot, 0x4a);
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
    candidateUnits[candidateCount] = unit;
    candidateCount++;
    if (candidateCount > 12) {
        candidateCount = max;
        goto end;
    }
next:
    i++;
    battleSlot++;
cond:
    if (i < 0x12) goto body;
end:
    i = 0;
    goto c1;
b1:
    {
        s32 slotPercent = Unit_GetBattleSlotProperty(candidateUnits[i], 0x35);
        if (highestSlotPercent < slotPercent) highestSlotPercent = slotPercent;
    }
    i++;
c1:
    if (i < candidateCount) goto b1;
    if (highestSlotPercent < 0x32) goto done;
    i = 0;
    goto c2;
b2:
    unit = candidateUnits[i];
    if (Unit_GetBattleSlotProperty(unit, 0x35) < highestSlotPercent) goto n2;
    if (unitsOut != 0) unitsOut[unitCount] = unit;
    unitCount++;
    if (unitCount > max) {
        unitCount = max;
        goto done;
    }
n2:
    i++;
c2:
    if (i < candidateCount) goto b2;
done:
    return unitCount;
}
