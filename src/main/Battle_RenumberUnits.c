#include "unit.h"
#include "battle_slot.h"
extern BattleSlot *BattleSlot_GetArray(void);
extern Unit *BattleSlot_GetProperty(BattleSlot *battleSlot, u32 propertyId);
extern u32 Unit_GetProperty(Unit *unit, u32 propertyId);
static inline BOOL z(Unit *unit) {
    return Unit_GetProperty(unit, 6) == 0;
}
static inline BOOL has(Unit *unit, u32 flagMask) {
    return (Unit_GetProperty(unit, 8) & flagMask) != 0;
}
void Battle_RenumberUnits(void) {
    BattleSlot *battleSlot = BattleSlot_GetArray();
    Unit *unit;
    s32 i;
    s32 nextAssignedNumber;
    nextAssignedNumber = 1;
    i = 0;
    goto cond;
body:
    unit = BattleSlot_GetProperty(battleSlot, 0x4a);
    if (z(unit)) goto next;
    if (has(unit, 1)) {
        unit->assignedNumber = nextAssignedNumber;
        nextAssignedNumber++;
        goto next;
    }
    if (has(unit, 4)) unit->assignedNumber = 0;
next:
    i++;
    battleSlot++;
cond:
    if (i < 0x12) goto body;
}
