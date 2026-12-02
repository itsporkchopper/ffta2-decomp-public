#include "types.h"
extern u32 Dir_FromDelta(s32 deltaX, s32 deltaY);
s32 Dir_CompareDeltaDirections(s8 *firstDeltaPair, s8 *secondDeltaPair)
{
    u32 x = Dir_FromDelta(firstDeltaPair[0], firstDeltaPair[1]);
    u32 y = Dir_FromDelta(secondDeltaPair[0], secondDeltaPair[1]);
    if (x < y) return -1;
    if (x > y) return 1;
    return 0;
}
