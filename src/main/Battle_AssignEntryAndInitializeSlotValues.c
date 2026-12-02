#pragma opt_lifetimes off
#include "unit.h"
#include "battle_slot.h"
extern BattleSlot *BattleSlot_GetArray(void);
extern u32 BattleSlot_GetProperty(BattleSlot *battleSlot, u32 propertyId);
extern u32 Unit_GetProperty(Unit *unit, u32 propertyId);
static inline BOOL z(Unit *unit) {
    return Unit_GetProperty(unit, 6) == 0;
}
static inline BOOL has(Unit *unit, u32 flagMask) {
    return (Unit_GetProperty(unit, 8) & flagMask) != 0;
}
#pragma opt_strength_reduction off
void Battle_AssignEntryAndInitializeSlotValues(u16 entryId) {
    s32 unitFlagsBits5And12Set;
    BattleSlot *battleSlot;
    Unit *unit;
    s32 i;
    s32 unitFlagsBits0And2And5Clear;
    s32 unitFlagsBits0And2Clear;
    s32 zero;
    battleSlot = BattleSlot_GetArray();
    i = 0;
    goto c1;
b1:
    unit = (Unit *)BattleSlot_GetProperty(battleSlot, 0x4a);
    if (z(unit)) goto n1;
    unitFlagsBits0And2And5Clear = 0;
    unitFlagsBits0And2Clear = 0;
    if (!has(unit, 1)) {
        if (!has(unit, 4)) unitFlagsBits0And2Clear = 1;
    }
    if (unitFlagsBits0And2Clear != 0) {
        if (!has(unit, 0x20)) unitFlagsBits0And2And5Clear = 1;
    }
    if (unitFlagsBits0And2And5Clear != 0) unit->assignedEntryId = entryId;
n1:
    i++;
    battleSlot++;
c1:
    if (i < 0x12) goto b1;
    battleSlot = BattleSlot_GetArray();
    i = zero = 0;
    goto c2;
b2:
    unit = (Unit *)BattleSlot_GetProperty(battleSlot, 0x4a);
    if (z(unit)) goto n2;
    if (has(unit, 0x40)) goto n2;
    unitFlagsBits5And12Set = 0;
    if (has(unit, 0x20)) {
        if (has(unit, 0x1000)) unitFlagsBits5And12Set = 1;
    }
    if (unitFlagsBits5And12Set != 0) goto n2;
    battleSlot->unk_04 = Unit_GetProperty(unit, 0x1d);
    battleSlot->unk_06 = zero;
n2:
    i++;
    battleSlot++;
c2:
    if (i < 0x12) goto b2;
}
