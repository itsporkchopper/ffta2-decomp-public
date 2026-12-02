#include "types.h"
extern u32 EfxCommon_CreateInstanceHandle(u32, u32, u32);
u32 Title_CreateEffectInstanceHandle(u32 sequenceResourceIndex, u32 b, u32 spriteAlphaMultiplierAddress)
{
    return EfxCommon_CreateInstanceHandle(sequenceResourceIndex, b, spriteAlphaMultiplierAddress);
}
