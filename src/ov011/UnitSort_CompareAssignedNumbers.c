#include "party_menu_unit_sort.h"

extern s32 Unit_GetProperty(s32, s32);

s32 UnitSort_CompareAssignedNumbers(void *firstEntry, void *secondEntry) {
    s32 *firstEntryWords = (s32 *)firstEntry;
    s32 *secondEntryWords = (s32 *)secondEntry;
    s32 secondUnit = *secondEntryWords;
    s32 firstAssignedNumber = Unit_GetProperty(*firstEntryWords, 7);
    return firstAssignedNumber - Unit_GetProperty(secondUnit, 7);
}
