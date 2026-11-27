#include "types.h"

s32 Color_CalculateLumaFx32(s32 a, s32 b, s32 c)
{
    return a * 0x4c9 + b * 0x964 + c * 0x1d3;
}
