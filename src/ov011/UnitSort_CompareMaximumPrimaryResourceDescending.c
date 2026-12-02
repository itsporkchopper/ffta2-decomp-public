#include "party_menu_unit_sort.h"

extern s32 Unit_GetProperty(s32, s32);

s32 UnitSort_CompareMaximumPrimaryResourceDescending(void *firstEntry, void *secondEntry) {
    s32 *firstEntryWords = (s32 *)firstEntry;
    s32 *secondEntryWords = (s32 *)secondEntry;
    s32 secondUnit = *secondEntryWords;
    s32 firstUnit = *firstEntryWords;
    s32 valueDifference = Unit_GetProperty(secondUnit, 0x1e) - Unit_GetProperty(firstUnit, 0x1e);
    if (valueDifference != 0) {
        return valueDifference;
    }
    return UnitSort_CompareAssignedNumbers(firstEntryWords, secondEntryWords);
}
