#include "types.h"

extern u32 func_0208592c(u32, u32);

u32 Text_ExtractDecimalFieldDigit(u32 value, u32 position)
{
    u32 modulus = func_0208592c(10, position);
    u32 divisor = func_0208592c(10, position - 1);
    return value % modulus / divisor;
}
