#include "party_menu_unit_sort.h"

extern s32 Unit_CalculateDerivedProperty(s32, s32, s32);

s32 UnitSort_CompareMagickDescending(void *firstEntry, void *secondEntry) {
    s32 *leftUnitEntry = (s32 *)firstEntry;
    s32 *rightUnitEntry = (s32 *)secondEntry;
    s32 rightUnit = *rightUnitEntry;
    s32 leftMagick = Unit_CalculateDerivedProperty(*leftUnitEntry, 0, 0x23);
    s32 magickDifference = Unit_CalculateDerivedProperty(rightUnit, 0, 0x23) - leftMagick;
    if (magickDifference != 0) {
        return magickDifference;
    }
    return UnitSort_CompareAssignedNumbers(leftUnitEntry, rightUnitEntry);
}
