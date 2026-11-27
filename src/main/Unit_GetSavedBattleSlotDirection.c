#include "types.h"
extern u8 *func_020bca7c(void);
u8 Unit_GetSavedBattleSlotDirection(u32 i)
{
    u8 *p = func_020bca7c() + 0x1d8;
    u8 *q = p + 0x1400;
    if (i >= 0x12) i = 0x11;
    return q[i];
}
