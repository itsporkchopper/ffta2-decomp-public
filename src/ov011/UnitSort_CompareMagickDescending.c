#include "types.h"

extern s32 Unit_CalculateDerivedProperty(s32, s32, s32);
extern s32 UnitSort_CompareAssignedNumbers(s32 *, s32 *);

s32 UnitSort_CompareMagickDescending(s32 *leftUnitEntry, s32 *rightUnitEntry) {
    s32 rightUnit = *rightUnitEntry;
    s32 leftMagick = Unit_CalculateDerivedProperty(*leftUnitEntry, 0, 0x23);
    s32 magickDifference = Unit_CalculateDerivedProperty(rightUnit, 0, 0x23) - leftMagick;
    if (magickDifference != 0) {
        return magickDifference;
    }
    return UnitSort_CompareAssignedNumbers(leftUnitEntry, rightUnitEntry);
}
