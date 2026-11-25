#include "types.h"

extern u32 func_0208592c(u32, u32);

u32 Text_ExtractDecimalFieldDigit(u32 v, u32 n)
{
    u32 a = func_0208592c(10, n);
    u32 b = func_0208592c(10, n - 1);
    return v % a / b;
}
