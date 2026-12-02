#include "battle_slot.h"

extern BattleSlot *BattleSlot_GetArray(void);

BattleSlot *BattleSlot_GetByOneBasedIndex(s32 slotNumber)
{
    s32 slotIndex = slotNumber - 1;

    if (slotIndex < 0 || slotIndex > 0x11) {
        return BattleSlot_GetArray();
    }
    return BattleSlot_GetArray() + (slotNumber - 1);
}
