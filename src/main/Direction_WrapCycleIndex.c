#include "types.h"
s32 Direction_WrapCycleIndex(s32 n)
{
top:
    if (n < 0) n += 4;
    if (n >= 4) n -= 4;
    if (n < 0) goto top;
    if (n >= 4) goto top;
    return n;
}
