#include "types.h"
extern u32 Unit_GetBattleSlotProperty(u32 a, u32 b);
extern u32 func_020b58a8(u8);
u32 func_020669c4(u32 a)
{
    u8 r = Unit_GetBattleSlotProperty(a, 0x44);
    if (r == 0)
        return 0;
    return func_020b58a8(r);
}
