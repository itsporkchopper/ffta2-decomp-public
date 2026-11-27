#include "types.h"

extern void Battle_BuildUnitOrderWithDefaultCost(s32 *out, s32 a, s32 b, s32 c);
extern s32 Unit_TestFlag(s32 a, s32 b);
extern void Unit_SetFlag(s32 a, s32 b, s32 c);
extern u8 *Unit_GetProperty(s32 a, s32 b);

void Battle_SetUnitReadinessAboveOrderLeader(s32 x)
{
    s32 buf[18];
    s32 a, h;
    u8 *p;
    Battle_BuildUnitOrderWithDefaultCost(buf, 0, 0x12, 0);
    a = buf[0];
    if (Unit_TestFlag(a, 4) != 0) {
        Unit_SetFlag(a, 4, 0);
        Battle_BuildUnitOrderWithDefaultCost(buf, 0, 0x12, 0);
        a = buf[0];
    }
    if (a == x) return;
    h = *(s16 *)(Unit_GetProperty(a, 1) + 0x12);
    p = Unit_GetProperty(x, 1);
    if (h > 100) *(s16 *)(p + 0x12) = h + 10;
    else *(s16 *)(p + 0x12) = 0x6e;
}
