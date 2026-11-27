#include "types.h"

extern s32 Unit_CalculateDerivedProperty(s32, s32, s32);
extern s32 UnitSort_CompareAssignedNumbers(s32 *, s32 *);

s32 UnitSort_CompareResistanceDescending(s32 *leftUnitEntry, s32 *rightUnitEntry) {
    s32 rightUnit = *rightUnitEntry;
    s32 leftResistance = Unit_CalculateDerivedProperty(*leftUnitEntry, 0, 0x24);
    s32 resistanceDifference = Unit_CalculateDerivedProperty(rightUnit, 0, 0x24) - leftResistance;
    if (resistanceDifference != 0) {
        return resistanceDifference;
    }
    return UnitSort_CompareAssignedNumbers(leftUnitEntry, rightUnitEntry);
}
