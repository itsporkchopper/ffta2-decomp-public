#include "unit.h"
#include "battle_slot.h"

extern BattleSlot *Unit_InitBattleSlot(Unit *unit);
extern void Battle_InsertUnitPointer(Unit *unit);

BattleSlot *Unit_PlaceInBattle(Unit *unit, u8 tileX, u8 tileY, u8 direction)
{
    BattleSlot *battleSlot;

    if (unit == 0) return 0;
    unit->flags |= 8;
    battleSlot = Unit_InitBattleSlot(unit);
    battleSlot->tileX = tileX;
    battleSlot->tileY = tileY;
    battleSlot->facingDirection = direction;
    Battle_InsertUnitPointer(unit);
    return battleSlot;
}
