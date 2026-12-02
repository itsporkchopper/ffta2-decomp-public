#include "unit.h"
#include "battle_slot.h"
extern BattleSlot *BattleSlot_GetArray(void);
extern Unit *BattleSlot_GetProperty(BattleSlot *battleSlot, u32 propertyId);
extern u32 Unit_GetProperty(Unit *unit, u32 propertyId);
extern s32 Unit_TestFlagSafe(Unit *unit, u32 flagIndex);
static inline BOOL z(Unit *unit) {
    return Unit_GetProperty(unit, 6) == 0;
}
static inline BOOL has(Unit *unit, u32 flagMask) {
    return (Unit_GetProperty(unit, 8) & flagMask) != 0;
}
s32 Battle_CountUnitsByDataGroup(u32 unitDataGroupId, s32 applyAdditionalFlagFilter) {
    BattleSlot *battleSlot;
    Unit *unit;
    s32 matchingUnitCount;
    s32 battleSlotIndex;
    s32 unitFlagsBits0And2And5Clear;
    s32 unitFlagsBits0And2Clear;
    battleSlot = BattleSlot_GetArray();
    matchingUnitCount = 0;
    battleSlotIndex = 0;
    goto cond;
body:
    unit = BattleSlot_GetProperty(battleSlot, 0x4a);
    if (z(unit)) goto next;
    if (has(unit, 0x20)) goto next;
    if (Unit_TestFlagSafe(unit, 1) != 0) goto next;
    if (Unit_TestFlagSafe(unit, 2) != 0) goto next;
    if (has(unit, 0x100)) goto next;
    if (applyAdditionalFlagFilter != 0) {
        unitFlagsBits0And2And5Clear = 0;
        unitFlagsBits0And2Clear = 0;
        if (!has(unit, 1)) {
            if (!has(unit, 4)) unitFlagsBits0And2Clear = 1;
        }
        if (unitFlagsBits0And2Clear != 0) {
            if (!has(unit, 0x20)) unitFlagsBits0And2And5Clear = 1;
        }
        if (unitFlagsBits0And2And5Clear != 0) goto next;
        if (has(unit, 4)) goto next;
    }
    if (unitDataGroupId == (Unit_GetProperty(unit, 5) & 0xff)) matchingUnitCount++;
next:
    battleSlotIndex++;
    battleSlot++;
cond:
    if (battleSlotIndex < 0x12) goto body;
    return matchingUnitCount;
}
