#include "types.h"

extern u8 *BattleSlot_GetArray(void);

u8 *BattleSlot_GetByOneBasedIndex(s32 slotNumber)
{
    s32 i = slotNumber - 1;

    if (i < 0 || i > 0x11) {
        return BattleSlot_GetArray();
    }
    return BattleSlot_GetArray() + (slotNumber - 1) * 0x48;
}
