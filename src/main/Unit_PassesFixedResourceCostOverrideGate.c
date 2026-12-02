#include "types.h"
extern u32 Unit_GetProperty(u32 unit, s32 k);
BOOL Unit_PassesFixedResourceCostOverrideGate(u32 o)
{
    if (Unit_GetProperty(o, 0x1f) < 0xa) return 0;
    return Unit_GetProperty(o, 0x29) == 0x368;
}
