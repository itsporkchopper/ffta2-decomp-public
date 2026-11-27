#include "types.h"

extern s32 Unit_GetProperty(s32, s32);
extern s32 UnitSort_CompareAssignedNumbers(s32 *, s32 *);

s32 UnitSort_CompareMaximumSecondaryResourceDescending(s32 *a, s32 *b) {
    s32 x = *b;
    s32 y = *a;
    s32 d = Unit_GetProperty(x, 0x20) - Unit_GetProperty(y, 0x20);
    if (d != 0) {
        return d;
    }
    return UnitSort_CompareAssignedNumbers(a, b);
}
