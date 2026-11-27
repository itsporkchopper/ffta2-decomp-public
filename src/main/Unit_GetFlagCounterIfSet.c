#include "types.h"

extern s8 *Unit_GetBattleSlotProperty(s32 a, s32 b);
extern s32 Unit_TestFlag(s32 a, s32 b);

s32 Unit_GetFlagCounterIfSet(s32 a, s32 b, s32 c)
{
    s8 *p = Unit_GetBattleSlotProperty(a, 0x40);
    if (Unit_TestFlag(a, b) != 0) return p[c];
    return 0;
}
