#include "types.h"

extern s32 Unit_ResolveSelector(u32);
extern s32 Unit_GetProperty(s32, s32);
extern u32 _u32_div_f(u32, u32);

u32 EventScript_QueryUnitPrimaryResourcePercentage(u32 unitSelector)
{
    s32 unit = Unit_ResolveSelector(unitSelector & 0xff);
    s32 currentPrimaryResource = Unit_GetProperty(unit, 0x1d);
    s32 maximumPrimaryResource = Unit_GetProperty(unit, 0x1e);
    return _u32_div_f(currentPrimaryResource * 100, maximumPrimaryResource);
}
