#include "types.h"
#include "unit.h"
extern u32 Unit_GetProperty(s32 unit, s32 propertyId);
BOOL Unit_AreOnOpposingSides(s32 a, s32 b)
{
    BOOL x = (Unit_GetProperty(b, 8) & UNIT_FLAG_ENEMY_SIDE) != 0;
    BOOL y = (Unit_GetProperty(a, 8) & UNIT_FLAG_ENEMY_SIDE) != 0;
    return y != x;
}
