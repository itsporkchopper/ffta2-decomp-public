#include "types.h"

u32 Math_PowU32(u32 base, u32 exp)
{
    u32 i;
    u32 result = 1;
    if (exp == 0) {
        return 1;
    }
    i = 0;
    goto cond;
body:
    result = result * base;
    i++;
cond:
    if (i < exp) goto body;
    return result;
}
