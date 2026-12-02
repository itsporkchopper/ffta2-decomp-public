#include "party_menu_unit_sort.h"

extern s32 Unit_CalculateDerivedProperty(s32, s32, s32);

s32 UnitSort_CompareEvasionDescending(void *firstEntry, void *secondEntry) {
    s32 *leftUnitEntry = (s32 *)firstEntry;
    s32 *rightUnitEntry = (s32 *)secondEntry;
    s32 rightUnit = *rightUnitEntry;
    s32 leftEvasion = Unit_CalculateDerivedProperty(*leftUnitEntry, 0, 0x75);
    s32 evasionDifference = Unit_CalculateDerivedProperty(rightUnit, 0, 0x75) - leftEvasion;
    if (evasionDifference != 0) {
        return evasionDifference;
    }
    return UnitSort_CompareAssignedNumbers(leftUnitEntry, rightUnitEntry);
}
