#include "party_menu_unit_sort.h"

extern s32 Unit_GetProperty(s32, s32);

s32 UnitSort_CompareMvpValuesDescending(void *firstEntry, void *secondEntry) {
    s32 *leftUnitEntry = (s32 *)firstEntry;
    s32 *rightUnitEntry = (s32 *)secondEntry;
    s32 rightUnit = *rightUnitEntry;
    s32 leftUnit = *leftUnitEntry;
    s32 mvpValueDifference = Unit_GetProperty(rightUnit, 0x10) - Unit_GetProperty(leftUnit, 0x10);
    if (mvpValueDifference != 0) {
        return mvpValueDifference;
    }
    return UnitSort_CompareAssignedNumbers(leftUnitEntry, rightUnitEntry);
}
