#include "types.h"
extern u32 Unit_GetProperty(u32 unit, s32 k);
extern s32 Unit_AreFlagsAllowedForAbility(u32 a, u32 b);
s32 Unit_AreCurrentFlagsAllowedForAbility(u32 o, u32 b)
{
    return Unit_AreFlagsAllowedForAbility(Unit_GetProperty(o, 0x27), b);
}
