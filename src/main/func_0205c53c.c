#include "types.h"

extern u32 Unit_GetBattleSlotProperty(void *, s32);
extern s32 func_020475bc(s8, s8);

BOOL func_0205c53c(void *a, s32 b, s32 c)
{
    u8 x = Unit_GetBattleSlotProperty(a, 0x2e);
    u8 y = Unit_GetBattleSlotProperty(a, 0x2f);
    return func_020475bc(b - x, c - y) != 0;
}
