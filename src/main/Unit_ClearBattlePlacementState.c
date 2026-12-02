#include "unit.h"
#include "battle_slot.h"
extern u32 Unit_GetProperty(void *unit, s32 propertyId);
static inline BOOL tst(void *unit) { return (Unit_GetProperty(unit, 8) & UNIT_FLAG_ENEMY_SIDE) != 0; }
void Unit_ClearBattlePlacementState(Unit *unit)
{
    BattleSlot *battleSlot;
    unit->currentPrimaryResource = 0;
    if (tst(unit)) return;
    battleSlot = (BattleSlot *)Unit_GetProperty(unit, 1);
    battleSlot->tileY = 0xff;
    battleSlot->tileX = 0xff;
}
