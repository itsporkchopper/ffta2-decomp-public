#include "party_menu_unit_sort.h"

extern s32 Unit_CalculateDerivedProperty(s32, s32, s32);

s32 UnitSort_CompareResistanceDescending(void *firstEntry, void *secondEntry) {
    s32 *leftUnitEntry = (s32 *)firstEntry;
    s32 *rightUnitEntry = (s32 *)secondEntry;
    s32 rightUnit = *rightUnitEntry;
    s32 leftResistance = Unit_CalculateDerivedProperty(*leftUnitEntry, 0, 0x24);
    s32 resistanceDifference = Unit_CalculateDerivedProperty(rightUnit, 0, 0x24) - leftResistance;
    if (resistanceDifference != 0) {
        return resistanceDifference;
    }
    return UnitSort_CompareAssignedNumbers(leftUnitEntry, rightUnitEntry);
}
