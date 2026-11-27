#include "types.h"

extern s32 abs(s32);

s32 Battle_CompareDestinationOffsetsByDistanceBand(s8 *a, s8 *b)
{
    s16 x = abs(a[0]) + abs(a[1]) - 3;
    s16 y = abs(b[0]) + abs(b[1]) - 3;
    if (x == y) {
        return 0;
    }
    if (x < 0) {
        if (y < 0) {
            if (abs(x) > abs(y)) {
                return 1;
            }
            return -1;
        }
        return 1;
    }
    if (y < 0) {
        return -1;
    }
    if (x < y) {
        return -1;
    }
    return 1;
}
