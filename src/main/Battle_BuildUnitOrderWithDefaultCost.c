#include "types.h"

extern void Battle_BuildUnitOrder(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g);

void Battle_BuildUnitOrderWithDefaultCost(s32 a, s32 b, s32 c, s32 d)
{
    Battle_BuildUnitOrder(a, b, c, d, 0, 0, 0x32);
}
