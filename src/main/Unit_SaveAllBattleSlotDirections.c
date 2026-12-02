#include "battle_slot.h"
extern BattleSlot *BattleSlot_GetArray(void);
extern void Unit_SaveBattleSlotDirection();
void Unit_SaveAllBattleSlotDirections(void)
{
    BattleSlot *battleSlot = BattleSlot_GetArray();
    s32 i = 0;
    goto cond;
body:
    Unit_SaveBattleSlotDirection(battleSlot);
    i++;
    battleSlot++;
cond:
    if (i < 0x12) goto body;
}
