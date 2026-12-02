#include "battle_slot.h"

extern void **Battle_GetUnitTable(void);
extern BattleSlot *Unit_GetProperty(void *unit, u32 propertyId);

void *Battle_FindUnitAtTile(u32 tileX, u32 tileY)
{
    void **battleUnits;
    BattleSlot *battleSlot;
    s32 battleUnitIndex;

    battleUnits = Battle_GetUnitTable();
    battleUnitIndex = 0;
    goto cond;
body:
    if (battleUnits[battleUnitIndex] != 0) {
        battleSlot = Unit_GetProperty(battleUnits[battleUnitIndex], 1);
        if (battleSlot->tileX == tileX && battleSlot->tileY == tileY) return battleUnits[battleUnitIndex];
    }
    battleUnitIndex++;
cond:
    if (battleUnitIndex < 0x12) goto body;
    return 0;
}
