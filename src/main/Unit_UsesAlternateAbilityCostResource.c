#include "types.h"

extern u32 Unit_GetProperty(void *r, s32 id);

BOOL Unit_UsesAlternateAbilityCostResource(void *r)
{
    return Unit_GetProperty(r, 0x29) == 0x36a;
}
