#include "battle_slot.h"

extern BattleSlot *BattleSlot_GetArray(void);
extern void *BattleSlot_GetProperty(void *, s32);
extern void Unit_MarkAdjacentTileFlagCodes(void *);

void Unit_MarkAllBattleSlotAdjacentTileCodes(void)
{
    BattleSlot *battleSlot = BattleSlot_GetArray();
    s32 i = 0;
    goto cond;
body:
    Unit_MarkAdjacentTileFlagCodes(BattleSlot_GetProperty(battleSlot, 0x4a));
    i++;
    battleSlot++;
cond:
    if (i < 0x12) goto body;
}
