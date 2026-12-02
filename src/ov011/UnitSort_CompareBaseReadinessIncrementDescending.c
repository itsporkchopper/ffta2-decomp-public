#include "party_menu_unit_sort.h"

extern s32 Unit_CalculateDerivedProperty(s32, s32, s32);

s32 UnitSort_CompareBaseReadinessIncrementDescending(void *firstEntry, void *secondEntry) {
    s32 *firstEntryWords = (s32 *)firstEntry;
    s32 *secondEntryWords = (s32 *)secondEntry;
    s32 secondUnit = *secondEntryWords;
    s32 firstUnitValue = Unit_CalculateDerivedProperty(*firstEntryWords, 0, 0x11);
    s32 valueDifference = Unit_CalculateDerivedProperty(secondUnit, 0, 0x11) - firstUnitValue;
    if (valueDifference != 0) {
        return valueDifference;
    }
    return UnitSort_CompareAssignedNumbers(firstEntryWords, secondEntryWords);
}
