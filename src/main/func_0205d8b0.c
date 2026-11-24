#include "types.h"
extern u32 Unit_GetBattleSlotProperty(void *a, s32 b);
extern u32 func_020b58a8(u32 a);
u32 func_0205d8b0(void *o)
{
    u8 v = Unit_GetBattleSlotProperty(o, 0x42);
    if (v == 0) return 0;
    return func_020b58a8(v);
}
