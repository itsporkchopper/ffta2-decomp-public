#include "types.h"

extern void Battle_BuildUnitOrder(s32 orderedUnitsOut, s32 turnOffset, s32 outputCount, s32 applyToUnits, s32 excludedUnits, s32 excludedUnitCount, s32 firstReadinessCost);

void Battle_BuildUnitOrderWithDefaultCost(s32 orderedUnitsOut, s32 turnOffset, s32 outputCount, s32 applyToUnits)
{
    Battle_BuildUnitOrder(orderedUnitsOut, turnOffset, outputCount, applyToUnits, 0, 0, 0x32);
}
