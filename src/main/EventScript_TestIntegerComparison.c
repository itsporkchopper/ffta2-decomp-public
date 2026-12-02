#include "types.h"

BOOL EventScript_TestIntegerComparison(s32 x, s32 y, s32 comparison)
{
    s32 greaterBit = (comparison >> 1) & 1;
    s32 lessBit = (comparison >> 2) & 1;
    s32 equalBit = comparison & 1;
    if (greaterBit & lessBit) return 0;
    if (greaterBit != 0) {
        if (equalBit != 0) {
            if (x < y) goto z1;
            return 1;
        }
        if (x > y) return 1;
z1:
        return 0;
    }
    if (lessBit != 0) {
        if (equalBit != 0) {
            if (x > y) goto z2;
            return 1;
        }
        if (x < y) return 1;
z2:
        return 0;
    }
    if (equalBit != 0) return x == y;
    return x != y;
}
