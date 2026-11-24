#include "types.h"

extern u8 *BattleSlot_GetArray(void);

u8 *func_020b5874(s32 n)
{
    s32 i = n - 1;

    if (i < 0 || i > 0x11) {
        return BattleSlot_GetArray();
    }
    return BattleSlot_GetArray() + (n - 1) * 0x48;
}
