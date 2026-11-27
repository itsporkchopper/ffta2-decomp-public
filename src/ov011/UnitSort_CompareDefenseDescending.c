#include "types.h"

extern s32 Unit_CalculateDerivedProperty(s32, s32, s32);
extern s32 UnitSort_CompareAssignedNumbers(s32 *, s32 *);

s32 UnitSort_CompareDefenseDescending(s32 *leftUnitEntry, s32 *rightUnitEntry) {
    s32 rightUnit = *rightUnitEntry;
    s32 leftDefense = Unit_CalculateDerivedProperty(*leftUnitEntry, 0, 0x22);
    s32 defenseDifference = Unit_CalculateDerivedProperty(rightUnit, 0, 0x22) - leftDefense;
    if (defenseDifference != 0) {
        return defenseDifference;
    }
    return UnitSort_CompareAssignedNumbers(leftUnitEntry, rightUnitEntry);
}
