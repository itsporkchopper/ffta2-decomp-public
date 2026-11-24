#include "types.h"

BOOL EventScript_TestIntegerComparison(s32 x, s32 y, s32 c)
{
    s32 a = (c >> 1) & 1;
    s32 b = (c >> 2) & 1;
    s32 e = c & 1;
    if (a & b) return 0;
    if (a != 0) {
        if (e != 0) {
            if (x < y) goto z1;
            return 1;
        }
        if (x > y) return 1;
z1:
        return 0;
    }
    if (b != 0) {
        if (e != 0) {
            if (x > y) goto z2;
            return 1;
        }
        if (x < y) return 1;
z2:
        return 0;
    }
    if (e != 0) return x == y;
    return x != y;
}
