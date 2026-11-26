#include "types.h"
void WorldMapMini_WriteTwoDigitTiles(u16 *buf, s32 a, s32 b, s32 n)
{
    s32 i;
    s32 hi;
    s32 lo;
    u16 *p;
    i = a + b * 32;
    p = buf + i;
    hi = n / 10;
    *p = (hi + 0x2c0) | 0x5000;
    lo = n % 10;
    p[1] = (lo + 0x2c0) | 0x5000;
    p[32] = (hi + 0x2e0) | 0x5000;
    p[33] = (lo + 0x2e0) | 0x5000;
}
