#include "types.h"
#pragma opt_strength_reduction off
#pragma opt_propagation off
s32 Array_ContainsBytePair(u8 *tilePairs, s32 n, u32 tileX, u32 tileY)
{
    s32 i = 0;
    s32 k;
    goto cond;
body:
    k = i << 1;
    if (tileX == tilePairs[i * 2] && tileY == *(tilePairs + k + 1)) return 1;
    i++;
cond:
    if (i < n) goto body;
    return 0;
}
#pragma opt_strength_reduction reset
