#include "unit.h"
#include "battle_slot.h"
extern u32 Unit_GetProperty(Unit *unit, u32 propertyId);
extern u32 Unit_TestFlagSafe(Unit *unit, u32 flagId);
extern u32 BattleSlot_GetProperty(BattleSlot *battleSlot, u32 propertyId);
static inline BOOL z(Unit *unit) {
    return Unit_GetProperty(unit, 6) == 0;
}
static inline BOOL has(Unit *unit, u32 flagMask) {
    return (Unit_GetProperty(unit, 8) & flagMask) != 0;
}
void Unit_IncrementTurnStartCount(Unit *unit) {
    BattleSlot *battleSlot;
    u32 nextTurnStartCount;
    if (z(unit)) return;
    if (has(unit, 0x40)) return;
    if (Unit_TestFlagSafe(unit, 1) != 0) return;
    battleSlot = (BattleSlot *)Unit_GetProperty(unit, 1);
    if (battleSlot == 0) return;
    nextTurnStartCount = BattleSlot_GetProperty(battleSlot, 0x31) + 1;
    if (nextTurnStartCount > 0xff) nextTurnStartCount = 0xff;
    battleSlot->turnStartCount = nextTurnStartCount;
}
