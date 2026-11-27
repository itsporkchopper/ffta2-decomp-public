#include "types.h"

extern s32 Unit_ResolveSelector(u32);
extern s32 Unit_GetProperty(s32, s32);
extern u32 _u32_div_f(u32, u32);

u32 EventScript_QueryUnitPrimaryResourcePercentage(u32 a)
{
    s32 h = Unit_ResolveSelector(a & 0xff);
    s32 x = Unit_GetProperty(h, 0x1d);
    s32 y = Unit_GetProperty(h, 0x1e);
    return _u32_div_f(x * 100, y);
}
