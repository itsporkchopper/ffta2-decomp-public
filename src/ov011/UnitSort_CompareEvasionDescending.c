#include "types.h"

extern s32 Unit_CalculateDerivedProperty(s32, s32, s32);
extern s32 UnitSort_CompareAssignedNumbers(s32 *, s32 *);

s32 UnitSort_CompareEvasionDescending(s32 *leftUnitEntry, s32 *rightUnitEntry) {
    s32 rightUnit = *rightUnitEntry;
    s32 leftEvasion = Unit_CalculateDerivedProperty(*leftUnitEntry, 0, 0x75);
    s32 evasionDifference = Unit_CalculateDerivedProperty(rightUnit, 0, 0x75) - leftEvasion;
    if (evasionDifference != 0) {
        return evasionDifference;
    }
    return UnitSort_CompareAssignedNumbers(leftUnitEntry, rightUnitEntry);
}
