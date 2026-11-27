#include "types.h"

extern s32 Unit_CalculateDerivedProperty(s32, s32, s32);
extern s32 UnitSort_CompareAssignedNumbers(s32 *, s32 *);

s32 UnitSort_CompareBaseReadinessIncrementDescending(s32 *a, s32 *b) {
    s32 x = *b;
    s32 q = Unit_CalculateDerivedProperty(*a, 0, 0x11);
    s32 d = Unit_CalculateDerivedProperty(x, 0, 0x11) - q;
    if (d != 0) {
        return d;
    }
    return UnitSort_CompareAssignedNumbers(a, b);
}
