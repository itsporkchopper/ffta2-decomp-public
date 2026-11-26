#include "types.h"

extern s32 Unit_GetProperty(s32, s32);

s32 UnitSort_CompareAssignedNumbers(s32 *a, s32 *b) {
    s32 y = *b;
    s32 x = Unit_GetProperty(*a, 7);
    return x - Unit_GetProperty(y, 7);
}
