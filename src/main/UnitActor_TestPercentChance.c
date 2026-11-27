#include "types.h"
extern u16 UnitActor_NextRandomU16ByUnit(s32 a);
BOOL UnitActor_TestPercentChance(s32 a, s32 b)
{
    s32 v;
    if (b >= 100) return 1;
    if (b <= 0) return 0;
    v = UnitActor_NextRandomU16ByUnit(a);
    return v % 10000 <= b * 100;
}
