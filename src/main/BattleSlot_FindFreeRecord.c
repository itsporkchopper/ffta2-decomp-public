#include "battle_slot.h"

extern BattleSlot *BattleSlot_GetArray(void);
extern void *BattleSlot_GetProperty(void *battleSlot, u32 propertyId);

BattleSlot *BattleSlot_FindFreeRecord(u8 *slotIndexOut)
{
    BattleSlot *battleSlot;
    u32 i;

    battleSlot = BattleSlot_GetArray();
    i = 0;
    goto cond;
body:
    if (BattleSlot_GetProperty(battleSlot, 0x4a) == 0) {
        if (slotIndexOut != 0) *slotIndexOut = i;
        return battleSlot;
    }
    i++;
    battleSlot++;
cond:
    if ((s32)i < 0x12) goto body;
    return 0;
}
