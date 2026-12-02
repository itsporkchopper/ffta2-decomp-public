#include "types.h"
extern s32 Unit_IsEligibleForCommandLoopSelection(u32 unit);
extern u32 Unit_GetProperty(u32 unit, u32 propertyId);
s32 Battle_CompareCommandLoopUnitPriority(u32 *leftUnitEntry, u32 *rightUnitEntry)
{
    u32 leftUnit = *leftUnitEntry;
    u32 rightUnit = *rightUnitEntry;
    if (Unit_IsEligibleForCommandLoopSelection(leftUnit) == 0 && Unit_IsEligibleForCommandLoopSelection(rightUnit) == 0)
        return 0;
    if (Unit_IsEligibleForCommandLoopSelection(leftUnit) != 0 && Unit_IsEligibleForCommandLoopSelection(rightUnit) == 0)
        return -1;
    if (Unit_IsEligibleForCommandLoopSelection(leftUnit) == 0 && Unit_IsEligibleForCommandLoopSelection(rightUnit) != 0)
        return 1;
    if (Unit_GetProperty(leftUnit, 0xe) > Unit_GetProperty(rightUnit, 0xe))
        return -1;
    return Unit_GetProperty(leftUnit, 0xe) < Unit_GetProperty(rightUnit, 0xe) ? 1 : 0;
}
