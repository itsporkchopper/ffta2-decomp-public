#include "types.h"

s32 Color_CalculateLumaFx32(s32 a, s32 green, s32 blue)
{
    return a * 0x4c9 + green * 0x964 + blue * 0x1d3;
}
