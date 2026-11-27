#include "types.h"
extern u32 Dir_FromDelta(s32 a, s32 b);
s32 Dir_CompareDeltaDirections(s8 *a, s8 *b)
{
    u32 x = Dir_FromDelta(a[0], a[1]);
    u32 y = Dir_FromDelta(b[0], b[1]);
    if (x < y) return -1;
    if (x > y) return 1;
    return 0;
}
