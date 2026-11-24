#include "types.h"

typedef struct {
    u8 p0[0xa];
    u16 flags;
} UnitFlagsView;

extern u8 *Unit_InitBattleSlot(UnitFlagsView *a);
extern void Battle_InsertUnitPointer(UnitFlagsView *a);

u8 *Unit_PlaceInBattle(UnitFlagsView *unit, u8 tileX, u8 tileY, u8 direction)
{
    u8 *battleSlot;

    if (unit == 0) return 0;
    unit->flags |= 8;
    battleSlot = Unit_InitBattleSlot(unit);
    battleSlot[8] = tileX;
    battleSlot[9] = tileY;
    battleSlot[0xa] = direction;
    Battle_InsertUnitPointer(unit);
    return battleSlot;
}
