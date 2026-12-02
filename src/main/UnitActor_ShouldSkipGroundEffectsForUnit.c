#include "types.h"
extern u32 Unit_GetProperty(u32, u32);
BOOL UnitActor_ShouldSkipGroundEffectsForUnit(u32 unit)
{
    u32 unitType = Unit_GetProperty(unit, 6);
    if (unitType != 0x89 && unitType != 0x8a && unitType != 0x88 && unitType != 0x82 && unitType != 0x84) goto no;
    return 1;
no:
    return 0;
}
