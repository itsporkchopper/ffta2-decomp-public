#include "types.h"
extern u32 Unit_GetBattleSlotProperty(u32 a, s32 b);
extern void *func_020597e8(void *a, u32 b, s32 c, u32 d, s32 e);
void *func_02059a0c(void *a, u32 b)
{
    return func_020597e8(a, b, 0xff, Unit_GetBattleSlotProperty(b, 0x30) & 0xff, 0x104);
}
