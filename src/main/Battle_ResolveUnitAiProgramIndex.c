#include "types.h"
extern s32 Unit_GetBattleSlotProperty(void *, s32);
extern s32 Unit_TestFlag(void *, s32);
s32 Battle_ResolveUnitAiProgramIndex(void *s)
{
    s32 r = Unit_GetBattleSlotProperty(s, 0x39);
    switch (r) {
    case 2:
    case 3:
    case 0x12:
    case 0x13:
        break;
    default:
        if (Unit_TestFlag(s, 0xa) != 0) r = 0;
        if (Unit_TestFlag(s, 0x1d) != 0 || Unit_TestFlag(s, 0x1e) != 0) r = 0xff;
        break;
    }
    return r;
}
