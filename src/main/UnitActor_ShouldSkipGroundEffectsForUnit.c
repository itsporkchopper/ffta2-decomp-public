#include "types.h"
extern u32 Unit_GetProperty(u32, u32);
BOOL UnitActor_ShouldSkipGroundEffectsForUnit(u32 a)
{
    u32 v = Unit_GetProperty(a, 6);
    if (v != 0x89 && v != 0x8a && v != 0x88 && v != 0x82 && v != 0x84) goto no;
    return 1;
no:
    return 0;
}
