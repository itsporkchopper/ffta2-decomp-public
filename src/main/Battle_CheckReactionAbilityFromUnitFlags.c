#include "types.h"
extern u32 Unit_GetProperty(u32, u32);
extern u32 Battle_CheckReactionAbilityWithFlagSet(u32, u32, u32, u32, s32, s32, u32, u32, u32);
u32 Battle_CheckReactionAbilityFromUnitFlags(u32 a, u32 b, u32 c, u32 d, s8 e, s8 f, u16 g, u32 h)
{
    return Battle_CheckReactionAbilityWithFlagSet(a, b, c, d, e, f, g, h, Unit_GetProperty(b, 0x27));
}
