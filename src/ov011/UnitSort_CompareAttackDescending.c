#include "party_menu_unit_sort.h"

extern s32 Unit_CalculateDerivedProperty(s32, s32, s32);

s32 UnitSort_CompareAttackDescending(void *firstEntry, void *secondEntry) {
    s32 *leftUnitEntry = (s32 *)firstEntry;
    s32 *rightUnitEntry = (s32 *)secondEntry;
    s32 rightUnit = *rightUnitEntry;
    s32 leftAttack = Unit_CalculateDerivedProperty(*leftUnitEntry, 0, 0x21);
    s32 attackDifference = Unit_CalculateDerivedProperty(rightUnit, 0, 0x21) - leftAttack;
    if (attackDifference != 0) {
        return attackDifference;
    }
    return UnitSort_CompareAssignedNumbers(leftUnitEntry, rightUnitEntry);
}
