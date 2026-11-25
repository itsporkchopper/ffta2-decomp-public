#include "types.h"

extern u32 Math_PowU32(u32, u32);

u32 Text_ExtractDecimalFieldDigit(u32 value, u32 position)
{
    u32 modulus = Math_PowU32(10, position);
    u32 divisor = Math_PowU32(10, position - 1);
    return value % modulus / divisor;
}
