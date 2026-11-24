#include "types.h"
extern u8 *Unit_GetBattleSlotProperty(s32 a, s32 b);
BOOL func_02062208(s32 a)
{
    return Unit_GetBattleSlotProperty(a, 0x45)[1] == 2;
}
