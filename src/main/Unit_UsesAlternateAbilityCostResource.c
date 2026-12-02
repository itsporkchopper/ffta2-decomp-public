#include "types.h"

extern u32 Unit_GetProperty(void *unit, s32 propertyId);

BOOL Unit_UsesAlternateAbilityCostResource(void *r)
{
    return Unit_GetProperty(r, 0x29) == 0x36a;
}
