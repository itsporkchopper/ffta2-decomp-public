#include "types.h"

extern s32 UnitData_GetProperty(s32 templateIndex, s32 unitTypeIndex, s32 propertyId);

BOOL EventScript_IsUnitTypeExcludedFromRandomPlacement(s32 unitType)
{
    if (unitType == 0) {
        return 1;
    }
    return UnitData_GetProperty(0, unitType, 0x8c) != 0;
}
