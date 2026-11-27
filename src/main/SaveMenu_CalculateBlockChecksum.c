#include "types.h"

s32 SaveMenu_CalculateBlockChecksum(s8 *p, s32 n)
{
    s32 i;
    s32 sum;
    i = sum = 0;
    goto c;
b:
    sum += p[i] + (n - i);
    i++;
c:
    if (i < n) goto b;
    return sum;
}
