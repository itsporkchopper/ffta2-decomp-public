#include "types.h"

extern s32 UnitData_GetProperty(s32 a, s32 b, s32 c);

BOOL EventScript_IsUnitTypeExcludedFromRandomPlacement(s32 a)
{
    if (a == 0) {
        return 1;
    }
    return UnitData_GetProperty(0, a, 0x8c) != 0;
}
