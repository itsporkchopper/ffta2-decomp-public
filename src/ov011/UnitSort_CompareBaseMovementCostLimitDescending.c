#include "types.h"

extern s32 Unit_CalculateDerivedProperty(s32, s32, s32);
extern s32 UnitSort_CompareAssignedNumbers(s32 *, s32 *);

s32 UnitSort_CompareBaseMovementCostLimitDescending(s32 *a, s32 *b) {
    s32 x = *b;
    s32 q = Unit_CalculateDerivedProperty(*a, 0, 0x5d);
    s32 d = Unit_CalculateDerivedProperty(x, 0, 0x5d) - q;
    if (d != 0) {
        return d;
    }
    return UnitSort_CompareAssignedNumbers(a, b);
}
