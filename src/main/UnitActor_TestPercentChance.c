#include "types.h"
extern u16 UnitActor_NextRandomU16ByUnit(s32 unit);
BOOL UnitActor_TestPercentChance(s32 unit, s32 probability)
{
    s32 randomValue;
    if (probability >= 100) return 1;
    if (probability <= 0) return 0;
    randomValue = UnitActor_NextRandomU16ByUnit(unit);
    return randomValue % 10000 <= probability * 100;
}
