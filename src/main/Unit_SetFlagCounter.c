#include "types.h"

extern u8 *SystemData_GetUnitFlagRecord(s32 a);
extern u8 *Unit_GetBattleSlotProperty(s32 a, s32 b);

void Unit_SetFlagCounter(s32 a, s32 b, u8 c)
{
    u8 *t = SystemData_GetUnitFlagRecord(b);
    u8 *p = Unit_GetBattleSlotProperty(a, 0x40);
    p[t[7]] = c;
}
