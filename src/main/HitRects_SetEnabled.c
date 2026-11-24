#include "types.h"

void HitRects_SetEnabled(u8 *a, u8 b)
{
    a[0x142] = b & 1;
}
