#include "types.h"

s32 SaveMenu_CalculateBlockChecksum(s8 *data, s32 length)
{
    s32 i;
    s32 sum;
    i = sum = 0;
    goto c;
b:
    sum += data[i] + (length - i);
    i++;
c:
    if (i < length) goto b;
    return sum;
}
