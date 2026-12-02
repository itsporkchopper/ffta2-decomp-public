#include "unit.h"
#include "battle_slot.h"
#pragma opt_lifetimes off

extern u32 Unit_GetProperty(Unit *unit, u32 propertyId);
extern void MI_CpuFill8(void *destination, u32 fillValue, u32 byteCount);
extern Unit *UnitRoster_GetArray(void);
extern BattleSlot *BattleSlot_GetArray(void);
extern Unit *BattleSlot_GetProperty(BattleSlot *battleSlot, u32 propertyId);
extern s32 Unit_CheckGeneratedNameCollision(Unit *unit, Unit *otherUnit);
extern u16 Unit_GenerateNameMessageId(Unit *unit);

static inline BOOL z6(Unit *unit)
{
    return Unit_GetProperty(unit, 6) == 0;
}

static inline BOOL nz4(Unit *unit)
{
    return Unit_GetProperty(unit, 4) != 0;
}

void Unit_RerollDuplicateName(Unit *unit, s32 includeBattleUnits)
{
    u16 otherNameMessages[0x2a];
    s32 comparisonResult;
    Unit *battleUnit;
    s32 k;
    Unit *rosterUnit;
    s32 otherNameIndex;
    BattleSlot *battleSlotCursor;
    s32 otherNameCount;
    s32 found;
    u16 candidateNameMessageId;

    otherNameCount = 0;
    found = 0;
    if (z6(unit)) return;
    if (nz4(unit)) return;
    if (unit->nameMessageAndFlag & 0x8000) return;
    MI_CpuFill8(otherNameMessages, 0, 0x54);
    rosterUnit = UnitRoster_GetArray();
    otherNameIndex = 0;
    goto c1;
b1:
    comparisonResult = Unit_CheckGeneratedNameCollision(unit, rosterUnit);
    if (comparisonResult == 1) {
        found = 1;
    } else if (comparisonResult == 0) {
        otherNameMessages[otherNameCount] = Unit_GetProperty(rosterUnit, 9);
        otherNameCount++;
    }
    otherNameIndex++;
    rosterUnit++;
c1:
    if (otherNameIndex < 0x18) goto b1;
    if (includeBattleUnits != 0) {
        battleSlotCursor = BattleSlot_GetArray();
        otherNameIndex = 0;
        goto c2;
    b2:
        battleUnit = BattleSlot_GetProperty(battleSlotCursor, 0x4a);
        comparisonResult = Unit_CheckGeneratedNameCollision(unit, battleUnit);
        if (comparisonResult == 1) {
            found = 1;
        } else if (comparisonResult == 0) {
            otherNameMessages[otherNameCount] = Unit_GetProperty(battleUnit, 9);
            otherNameCount++;
        }
        otherNameIndex++;
        battleSlotCursor++;
    c2:
        if (otherNameIndex < 0x12) goto b2;
    }
    if (found == 0) return;
    k = 0;
    goto c3;
b3:
    candidateNameMessageId = Unit_GenerateNameMessageId(unit);
    found = 0;
    otherNameIndex = 0;
    goto c4;
b4:
    if (candidateNameMessageId == otherNameMessages[otherNameIndex]) {
        found = 1;
        goto e4;
    }
    otherNameIndex++;
c4:
    if (otherNameIndex < otherNameCount) goto b4;
e4:
    if (found == 0) {
        unit->nameMessageAndFlag = candidateNameMessageId;
        return;
    }
    k++;
c3:
    if (k < 0x2a) goto b3;
    unit->nameMessageAndFlag = Unit_GenerateNameMessageId(unit);
}
