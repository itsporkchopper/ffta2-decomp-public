#include "types.h"
extern u8 *Unit_GetBattleSlotProperty(u32, u32);
u32 func_02064bb4(u32 a)
{
    return Unit_GetBattleSlotProperty(a, 0x45)[1] == 4;
}
